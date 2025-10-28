#需要连接相机
from techlego_sdk import binary_protocol, scan3d_client
import sys
import time

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#获取相机状态
operation_status = client.get_camera_state()
#相机关闭时将其打开
if operation_status == False:
    print("camera is closed, open camera")
    client.open_camera(0)
else:
    print("camera is open")

#设置采集点云时标记点识别直径范围
client.set_feature_mark_diameters(0.1,1);

