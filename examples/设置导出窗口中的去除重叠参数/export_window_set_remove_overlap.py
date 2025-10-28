from techlego_sdk import binary_protocol, scan3d_client, remove_overlap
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

#显示窗口
client.export_window_show()

#创建并设置用于设置去除重叠参数的对象

ro = remove_overlap()
#以下参数中第一个代表设置的值，第二个代表是否修改此项
ro.set_enable(True, True) #是否激活去除重叠
ro.set_deep(2, True) #去除重叠深度
ro.set_factor(3, True) #去除重叠系数

#设置去除重叠参数
client.export_window_set_remove_overlap(ro)

