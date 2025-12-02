# 快速参考指南

## 快速启动命令

```bash
# 1. 导航到项目目录
cd ai-search-engine

# 2. 配置你的 API 密钥
nano config/api_config.json    # 添加你的 API 密钥

# 3. 构建并运行（自动化）
./start.sh

# 或手动构建并运行：
cd backend
make
./server
```

## 使用场景

### 本地测试（无需远程访问）

仅在本地机器上测试：

```bash
# 只需启动服务器
./start.sh

# 访问地址：http://localhost:8080
```

### 远程访问（从任何设备访问）

使你的搜索引擎可通过互联网从任何地方访问（内网穿透）：

```bash
# 1. 启用身份验证（推荐用于安全）
nano config/api_config.json
# 设置 "enable_auth": true 并更改用户名/密码

# 2. 在当前终端启动服务器
./start.sh

# 3. 打开一个新终端，然后运行远程访问脚本
./remote-access.sh

# 4. 选择隧道服务（ngrok/localtunnel/cloudflared）
# 5. 点击或与任何人分享生成的 ngrok URL！
```

**重要提示：** 你需要同时运行两个终端：
- 终端 1：运行 `./start.sh`（服务器必须保持运行）
- 终端 2：运行 `./remote-access.sh`（隧道必须保持运行）

详细说明请参阅 [REMOTE_ACCESS_CN.md](REMOTE_ACCESS_CN.md)

---

**返回：** [主 README](../README_CN.md) | [English Docs](../README.md)

## 常用命令

### 构建

```bash
cd backend
make              # 以发布模式构建
make debug        # 以调试模式构建
make clean        # 清理构建文件
make run          # 构建并运行
```

### 配置

```bash
# 编辑 API 设置
nano config/api_config.json

# 查看当前配置
cat config/api_config.json
```

### 测试

```bash
# 启动服务器
cd backend && ./server

# 在另一个终端中，测试 API
curl -X POST http://localhost:8080/api/search \
  -H "Content-Type: application/x-www-form-urlencoded" \
  -d "query=What is AI?"
```

## API 配置示例

### DeepSeek（默认配置）
```json
{
    "api_url": "https://api.deepseek.com/v1/chat/completions",
    "api_key": "sk-your-key-here",
    "model": "deepseek-chat",
    "enable_auth": false
}
```

### OpenAI (GPT)
```json
{
    "api_url": "https://api.openai.com/v1/chat/completions",
    "api_key": "sk-your-key-here",
    "model": "gpt-3.5-turbo",
    "enable_auth": false
}
```

### Anthropic Claude
```json
{
    "api_url": "https://api.anthropic.com/v1/messages",
    "api_key": "sk-ant-your-key-here",
    "model": "claude-3-sonnet-20240229",
    "enable_auth": false
}
```

### 启用身份验证（用于远程访问）
```json
{
    "api_url": "https://api.deepseek.com/v1/chat/completions",
    "api_key": "sk-your-key-here",
    "model": "deepseek-chat",
    "enable_auth": true,
    "auth_username": "admin",
    "auth_password": "YourSecurePassword123!"
}
```

### 本地模型（例如 Ollama）
```json
{
    "api_url": "http://localhost:11434/api/chat",
    "api_key": "not-needed",
    "model": "llama2",
    "enable_auth": false
}
```

## 故障排除

### 端口 8080 被占用
```cpp
// 在 server.cpp 中，更改第 252 行：
serverAddr.sin_port = htons(8080);  // 更改为 8081 或其他端口
```

### 缺少 libcurl
```bash
# Ubuntu/Debian
sudo apt-get install libcurl4-openssl-dev

# Fedora/RHEL
sudo dnf install libcurl-devel

# macOS
brew install curl
```

### API 密钥无效
- 检查是否有多余的空格或引号
- 验证密钥是否有适当的权限
- 确保你有 API 额度

## 文件位置

| 文件                              | 用途                          |
|-----------------------------------|-------------------------------|
| `backend/server.cpp`              | 主 C++ 服务器代码             |
| `backend/Makefile`                | 构建配置                      |
| `frontend/index.html`             | 主网页                        |
| `frontend/style.css`              | 样式                          |
| `frontend/script.js`              | 前端逻辑                      |
| `config/api_config.json`          | API 凭证（保密）              |
| `config/api_config.template.json` | 配置模板                      |
| `README.md`                       | 完整文档                      |
| `start.sh`                        | 快速启动脚本                  |

## 开发工作流程

1. **修改后端**：编辑 `server.cpp` → `make clean && make` → `./server`
2. **修改前端**：编辑 HTML/CSS/JS → 刷新浏览器（无需重新构建）
3. **更改配置**：编辑 `api_config.json` → 重启服务器

## 安全检查清单

- [ ] API 密钥存储在 `api_config.json` 中（未硬编码）
- [ ] `api_config.json` 在 `.gitignore` 中
- [ ] 切勿将真实 API 密钥提交到版本控制
- [ ] 生产环境使用环境变量
- [ ] 生产环境考虑速率限制

## 浏览器访问

服务器运行后：

- **主应用**：http://localhost:8080
- **直接 HTML**：http://localhost:8080/index.html
- **API 端点**：http://localhost:8080/api/search（仅 POST）

## 性能提示

- 使用 `gpt-3.5-turbo` 或 `deepseek-chat` 以获得更快、更便宜的响应
- 调整 `server.cpp:76` 中的 `max_tokens` 以限制响应长度
- 考虑缓存常见问题
- 使用线程处理并发请求（已实现）

---

完整文档请参阅 [README_CN.md](../README_CN.md) 或 [README.md](../README.md)
