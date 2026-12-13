from ultralytics import YOLO

def main():
    # 加载模型。你需要确保 yolo26n-pose.pt 文件在这个文件夹下
    model = YOLO("yolo11n-pose.pt") 
    
    model.train(
        data="/home/fca/桌面/yolo/dataset/dataset.yaml", 
        epochs=50,
        imgsz=640,
        # 训练参数
        device=0,           # 使用你的 RTX 5060 显卡
        batch=8,            # 批次大小，如果显存报错（OOM），就改成 4 或者 2
        workers=4,          # 数据加载线程
        project="/home/fca/桌面/yolo/armor", # 训练结果保存目录
        name="armor",       # 结果文件夹名
        exist_ok=True,
    )
    
    # 训练结束后自动进行验证
    metrics = model.val(data="/home/fca/桌面/yolo/dataset/dataset.yaml", device=0)
    print(metrics)

if __name__ == "__main__":
    main()