# 远程访问指南

本指南说明如何让你的 AI 搜索引擎可以从互联网上的任何地方访问，而不仅仅是本地网络。

## 概述

默认情况下，服务器运行在 `localhost:8080`，仅可从你的计算机访问。要从世界各地的任何设备访问它，你需要使用隧道服务将本地服务器暴露到互联网。

## 快速开始

### 1. 启用身份验证（远程访问推荐）

编辑 `config/api_config.json`：

```json
{
    "enable_auth": true,
    "auth_username": "your_username",
    "auth_password": "your_strong_password"
}
```

修改后重启服务器。

### 2. 启动服务器（终端 1）

```bash
# 从 ai-search-engine 目录
./start.sh
```

保持此终端运行 - 不要关闭它。

### 3. 运行远程访问脚本（终端 2）

打开一个**新终端窗口**并运行：

```bash
# 从 ai-search-engine 目录
./remote-access.sh
```

选择你喜欢的隧道服务（ngrok、localtunnel 或 cloudflared）。

### 4. 访问你的公共 URL

脚本将显示一个公共 URL，例如：
- ngrok: `https://abc123.ngrok.io`
- localtunnel: `https://random-words-1234.loca.lt`
- cloudflared: `https://random-string.trycloudflare.com`

点击或与任何人分享此 URL，即可让他们访问你的搜索引擎！

**重要提示：** 两个终端必须保持打开：
- 终端 1：运行服务器（`./start.sh`）
- 终端 2：运行隧道（`./remote-access.sh`）

在任一终端中按 `Ctrl+C` 可停止该服务。

## 隧道服务比较

| 服务          | 免费版   | 需要账户 | URL 格式                      | 优点                           |
|---------------|---------|---------|-------------------------------|--------------------------------|
| **ngrok**     | 有      | 需要    | `https://xxx.ngrok.io`        | 可靠，支持自定义域名           |
| **localtunnel**| 有     | 不需要  | `https://xxx.loca.lt`         | 无需注册，简单                 |
| **cloudflared**| 有     | 不需要  | `https://xxx.trycloudflare.com`| 快速，Cloudflare 网络         |

## 详细设置说明

### 方式 1：ngrok（推荐）

**优势：**
- 最可靠
- 可用自定义域名（付费）
- 持久 URL（付费）
- 适合生产环境使用

**设置：**

1. **注册 ngrok：**
   - 访问 https://dashboard.ngrok.com/signup
   - 创建免费账户

2. **获取你的授权令牌：**
   - 前往 https://dashboard.ngrok.com/get-started/your-authtoken
   - 复制你的授权令牌

3. **安装 ngrok：**
   ```bash
   # Ubuntu/Debian
   curl -s https://ngrok-agent.s3.amazonaws.com/ngrok.asc | sudo tee /etc/apt/trusted.gpg.d/ngrok.asc >/dev/null
   echo "deb https://ngrok-agent.s3.amazonaws.com buster main" | sudo tee /etc/apt/sources.list.d/ngrok.list
   sudo apt update && sudo apt install ngrok

   # macOS
   brew install ngrok/ngrok/ngrok
   ```

4. **添加你的授权令牌：**
   ```bash
   ngrok config add-authtoken YOUR_TOKEN_HERE
   ```

5. **启动隧道：**
   ```bash
   ./remote-access.sh
   # 选择选项 1 (ngrok)
   ```

   或手动：
   ```bash
   ngrok http 8080
   ```

6. **访问你的 URL：**
   - ngrok 将显示类似 `https://abc123.ngrok.io` 的 URL
   - 与任何人分享此 URL！

### 方式 2：localtunnel

**优势：**
- 不需要账户
- 快速设置
- 适合测试

**设置：**

1. **安装 Node.js（如果尚未安装）：**
   ```bash
   # Ubuntu/Debian
   sudo apt install nodejs npm

   # macOS
   brew install node
   ```

2. **安装 localtunnel：**
   ```bash
   sudo npm install -g localtunnel
   ```

3. **启动隧道：**
   ```bash
   ./remote-access.sh
   # 选择选项 2 (localtunnel)
   ```

   或手动：
   ```bash
   lt --port 8080
   ```

4. **访问你的 URL：**
   - localtunnel 将显示类似 `https://random-words.loca.lt` 的 URL
   - 首次访问者可能会看到一个要求点击按钮的页面

### 方式 3：Cloudflare Tunnel

**优势：**
- 基本使用不需要账户
- 使用 Cloudflare 的全球网络
- 快速可靠

**设置：**

1. **安装 cloudflared：**
   ```bash
   # Ubuntu/Debian
   wget -q https://github.com/cloudflare/cloudflared/releases/latest/download/cloudflared-linux-amd64.deb
   sudo dpkg -i cloudflared-linux-amd64.deb
   rm cloudflared-linux-amd64.deb

   # macOS
   brew install cloudflared
   ```

2. **启动隧道：**
   ```bash
   ./remote-access.sh
   # 选择选项 3 (cloudflared)
   ```

   或手动：
   ```bash
   cloudflared tunnel --url http://localhost:8080
   ```

3. **访问你的 URL：**
   - cloudflared 将显示类似 `https://random.trycloudflare.com` 的 URL

## 身份验证设置

将服务器暴露到互联网时，**强烈建议启用身份验证**以防止未经授权的访问。

### 启用身份验证

1. 编辑 `config/api_config.json`：
   ```json
   {
       "api_url": "https://api.deepseek.com/v1/chat/completions",
       "api_key": "your-api-key",
       "model": "deepseek-chat",
       "enable_auth": true,
       "auth_username": "admin",
       "auth_password": "MySecurePassword123!"
   }
   ```

2. 重启服务器：
   ```bash
   ./start.sh
   ```

3. 访问 URL 时，用户将被提示输入用户名和密码。

### 选择强密码

- 使用至少 12 个字符
- 混合大写、小写、数字和符号
- 不要使用常见单词或个人信息
- 示例：`P@ssw0rd!2024#Secure`

## 安全最佳实践

1. **始终使用身份验证** 当暴露到互联网时
2. **使用 HTTPS** - 所有隧道服务自动提供 HTTPS
3. **保护你的 API 密钥** - 保持 `api_config.json` 安全
4. **监控访问日志** - 检查服务器控制台是否有可疑活动
5. **使用强密码** - 不要使用默认凭据
6. **限制分享** - 仅与受信任的人分享 URL
7. **不使用时停止隧道** - 按 Ctrl+C 停止

## 从不同设备访问

一旦有了公共 URL，你可以从以下设备访问搜索引擎：

### 台式机/笔记本电脑
1. 打开任何网络浏览器
2. 导航到你的隧道 URL（例如 `https://abc123.ngrok.io`）
3. 如果提示，输入用户名和密码
4. 开始搜索！

### 手机/平板电脑
1. 打开 Safari (iOS) 或 Chrome (Android)
2. 导航到你的隧道 URL（例如 `https://abc123.ngrok.io`）
3. 如果提示，输入凭据
4. 像在桌面上一样使用搜索引擎

### 与他人分享
- 只需将 URL 发送给任何人
- 他们可以从任何有互联网的设备访问
- 如果启用了身份验证，他们需要用户名/密码

## 故障排除

### 隧道无法启动

**问题：** "Address already in use" 或类似错误

**解决方案：**
- 确保服务器首先运行（`./start.sh`）
- 检查是否已有隧道在运行
- 尝试不同的隧道服务

### 无法访问 URL

**问题：** URL 加载但显示错误或什么都没有

**解决方案：**
- 验证你的服务器在端口 8080 上运行
- 检查计算机上的防火墙设置
- 先尝试访问 `http://localhost:8080`
- 重启服务器和隧道

### 身份验证不起作用

**问题：** 仍然可以无密码访问

**解决方案：**
- 验证配置中 `enable_auth` 设置为 `true`
- 更改配置后重启服务器
- 清除浏览器缓存/cookie
- 检查服务器日志中的 "Authentication: Enabled"

### 性能缓慢

**问题：** 搜索结果花费太长时间

**解决方案：**
- 这对于免费隧道服务是正常的
- 升级到付费 ngrok 以获得更好的性能
- 使用 cloudflared 通常速度更好
- 检查你的互联网连接

## 高级：自定义域名（ngrok）

使用 ngrok 付费计划，你可以使用自定义域名：

1. 升级到 ngrok Pro 或更高版本
2. 在 ngrok 仪表板中添加你的自定义域名
3. 运行：`ngrok http --domain=yourdomain.com 8080`

## 停止远程访问

停止分享你的服务器：

1. 在隧道终端中按 `Ctrl+C`
2. 公共 URL 将立即停止工作
3. 你的服务器仍将在本地运行
4. 要也停止服务器：在服务器终端中按 `Ctrl+C`

## 费用比较

所有三个选项基本使用都是免费的：

- **ngrok 免费版：** 1 个隧道，随机 URL，带宽限制
- **ngrok Pro：** $8/月 - 自定义域名，更多隧道
- **localtunnel：** 免费，无限使用
- **cloudflared：** 免费，无限使用

## 常见问题

**问：URL 会保持不变吗？**
- ngrok 免费版：否，每次重启都会更改
- localtunnel：否，每次都是随机的
- cloudflared：否，每次都是随机的
- ngrok 付费版：是，可以使用自定义域名

**问：我的数据安全吗？**
- 是的，所有隧道服务都使用 HTTPS 加密
- 添加身份验证以获得额外安全性

**问：我可以将此用于生产环境吗？**
- 免费版适用于开发/测试
- 对于生产环境，考虑 ngrok 付费版或适当的托管

**问：可以同时有多少人访问？**
- 取决于你的计算机和互联网速度
- 免费版通常处理 5-10 个并发用户
- 受你的 API 速率限制限制

**问：如果我关闭笔记本电脑，它还能工作吗？**
- 否，你的服务器必须保持运行
- 考虑使用云服务器实现 24/7 可用性

---

更多信息，请参阅：
- [主 README](../README_CN.md)
- [快速开始指南](QUICKSTART_CN.md)
- [English Docs](../README.md)
