#需要连接相机
from techlego_sdk import binary_protocol, scan3d_client, image_info
import sys

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#查看相机状态，若相机关闭则将其打开
is_open = client.get_camera_state()
if is_open == False:
    client.open_camera(0)

#查看打开是否成功
is_open = client.get_camera_state()
if is_open == False:
    print("open camera failed")
    sys.exit()

#获取指定相机图片数据并输出
list1 = client.get_camera_data()

print("number of image datas: ")
print(list1.__len__())

for data in list1:
    print("height: ", data.height)
    print("width: ", data.width)
    print("byte count: ", data.byte_count)
    print("------")
