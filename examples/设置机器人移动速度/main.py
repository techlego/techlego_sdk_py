from techlego_sdk import binary_protocol, scan3d_client, robot_type
import math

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
    
#设置机器人角速度
client.set_robot_global_end_max_angle_speed(10);

#设置机器人线速度
client.set_robot_global_end_max_line_speed(10);