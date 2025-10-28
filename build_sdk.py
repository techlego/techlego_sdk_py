import os
import shutil
from glob import glob
import subprocess


def copyfile(srcfile, dstpath):
    if not os.path.isfile(srcfile):
        print("%s not exist!" % (srcfile))
    else:
        fpath, fname = os.path.split(srcfile)
        if not os.path.exists(dstpath):
            os.makedirs(dstpath)
        shutil.copy(srcfile, dstpath + fname)
        print("copy %s -> %s" % (srcfile, dstpath + fname))


current_path = os.getcwd()
print("当前工作目录（运行路径）:", current_path)

### techlego c++ sdk 位置
cpp_dll_file_dir = current_path + "\\techlego_python_lib\\deps\\techlego_sdk\\dll\\"
print(cpp_dll_file_dir)
cpp_dll_file = glob(cpp_dll_file_dir + '*.dll')
for f in cpp_dll_file:
    copyfile(f, ".\\techlego_sdk\\")
    copyfile(f, ".\\techlego_python_lib\\x64\\Debug\\")

### 编译sdk

# msbuild 位置
msbuild_path = "C:\\Program Files\\Microsoft Visual Studio\\2022\\Community\\MSBuild\\Current\\Bin\\MSBuild.exe"
# python sdk 名称 根据不同python版本变化
output_file_name = "techlego_sdk.cp310-win_amd64.pyd"

# python sdk 位置，用于生成python类型信息
sdk_mod_dir = current_path + "\\techlego_python_lib\\x64\\Debug"

sin_dir = current_path + "\\techlego_python_lib\\"
sin = sin_dir + "techlego_python_lib.sln"
debug_res_dir = sin_dir + "\\x64\\Debug\\"
release_res_dir = sin_dir + "\\x64\\Release\\"

debug_res_file = debug_res_dir + "techlego_python_lib.dll"
release_res_file = release_res_dir + "techlego_python_lib.dll"

debug_output_file = debug_res_dir + output_file_name
release_output_file = release_res_dir + output_file_name

debug_flag = "-p:Configuration=Debug"
release_flag = "-p:Configuration=Release"
flag_x64 = "-p:platform=x64"

debug_result = subprocess.run([msbuild_path, sin, debug_flag, flag_x64])
release_result = subprocess.run([msbuild_path, sin, release_flag, flag_x64])

if debug_result.returncode != 0:
    print("sdk debug build error")
if release_result.returncode != 0:
    print("sdk release build error")

# generating pyi
shutil.copy(debug_res_file, debug_output_file)
shutil.copy(release_res_file, release_output_file)
print("copy %s -> %s" % (debug_res_file, debug_output_file))
print("copy %s -> %s" % (release_res_file, release_output_file))

# python_path = os.getenv('PYTHONPATH')
os.environ['PYTHONPATH'] = sdk_mod_dir

gen_pyi_result = subprocess.run(["pybind11-stubgen", "techlego_sdk"])

if gen_pyi_result.returncode != 0:
    print("gen sdk pyi error")

### 拷贝已生成文件

pyd_file_dir = ".\\techlego_python_lib\\x64\\Release\\"
pyi_file_dir = ".\\stubs\\techlego_sdk\\"
output_dir = ".\\techlego_sdk\\"

pyd_file_list = glob(pyd_file_dir + '*.pyd')
print("pyd:")
print(pyd_file_list)
pyi_file_list = glob(pyi_file_dir + '*.pyi')
print("pyi:")
print(pyi_file_list)

for f in pyd_file_list:
    copyfile(f, output_dir)

for f in pyi_file_list:
    copyfile(f, output_dir)
copyfile(".\\asset\\__init__.py", output_dir)
