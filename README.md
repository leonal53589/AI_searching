<div align="center">

# AI Search Engine

**A lightweight, high-performance AI-powered search engine built with C++ and modern web technologies**

[中文文档](README_CN.md) | [English Documentation](README.md)

[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
[![C++](https://img.shields.io/badge/C++-11-blue.svg)](https://isocpp.org/)
[![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20macOS-lightgrey.svg)](https://github.com)

[Features](#features) • [Quick Start](#quick-start) • [Documentation](#documentation) • [Configuration](#configuration-options) • [Contributing](#contributing)

</div>

---

## Table of Contents

- [Features](#features)
- [Quick Start](#quick-start)
- [Documentation](#documentation)
- [Project Structure](#project-structure)
- [Prerequisites](#prerequisites)
- [Setup Instructions](#setup-instructions)
- [Configuration Options](#configuration-options)
- [Remote Access](#remote-access)
- [Usage](#usage)
- [Troubleshooting](#troubleshooting)
- [Development](#development)
- [Technical Details](#technical-details)
- [Security Notes](#security-notes)
- [Contributing](#contributing)
- [License](#license)

---

## Features

✨ **Modern Web Interface** - Clean, responsive design with gradient themes
🤖 **AI-Powered Search** - Integrates with OpenAI, Claude, DeepSeek, and more
⚡ **High-Performance C++ Backend** - Built from scratch with multithreading support
🔧 **Easy Configuration** - Simple JSON-based API configuration
🌐 **Remote Access Ready** - Access from anywhere with built-in tunneling support
🔒 **Optional Authentication** - Secure your server with HTTP Basic Auth
🚀 **Real-time Results** - Asynchronous search with loading states

---

## Quick Start

Get up and running in 3 simple steps:

```bash
# 1. Clone and navigate to project
cd ai-search-engine

# 2. Configure your API key
nano config/api_config.json    # Add your API key

# 3. Build and run
./start.sh
```

**Access at:** `http://localhost:8080`

📚 **For detailed instructions, see:** [Quick Start Guide](docs/QUICKSTART.md)

---

## Documentation

| Document | Description |
|----------|-------------|
| [📖 Quick Start Guide](docs/QUICKSTART.md) | Fast setup and basic usage |
| [🌐 Remote Access Guide](docs/REMOTE_ACCESS.md) | Access from any device worldwide |
| [🇨🇳 中文快速开始](docs/QUICKSTART_CN.md) | 中文快速入门指南 |
| [🇨🇳 中文远程访问指南](docs/REMOTE_ACCESS_CN.md) | 中文远程访问指南 |

## Project Structure

```
ai-search-engine/
├── 📁 frontend/
│   ├── index.html           # Main HTML page
│   ├── style.css            # Styling
│   └── script.js            # Frontend logic
├── 📁 backend/
│   ├── server.cpp           # C++ HTTP server
│   ├── json.hpp             # JSON library (nlohmann/json)
│   ├── Makefile             # Build configuration
│   └── server               # Compiled executable
├── 📁 config/
│   ├── api_config.json      # API configuration (your keys here)
│   └── api_config.template.json  # Configuration template
├── 📁 docs/
│   ├── QUICKSTART.md        # Quick start guide (English)
│   ├── QUICKSTART_CN.md     # Quick start guide (中文)
│   ├── REMOTE_ACCESS.md     # Remote access guide (English)
│   └── REMOTE_ACCESS_CN.md  # Remote access guide (中文)
├── start.sh                 # Quick start script
├── remote-access.sh         # Remote access setup script
├── README.md                # This file
└── README_CN.md             # 中文说明文档
```

---

## Prerequisites

Before running the project, ensure you have:

- **C++ Compiler**: g++ or clang with C++11 support
- **libcurl**: For HTTP requests
- **Development tools**: make, curl

### Installing Dependencies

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

## Setup Instructions

### 1. Configure API Key

Edit the configuration file to add your API credentials:

```bash
cd config
nano api_config.json
```

Replace `YOUR_API_KEY_HERE` with your actual API key:

```json
{
    "api_url": "https://api.openai.com/v1/chat/completions",
    "api_key": "sk-your-actual-api-key-here",
    "model": "gpt-3.5-turbo"
}
```

**Getting an API Key:**
- **OpenAI**: Visit https://platform.openai.com/api-keys
- **Anthropic Claude**: Visit https://console.anthropic.com/

### 2. Build the Backend

Navigate to the backend directory and compile:

```bash
cd backend
make
```

This will create an executable named `server`.

### 3. Run the Server

Start the C++ backend server:

```bash
./server
```

Or run from the project root:

```bash
cd backend && ./server
```

You should see:
```
Configuration loaded successfully
API URL: https://api.openai.com/v1/chat/completions
Model: gpt-3.5-turbo
Server started on port 8080
Visit http://localhost:8080 in your browser
```

### 4. Access the Application

Open your web browser and navigate to:

```
http://localhost:8080
```

## Usage

1. **Enter a Query**: Type your question in the search box
2. **Click Search**: Press the search button or hit Enter
3. **View Results**: The AI response will appear below
4. **Try Examples**: Click example query buttons for quick searches

## Configuration Options

### API Configuration (`config/api_config.json`)

| Field          | Description                          | Example                                    |
|----------------|--------------------------------------|--------------------------------------------|
| api_url        | API endpoint URL                     | `https://api.deepseek.com/v1/chat/completions` |
| api_key        | Your API authentication key          | `sk-...`                                   |
| model          | AI model to use                      | `deepseek-chat`, `gpt-3.5-turbo`, `gpt-4`  |
| enable_auth    | Enable HTTP basic authentication     | `true` or `false`                          |
| auth_username  | Username for authentication          | `admin`                                    |
| auth_password  | Password for authentication          | Your secure password                       |

### Supported AI Providers

The backend supports any OpenAI-compatible API:

- **DeepSeek**: deepseek-chat (configured by default)
- **OpenAI**: GPT-3.5, GPT-4
- **Anthropic**: Claude (update api_url to Claude endpoint)
- **Local Models**: Any OpenAI-compatible local server

---

## Remote Access

Make your search engine accessible from anywhere in the world:

### Quick Setup

```bash
# Terminal 1: Start the server
./start.sh

# Terminal 2: Run remote access script
./remote-access.sh
```

Choose from three tunneling services:
- **ngrok** - Most reliable, requires free account
- **localtunnel** - No signup needed, simple setup
- **cloudflared** - Fast, powered by Cloudflare

**📚 Full guide:** [Remote Access Documentation](docs/REMOTE_ACCESS.md)

**Security Note:** Always enable authentication when using remote access!

---

## Troubleshooting

### Port Already in Use

If port 8080 is already in use, modify `server.cpp`:

```cpp
serverAddr.sin_port = htons(8080);  // Change to another port
```

Then rebuild and restart.

### CURL Library Not Found

Install libcurl development package:

```bash
# Ubuntu/Debian
sudo apt-get install libcurl4-openssl-dev

# Fedora
sudo dnf install libcurl-devel
```

### API Errors

- Check your API key is correct
- Verify you have API credits/access
- Check the API URL is correct for your provider
- Review backend console for error messages

### Compilation Errors

Ensure you have C++11 support:

```bash
g++ --version  # Should be 4.8.1 or higher
```

## Development

### Building in Debug Mode

```bash
cd backend
make debug
```

### Cleaning Build Files

```bash
cd backend
make clean
```

### Modifying the Frontend

Frontend files are served directly by the C++ server. Simply edit:
- `frontend/index.html` for structure
- `frontend/style.css` for styling
- `frontend/script.js` for functionality

Refresh your browser to see changes.

### Modifying the Backend

After changing `server.cpp`:

```bash
cd backend
make clean
make
./server
```

## Technical Details

### Backend Architecture

- **HTTP Server**: Custom socket-based implementation
- **Multithreading**: Each request handled in a separate thread
- **JSON Parsing**: nlohmann/json library (header-only)
- **HTTP Client**: libcurl for API requests

### Frontend Architecture

- **Vanilla JavaScript**: No frameworks required
- **Fetch API**: Modern async HTTP requests
- **CSS3**: Gradients, animations, responsive design
- **Mobile-First**: Responsive breakpoints for all devices

## Security Notes

⚠️ **Important Security Considerations:**

- 🔑 Keep your API key secure - never commit it to version control
- 🔒 Always add `api_config.json` to `.gitignore`
- 🌐 The server binds to `0.0.0.0` - configure firewall rules if needed
- ✅ Input validation is performed on both frontend and backend
- 🛡️ Enable authentication when using remote access
- 📝 CORS is enabled for development - restrict in production

---

## Contributing

Contributions are welcome! Here's how you can help:

1. 🍴 Fork the repository
2. 🌿 Create a feature branch (`git checkout -b feature/amazing-feature`)
3. 💾 Commit your changes (`git commit -m 'Add amazing feature'`)
4. 📤 Push to the branch (`git push origin feature/amazing-feature`)
5. 🎉 Open a Pull Request

**Bug Reports & Feature Requests:** Please use the [GitHub Issues](https://github.com/yourusername/ai-search-engine/issues) page.

---

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

Free for educational purposes and personal exploration.

---

## Acknowledgments

Built with ❤️ using:

- **Backend:** C++11 with custom HTTP server implementation
- **Frontend:** Vanilla HTML5, CSS3, and JavaScript
- **Libraries:**
  - [nlohmann/json](https://github.com/nlohmann/json) - JSON parsing
  - [libcurl](https://curl.se/libcurl/) - HTTP client

---

## Support

If you find this project useful, please consider:

- ⭐ Starring the repository
- 🐛 Reporting bugs and issues
- 📖 Improving documentation
- 💡 Suggesting new features

---

<div align="center">

**Happy Searching!** 🚀

Made with passion for AI and clean code

[⬆ Back to Top](#ai-search-engine)

</div>
