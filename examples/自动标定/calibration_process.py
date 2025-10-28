from techlego_sdk import binary_protocol, scan3d_client, robot_type, double_bvec
import math
import os
#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)

#通过协议创建客户端
client = scan3d_client(protocol)

#角度转弧度
def angle2arc (d:float) -> float:
    return d * math.pi / 180

#连接机器人
type = robot_type(6)
operation_status = client.free_mode_connect_robot(type, "192.168.1.100", 8899)

#设置相机亮度
client.open_camera(0)
client.set_camera_brightness(2)
#设置投射白光
client.set_project_mode(1)
#标定行数
row = 29
#标定列数
column = 29
#环境温度
temperature = 20.0
#标定配置文件，需要找相关人员获取，有此文件就不用配置标定靶单个格长、标定靶单个格宽和标定靶热胀系数参数
calibration_file_path = "D:\\test\\M-1150.ctf"
client.set_camera_calibration_para(row,column,temperature,0,0,0,True,calibration_file_path,"")

#加载六轴移动文件  
#该移动示例只能在有固定标定板的机器人使用，注意使用场景。
cali_path = "D:\\test\\auto_cali.asc"
cali_data = []
with open(cali_path,"r") as file:
     for line in file:
        data = list(map(float, line.split())) 
        cali_data.append(data)
dest = []
for row in cali_data:
    bvec = double_bvec()
    for j in range(6):
        bvec.emplace_back(row[j])
    dest.append(bvec)

#机器人六轴移动
client.move_robot_by_robot_six_angle(dest[0],False)
for i in range(5):
    client.move_robot_by_robot_six_angle(dest[i+1], False)
    #进行相机标定
    is_cali = client.calibration_by_index(i)
    if(is_cali == False):
        print("err cali")
#标定解算
client.calibration_resolve(True)

#将相机改为对焦模式
operation_flag = client.set_project_mode(2)

if(operation_flag == False):
    print("set)project_mode err")
else:
    print("calibration success")
