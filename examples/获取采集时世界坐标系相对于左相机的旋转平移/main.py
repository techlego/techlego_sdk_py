from techlego_sdk import binary_protocol, scan3d_client
import os

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)

#通过协议创建客户端
client = scan3d_client(protocol)

#打开工程
path = os.getcwd() + "\\test\\test.vtop";
print(path)
if not client.open_project(path) :
    print("打开工程失败")
    exit(0)

#获取扫描幅数
count = client.get_total_scan_groups()

#获取每幅的rt
for i in range(count):
    # rt前9个值为旋转矩阵，后单个值为平移向量
    rt = client.get_camera_rt_by_group_index(i)
    if(len(rt) == 0):
        print("获取rt失败")
        exit(0)
    print(f"index {i} data {rt}")
    