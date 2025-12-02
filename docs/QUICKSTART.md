# Quick Reference Guide

## Quick Start Commands

```bash
# 1. Navigate to project directory
cd ai-search-engine

# 2. Configure your API key
nano config/api_config.json    # Add your API key

# 3. Build and run (automated)
./start.sh

# OR build and run manually:
cd backend
make
./server
```

## Usage Scenarios

### Local Testing (No Remote Access)

For testing on your local machine only:

```bash
# Just start the server
./start.sh

# Access at: http://localhost:8080
```

### Remote Access (Access from Any Device)

To make your search engine accessible from anywhere via internet (intranet penetration):

```bash
# 1. Enable authentication (recommended for security)
nano config/api_config.json
# Set "enable_auth": true and change username/password

# 2. Start the server in current terminal
./start.sh

# 3. Open a NEW terminal, then run remote access script
./remote-access.sh

# 4. Choose tunneling service (ngrok/localtunnel/cloudflared)
# 5. Click or share the generated ngrok URL with anyone!
```

**Important:** You need TWO terminals running simultaneously:
- Terminal 1: Running `./start.sh` (server must stay running)
- Terminal 2: Running `./remote-access.sh` (tunnel must stay running)

See [REMOTE_ACCESS.md](REMOTE_ACCESS.md) for detailed instructions.

---

**Back to:** [Main README](../README.md) | [中文文档](../README_CN.md)

## Common Commands

### Building
```bash
cd backend
make              # Build in release mode
make debug        # Build in debug mode
make clean        # Clean build files
make run          # Build and run
```

### Configuration
```bash
# Edit API settings
nano config/api_config.json

# View current config
cat config/api_config.json
```

### Testing
```bash
# Start server
cd backend && ./server

# In another terminal, test API
curl -X POST http://localhost:8080/api/search \
  -H "Content-Type: application/x-www-form-urlencoded" \
  -d "query=What is AI?"
```

## API Configuration Examples

### DeepSeek (Configured by default)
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

### With Authentication Enabled (for remote access)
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

### Local Model (e.g., Ollama)
```json
{
    "api_url": "http://localhost:11434/api/chat",
    "api_key": "not-needed",
    "model": "llama2",
    "enable_auth": false
}
```

## Troubleshooting

### Port 8080 in use
```cpp
// In server.cpp, change line 227:
serverAddr.sin_port = htons(8080);  // Change to 8081 or other port
```

### Missing libcurl
```bash
# Ubuntu/Debian
sudo apt-get install libcurl4-openssl-dev

# Fedora/RHEL
sudo dnf install libcurl-devel

# macOS
brew install curl
```

### API Key Invalid
- Check for extra spaces or quotes
- Verify key has proper permissions
- Ensure you have API credits

## File Locations

| File                          | Purpose                        |
|-------------------------------|--------------------------------|
| `backend/server.cpp`          | Main C++ server code          |
| `backend/Makefile`            | Build configuration           |
| `frontend/index.html`         | Main webpage                  |
| `frontend/style.css`          | Styling                       |
| `frontend/script.js`          | Frontend logic                |
| `config/api_config.json`      | API credentials (keep secret) |
| `config/api_config.template.json` | Config template          |
| `README.md`                   | Full documentation            |
| `start.sh`                    | Quick start script            |

## Development Workflow

1. **Modify Backend**: Edit `server.cpp` → `make clean && make` → `./server`
2. **Modify Frontend**: Edit HTML/CSS/JS → Refresh browser (no rebuild needed)
3. **Change Config**: Edit `api_config.json` → Restart server

## Security Checklist

- [ ] API key stored in `api_config.json` (not hardcoded)
- [ ] `api_config.json` in `.gitignore`
- [ ] Never commit real API keys to version control
- [ ] Use environment variables for production
- [ ] Consider rate limiting for production use

## Browser Access

Once the server is running:

- **Main App**: http://localhost:8080
- **Direct HTML**: http://localhost:8080/index.html
- **API Endpoint**: http://localhost:8080/api/search (POST only)

## Performance Tips

- Use `gpt-3.5-turbo` for faster, cheaper responses
- Adjust `max_tokens` in `server.cpp:72` to limit response length
- Consider caching frequently asked questions
- Use threading for concurrent requests (already implemented)

---

For complete documentation, see [README.md](../README.md)
