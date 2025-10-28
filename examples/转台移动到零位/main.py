from techlego_sdk import binary_protocol, scan3d_client

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)
#移动转台到零位
client.turntable_move_to_zero(False)