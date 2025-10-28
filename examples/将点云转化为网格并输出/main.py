from techlego_sdk import binary_protocol, scan3d_client
import os

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#获取当前执行路径
current_path = os.getcwd()
#点云文件路径
point_cloud_path = current_path + "\\test.asc"
#导出mesh文件路径
mesh_path = current_path + "\\test.ply"

if not client.load_feature_align_data_from_file(point_cloud_path, False):
    print("读取点云文件失败")
    exit(-1)

client.moving_data_to_scan_group(False);

#处理点云，准备导出网格
client.process_data();

#输出网格
mesh = client.export_mesh_file2(mesh_path)

#打印mesh中的顶点
print(mesh.vertices)


