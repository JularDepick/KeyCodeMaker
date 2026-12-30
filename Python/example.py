#!/usr/bin/env python3
"""
KCM Python 使用示例
"""

import sys
import os

# 添加当前目录到路径
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

try:
    import kcm
except ImportError:
    print("请先编译 Python 模块: python setup.py build_ext --inplace")
    sys.exit(1)

def main():
    print("=== KCM Python 示例 ===\n")

    # 1. 基本使用
    print("--- 1. 基本使用 ---")
    kcm.init()
    kcm.set_charset("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789")
    kcm.set_length(8)
    print(f"字符集: {kcm.get_charset()}")
    print(f"长度: {kcm.get_length()}")
    print(f"状态: {kcm.get_status_desc()}")

    # 2. 生成验证码
    print("\n--- 2. 生成验证码 ---")
    for i in range(5):
        code = kcm.generate()
        print(f"验证码 {i+1}: {code}")

    # 3. 批量生成
    print("\n--- 3. 批量生成 ---")
    kcm.clear_history()
    codes = kcm.generate_batch(10)
    print(f"生成 {len(codes)} 个验证码:")
    for code in codes[:5]:
        print(f"  {kcm.format_code(code, '-', 4)}")
    print("  ...")

    # 4. 格式模板
    print("\n--- 4. 格式模板 ---")
    kcm.set_charset("ABCDEF0123456789")
    for i in range(3):
        code = kcm.generate_with_format("XXXX-XXXX-XXXX")
        print(f"模板: {code}")

    # 5. 安全随机数
    print("\n--- 5. 安全随机数 ---")
    kcm.set_secure_random(True)
    print(f"安全模式: {kcm.is_secure_random()}")
    code = kcm.generate()
    print(f"安全码: {code}")
    kcm.set_secure_random(False)

    # 6. 易混淆字符
    print("\n--- 6. 易混淆字符 ---")
    kcm.set_exclude_confusable(True)
    print(f"安全字符集: {kcm.get_charset()}")
    code = kcm.generate()
    print(f"安全码: {code}")
    kcm.set_exclude_confusable(False)

    # 7. 校验码
    print("\n--- 7. 校验码 ---")
    kcm.set_charset("0123456789")
    kcm.set_length(10)
    code = kcm.generate_with_checksum(10)
    print(f"带校验码: {code}")
    print(f"校验有效: {kcm.verify_luhn_checksum(code, '0123456789')}")

    # 8. 码池管理
    print("\n--- 8. 码池管理 ---")
    kcm.init()
    kcm.set_charset("AB")
    kcm.set_length(4)
    kcm.generate_batch(20)

    stats = kcm.get_pool_stats()
    print(f"统计: {stats}")

    # 保存和加载
    kcm.save_pool("test_pool.kcm")
    kcm.clear_history()
    print(f"清空后: {kcm.get_history_count()}")

    kcm.load_pool("test_pool.kcm")
    print(f"加载后: {kcm.get_history_count()}")

    # 9. 导出
    print("\n--- 9. 导出 ---")
    csv = kcm.export_csv()
    print(f"CSV (前200字符): {csv[:200]}...")

    json_str = kcm.export_json()
    print(f"JSON (前200字符): {json_str[:200]}...")

    # 清理
    if os.path.exists("test_pool.kcm"):
        os.remove("test_pool.kcm")

    print("\n=== 完成 ===")

if __name__ == "__main__":
    main()
