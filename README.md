# AI Search Engine

A full-stack search engine powered by AI, featuring a modern frontend built with HTML, CSS, and JavaScript, and a robust C++ backend server.

## Features

- **Modern Web Interface**: Clean, responsive design with gradient themes
- **AI-Powered Search**: Integrates with AI APIs (OpenAI, Claude, DeepSeek, etc.)
- **C++ Backend**: High-performance HTTP server built from scratch
- **JSON Configuration**: Easy API configuration through JSON file
- **Real-time Results**: Asynchronous search with loading states
- **Example Queries**: Quick-start buttons for common searches
- **Remote Access**: Access from any device, anywhere with internet tunneling
- **Optional Authentication**: Secure your server with username/password protection

## Remote Access

By default, the server runs locally on `localhost:8080`. To access it from any device worldwide (not just your local network):

1. **Enable authentication** (recommended):
   ```json
   {
       "enable_auth": true,
       "auth_username": "your_username",
       "auth_password": "strong_password"
   }
   ```

2. **Start the server** as usual

3. **Run the remote access script**:
   ```bash
   ./remote-access.sh
   ```

4. Choose your tunneling service (ngrok, localtunnel, or cloudflared)

5. **Share the public URL** with anyone!

For detailed instructions, see [REMOTE_ACCESS.md](REMOTE_ACCESS.md)

## Project Structure

```
ai-search-engine/
├── frontend/
│   ├── index.html      # Main HTML page
│   ├── style.css       # Styling
│   └── script.js       # Frontend logic
├── backend/
│   ├── server.cpp      # C++ HTTP server
│   ├── json.hpp        # JSON library
│   └── Makefile        # Build configuration
├── config/
│   └── api_config.json # API configuration
└── README.md           # This file
```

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

- Keep your API key secure and never commit it to version control
- The server binds to all interfaces (0.0.0.0) - consider firewall rules
- Input validation is performed on both frontend and backend
- CORS is enabled for development - restrict in production

## License

This project is open source and available for educational purposes or personal exploration.

## Contributing

Feel free to submit issues and enhancement requests!

## Credits

Built with:
- C++ (Backend)
- HTML5, CSS3, JavaScript (Frontend)
- nlohmann/json (JSON parsing)
- libcurl (HTTP client)

---

**Happy Searching!** 🚀
