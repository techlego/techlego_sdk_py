from techlego_sdk import binary_protocol, scan3d_client, robot_type, double_bvec
import math

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#角度转弧度
def angle2arc (d:float) -> float:
    return d * math.pi / 180

type = robot_type(6)
operation_status = client.free_mode_connect_robot(type, "192.168.1.100", 8899)

if (operation_status == True):
    print("connect success")
else:
    print("connect failed")

#机器人目标位姿，六个值分别为六个关节角
dest = double_bvec()
for i in range(6):
    dest.emplace_back(angle2arc(90)) #测试用数据，实际运行时需要填入目标关节角

client.move_robot_by_robot_six_angle(dest, False)