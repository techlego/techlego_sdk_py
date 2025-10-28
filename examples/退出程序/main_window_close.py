from techlego_sdk import binary_protocol, scan3d_client
import sys
import os
import time

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#退出程序
client.main_window_close()