#连接相机
from techlego_sdk import binary_protocol,scan3d_client
import os

#通过IP端口创建协议
protocol = binary_protocol("localhost",5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#获取相机状态
operation_status = client.get_camera_state()
#相机关闭将其打开
if operation_status == False:
    print("camera is closed,openning camera")
    client.open_camera(0)
    print("open success")
else:
    print("camera is open")

#将数据导入移动数据窗口
path = os.getcwd() + "\\test.asc"
ret = client.load_feature_align_data_from_file(path,False)
if ret == False:
    print("移动数据导入失败！")

#将数据移动到参考数据窗口
path = os.getcwd() + "\\test.asc"
ret = client.load_feature_align_data_from_file(path,True)
if ret == False:
    print("参考数据导入失败！")

#特征拼接
res = client.feature_align2()
if res == False:
    print("特征拼接失败！")

#特征拼接后的旋转矩阵
tt1 = " ".join(f"{element:.6f}"for element in res.pose.t)
tt2 = "\n".join(" ".join(f"{element:.6f}" for element in row) for row in res.pose.r)
print(f"平移向量:\n{tt1}")
print(f"旋转矩阵:\n{tt2}")

#特征拼接后的拟合误差
print (f"拟合误差:\n{res.error}\n")
#特征拼接后的匹配上的点序号
print(f"匹配点数:\n{len(res.indices)}\n")
