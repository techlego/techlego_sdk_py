from techlego_sdk import binary_protocol, scan3d_client
import os

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)

#通过协议创建客户端
client = scan3d_client(protocol)

#打开工程
# path = os.getcwd() + "\\test\\test.vtop";
# print(path)
# if not client.open_project(path) :
#     print("打开工程失败")
#     exit(0)

#获取标记点前需要打开导出窗口
client.export_window_show()

#获取工程中标记点
md = client.get_mark_data()

#关闭导出窗口
client.export_window_close()

#打印标记点
for d in md:
    print(f"x:{d.x} y:{d.y} z:{d.z} nx:{d.nx} ny:{d.ny} nz:{d.nz} r:{d.r}")


