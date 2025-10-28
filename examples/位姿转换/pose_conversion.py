from techlego_sdk import rotate_3d

r3d = rotate_3d()
#输入欧拉角
hola = list(map(float, input(f"请输入欧拉角 (以空格分隔): ").split()))

#欧拉角到旋转矩阵
r3d.from_rpy(hola)
tt = "\n".join(" ".join(f"{element:.6f}" for element in row) for row in r3d.r)
print(f"欧拉角转转旋转矩阵：\n{tt}\n")

#旋转矩阵到欧拉角
euler_angles = r3d.to_rpy()
var = " ".join((f"{element:.6f}" for element in euler_angles))
print(f"旋转矩阵转回欧拉角：\n{var}\n")

#旋转矩阵到四元数
quaternion = r3d.to_quaternion()
var2 = " ".join((f"{element:.6f}" for element in quaternion))
print(f"旋转矩阵转四元数：\n{var2}\n")

#四元数到旋转矩阵
r3d.from_quaternion(quaternion)
tt1 = "\n".join(" ".join(f"{element:.6f}" for element in row) for row in r3d.r)
print(f"四元数转转旋转矩阵：\n{tt1}\n")

#旋转矩阵到旋转向量
vector = r3d.to_vector()
var3 = " ".join((f"{element:.6f}" for element in vector))
print(f"旋转矩阵转旋转向量:\n{var3}\n")

#旋转向量到旋转矩阵
r3d.from_vector(vector)
tt2 = "\n".join("".join(f"{element:.6f}" for element in row) for row in r3d.r)
print(f"旋转向量到旋转矩阵:\n{tt2}\n")

