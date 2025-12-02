# AI 搜索引擎

一个由 AI 驱动的全栈搜索引擎，拥有使用 HTML、CSS 和 JavaScript 构建的现代化前端，以及强大的 C++ 后端服务器。

## 功能特性

- **现代化 Web 界面**：简洁、响应式设计，带有渐变主题
- **AI 驱动搜索**：集成 AI API（OpenAI、Claude、DeepSeek 等）
- **C++ 后端**：从零构建的高性能 HTTP 服务器
- **JSON 配置**：通过 JSON 文件轻松配置 API
- **实时结果**：异步搜索，带有加载状态
- **示例查询**：常见搜索的快速启动按钮
- **远程访问**：通过互联网隧道从任何设备、任何地方访问
- **可选身份验证**：使用用户名/密码保护你的服务器

## 远程访问

默认情况下，服务器在 `localhost:8080` 本地运行。要从世界各地的任何设备访问（不仅限于本地网络）：

1. **启用身份验证**（推荐）：
   ```json
   {
       "enable_auth": true,
       "auth_username": "your_username",
       "auth_password": "strong_password"
   }
   ```

2. **照常启动服务器**

3. **运行远程访问脚本**：
   ```bash
   ./remote-access.sh
   ```

4. 选择你的隧道服务（ngrok、localtunnel 或 cloudflared）

5. **与任何人分享公共 URL**！

详细说明请参阅 [REMOTE_ACCESS_CN.md](REMOTE_ACCESS_CN.md)

## 项目结构

```
ai-search-engine/
├── frontend/
│   ├── index.html      # 主 HTML 页面
│   ├── style.css       # 样式文件
│   └── script.js       # 前端逻辑
├── backend/
│   ├── server.cpp      # C++ HTTP 服务器
│   ├── json.hpp        # JSON 库
│   └── Makefile        # 构建配置
├── config/
│   └── api_config.json # API 配置
└── README.md           # 本文件
```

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

- **OpenAI**：GPT-3.5、GPT-4
- **DeepSeek**：deepseek-chat（已配置）
- **Anthropic**：Claude（更新 api_url 到 Claude 端点）
- **本地模型**：任何与 OpenAI 兼容的本地服务器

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

- 保护好你的 API 密钥，切勿提交到版本控制系统
- 服务器绑定到所有接口 (0.0.0.0) - 请考虑防火墙规则
- 前端和后端都进行了输入验证
- CORS 已启用用于开发 - 生产环境请限制

## 许可证

本项目开源，可用于教育目的或者自行探索。

## 贡献

欢迎提交问题和增强请求！

## 致谢

构建工具：
- C++（后端）
- HTML5、CSS3、JavaScript（前端）
- nlohmann/json（JSON 解析）
- libcurl（HTTP 客户端）

---

**祝你搜索愉快！** 🚀
