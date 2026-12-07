from ultralytics import YOLO


def main():
    #以下涉及到路径请换为自己实际路径
    model = YOLO("/home/phoenix/Desktop/tuorial_s28/tutorial_s28/homework/yolo/yolo26n-pose.pt")
    model.train(
        data="/home/phoenix/Desktop/tuorial_s28/tutorial_s28/homework/yolo/dataset/dataset.yaml",
        epochs=50,
        imgsz=640,
        #TODO:请看yolo文档并自行设置训练参数
        project="/home/phoenix/Desktop/tuorial_s28/tutorial_s28/homework/yolo/armor",
        name="armor",
        exist_ok=True,
    )
    metrics = model.val(data="/home/phoenix/Desktop/tuorial_s28/tutorial_s28/homework/yolo/dataset/dataset.yaml", device=0)
    print(metrics)


if __name__ == "__main__":
    main()
