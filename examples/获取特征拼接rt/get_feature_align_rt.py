from techlego_sdk import binary_protocol, scan3d_client

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)
#获取
rt_pose = client.manual_align_window_get_result()

print("x,y,z: ")
print(rt_pose.pose.t[0],rt_pose.pose.t[1], rt_pose.pose.t[2])

print("nx,ny,nz: ")
for row in rt_pose.pose.r:
    print(row)