from techlego_sdk import binary_protocol, scan3d_client, pos6d_bvec, pos6d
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
#获取标记点信息
points = client.get_feature_data()
#输出所有标记点信息（坐标，法向量）
for point in points:
    print("points index:")
    print("x,y,z: ")
    print(point.x, point.y, point.z, )
    print("nx,ny,nz: ")
    print(point.nx, point.ny, point.nz, )
    print("------")

#根据项目文件打开项目，项目文件不存在会失败
path = os.getcwd() + "\\testpy.vtop"
is_open = client.open_project(path)
if is_open == False:
    print("open project fail")
    sys.exit()
print("open project success")
#获取最后一组标记点信息
points = client.get_last_feature_data()
#输出所有标记点信息（坐标，法向量）
print("\nlast feature data:")
for point in points:
    print("points index:")
    print("x,y,z: ")
    print(point.x, point.y, point.z, )
    print("nx,ny,nz: ")
    print(point.nx, point.ny, point.nz, )
    print("------")