# 快速参考指南

## 快速启动命令

```bash
# 1. 导航到项目目录
cd ai-search-engine

# 2. 配置您的 API 密钥
nano config/api_config.json    # 添加您的 API 密钥

# 3. 构建并运行（自动化）
./start.sh

# 或手动构建并运行：
cd backend
make
./server
```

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

### OpenAI (GPT)
```json
{
    "api_url": "https://api.openai.com/v1/chat/completions",
    "api_key": "sk-your-key-here",
    "model": "gpt-3.5-turbo"
}
```

### DeepSeek
```json
{
    "api_url": "https://api.deepseek.com/v1/chat/completions",
    "api_key": "sk-your-key-here",
    "model": "deepseek-chat"
}
```

### Anthropic Claude
```json
{
    "api_url": "https://api.anthropic.com/v1/messages",
    "api_key": "sk-ant-your-key-here",
    "model": "claude-3-sonnet-20240229"
}
```

### 本地模型（例如 Ollama）
```json
{
    "api_url": "http://localhost:11434/api/chat",
    "api_key": "not-needed",
    "model": "llama2"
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
- 确保您有 API 额度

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

完整文档请参阅 README.md 或 README_CN.md
