from techlego_sdk import *
import sys

CIRCUMFERENCE = 360

#通过IP端口创建协议
protocol = binary_protocol("localhost",5252)

#通过协议创建客户端
client = scan3d_client(protocol)

#根据路径和文件名打开项目，没有项目会自动创建项目
op_flag = client.open_project("D:\\soft_product1\\techlego_sdk\\Python\\examples\\单轴转台自动采集\\tmp_project\\tmp_project.vtop")
if op_flag :
    print("打开项目成功")
else :
    print("打开项目失败")
    op_flag = client.create_project("D:\\soft_product1\\techlego_sdk\\Python\\examples\\单轴转台自动采集\\","tmp_project")
    if op_flag :
        print("创建项目成功")
    else :
        print("创建项目失败")
        sys.exit()

#判断相机是否打开，没有打开则给出提示并返回
if not client.get_camera_state() :
    if not client.open_camera(0) :
        print("相机打开失败")
        sys.exit()

#删除项目内所有数据
client.delete_all_scan_groups()

#设置单次转动角度
degree = 90

#连续扫描，每次转盘转动
for i in range(CIRCUMFERENCE//degree) :
    #扫描获取物件点云数据到客户端
    client.start_scan()
    #每次扫描转动一次转台
    client.free_mode_turntable_move(degree,False)

#可以替代上面两行
# client.auto_scan_by_turntable(degree)

#移动转台回原位
client.turntable_move_to_zero(False)

#扫描结束保存工程
client.save_project()

#导出STL网格数据
client.export_mesh_file("D:\\soft_product1\\techlego_sdk\\Python\\examples\\单轴转台自动采集\\tmp_project.stl")

sys.exit()