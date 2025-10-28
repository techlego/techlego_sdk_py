#需要连接相机
from techlego_sdk import binary_protocol, scan3d_client, pos6d_bvec, pos6d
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

#设置光源投射模式为关闭
operation_status = client.set_project_mode(0);
if operation_status == False:
    print("set lignt mode fail")
    sys.exit()
print("set lignt mode close")
time.sleep(2)

#设置光源投射模式为全亮
operation_status = client.set_project_mode(1);
if operation_status == False:
    print("set lignt mode fail")
    sys.exit()
print("set lignt mode fully bright")
time.sleep(2)

#设置光源投射模式为对焦
operation_status = client.set_project_mode(2);
if operation_status == False:
    print("set lignt mode fail")
    sys.exit()
print("set lignt mode focusing")
