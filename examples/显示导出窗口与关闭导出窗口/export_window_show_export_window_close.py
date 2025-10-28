from techlego_sdk import binary_protocol, scan3d_client
import sys
import os
import time

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#根据项目文件打开项目，项目文件不存在会失败
path = os.getcwd() + "\\testpy.vtop"
is_open = client.open_project(path)
if is_open == False:
    print("open project fail")
    sys.exit()
print("open project success")

#显示窗口，3秒后关闭
client.export_window_show()
time.sleep(3)
client.export_window_close()