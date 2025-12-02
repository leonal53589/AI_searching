#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <thread>
#include <curl/curl.h>
#include "json.hpp"

using json = nlohmann::json;

// Configuration structure
struct APIConfig {
    std::string url;
    std::string api_key;
    std::string model;
    bool enable_auth;
    std::string auth_username;
    std::string auth_password;
};

// Global config
APIConfig g_config;

// Callback function for CURL to write response data
size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* userp) {
    userp->append((char*)contents, size * nmemb);
    return size * nmemb;
}

// Load configuration from JSON file
bool loadConfig(const std::string& configPath) {
    try {
        std::ifstream configFile(configPath);
        if (!configFile.is_open()) {
            std::cerr << "Failed to open config file: " << configPath << std::endl;
            return false;
        }

        json config;
        configFile >> config;

        g_config.url = config["api_url"];
        g_config.api_key = config["api_key"];
        g_config.model = config.value("model", "gpt-3.5-turbo");
        g_config.enable_auth = config.value("enable_auth", false);
        g_config.auth_username = config.value("auth_username", "");
        g_config.auth_password = config.value("auth_password", "");

        std::cout << "Configuration loaded successfully" << std::endl;
        std::cout << "API URL: " << g_config.url << std::endl;
        std::cout << "Model: " << g_config.model << std::endl;
        if (g_config.enable_auth) {
            std::cout << "Authentication: Enabled" << std::endl;
        }

        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error loading config: " << e.what() << std::endl;
        return false;
    }
}

// Call AI API
std::string callAIAPI(const std::string& query) {
    CURL* curl;
    CURLcode res;
    std::string response;

    curl = curl_easy_init();
    if (!curl) {
        return "{\"error\": \"Failed to initialize CURL\"}";
    }

    // Prepare request body
    json requestBody;
    requestBody["model"] = g_config.model;
    requestBody["messages"] = json::array({
        {{"role", "system"}, {"content", "You are a helpful search assistant. Provide concise and relevant answers."}},
        {{"role", "user"}, {"content", query}}
    });
    requestBody["max_tokens"] = 500;
    requestBody["temperature"] = 0.7;

    std::string jsonStr = requestBody.dump();

    // Log API request details
    std::cout << "=== API Request ===" << std::endl;
    std::cout << "URL: " << g_config.url << std::endl;
    std::cout << "Model: " << g_config.model << std::endl;
    std::cout << "Request body: " << jsonStr << std::endl;

    // Set CURL options
    struct curl_slist* headers = NULL;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    std::string authHeader = "Authorization: Bearer " + g_config.api_key;
    headers = curl_slist_append(headers, authHeader.c_str());

    curl_easy_setopt(curl, CURLOPT_URL, g_config.url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonStr.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);
    // Optional: Enable verbose CURL output for debugging
    // curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);

    // Perform request
    res = curl_easy_perform(curl);

    // Get HTTP response code
    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);

    std::cout << "=== API Response ===" << std::endl;
    std::cout << "HTTP Status: " << http_code << std::endl;

    if (res != CURLE_OK) {
        std::string error = "{\"error\": \"" + std::string(curl_easy_strerror(res)) + "\"}";
        std::cerr << "CURL Error: " << curl_easy_strerror(res) << std::endl;
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
        return error;
    }

    std::cout << "Response body: " << response << std::endl;

    if (http_code != 200) {
        std::cerr << "API returned error status: " << http_code << std::endl;
        // Response already contains the error message from API
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    return response;
}

// URL decode helper
std::string urlDecode(const std::string& str) {
    std::string result;
    char ch;
    int i, j;
    for (i = 0; i < str.length(); i++) {
        if (str[i] == '%') {
            sscanf(str.substr(i + 1, 2).c_str(), "%x", &j);
            ch = static_cast<char>(j);
            result += ch;
            i += 2;
        } else if (str[i] == '+') {
            result += ' ';
        } else {
            result += str[i];
        }
    }
    return result;
}

// Parse POST body
std::string parsePostBody(const std::string& body, const std::string& key) {
    size_t pos = body.find(key + "=");
    if (pos == std::string::npos) return "";

    pos += key.length() + 1;
    size_t end = body.find("&", pos);

    std::string value = (end == std::string::npos) ?
                        body.substr(pos) :
                        body.substr(pos, end - pos);

    return urlDecode(value);
}

// Base64 decode helper (simple implementation)
std::string base64_decode(const std::string& encoded) {
    const std::string base64_chars =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz"
        "0123456789+/";

    std::string decoded;
    int val = 0;
    int bits = -8;

    for (unsigned char c : encoded) {
        if (c == '=') break;
        if (base64_chars.find(c) == std::string::npos) continue;

        val = (val << 6) + base64_chars.find(c);
        bits += 6;

        if (bits >= 0) {
            decoded.push_back(char((val >> bits) & 0xFF));
            bits -= 8;
        }
    }

    return decoded;
}

// Check basic authentication
bool checkAuth(const std::string& request) {
    if (!g_config.enable_auth) {
        return true;  // Authentication disabled
    }

    // Look for Authorization header
    size_t authPos = request.find("Authorization: Basic ");
    if (authPos == std::string::npos) {
        return false;  // No auth header
    }

    // Extract the base64 encoded credentials
    size_t start = authPos + 21;  // Length of "Authorization: Basic "
    size_t end = request.find("\r\n", start);
    if (end == std::string::npos) {
        return false;
    }

    std::string encoded = request.substr(start, end - start);
    std::string decoded = base64_decode(encoded);

    // Expected format: username:password
    std::string expected = g_config.auth_username + ":" + g_config.auth_password;

    return decoded == expected;
}

// Handle HTTP request
void handleRequest(int clientSocket) {
    char buffer[4096] = {0};
    read(clientSocket, buffer, 4096);

    std::string request(buffer);
    std::istringstream requestStream(request);
    std::string method, path, protocol;
    requestStream >> method >> path >> protocol;

    std::cout << "Received request: " << method << " " << path << std::endl;

    // Check authentication if enabled
    if (!checkAuth(request)) {
        std::cout << "Authentication failed" << std::endl;
        std::ostringstream httpResponse;
        httpResponse << "HTTP/1.1 401 Unauthorized\r\n";
        httpResponse << "WWW-Authenticate: Basic realm=\"AI Search Engine\"\r\n";
        httpResponse << "Content-Type: text/html\r\n";
        httpResponse << "Connection: close\r\n";
        httpResponse << "\r\n";
        httpResponse << "<html><body><h1>401 Unauthorized</h1><p>Authentication required</p></body></html>";

        std::string fullResponse = httpResponse.str();
        write(clientSocket, fullResponse.c_str(), fullResponse.length());
        close(clientSocket);
        return;
    }

    std::string response;
    std::string contentType = "text/html";

    if (path == "/" || path == "/index.html") {
        // Serve frontend
        std::ifstream htmlFile("../frontend/index.html");
        if (htmlFile.is_open()) {
            std::stringstream buffer;
            buffer << htmlFile.rdbuf();
            response = buffer.str();
        } else {
            response = "<html><body><h1>Frontend file not found</h1></body></html>";
        }
    } else if (path == "/style.css") {
        std::ifstream cssFile("../frontend/style.css");
        if (cssFile.is_open()) {
            std::stringstream buffer;
            buffer << cssFile.rdbuf();
            response = buffer.str();
            contentType = "text/css";
        }
    } else if (path == "/script.js") {
        std::ifstream jsFile("../frontend/script.js");
        if (jsFile.is_open()) {
            std::stringstream buffer;
            buffer << jsFile.rdbuf();
            response = buffer.str();
            contentType = "application/javascript";
        }
    } else if (path == "/api/search" && method == "POST") {
        // Extract POST body
        size_t bodyPos = request.find("\r\n\r\n");
        std::string body = (bodyPos != std::string::npos) ?
                          request.substr(bodyPos + 4) : "";

        std::string query = parsePostBody(body, "query");

        if (!query.empty()) {
            std::cout << "Search query: " << query << std::endl;
            std::string aiResponse = callAIAPI(query);
            response = aiResponse;
            contentType = "application/json";
        } else {
            response = "{\"error\": \"No query provided\"}";
            contentType = "application/json";
        }
    } else {
        response = "<html><body><h1>404 Not Found</h1></body></html>";
    }

    // Build HTTP response
    std::ostringstream httpResponse;
    httpResponse << "HTTP/1.1 200 OK\r\n";
    httpResponse << "Content-Type: " << contentType << "\r\n";
    httpResponse << "Content-Length: " << response.length() << "\r\n";
    httpResponse << "Access-Control-Allow-Origin: *\r\n";
    httpResponse << "Connection: close\r\n";
    httpResponse << "\r\n";
    httpResponse << response;

    std::string fullResponse = httpResponse.str();
    write(clientSocket, fullResponse.c_str(), fullResponse.length());
    close(clientSocket);
}

int main(int argc, char* argv[]) {
    // Load configuration
    std::string configPath = "../config/api_config.json";
    if (argc > 1) {
        configPath = argv[1];
    }

    if (!loadConfig(configPath)) {
        std::cerr << "Failed to load configuration. Exiting." << std::endl;
        return 1;
    }

    // Initialize CURL globally
    curl_global_init(CURL_GLOBAL_DEFAULT);

    // Create socket
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1) {
        std::cerr << "Failed to create socket" << std::endl;
        return 1;
    }

    // Set socket options
    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Bind socket
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8080);

    if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        std::cerr << "Bind failed" << std::endl;
        return 1;
    }

    // Listen
    if (listen(serverSocket, 10) < 0) {
        std::cerr << "Listen failed" << std::endl;
        return 1;
    }

    std::cout << "Server started on port 8080" << std::endl;
    std::cout << "Visit http://localhost:8080 in your browser" << std::endl;

    // Accept connections
    while (true) {
        struct sockaddr_in clientAddr;
        socklen_t clientLen = sizeof(clientAddr);
        int clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &clientLen);

        if (clientSocket < 0) {
            std::cerr << "Accept failed" << std::endl;
            continue;
        }

        // Handle request in a separate thread
        std::thread(handleRequest, clientSocket).detach();
    }

    close(serverSocket);
    curl_global_cleanup();

    return 0;
}
