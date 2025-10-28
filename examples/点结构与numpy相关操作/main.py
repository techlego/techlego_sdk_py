import numpy as np
from techlego_sdk import *

p6d = pos6d(1,1,1,1,1,1)
p3d = pos3d(1,1,1)
vec = np.array([1,2,3], dtype=np.float64)
p6d_add_res = p6d + vec
p3d_add_res = p3d + vec
print(f"pos6d 加法结果:{p6d_add_res}")
print(f"pos3d 加法结果:{p3d_add_res}")

mat = np.asfortranarray(np.array([[1.0, 2.0, 3.0], [4.0, 5.0, 6.0], [7.0, 8.0, 9.0]], dtype=np.float64, order="C"))
p6d_times_res = p6d * mat
p3d_times_res = p3d * mat
print(f"pos6d 乘法结果:{p6d_times_res}")
print(f"pos3d 乘法结果:{p3d_times_res}")

mat_col = np.array([[1.0, 2.0, 3.0], [4.0, 5.0, 6.0], [7.0, 8.0, 9.0]], dtype=np.float64, order="F")
p6d_dot_res = p6d.dot(mat_col)
p3d_dot_res = p3d.dot(mat_col)
print(f"pos6d dot函数结果:{p6d_dot_res}")
print(f"pos3d dot函数结果:{p3d_dot_res}")

p6d_np = p6d.to_np()
p3d_np = p3d.to_np()
print(f"pos6d to_np函数结果:{p6d_np}")
print(f"pos3d to_np函数结果:{p3d_np}")


p6f = pos6f(1,1,1,1,1,1)
p3f = pos3f(1,1,1)
vecf = np.array([1,2,3], dtype=np.float32)
p6f_add_res = p6f + vecf
p3f_add_res = p3f + vecf
print(f"pos6f 加法结果:{p6f_add_res}")
print(f"pos3f 加法结果:{p3f_add_res}")

matf = np.asfortranarray(np.array([[1.0, 2.0, 3.0], [4.0, 5.0, 6.0], [7.0, 8.0, 9.0]], dtype=np.float32, order="C"))
p6f_times_res = p6f * matf
p3f_times_res = p3f * matf
print(f"pos6f 乘法结果:{p6f_times_res}")
print(f"pos3f 乘法结果:{p3f_times_res}")

mat_colf = np.array([[1.0, 2.0, 3.0], [4.0, 5.0, 6.0], [7.0, 8.0, 9.0]], dtype=np.float32, order="F")
p6f_dot_res = p6f.dot(mat_colf)
p3f_dot_res = p3f.dot(mat_colf)
print(f"pos6f dot函数结果:{p6f_dot_res}")
print(f"pos3f dot函数结果:{p3f_dot_res}")

p6f_np = p6f.to_np()
p3f_np = p3f.to_np()
print(f"pos6f to_np函数结果:{p6f_np}")
print(f"pos6f to_np函数结果:{p3f_np}")