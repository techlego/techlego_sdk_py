#需要连接相机
from techlego_sdk import binary_protocol, scan3d_client, pos6d_bvec, pos6d
import sys
import os

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#根据项目文件打开项目，项目文件不存在会失败
path = os.getcwd() + "\\testpyempty.vtop"
is_open = client.open_project(path)
if is_open == False:
    print("open project fail")
    sys.exit()
print("open project success")

#获取相机状态
operation_status = client.get_camera_state()
#相机关闭时将其打开
if operation_status == False:
    print("camera is closed, open camera")
    client.open_camera(0)
else:
    print("camera is open")

#扫描并得到点云
points = client.scan_and_get_data()
#输出点数
print("number of points: ", points.__len__())
print("display 10 points:")
#输出前10个点数据（坐标，法向量）
i = 0;
for point in points:
    print("points index:")
    print("x,y,z: ")
    print(point.x, point.y, point.z, )
    print("nx,ny,nz: ")
    print(point.nx, point.ny, point.nz, )
    print("------")
    i+=1
    if i >= 10:
        break
    
