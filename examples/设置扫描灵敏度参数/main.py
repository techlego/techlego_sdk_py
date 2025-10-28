# get_sensitivity_param
from techlego_sdk import binary_protocol, scan3d_client

#通过IP端口创建协议
protocol = binary_protocol("localhost", 5252)
#通过协议创建客户端
client = scan3d_client(protocol)

#获取灵敏度参数
param = client.get_sensitivity_param()

#设置对焦级别
param.focus_level = "0.2"

print(f"允许相机过曝 {param.allow_overexposure}")
print(f"相机灵敏度 {param.camera_sensitivity}")
print(f"对焦级别 {param.focus_level}")
print(f"最大灰度范围 {param.high_gray_value}")
print(f"最小灰度范围 {param.low_gray_value}")
print(f"最大允许角度 {param.max_angle}")
print(f"去除虚点 {param.remove_fake_points}")
print(f"采集灵敏度 {param.sensitivity}")

#设置灵敏度参数
client.set_sensitivity_param(param)
