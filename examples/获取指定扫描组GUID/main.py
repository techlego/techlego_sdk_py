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

#获取扫描幅数
size = client.get_total_scan_groups()

#打印各个GUID
for i in range(size):
    guid = client.get_guid_by_group_index(0)
    print(f"index {i} guid {guid}")
    

