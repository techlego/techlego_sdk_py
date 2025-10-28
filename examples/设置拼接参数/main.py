from techlego_sdk import binary_protocol, scan3d_client, feature_align_correct_parameters

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)
#初始化设置参数
param = feature_align_correct_parameters();

#设置是否勾选拼接修正
param.set_enable(True, True);
#设置最小连接
param.set_min_connection(1.0, True);
#设置最大连接
param.set_max_connection(4.0, True);
#设置迭代次数
param.set_iterations(50, True);
#设置采样移动数据
param.set_sample_moving(True, True);
#设置采样数
param.set_sample_count(2500, True);
#设置投影距离
param.set_project_dist(True, True);

#设置参数
client.set_feature_align_correct_parameters(param);