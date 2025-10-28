from techlego_sdk import binary_protocol, scan3d_client, pos6d_bvec, pos6f_bvec,feature_align_correct_parameters
import sys
import os

#设置拼接点坐标时需要使用pos6f_bvec， 但get_feature_data获取的是pos6d_bvec， 因此需要转换
def pos6d_vec_to_pos6f(input:pos6d_bvec) -> pos6f_bvec:
    output = pos6f_bvec()
    size = len(input)
    for i in range(size):
        item = input[i]
        output.emplace_back(item.x, item.y, item.z, item.nx, item.ny, item.nz)
    return output

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#根据项目文件打开项目，项目文件不存在会失败
#打开待拼接的第一个项目
is_open = client.open_project("D:\\test\\test.vtop")
if is_open == False:
    print("open project fail")
    sys.exit()
print("open project success")

#获取当前项目标记点数据
vec1 = client.get_feature_data()

#设置待拼接的第一组标记点坐标
client.load_feature_align_data_from_memory(pos6d_vec_to_pos6f(vec1), False)

#打开待拼接的第二个项目
is_open = client.open_project("D:\\test\\test1.vtop")
if is_open == False:
    print("open project fail")
    sys.exit()
print("open project success")

#获取当前项目标记点数据
vec2 = client.get_feature_data()

#设置待拼接的第二组标记点坐标
client.load_feature_align_data_from_memory(pos6d_vec_to_pos6f(vec2), True)

# 模型采样距离（mm）
model_sampling = 1.0
# 场景采样距离（mm）
scene_sampling = 1.0
# 分类角度（度）
classification_angle = 3
# 搜索范围，越大越完整，取值范围(0,1]
search_ratio = 1.0
# 模型曲率采样比例，取值范围(0,1]
model_curvature_sampling = 1.0
# 场景曲率采样比例，取值范围(0,1]
scene_curvature_sampling = 1.0

client.set_feature_align_parameters(model_sampling, scene_sampling, classification_angle,
		search_ratio, model_curvature_sampling, scene_curvature_sampling)


#进行拼接，输出结果
res = client.feature_align2()

#误差
print("error:", res.error)

#旋转矩阵：
print("rotate: ")
for i in range(3):
    print(res.pose.r[i][0], " ", res.pose.r[i][1], " ", res.pose.r[i][2])

#平移向量：
print("translate:")
print(res.pose.t[0], " ", res.pose.t[1], " ", res.pose.t[2])

#结果是否合法
print("valid: ", res.valid)

