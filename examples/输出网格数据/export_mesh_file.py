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
#导出网格数据，之后会关闭项目
client.export_mesh_file("d:\\mesh.ply")
#此后可在D盘根目录下找到网格文件数据mesh.ply
mesh1 = client.export_mesh_file2("d:\\mesh1.ply")
#此后可在D盘根目录下找到网格文件数据mesh1.ply

