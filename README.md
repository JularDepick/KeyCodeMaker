# KeyCodeMaker

为通行密钥、福利码、兑换码、邀请码等一次性资格验证码撰写的批量生成程序。

## 功能特性

- 多种字符集：数字、字母、十六进制、自定义
- 安全字符集：排除易混淆字符（0/O/1/I/L）
- 密码学安全随机数
- 格式模板：`XXXX-XXXX-XXXX`
- Luhn校验码
- 前缀/后缀支持
- 批量生成与导出（CSV/JSON）
- 码池管理（保存/加载/查询）

## 项目结构

```
KeyCodeMaker/
├── AloneCpp/          # 独立命令行工具
│   └── dhm.cpp
├── ForProject/        # 可复用库
│   ├── kcm.h          # 库头文件
│   ├── kcm.cpp        # 库实现
│   ├── main.cpp       # 示例程序
│   └── test_kcm.cpp   # 单元测试
└── docs/devByClaude/  # 开发文档
```

## 快速开始

### 编译运行示例
```bash
cd ForProject
g++ -std=c++11 -o kcm_demo main.cpp kcm.cpp
./kcm_demo
```

### 运行测试
```bash
cd ForProject
g++ -std=c++11 -o test_kcm test_kcm.cpp kcm.cpp
./test_kcm
```

### 使用命令行工具
```bash
cd AloneCpp
g++ -std=c++11 -I../ForProject -o dhm dhm.cpp ../ForProject/kcm.cpp

# 生成5个长度为8的验证码
./dhm -n 5 -l 8

# 使用格式模板
./dhm -n 5 -fmt "XXXX-XXXX"

# 使用安全字符集
./dhm -n 10 -l 8 -safe
```

## 命令行选项

| 选项 | 说明 |
|------|------|
| `-n <数量>` | 生成数量 |
| `-l <长度>` | 验证码长度 |
| `-f` | 输出到文件 |
| `-all` | 字符集: [0-9A-Z] (默认) |
| `-num` | 字符集: [0-9] |
| `-abc` | 字符集: [A-Z] |
| `-hex` | 字符集: [0-9A-F] |
| `-safe` | 排除易混淆字符 |
| `-secure` | 密码学安全随机数 |
| `-fmt <模板>` | 格式模板 |
| `-checksum` | 带校验码 |
| `-prefix <前缀>` | 添加前缀 |
| `-suffix <后缀>` | 添加后缀 |

## 文档

- [API参考](docs/devByClaude/api-reference.md)
- [使用指南](docs/devByClaude/usage-guide.md)

## 依赖

- C++11 或更高版本
- 无外部依赖
