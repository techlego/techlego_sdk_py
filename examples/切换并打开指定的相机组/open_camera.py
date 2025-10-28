#需要连接相机
from techlego_sdk import binary_protocol, scan3d_client
import sys

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#获取相机状态
operation_status = client.get_camera_state()

#相机打开时将其关闭
if operation_status == True:
    print("camera is open, close camera")
    client.close_camera()
else:
    print("camera is closed")
    
#检验当前相机是否为关闭状态
operation_status = client.get_camera_state()
if operation_status == True:
    print("close camera failed!")
    sys.exit()

#打开相机
client.open_camera(0)

#检验当前相机是否为打开状态
operation_status = client.get_camera_state()
if operation_status == False:
    print("Open camera failed!")
else:
    print("Open camera success")