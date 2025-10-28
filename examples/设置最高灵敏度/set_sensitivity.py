from techlego_sdk import binary_protocol, scan3d_client,sensitivity_param

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

client.set_highest_sensitivity()
