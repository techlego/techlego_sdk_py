from techlego_sdk import binary_protocol, scan3d_client

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#根据路径和文件名创建项目，已创建会失败
op = client.open_project("D:\\test\\test.vtop")
if op == True:
    print("open project success")
else:
    print("oepn project failed")


#例如扫描十组
for i in range(10):
    client.start_scan()
    #如果出现为拼接数据则停止后续扫描
    if client.has_unalign_group():
        print("存在未拼接数据")
        exit(-1)
