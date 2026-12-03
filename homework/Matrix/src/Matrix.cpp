#include "Matrix.hpp"
#include <stdexcept>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <limits>
// 构造函数
Matrix::Matrix(int rows, int cols) 
    : rows(rows), cols(cols) ,data(nullptr) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("矩阵的行数和列数必须大于0");
    }
    data = new double *[rows];
    for (int i = 0; i < rows; ++i) {
        data[i] = new double [cols]();
    }
    
}

// 拷贝构造函数
Matrix::Matrix(const Matrix &other) 
    : rows(other.rows), cols(other.cols), data(nullptr) {
    data = new double *[rows];
    for (int i = 0; i < rows; ++i) {
        data[i] = new double [cols];
        for (int j = 0; j < cols; ++j) {
            data[i][j] = other.data[i][j];
        }
    }
}

// 移动构造函数
Matrix::Matrix(Matrix &&other)
    : rows(other.rows), cols(other.cols), data(other.data) {
    other.data = nullptr;
    other.rows = 0;
    other.cols = 0;
}

// 析构函数
Matrix::~Matrix() {
    for (int i = 0; i < rows; ++i) {
        delete[] data[i];
    }
    delete[] data;
}

// 设置矩阵元素
Matrix &Matrix::set(int row, int col, double value) {
    if (row <= 0 || row > rows || col <= 0 || col > cols) {
        throw std::out_of_range("索引超出范围");
    }
    data[row - 1][col - 1] = value;
    return *this;
}

// 获取矩阵元素
double Matrix::get(int row, int col) const {
    if (row <= 0 || row > rows || col <= 0 || col > cols) {
        throw std::out_of_range("索引超出范围");
    }
    return data[row - 1][col - 1];
}

// 获取矩阵行
double *Matrix::getRow(int row) const {
    if (row < 1 || row > rows) {
        throw std::out_of_range("索引超出范围");
    }
    return data[row - 1];
}

// 设置矩阵行
Matrix &Matrix::setRow(int row, double *values) {
    if (row < 1 || row > rows) {
        throw std::out_of_range("索引超出范围");
    }
    if (!values) {
        throw std::invalid_argument("无效值");
    }
    for (int i = 0; i < cols; ++i) {
        data[row - 1][i] = values[i];
    }
    return *this;
    }

// 获取矩阵列
double *Matrix::getCol(int col) const {
    if (col < 1 || col > cols) {
    throw std::out_of_range("索引超出范围");
    } 
    double *col_temp = new double[rows];
    for (int i = 0; i < rows; ++i) {
        col_temp[i] = data[i][col - 1];
    }
    return col_temp;
}

// 设置矩阵列
Matrix &Matrix::setCol(int col, double *values) {
    if (col < 1 || col > cols) {
    throw std::out_of_range("索引超出范围");
    } 
    if (!values) {
        throw std::invalid_argument("无效值");
    }
    for (int i = 0; i < rows; ++i) {
        data[i][col - 1] = values[i];
    }
    return *this;
}

// 获取矩阵行数
int Matrix::getRows() const{
    return rows;
}

// 获取矩阵列数
int Matrix::getCols() const{
    return cols;
}

// 获取矩阵数据
double **Matrix::getData() const{
    return data;
}

// 打印矩阵
void Matrix::print() const{
    for (int i = 0; i < rows; ++i){
        for (int j = 0; j < cols; ++j){
            std::cout << std::setw(10) << data[i][j];
        }
        std::cout << '\n';
    }
}

// 矩阵加法
Matrix Matrix::add(const Matrix &other) const{
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("两个矩阵的行/列不匹配");
    }

    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i){
        for (int j = 0; j < cols; ++j){
            result.data[i][j] = data[i][j] + other.data[i][j];
        }
    }
    return result;
}

// 矩阵乘法
Matrix Matrix::multiply(const Matrix &other) const{
    if (cols != other.rows){
        throw std::invalid_argument("二者维度不匹配");
    }
    Matrix result(rows,other.cols);
    for (int i = 0; i < rows; ++i){
        for (int j = 0; j < cols; ++j){
            for (int k = 0; k < other.cols; ++k){
                result.data[i][k] += data[i][j] * other.data[j][k];
            }
        }
    }
    return result;
}

// 矩阵转置
Matrix Matrix::transpose() const{
    Matrix result(cols, rows);
    for (int i = 0; i < rows; ++i){
        for (int j = 0; j < cols; ++j){
            result.data[j][i] = data[i][j];
        }
    }
    return result;
}

// 矩阵求逆 (这个真不会
Matrix Matrix::inverse() const {
    if (!Matrix::isSquare()) {
        throw std::invalid_argument("非方阵无法求逆");
    }

    const int n = rows;

    // left 保存原矩阵的副本，right 从单位矩阵开始
    Matrix left(*this);
    Matrix right(n, n);

    for (int i = 0; i < n; ++i) {
        right.data[i][i] = 1.0;
    }

    for (int col = 0; col < n; ++col) {
        // 在当前列，从 col 行开始找绝对值最大的主元
        int pivotRow = col;
        for (int row = col + 1; row < n; ++row) {
            if (std::abs(left.data[row][col]) >
                std::abs(left.data[pivotRow][col])) {
                pivotRow = row;
            }
        }

        const double pivot = left.data[pivotRow][col];

        // 按当前矩阵的最大元素来确定近零阈值
        double scale = 0.0;
        for (int row = 0; row < n; ++row) {
            for (int j = 0; j < n; ++j) {
                scale = std::max(scale, std::abs(left.data[row][j]));
            }
        }

        const double tolerance =
            std::numeric_limits<double>::epsilon() * n * scale;

        if (std::abs(pivot) <= tolerance) {
            throw std::runtime_error("矩阵不可逆或数值上接近不可逆");
        }

        // 把主元行交换到当前行，左右两边都要交换
        if (pivotRow != col) {
            for (int j = 0; j < n; ++j) {
                std::swap(left.data[col][j], left.data[pivotRow][j]);
                std::swap(right.data[col][j], right.data[pivotRow][j]);
            }
        }

        // 主元行除以主元，使当前主元变成 1
        const double divisor = left.data[col][col];
        for (int j = 0; j < n; ++j) {
            left.data[col][j] /= divisor;
            right.data[col][j] /= divisor;
        }

        // 消掉其他行当前列的元素
        for (int row = 0; row < n; ++row) {
            if (row == col) {
                continue;
            }

            const double factor = left.data[row][col];
            for (int j = 0; j < n; ++j) {
                left.data[row][j] -= factor * left.data[col][j];
                right.data[row][j] -= factor * right.data[col][j];
            }
        }
    }

    // left 已经化成单位矩阵，right 就是逆矩阵
    return right;
}

// 矩阵行列式 （这个也不会
double Matrix::determinant() const {
    if (!Matrix::isSquare()) {
        throw std::invalid_argument("非方阵无法求逆");
    }

    const int n = rows;
    Matrix temp(*this);  // 复制一份，消元不修改原矩阵
    double det = 1.0;

    for (int col = 0; col < n; ++col) {
        // 找当前列绝对值最大的主元行
        int pivotRow = col;
        for (int row = col + 1; row < n; ++row) {
            if (std::abs(temp.data[row][col]) >
                std::abs(temp.data[pivotRow][col])) {
                pivotRow = row;
            }
        }

        // 整列都为 0，行列式为 0
        if (temp.data[pivotRow][col] == 0.0) {
            return 0.0;
        }

        // 交换行会让行列式变号
        if (pivotRow != col) {
            for (int j = 0; j < n; ++j) {
                std::swap(temp.data[col][j], temp.data[pivotRow][j]);
            }
            det = -det;
        }

        const double pivot = temp.data[col][col];
        det *= pivot;

        // 消掉主元下方的元素
        for (int row = col + 1; row < n; ++row) {
            const double factor = temp.data[row][col] / pivot;
            for (int j = col + 1; j < n; ++j) {
                temp.data[row][j] -= factor * temp.data[col][j];
            }
        }
    }

    return det;
}

//矩阵是否为方阵
bool Matrix::isSquare() const{
    return rows == cols;
}

    // 重载运算符 + - * / = == !=, 实现矩阵的加减乘除赋值比较
//重载加号
Matrix Matrix::operator+(const Matrix &other) const{
    return add(other);
}
//重载减号
//1.矩阵减法
Matrix Matrix::operator-(const Matrix &other) const{
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("两个矩阵的行/列不匹配");
    }
    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i){
        for (int j = 0; j < cols; ++j){
            result.data[i][j] = data[i][j] - other.data[i][j];
        }
    }
    return result;
}

//2.一元负号
Matrix Matrix::operator-() const{
    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i){
        for (int j = 0; j < cols; ++j){
            result.data[i][j] = -data[i][j];
        }
    }
    return result;
}

//矩阵乘法
Matrix Matrix::operator*(const Matrix &other) const{
    return multiply(other);
}

//矩阵除法
Matrix Matrix::operator/(const Matrix &other) const{
    return (multiply(other.inverse()));
}

// 赋值运算符 主要用在 a = b 这种情形
Matrix &Matrix::operator=(const Matrix &other){
    if (this == &other) return *this;
    Matrix temp(other);
    std::swap(rows, temp.rows);
    std::swap(cols, temp.cols);
    std::swap(data, temp.data);
    return *this;
}

// 移动赋值运算符 主要用在 a = Matrix(2,2) 情形
Matrix &Matrix::operator=(Matrix &&other){
    if (this == &other) return *this;
    if (data != nullptr) {
        for (int i = 0; i < rows; ++i) {
            delete[] data[i];
        }
        delete[] data;
    }
    rows = other.rows;
    cols = other.cols;
    data = other.data;
    other.rows = 0;
    other.cols = 0;
    other.data = nullptr;
    return *this;
}

//矩阵相等
bool Matrix::operator==(const Matrix &other) const{
    if (rows != other.rows || cols != other.cols) {
        return false;
    }
    for (int i = 0; i < rows; ++i){
        for (int j = 0; j < cols; ++j){
            if (data[i][j] != other.data[i][j]) return false;
        }
    }
    return true;
}

//矩阵不相等
bool Matrix::operator!=(const Matrix &other) const{
    return !(*this == other);
}
// 重载运算符 ()，实现矩阵的访问
double Matrix::operator()(int row, int col) const{
    if (row < 1 || row > rows || col < 1 || col > cols) {
        throw std::out_of_range("索引超出范围");
    }
    return data[row - 1][col - 1];
}

double &Matrix::operator()(int row, int col){
    if (row < 1 || row > rows || col < 1 || col > cols) {
        throw std::out_of_range("索引超出范围");
    }
    return data[row - 1][col - 1];
}

// 重载运算符 <<，实现矩阵的输入，如：Matrix m(2, 2); m << 1 << 2 << 3
//(hpp的演示不合理)
//Matrix &Matrix::operator<<(double value)
//需要加入成员游标标记插入位置 无法完成

//
std::ostream& operator<<(std::ostream& os, const Matrix& matrix){
    for (int i = 0; i < matrix.rows; ++i){
        for (int j = 0; j < matrix.cols; ++j){
            os << matrix.data[i][j] << ' ';
        }
        os << '\n';
    }
    return os;
}