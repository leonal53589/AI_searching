<div align="center">

# AI 搜索引擎

**基于 C++ 和现代 Web 技术构建的轻量级、高性能 AI 搜索引擎**

[English Documentation](README.md) | [中文文档](README_CN.md)

[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
[![C++](https://img.shields.io/badge/C++-11-blue.svg)](https://isocpp.org/)
[![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20macOS-lightgrey.svg)](https://github.com)

[功能特性](#功能特性) • [快速开始](#快速开始) • [文档](#文档) • [配置选项](#配置选项) • [贡献](#贡献)

</div>

---

## 目录

- [功能特性](#功能特性)
- [快速开始](#快速开始)
- [文档](#文档)
- [项目结构](#项目结构)
- [前置要求](#前置要求)
- [设置说明](#设置说明)
- [配置选项](#配置选项)
- [远程访问](#远程访问)
- [使用方法](#使用方法)
- [故障排除](#故障排除)
- [开发](#开发)
- [技术细节](#技术细节)
- [安全注意事项](#安全注意事项)
- [贡献](#贡献)
- [许可证](#许可证)

---

## 功能特性

✨ **现代化 Web 界面** - 简洁、响应式设计，带有渐变主题
🤖 **AI 驱动搜索** - 集成 OpenAI、Claude、DeepSeek 等
⚡ **高性能 C++ 后端** - 从零构建，支持多线程
🔧 **轻松配置** - 基于 JSON 的简单 API 配置
🌐 **远程访问就绪** - 内置隧道支持，随处访问
🔒 **可选身份验证** - 使用 HTTP 基本认证保护服务器
🚀 **实时结果** - 异步搜索，带有加载状态

---

## 快速开始

三步即可运行：

```bash
# 1. 克隆并进入项目
cd ai-search-engine

# 2. 配置你的 API 密钥
nano config/api_config.json    # 添加你的 API 密钥

# 3. 构建并运行
./start.sh
```

**访问地址：** `http://localhost:8080`

📚 **详细说明请参阅：** [快速开始指南](docs/QUICKSTART_CN.md)

---

## 文档

| 文档 | 描述 |
|------|------|
| [📖 快速开始指南](docs/QUICKSTART_CN.md) | 快速设置和基本使用 |
| [🌐 远程访问指南](docs/REMOTE_ACCESS_CN.md) | 从任何设备访问 |
| [🇺🇸 English Quick Start](docs/QUICKSTART.md) | English quick start guide |
| [🇺🇸 English Remote Access Guide](docs/REMOTE_ACCESS.md) | English remote access guide |

## 项目结构

```
ai-search-engine/
├── 📁 frontend/
│   ├── index.html           # 主 HTML 页面
│   ├── style.css            # 样式文件
│   └── script.js            # 前端逻辑
├── 📁 backend/
│   ├── server.cpp           # C++ HTTP 服务器
│   ├── json.hpp             # JSON 库 (nlohmann/json)
│   ├── Makefile             # 构建配置
│   └── server               # 编译后的可执行文件
├── 📁 config/
│   ├── api_config.json      # API 配置（你的密钥）
│   └── api_config.template.json  # 配置模板
├── 📁 docs/
│   ├── QUICKSTART.md        # 快速开始指南（英文）
│   ├── QUICKSTART_CN.md     # 快速开始指南（中文）
│   ├── REMOTE_ACCESS.md     # 远程访问指南（英文）
│   └── REMOTE_ACCESS_CN.md  # 远程访问指南（中文）
├── start.sh                 # 快速启动脚本
├── remote-access.sh         # 远程访问设置脚本
├── README.md                # 英文说明文档
└── README_CN.md             # 本文件
```

---

## 前置要求

运行项目前，请确保你已安装：

- **C++ 编译器**：支持 C++11 的 g++ 或 clang
- **libcurl**：用于 HTTP 请求
- **开发工具**：make、curl

### 安装依赖

#### Ubuntu/Debian
```bash
sudo apt-get update
sudo apt-get install build-essential libcurl4-openssl-dev
```

#### Fedora/RHEL
```bash
sudo dnf install gcc-c++ libcurl-devel
```

#### macOS
```bash
brew install curl
```

## 设置说明

### 1. 配置 API 密钥

编辑配置文件以添加你的 API 凭证：

```bash
cd config
nano api_config.json
```

将 `YOUR_API_KEY_HERE` 替换为你的实际 API 密钥：

```json
{
    "api_url": "https://api.deepseek.com/v1/chat/completions",
    "api_key": "sk-your-actual-api-key-here",
    "model": "deepseek-chat"
}
```

**获取 API 密钥：**
- **OpenAI**：访问 https://platform.openai.com/api-keys
- **Anthropic Claude**：访问 https://console.anthropic.com/
- **DeepSeek**：访问 https://platform.deepseek.com/

### 2. 构建后端

导航到后端目录并编译：

```bash
cd backend
make
```

这将创建一个名为 `server` 的可执行文件。

### 3. 运行服务器

启动 C++ 后端服务器：

```bash
./server
```

或从项目根目录运行：

```bash
cd backend && ./server
```

你应该看到：
```
Configuration loaded successfully
API URL: https://api.deepseek.com/v1/chat/completions
Model: deepseek-chat
Server started on port 8080
Visit http://localhost:8080 in your browser
```

### 4. 访问应用

打开你的 Web 浏览器并导航至：

```
http://localhost:8080
```

## 使用方法

1. **输入查询**：在搜索框中输入你的问题
2. **点击搜索**：按搜索按钮或按 Enter 键
3. **查看结果**：AI 响应将显示在下方
4. **尝试示例**：点击示例查询按钮进行快速搜索

## 配置选项

### API 配置 (`config/api_config.json`)

| 字段           | 描述                             | 示例                                        |
|----------------|----------------------------------|---------------------------------------------|
| api_url        | API 端点 URL                     | `https://api.deepseek.com/v1/chat/completions` |
| api_key        | 你的 API 认证密钥                | `sk-...`                                    |
| model          | 使用的 AI 模型                   | `deepseek-chat`, `gpt-3.5-turbo`, `gpt-4`   |
| enable_auth    | 启用 HTTP 基本身份验证           | `true` 或 `false`                           |
| auth_username  | 身份验证用户名                   | `admin`                                     |
| auth_password  | 身份验证密码                     | `你的安全密码`                                |

### 支持的 AI 提供商

后端支持任何与 OpenAI 兼容的 API：

- **DeepSeek**：deepseek-chat（已配置）
- **OpenAI**：GPT-3.5、GPT-4
- **Anthropic**：Claude（更新 api_url 到 Claude 端点）
- **本地模型**：任何与 OpenAI 兼容的本地服务器

---

## 远程访问

让你的搜索引擎可以从世界任何地方访问：

### 快速设置

```bash
# 终端 1：启动服务器
./start.sh

# 终端 2：运行远程访问脚本
./remote-access.sh
```

从三种隧道服务中选择：
- **ngrok** - 最可靠，需要免费账户
- **localtunnel** - 无需注册，简单设置
- **cloudflared** - 快速，由 Cloudflare 提供支持

**📚 完整指南：** [远程访问文档](docs/REMOTE_ACCESS_CN.md)

**安全提示：** 使用远程访问时请务必启用身份验证！

---

## 故障排除

### 端口已被占用

如果端口 8080 已被占用，修改 `server.cpp`：

```cpp
serverAddr.sin_port = htons(8080);  // 更改为其他端口
```

然后重新构建并重启。

### 未找到 CURL 库

安装 libcurl 开发包：

```bash
# Ubuntu/Debian
sudo apt-get install libcurl4-openssl-dev

# Fedora
sudo dnf install libcurl-devel
```

### API 错误

- 检查你的 API 密钥是否正确
- 验证你是否有 API 额度/访问权限
- 检查你的提供商的 API URL 是否正确
- 查看后端控制台的错误消息

### 编译错误

确保你有 C++11 支持：

```bash
g++ --version  # 应为 4.8.1 或更高版本
```

## 开发

### 以调试模式构建

```bash
cd backend
make debug
```

### 清理构建文件

```bash
cd backend
make clean
```

### 修改前端

前端文件由 C++ 服务器直接提供。只需编辑：
- `frontend/index.html` 修改结构
- `frontend/style.css` 修改样式
- `frontend/script.js` 修改功能

刷新浏览器即可看到更改。

### 修改后端

修改 `server.cpp` 后：

```bash
cd backend
make clean
make
./server
```

## 技术细节

### 后端架构

- **HTTP 服务器**：基于 socket 的自定义实现
- **多线程**：每个请求在单独的线程中处理
- **JSON 解析**：nlohmann/json 库（仅头文件）
- **HTTP 客户端**：使用 libcurl 进行 API 请求

### 前端架构

- **原生 JavaScript**：无需框架
- **Fetch API**：现代异步 HTTP 请求
- **CSS3**：渐变、动画、响应式设计
- **移动优先**：适配所有设备的响应式断点

## 安全注意事项

⚠️ **重要安全考虑：**

- 🔑 保护好你的 API 密钥 - 切勿提交到版本控制系统
- 🔒 始终将 `api_config.json` 添加到 `.gitignore`
- 🌐 服务器绑定到 `0.0.0.0` - 如需要请配置防火墙规则
- ✅ 前端和后端都进行了输入验证
- 🛡️ 使用远程访问时请启用身份验证
- 📝 CORS 已启用用于开发 - 生产环境请限制

---

## 贡献

欢迎贡献！你可以这样帮助：

1. 🍴 Fork 本仓库
2. 🌿 创建特性分支 (`git checkout -b feature/amazing-feature`)
3. 💾 提交你的更改 (`git commit -m 'Add amazing feature'`)
4. 📤 推送到分支 (`git push origin feature/amazing-feature`)
5. 🎉 创建 Pull Request

**Bug 报告和功能请求：** 请使用 [GitHub Issues](https://github.com/yourusername/ai-search-engine/issues) 页面。

---

## 许可证

本项目采用 MIT 许可证 - 详见 [LICENSE](LICENSE) 文件。

可免费用于教育目的和个人探索。

---

## 致谢

使用 ❤️ 构建：

- **后端：** C++11 自定义 HTTP 服务器实现
- **前端：** 原生 HTML5、CSS3 和 JavaScript
- **库：**
  - [nlohmann/json](https://github.com/nlohmann/json) - JSON 解析
  - [libcurl](https://curl.se/libcurl/) - HTTP 客户端

---

## 支持

如果你觉得这个项目有用，请考虑：

- ⭐ 给仓库加星
- 🐛 报告 bug 和问题
- 📖 改进文档
- 💡 提出新功能建议

---

<div align="center">

**祝你搜索愉快！** 🚀

用热情打造 AI 和简洁代码

[⬆ 回到顶部](#ai-搜索引擎)

</div>
