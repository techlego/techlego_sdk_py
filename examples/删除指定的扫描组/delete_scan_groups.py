from techlego_sdk import binary_protocol, scan3d_client
import sys
import os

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

#扫描组编号从0开始，因此删除的是第3，4，6组
list1 = [2, 3, 5]

operation_status = client.delete_scan_groups(list1)

if (operation_status == True):
    print("delete success")
else:
    print("delete failed")

