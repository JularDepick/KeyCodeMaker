from setuptools import setup, Extension
from setuptools.command.build_ext import build_ext
import sys
import os

# 获取 pybind11 的 include 路径
import pybind11
pybind11_include = pybind11.get_include()

# 定义扩展模块
ext_modules = [
    Extension(
        "kcm",
        sources=[
            "kcm_python.cpp",
            "../ForProject/kcm.cpp"
        ],
        include_dirs=[
            pybind11_include,
            "../ForProject"
        ],
        language="c++",
        extra_compile_args=["-std=c++11"] if sys.platform != "win32" else ["/std:c++11"],
    ),
]

setup(
    name="kcm",
    version="1.0.0",
    author="JularDepick",
    description="KCM - KeyCodeMaker Python 绑定",
    long_description=open("../README.md", encoding="utf-8").read() if os.path.exists("../README.md") else "",
    long_description_content_type="text/markdown",
    ext_modules=ext_modules,
    python_requires=">=3.6",
    classifiers=[
        "Programming Language :: Python :: 3",
        "Programming Language :: C++",
        "License :: OSI Approved :: MIT License",
        "Operating System :: OS Independent",
    ],
)
