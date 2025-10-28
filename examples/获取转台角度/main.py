from techlego_sdk import binary_protocol, scan3d_client

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)

#通过协议创建客户端
client = scan3d_client(protocol)

#当前转台的位置,通常是2个,分别代表x轴和y轴,单位是度
pos = client.get_turntable_pos()

#打印结果
for p in pos:
    print(p)