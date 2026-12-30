/**
 * KCM HTTP API 服务
 * 提供 RESTful API 接口
 *
 * 编译: g++ -std=c++11 -o http_server http_server.cpp ../ForProject/kcm.cpp -I../ForProject -pthread
 * 运行: ./http_server
 * 端口: 8080
 */

#include <iostream>
#include <string>
#include <sstream>
#include <map>
#include <functional>
#include <thread>
#include <mutex>
#include <atomic>

// 跨平台 socket 支持
#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef int socklen_t;
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <unistd.h>
    #include <arpa/inet.h>
    typedef int SOCKET;
    #define INVALID_SOCKET -1
    #define SOCKET_ERROR -1
    #define closesocket close
#endif

#include "../ForProject/kcm.h"

using namespace std;

// HTTP 请求结构
struct HttpRequest {
    string method;
    string path;
    map<string, string> params;
    string body;
};

// HTTP 响应结构
struct HttpResponse {
    int status = 200;
    string contentType = "application/json";
    string body;
};

// 解析 URL 参数
map<string, string> parseParams(const string& query) {
    map<string, string> params;
    if (query.empty()) return params;

    size_t start = 0;
    while (start < query.size()) {
        size_t eq = query.find('=', start);
        if (eq == string::npos) break;

        size_t amp = query.find('&', eq);
        if (amp == string::npos) amp = query.size();

        string key = query.substr(start, eq - start);
        string value = query.substr(eq + 1, amp - eq - 1);
        params[key] = value;

        start = amp + 1;
    }

    return params;
}

// 解析 HTTP 请求
HttpRequest parseRequest(const string& raw) {
    HttpRequest req;

    istringstream stream(raw);
    string line;

    // 解析请求行
    if (getline(stream, line)) {
        size_t methodEnd = line.find(' ');
        size_t pathEnd = line.find(' ', methodEnd + 1);

        req.method = line.substr(0, methodEnd);
        string fullPath = line.substr(methodEnd + 1, pathEnd - methodEnd - 1);

        // 分离路径和参数
        size_t queryStart = fullPath.find('?');
        if (queryStart != string::npos) {
            req.path = fullPath.substr(0, queryStart);
            string query = fullPath.substr(queryStart + 1);
            req.params = parseParams(query);
        } else {
            req.path = fullPath;
        }
    }

    // 解析请求体
    size_t bodyStart = raw.find("\r\n\r\n");
    if (bodyStart != string::npos) {
        req.body = raw.substr(bodyStart + 4);
    }

    return req;
}

// JSON 工具函数
string jsonEscape(const string& s) {
    string result;
    for (char c : s) {
        switch (c) {
            case '"': result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\n': result += "\\n"; break;
            case '\r': result += "\\r"; break;
            case '\t': result += "\\t"; break;
            default: result += c;
        }
    }
    return result;
}

string jsonArray(const vector<string>& items) {
    string result = "[";
    for (size_t i = 0; i < items.size(); i++) {
        if (i > 0) result += ",";
        result += "\"" + jsonEscape(items[i]) + "\"";
    }
    result += "]";
    return result;
}

// API 处理函数
HttpResponse handleGenerate(const HttpRequest& req) {
    HttpResponse resp;

    int count = 1;
    int length = 16;
    string charset = kcm::DEFAULT_CHARSET;
    bool secure = false;

    // 解析参数
    if (req.params.count("count")) {
        try { count = stoi(req.params.at("count")); } catch (...) {}
    }
    if (req.params.count("length")) {
        try { length = stoi(req.params.at("length")); } catch (...) {}
    }
    if (req.params.count("charset")) {
        charset = req.params.at("charset");
    }
    if (req.params.count("secure")) {
        secure = req.params.at("secure") == "true";
    }

    // 配置
    kcm::init();
    kcm::setCharset(charset);
    kcm::setLength(length);
    kcm::setSecureRandom(secure);

    // 生成
    auto codes = kcm::generateBatch(count);

    // 响应
    resp.body = "{\"codes\":" + jsonArray(codes) + "}";
    return resp;
}

HttpResponse handleFormat(const HttpRequest& req) {
    HttpResponse resp;

    string code = req.params.count("code") ? req.params.at("code") : "";
    string separator = req.params.count("separator") ? req.params.at("separator") : "-";
    int groupSize = 4;

    if (req.params.count("group_size")) {
        try { groupSize = stoi(req.params.at("group_size")); } catch (...) {}
    }

    string formatted = kcm::formatCode(code, separator, groupSize);

    resp.body = "{\"formatted\":\"" + jsonEscape(formatted) + "\"}";
    return resp;
}

HttpResponse handleVerify(const HttpRequest& req) {
    HttpResponse resp;

    string code = req.params.count("code") ? req.params.at("code") : "";
    string algorithm = req.params.count("algorithm") ? req.params.at("algorithm") : "luhn";

    bool valid = false;
    if (algorithm == "luhn") {
        valid = kcm::verifyLuhnChecksum(code);
    } else {
        valid = kcm::verifyChecksum(code);
    }

    resp.body = "{\"valid\":" + string(valid ? "true" : "false") + "}";
    return resp;
}

HttpResponse handlePool(const HttpRequest& req) {
    HttpResponse resp;

    auto stats = kcm::getPoolStats();

    string json = "{";
    bool first = true;
    for (const auto& pair : stats) {
        if (!first) json += ",";
        json += "\"" + jsonEscape(pair.first) + "\":\"" + jsonEscape(pair.second) + "\"";
        first = false;
    }
    json += "}";

    resp.body = json;
    return resp;
}

// 路由处理
HttpResponse routeRequest(const HttpRequest& req) {
    if (req.path == "/api/generate") {
        return handleGenerate(req);
    } else if (req.path == "/api/format") {
        return handleFormat(req);
    } else if (req.path == "/api/verify") {
        return handleVerify(req);
    } else if (req.path == "/api/pool") {
        return handlePool(req);
    } else if (req.path == "/") {
        HttpResponse resp;
        resp.contentType = "text/html";
        resp.body = R"(
<!DOCTYPE html>
<html>
<head><title>KCM API</title></head>
<body>
<h1>KCM API Server</h1>
<h2>Endpoints:</h2>
<ul>
<li><a href="/api/generate?count=5&length=8">/api/generate</a> - Generate codes</li>
<li><a href="/api/format?code=ABCDEFGH&separator=-&group_size=4">/api/format</a> - Format code</li>
<li><a href="/api/verify?code=79927398713&algorithm=luhn">/api/verify</a> - Verify checksum</li>
<li><a href="/api/pool">/api/pool</a> - Pool statistics</li>
</ul>
</body>
</html>
)";
        return resp;
    }

    HttpResponse resp;
    resp.status = 404;
    resp.body = "{\"error\":\"Not found\"}";
    return resp;
}

// 处理客户端连接
void handleClient(SOCKET clientSocket) {
    char buffer[4096] = {0};
    int bytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (bytesRead <= 0) {
        closesocket(clientSocket);
        return;
    }

    string rawRequest(buffer, bytesRead);
    HttpRequest req = parseRequest(rawRequest);
    HttpResponse resp = routeRequest(req);

    // 构建 HTTP 响应
    ostringstream response;
    response << "HTTP/1.1 " << resp.status << " ";
    switch (resp.status) {
        case 200: response << "OK"; break;
        case 404: response << "Not Found"; break;
        case 500: response << "Internal Server Error"; break;
        default: response << "Unknown"; break;
    }
    response << "\r\n";
    response << "Content-Type: " << resp.contentType << "\r\n";
    response << "Content-Length: " << resp.body.size() << "\r\n";
    response << "Access-Control-Allow-Origin: *\r\n";
    response << "Connection: close\r\n";
    response << "\r\n";
    response << resp.body;

    string responseStr = response.str();
    send(clientSocket, responseStr.c_str(), responseStr.size(), 0);

    closesocket(clientSocket);
}

int main() {
    cout << "=== KCM HTTP API Server ===" << endl;

    // 初始化 KCM
    kcm::init();

#ifdef _WIN32
    // 初始化 Winsock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "WSAStartup failed" << endl;
        return 1;
    }
#endif

    // 创建 socket
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        cerr << "Socket creation failed" << endl;
        return 1;
    }

    // 绑定地址
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8080);

    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        cerr << "Bind failed" << endl;
        closesocket(serverSocket);
        return 1;
    }

    // 监听
    if (listen(serverSocket, 10) == SOCKET_ERROR) {
        cerr << "Listen failed" << endl;
        closesocket(serverSocket);
        return 1;
    }

    cout << "Server running on http://localhost:8080" << endl;
    cout << "Endpoints:" << endl;
    cout << "  /api/generate?count=5&length=8" << endl;
    cout << "  /api/format?code=ABCDEFGH&separator=-&group_size=4" << endl;
    cout << "  /api/verify?code=79927398713&algorithm=luhn" << endl;
    cout << "  /api/pool" << endl;

    // 接受连接
    while (true) {
        sockaddr_in clientAddr;
        socklen_t clientAddrSize = sizeof(clientAddr);
        SOCKET clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &clientAddrSize);

        if (clientSocket == INVALID_SOCKET) {
            cerr << "Accept failed" << endl;
            continue;
        }

        // 处理客户端连接
        thread clientThread(handleClient, clientSocket);
        clientThread.detach();
    }

    closesocket(serverSocket);

#ifdef _WIN32
    WSACleanup();
#endif

    return 0;
}
