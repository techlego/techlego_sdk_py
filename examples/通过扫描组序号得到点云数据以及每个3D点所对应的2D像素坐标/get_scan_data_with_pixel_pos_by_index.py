from techlego_sdk import binary_protocol, scan3d_client, double_bvec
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
#获取指定组点云信息

res = double_bvec()

client.get_scan_data_with_pixel_pos_by_index(res, 3)

print("display 10 points:")
#输出前10个点数据（坐标，法向量,2D下坐标）
i = 0;
for j in range(10):
    print("points index:")
    print("x,y,z: ")
    print(res[8*i], res[8*i+1], res[8*i+2], )
    print("nx,ny,nz: ")
    print(res[8*i+3], res[8*i+4], res[8*i+5], )
    print("2d x,y: ")
    print(res[8*i+6], res[8*i+7],)
    print("------")
    i+=1
    if i >= 10:
        break
    
