# techlego_sdk_py

## 说明
techlego sdk的python版本

## 构建
* 把python的include文件夹和lib文件夹放在techlego_python_lib/deps/python目录下
* 把techlego C++ sdk的include文件夹，lib文件夹和dll文件夹放在techlego_python_lib/deps/techlego目录下
* 安装好Visual Studio IDE，需要支持C++20
* 使用vcpkg下载静态链接64位版的pybind11库，boost locale库，Eigen库
* 安装python
* 使用pip下载pybind11-stubgen库
* 在build_sdk.py中设置“msbuild 位置”，“python sdk 名称”（根据不同python版本变化），默认为python3.10版本名称
* 使用python在项目根目录运行build_sdk.py，会在根目录生成techlego_sdk文件夹，这个就是techlego sdk的python版本库，放入python库路径即可调用