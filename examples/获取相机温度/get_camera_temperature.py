#需要连接相机
from techlego_sdk import binary_protocol, scan3d_client
import sys

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#获取相机状态
operation_status = client.get_camera_state()

#相机关闭将其打开
if operation_status == False:
    print("camera is closed,openning camera")
    client.open_camera(0)
    print("open success")
else:
    print("camera is open")

#获取右相机温度
success,temperature = client.get_camera_temperature(0)
if success:
    print(f"Left Camera temperature:{temperature:.2f}°C")
else:
    print("Failed to get Left Camera temperature.")

#获取右相机温度
success,temperature = client.get_camera_temperature(1)
if success:
    print(f"Right Camera temperature:{temperature:.2f}°C")
else:
    print("Failed to get Right Camera temperature.")






