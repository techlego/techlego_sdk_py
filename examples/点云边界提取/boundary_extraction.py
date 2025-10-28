from techlego_sdk import binary_protocol, scan3d_client, pos6f_bvec, pos3f_bvec, pos3f,calculate_boundary

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)
#获取选中的点云
select_points = client.get_select_points();
#获取点云边界序号
boundary_num = calculate_boundary(select_points,1)
print("边界点云编号: ")
for row in boundary_num:
    print(row)
