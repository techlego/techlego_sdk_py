from techlego_sdk import binary_protocol, scan3d_client

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#根据路径和文件名创建项目，已创建会失败
is_create = client.create_project("D:\\", "tmp_project")
if is_create == True:
    print("create project success")
else:
    print("create project failed")

