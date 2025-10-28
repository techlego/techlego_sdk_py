from techlego_sdk import binary_protocol, scan3d_client

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)

#通过协议创建客户端
client = scan3d_client(protocol)

#获取手动拼接窗口的拼接结果
pose_res = client.manual_align_window_get_result()

#查看结果是否合法
if(not pose_res.valid):
    print("pose result is not valid")

#查看旋转矩阵，转换为numpy格式可以直接打印结果
print(pose_res.pose.r_to_np())

#查看平移向量，转换为numpy格式可以直接打印结果
print(pose_res.pose.t_to_np())

