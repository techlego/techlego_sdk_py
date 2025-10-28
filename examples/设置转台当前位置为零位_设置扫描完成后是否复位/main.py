from techlego_sdk import binary_protocol, scan3d_client

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#设置转台当前位置为零位，重新开关转台也会把当前位置设置为零位
client.reset_rotations();
#设置扫描后复位。复位即转台回零位，机器臂回到最开始的位置
client.set_reset_pos_after_scan(True);
#设置扫描后不复位
client.set_reset_pos_after_scan(False);