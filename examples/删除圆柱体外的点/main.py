from techlego_sdk import *
import sys
import numpy as np

def get_pose3d_from(rt):
    res = pose_3d()
    rt = np.array(rt)
    res.r = rt[:9].reshape(3, 3)
    res.t = rt[9:]
    return res

# 连接到服务器
protocol = binary_protocol("localhost", 5252)

client = scan3d_client(protocol)

is_open = client.open_project("test.vtop")

if is_open :
    print("文件打开成功")
else :
    print("文件打开失败")
    
group_num = client.get_total_scan_groups()

print("共有", group_num, "个扫描组")

if group_num < 2:
    print("最少需要两幅点云")
    sys.exit()

axis = [0.0] * 6      
rt1 = [0.0] * 12     
rt2 = [0.0] * 12  
#选取扫描组，假设选取1，2
rt1 = client.get_camera_rt_by_group_index(0)
rt2 = client.get_camera_rt_by_group_index(1)

pose3d1 = get_pose3d_from(rt1)
pose3d2 = get_pose3d_from(rt2)

#获取轴线方向和轴线上一点
axis = am.get_rotate_vector_and_axis_pt(pose3d1,pose3d2)

#半径
r = 30
# 旋转轴方向 (轴的方向向量)
rotation_axis_direction = np.array([axis[0], axis[1], axis[2]])
# 旋转轴上的点
point_on_axis = np.array([axis[3], axis[4], axis[5]]) 
# 旋转轴上一点按旋转轴方向平移r后一点
point_r_axis = point_on_axis + rotation_axis_direction * r
vec_in_line = point_on_axis - point_r_axis

for i in range(group_num):
    points = client.get_scan_data_by_index(i)
    filtered_points = pos6f_bvec()
    for point in points:
        point1 = np.array([point.x, point.y, point.z])
        vec2 = point_on_axis - point1
        delta = np.arccos(np.dot(vec2, vec_in_line) / (np.linalg.norm(vec2) * np.linalg.norm(vec_in_line)))
        distance_b_p = np.linalg.norm(vec2) * np.sin(delta)
        if distance_b_p > r:
            continue
        else:
            filtered_points.emplace_back(point.x, point.y, point.z, point.nx, point.ny, point.nz)
    print("第", i+1, "组点云过滤完成,共",len(filtered_points),"个点")
    client.replace_scan_data_by_index_without_rt(i, filtered_points)
    