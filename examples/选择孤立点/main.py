import numpy as np
from techlego_sdk import *

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)

#通过协议创建客户端
client = scan3d_client(protocol)

#选择孤立点
client.select_isolated_points(3)

#获取选择的孤立点
point = client.get_select_points()

#打印孤立点
print(point)