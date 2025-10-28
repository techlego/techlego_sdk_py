from techlego_sdk import binary_protocol, scan3d_client, robot_type, double_bvec

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

type = robot_type(6)
operation_status = client.free_mode_connect_robot(type, "192.168.1.100", 8899)

if (operation_status == True):
    print("connect success")
else:
    print("connect failed")

#机器人初始位姿，七个值分别为坐标xyz和四元数wxyz
start = double_bvec()
for i in range(7):
    start.emplace_back(1) #测试用数据，实际运行时需要填入坐标和四元数


#机器人目标位姿，七个值分别为坐标xyz和四元数wxyz
dest = double_bvec()
for i in range(7):
    dest.emplace_back(1) #测试用数据，实际运行时需要填入坐标和四元数

client.move_robot_by_robot_pos_and_orientation(start, dest, False)