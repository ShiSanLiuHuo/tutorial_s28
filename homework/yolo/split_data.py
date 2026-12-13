import os
import random
import shutil

# 1. 设置你的数据集路径 (根据你现在的截图，就是相对路径 dataset)
dataset_dir = 'dataset'
images_dir = os.path.join(dataset_dir, 'images')
labels_dir = os.path.join(dataset_dir, 'labels')

# 2. 创建新的文件夹结构
splits = ['train', 'val', 'test']
for split in splits:
    os.makedirs(os.path.join(images_dir, split), exist_ok=True)
    os.makedirs(os.path.join(labels_dir, split), exist_ok=True)

# 3. 获取所有的图片文件名 (假设图片是 .jpg 或 .png)
# 过滤掉文件夹，只留文件
all_files = [f for f in os.listdir(images_dir) if os.path.isfile(os.path.join(images_dir, f))]
# 提取文件名（不包含后缀），方便找对应的 txt
file_names = [os.path.splitext(f)[0] for f in all_files]

# 4. 随机打乱顺序
random.seed(42) # 固定随机种子，保证每次划分结果一样
random.shuffle(file_names)

# 5. 按照 7:2:1 划分 (2000张图：1400 / 400 / 200)
total = len(file_names)
train_end = int(total * 0.7)
val_end = int(total * 0.9)

train_names = file_names[:train_end]
val_names = file_names[train_end:val_end]
test_names = file_names[val_end:]

# 6. 定义复制函数
def move_files(names, split_name):
    for name in names:
        # 找原图片
        for ext in ['.jpg', '.png', '.jpeg']:
            img_path = os.path.join(images_dir, name + ext)
            if os.path.exists(img_path):
                shutil.copy(img_path, os.path.join(images_dir, split_name, name + ext))
                break
        
        # 找原标签
        label_path = os.path.join(labels_dir, name + '.txt')
        if os.path.exists(label_path):
            shutil.copy(label_path, os.path.join(labels_dir, split_name, name + '.txt'))

# 7. 执行复制
print("正在划分数据集...")
move_files(train_names, 'train')
move_files(val_names, 'val')
move_files(test_names, 'test')

print(f"划分完成！训练集: {len(train_names)} 张，验证集: {len(val_names)} 张，测试集: {len(test_names)} 张。")