import numpy as np
from techlego_sdk import *


mat_col = np.array([[1.0, 2.0, 3.0], [4.0, 5.0, 6.0], [7.0, 8.0, 9.0]], dtype=np.float64, order="F")
vec = np.array([1.0, 2.0, 3.0], dtype=np.float64, order="F")

p3d = pose_3d(mat_col, vec)
print(f"pose_3d to numpy r:\n {p3d.r_to_np()}")
print(f"pose_3d to numpy t:\n {p3d.t_to_np()}")

r3d = rotate_3d(mat_col)
print(f"rotate_3d to numpy r:\n {r3d.r_to_np()}")

