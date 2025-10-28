#需要连接相机
from techlego_sdk import binary_protocol, scan3d_client
import sys
import os

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#查询相机状态
operation_status = client.get_camera_state()

#相机关闭时将其打开
if operation_status == False:
    print("camera is closed, open camera")
    client.open_camera(0)
else:
    print("camera is open")

#根据项目文件打开项目，项目文件不存在会失败
path = os.getcwd() + "\\testpyempty.vtop"
is_open = client.open_project(path)
if is_open == False:
    print("open project fail")
    sys.exit()
print("open project success")

#进行扫描
operation_status = client.start_scan()

if operation_status == False:
    print("scan failed")
else:
    print("scan success")

#进行扫描并替换
client.start_scan_by_index(0)