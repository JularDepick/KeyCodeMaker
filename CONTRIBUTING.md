# 贡献指南

感谢您对 KeyCodeMaker 项目的关注！我们欢迎各种形式的贡献。

## 如何贡献

### 报告 Bug

1. 使用 [Issue 模板](.github/ISSUE_TEMPLATE/bug_report.md) 创建 Bug 报告
2. 提供详细的复现步骤
3. 包含系统环境信息
4. 如果可能，提供最小复现代码

### 提出新功能

1. 使用 [Issue 模板](.github/ISSUE_TEMPLATE/feature_request.md) 创建功能请求
2. 描述使用场景
3. 说明期望的行为
4. 如果可能，提供设计文档

### 提交代码

1. Fork 项目
2. 创建功能分支: `git checkout -b feature/your-feature`
3. 提交更改: `git commit -m 'Add your feature'`
4. 推送分支: `git push origin feature/your-feature`
5. 创建 Pull Request

## 开发规范

### 代码风格

- 使用 C++11 标准
- 遵循 [Google C++ 风格指南](https://google.github.io/styleguide/cppguide.html)
- 使用 4 空格缩进
- 函数命名使用 camelCase
- 类命名使用 PascalCase
- 常量命名使用 UPPER_SNAKE_CASE

### 提交规范

使用 [Conventional Commits](https://www.conventionalcommits.org/) 规范:

```
<type>(<scope>): <subject>

<body>

<footer>
```

类型:
- `feat`: 新功能
- `fix`: Bug 修复
- `docs`: 文档更新
- `style`: 代码格式调整
- `refactor`: 重构
- `test`: 测试相关
- `chore`: 构建/工具相关

示例:
```
feat(core): add new checksum algorithm

- Add CRC16 checksum algorithm
- Add sum-mod checksum algorithm
- Update tests

Closes #123
```

### 测试要求

- 所有新功能必须包含测试
- 所有测试必须通过
- 保持测试覆盖率在 90% 以上

### 文档要求

- 新功能必须更新 API 文档
- 复杂功能必须提供使用示例
- 保持文档简洁明了

## Pull Request 流程

1. 确保代码符合规范
2. 运行所有测试: `./test_kcm`
3. 更新相关文档
4. 创建 PR 并填写描述
5. 等待代码审查
6. 根据反馈修改代码
7. 合并到主分支

## Issue 模板

### Bug 报告

```markdown
## Bug 描述
[简要描述 Bug]

## 复现步骤
1. [步骤 1]
2. [步骤 2]
3. [步骤 3]

## 期望行为
[描述期望的行为]

## 实际行为
[描述实际的行为]

## 环境信息
- OS: [操作系统]
- Compiler: [编译器版本]
- KCM Version: [KCM 版本]

## 附加信息
[其他相关信息]
```

### 功能请求

```markdown
## 功能描述
[简要描述功能]

## 使用场景
[描述使用场景]

## 期望行为
[描述期望的行为]

## 替代方案
[描述替代方案]

## 附加信息
[其他相关信息]
```

## 联系方式

- Issue: [GitHub Issues](https://github.com/your-username/KeyCodeMaker/issues)
- Email: [your-email@example.com]

## 许可证

贡献的代码将使用与项目相同的 [MIT License](LICENSE)。
