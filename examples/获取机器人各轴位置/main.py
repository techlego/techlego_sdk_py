from techlego_sdk import binary_protocol, scan3d_client, robot_type

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)

#通过协议创建客户端
client = scan3d_client(protocol)

#连接机器人，以aubo机器人为例
operation_status = client.free_mode_connect_robot(robot_type.AUBO, "192.168.1.100", 8899)

if (operation_status == True):
    print("connect success")
else:
    print("connect failed")

#获取机器人轴位姿
pos = client.get_robot_pos()

#打印机器人轴位姿结果
for p in pos:
    print(p)