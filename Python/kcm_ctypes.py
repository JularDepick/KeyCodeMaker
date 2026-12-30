"""
KCM Python 绑定 (ctypes 版本)
使用 C 包装器提供稳定的 ABI
"""

import ctypes
import os
import sys

# 查找动态库
def find_library():
    """查找编译好的 kcm 动态库"""
    # 可能的路径
    possible_paths = [
        "../ForProject/libkcm.so",      # Linux
        "../ForProject/libkcm.dylib",   # macOS
        "../ForProject/kcm.dll",        # Windows
        "../ForProject/kcm.so",         # Linux alternative
        "../ForProject/kcm.dylib",      # macOS alternative
    ]

    for path in possible_paths:
        if os.path.exists(path):
            return path

    return None

# 加载库
def load_library():
    """加载 kcm 动态库"""
    lib_path = find_library()
    if lib_path is None:
        # 尝试从源码编译
        print("未找到预编译的库，尝试从源码编译...")
        compile_library()
        lib_path = find_library()

    if lib_path is None:
        raise RuntimeError("无法找到或编译 kcm 库")

    return ctypes.CDLL(lib_path)

def compile_library():
    """从源码编译库"""
    import subprocess

    # 编译命令
    if sys.platform == "win32":
        # Windows
        cmd = [
            "g++", "-std=c++11", "-shared", "-o", "kcm.dll",
            "../ForProject/kcm.cpp",
            "../ForProject/kcm_c_wrapper.cpp",
            "-I", "../ForProject"
        ]
    else:
        # Linux/macOS
        cmd = [
            "g++", "-std=c++11", "-shared", "-fPIC", "-o", "libkcm.so",
            "../ForProject/kcm.cpp",
            "../ForProject/kcm_c_wrapper.cpp",
            "-I", "../ForProject"
        ]

    try:
        subprocess.run(cmd, check=True)
        print("编译成功")
    except subprocess.CalledProcessError as e:
        print(f"编译失败: {e}")
        raise

# 加载库
try:
    lib = load_library()
except Exception as e:
    print(f"警告: {e}")
    print("Python 绑定将不可用")
    lib = None

# 定义函数签名
if lib is not None:
    # 初始化
    lib.kcm_init.restype = ctypes.c_int
    lib.kcm_is_ready.restype = ctypes.c_bool
    lib.kcm_get_status_desc.restype = ctypes.c_char_p

    # 配置
    lib.kcm_set_charset.argtypes = [ctypes.c_char_p]
    lib.kcm_set_charset.restype = ctypes.c_int
    lib.kcm_get_charset.restype = ctypes.c_char_p

    lib.kcm_set_length.argtypes = [ctypes.c_uint]
    lib.kcm_set_length.restype = ctypes.c_int
    lib.kcm_get_length.restype = ctypes.c_uint

    lib.kcm_set_secure_random.argtypes = [ctypes.c_bool]
    lib.kcm_set_secure_random.restype = None
    lib.kcm_is_secure_random.restype = ctypes.c_bool

    lib.kcm_set_exclude_confusable.argtypes = [ctypes.c_bool]
    lib.kcm_set_exclude_confusable.restype = ctypes.c_int

    # 生成
    lib.kcm_generate.restype = ctypes.c_char_p
    lib.kcm_generate_with_format.argtypes = [ctypes.c_char_p]
    lib.kcm_generate_with_format.restype = ctypes.c_char_p
    lib.kcm_generate_with_checksum.argtypes = [ctypes.c_uint]
    lib.kcm_generate_with_checksum.restype = ctypes.c_char_p

    # 格式化
    lib.kcm_format_code.argtypes = [ctypes.c_char_p, ctypes.c_char_p, ctypes.c_uint]
    lib.kcm_format_code.restype = ctypes.c_char_p
    lib.kcm_add_affixes.argtypes = [ctypes.c_char_p, ctypes.c_char_p, ctypes.c_char_p]
    lib.kcm_add_affixes.restype = ctypes.c_char_p

    # 校验
    lib.kcm_calculate_luhn_check.argtypes = [ctypes.c_char_p, ctypes.c_char_p]
    lib.kcm_calculate_luhn_check.restype = ctypes.c_char
    lib.kcm_verify_luhn_checksum.argtypes = [ctypes.c_char_p, ctypes.c_char_p]
    lib.kcm_verify_luhn_checksum.restype = ctypes.c_bool
    lib.kcm_verify_format.argtypes = [ctypes.c_char_p, ctypes.c_uint]
    lib.kcm_verify_format.restype = ctypes.c_bool
    lib.kcm_verify_exists.argtypes = [ctypes.c_char_p]
    lib.kcm_verify_exists.restype = ctypes.c_bool

    # 历史
    lib.kcm_clear_history.restype = None
    lib.kcm_get_history_count.restype = ctypes.c_uint

    # 码池
    lib.kcm_save_pool.argtypes = [ctypes.c_char_p]
    lib.kcm_save_pool.restype = ctypes.c_int
    lib.kcm_load_pool.argtypes = [ctypes.c_char_p]
    lib.kcm_load_pool.restype = ctypes.c_int

    # 导出
    lib.kcm_export_csv.argtypes = [ctypes.c_char_p]
    lib.kcm_export_csv.restype = ctypes.c_char_p
    lib.kcm_export_json.restype = ctypes.c_char_p

# Python 包装类
class KCM:
    """KCM 库的 Python 包装"""

    def __init__(self):
        if lib is None:
            raise RuntimeError("KCM 库未加载")
        self._lib = lib

    def init(self):
        """初始化库"""
        return self._lib.kcm_init()

    def is_ready(self):
        """检查库是否就绪"""
        return self._lib.kcm_is_ready()

    def get_status_desc(self):
        """获取状态描述"""
        return self._lib.kcm_get_status_desc().decode("utf-8")

    def set_charset(self, charset):
        """设置字符集"""
        return self._lib.kcm_set_charset(charset.encode("utf-8"))

    def get_charset(self):
        """获取字符集"""
        return self._lib.kcm_get_charset().decode("utf-8")

    def set_length(self, length):
        """设置验证码长度"""
        return self._lib.kcm_set_length(length)

    def get_length(self):
        """获取验证码长度"""
        return self._lib.kcm_get_length()

    def set_secure_random(self, secure):
        """设置安全随机数"""
        self._lib.kcm_set_secure_random(secure)

    def is_secure_random(self):
        """检查是否使用安全随机数"""
        return self._lib.kcm_is_secure_random()

    def set_exclude_confusable(self, exclude):
        """设置排除易混淆字符"""
        return self._lib.kcm_set_exclude_confusable(exclude)

    def generate(self):
        """生成单个验证码"""
        result = self._lib.kcm_generate()
        return result.decode("utf-8") if result else ""

    def generate_batch(self, count):
        """批量生成验证码"""
        codes = []
        for _ in range(count):
            code = self.generate()
            if code:
                codes.append(code)
        return codes

    def generate_with_format(self, format_str):
        """使用格式模板生成"""
        result = self._lib.kcm_generate_with_format(format_str.encode("utf-8"))
        return result.decode("utf-8") if result else ""

    def generate_with_checksum(self, length):
        """生成带校验码的验证码"""
        result = self._lib.kcm_generate_with_checksum(length)
        return result.decode("utf-8") if result else ""

    def format_code(self, code, separator="-", group_size=4):
        """格式化验证码"""
        result = self._lib.kcm_format_code(
            code.encode("utf-8"),
            separator.encode("utf-8"),
            group_size
        )
        return result.decode("utf-8") if result else ""

    def add_affixes(self, code, prefix="", suffix=""):
        """添加前后缀"""
        result = self._lib.kcm_add_affixes(
            code.encode("utf-8"),
            prefix.encode("utf-8"),
            suffix.encode("utf-8")
        )
        return result.decode("utf-8") if result else ""

    def calculate_luhn_check(self, code, charset=None):
        """计算Luhn校验码"""
        if charset is None:
            charset = self.get_charset()
        result = self._lib.kcm_calculate_luhn_check(
            code.encode("utf-8"),
            charset.encode("utf-8")
        )
        return result.decode("utf-8") if result else ""

    def verify_luhn_checksum(self, code, charset=None):
        """验证Luhn校验码"""
        if charset is None:
            charset = self.get_charset()
        return self._lib.kcm_verify_luhn_checksum(
            code.encode("utf-8"),
            charset.encode("utf-8")
        )

    def verify_format(self, code, expected_length=0):
        """验证格式"""
        return self._lib.kcm_verify_format(
            code.encode("utf-8"),
            expected_length
        )

    def verify_exists(self, code):
        """验证是否存在"""
        return self._lib.kcm_verify_exists(code.encode("utf-8"))

    def clear_history(self):
        """清空历史记录"""
        self._lib.kcm_clear_history()

    def get_history_count(self):
        """获取历史记录数量"""
        return self._lib.kcm_get_history_count()

    def save_pool(self, filename):
        """保存码池到文件"""
        return self._lib.kcm_save_pool(filename.encode("utf-8"))

    def load_pool(self, filename):
        """从文件加载码池"""
        return self._lib.kcm_load_pool(filename.encode("utf-8"))

    def export_csv(self, separator=","):
        """导出为CSV格式"""
        result = self._lib.kcm_export_csv(separator.encode("utf-8"))
        return result.decode("utf-8") if result else ""

    def export_json(self):
        """导出为JSON格式"""
        result = self._lib.kcm_export_json()
        return result.decode("utf-8") if result else ""

# 便捷函数
def create_kcm():
    """创建 KCM 实例"""
    return KCM()

# 测试
if __name__ == "__main__":
    print("=== KCM Python 绑定测试 ===")

    try:
        kcm = create_kcm()
        kcm.init()
        print(f"状态: {kcm.get_status_desc()}")
        print(f"字符集: {kcm.get_charset()}")
        print(f"长度: {kcm.get_length()}")

        # 生成测试
        for i in range(5):
            code = kcm.generate()
            print(f"验证码 {i+1}: {code}")

        print("\n测试完成!")
    except Exception as e:
        print(f"错误: {e}")
