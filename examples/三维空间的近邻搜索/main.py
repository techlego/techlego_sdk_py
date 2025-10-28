from techlego_sdk import binary_protocol, scan3d_client, tree_3f, pos3f_bvec, pos3f

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#打开工程
if not client.open_project("D:\\0temp\\new1\\new1.vtop") :
    print("打开工程失败")
    exit(-1)

#获取该工程内所有点云
all_points = client.get_scan_data_all();

#转换点云格式
points  = pos3f_bvec()
for p in all_points:
    points.emplace_back(p.x, p.y, p.z)

#初始化搜索树
tree = tree_3f(points)
#构建搜索树
if not tree.build_tree():
    print("构建搜索树失败")
    exit(-1)

p1 = pos3f(1,2,3)
#k近邻搜索
knn_search_res = tree.knn_search(p1, 2)
print("knn_search 结果序号")
print(knn_search_res)
print("knn_search 结果点")
for idx in knn_search_res:
    print(points[idx])

#基于半径的搜索
#第二个参数k表示查询半径内最近的k个点,如果为-1,代表查询所有
radius_search_res = tree.radius_search(p1, 3, 4000, True)
print("radius_search 结果序号")
print(radius_search_res)
print("radius_search 结果点")
for idx in radius_search_res:
    print(points[idx])
