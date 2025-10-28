from techlego_sdk import binary_protocol, scan3d_client,collect_parameters
import os
import sys
#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)

#通过协议创建客户端
client = scan3d_client(protocol)

#设置快速扫描
obj = collect_parameters()
obj.set_fast_scan(True,True)

#设置
client.collect_params_window_set(obj)

#打开相机
client.open_camera(0)

#根据项目文件打开项目，项目文件不存在会失败
path = os.getcwd() + "\\test.vtop"
is_open = client.open_project(path)
if is_open == False:
    print("open project fail")
    sys.exit()
print("open project success")

#开始扫描
client.start_scan()