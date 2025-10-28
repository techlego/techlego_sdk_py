from techlego_sdk import binary_protocol, scan3d_client, tree_3f, pos3f_bvec, pos3f,calculate_curvature

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)
#获取选中的点云
all_points = client.get_select_points();
#计算点云曲率
curature = calculate_curvature(all_points,1)
#输出坐标
print("点云曲率: ")
for row in curature:
    print(row)