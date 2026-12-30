/**
 * KCM - KeyCodeMaker 库实现
 */

#include "kcm.h"
#include <random>
#include <unordered_set>
#include <stdexcept>
#include <functional>
#include <fstream>
#include <sstream>
#include <cmath>
#include <thread>
#include <mutex>
#include <algorithm>

namespace kcm {

// 内部状态
static struct {
    bool initialized = false;
    std::string charset = DEFAULT_CHARSET;
    unsigned int length = 16;
    bool secureRandom = false;
    Status lastStatus = KCM_OK;
    std::unordered_set<std::string> history;
    ChecksumAlgorithm checksumAlg = CHECKSUM_LUHN;
    ChecksumFunc customCalcFunc = nullptr;
    VerifyFunc customVerifyFunc = nullptr;
    std::mutex mutex;  // 用于线程安全
} state;

// 随机数生成器封装
class RandomGenerator {
public:
    static RandomGenerator& instance() {
        static RandomGenerator inst;
        return inst;
    }

    void setSecure(bool secure) {
        secure_ = secure;
    }

    bool isSecure() const {
        return secure_;
    }

    // 生成 [0, max) 的随机数
    size_t next(size_t max) {
        std::uniform_int_distribution<size_t> dist(0, max - 1);
        if (secure_) {
            // 每次调用创建新的 random_device（确保使用系统熵源）
            std::random_device rd;
            return dist(rd);
        } else {
            return dist(fastRng_);
        }
    }

private:
    RandomGenerator() : fastRng_(std::random_device{}()) {}

    bool secure_ = false;
    std::mt19937 fastRng_;          // 快速随机数
};

Status init() {
    state.charset = DEFAULT_CHARSET;
    state.length = 16;
    state.secureRandom = false;
    state.history.clear();
    state.initialized = true;
    state.lastStatus = KCM_OK;
    return KCM_OK;
}

bool isReady() {
    return state.initialized &&
           !state.charset.empty() &&
           state.length > 0;
}

std::string getStatusDesc() {
    if (!state.initialized) return "Not initialized";
    if (state.charset.empty()) return "Error: charset is empty";
    if (state.length == 0) return "Error: length is zero";
    return "OK";
}

Status setCharset(const std::string& charset) {
    if (charset.empty()) {
        state.lastStatus = KCM_ERR_CHARSET_EMPTY;
        return KCM_ERR_CHARSET_EMPTY;
    }
    state.charset = charset;
    state.lastStatus = KCM_OK;
    return KCM_OK;
}

std::string getCharset() {
    return state.charset;
}

Status setLength(unsigned int len) {
    if (len == 0) {
        state.lastStatus = KCM_ERR_LENGTH_ZERO;
        return KCM_ERR_LENGTH_ZERO;
    }
    state.length = len;
    state.lastStatus = KCM_OK;
    return KCM_OK;
}

unsigned int getLength() {
    return state.length;
}

void setSecureRandom(bool secure) {
    state.secureRandom = secure;
    RandomGenerator::instance().setSecure(secure);
}

bool isSecureRandom() {
    return state.secureRandom;
}

Status setExcludeConfusable(bool exclude) {
    if (exclude) {
        state.charset = SAFE_CHARSET;
    } else {
        state.charset = DEFAULT_CHARSET;
    }
    return KCM_OK;
}

std::string generate() {
    if (!isReady()) {
        return "";
    }

    auto& rng = RandomGenerator::instance();
    std::string code;
    code.reserve(state.length);

    for (unsigned int i = 0; i < state.length; i++) {
        code += state.charset[rng.next(state.charset.size())];
    }

    state.history.insert(code);
    return code;
}

std::vector<std::string> generateBatch(unsigned int count) {
    std::vector<std::string> result;
    if (!isReady() || count == 0) {
        return result;
    }

    result.reserve(count);
    state.history.reserve(state.history.size() + count);

    auto& rng = RandomGenerator::instance();
    unsigned int maxAttempts = count * 1000;
    unsigned int attempts = 0;

    while (result.size() < count && attempts < maxAttempts) {
        std::string code;
        code.reserve(state.length);

        for (unsigned int i = 0; i < state.length; i++) {
            code += state.charset[rng.next(state.charset.size())];
        }

        if (state.history.insert(code).second) {
            result.push_back(std::move(code));
        }
        attempts++;
    }

    return result;
}

std::string formatCode(const std::string& code, const std::string& separator, unsigned int groupSize) {
    if (code.empty() || groupSize == 0) {
        return code;
    }

    std::string result;
    result.reserve(code.size() + code.size() / groupSize * separator.size());

    for (size_t i = 0; i < code.size(); i++) {
        if (i > 0 && i % groupSize == 0) {
            result += separator;
        }
        result += code[i];
    }

    return result;
}

std::string generateWithFormat(const std::string& format) {
    if (!isReady()) {
        return "";
    }

    auto& rng = RandomGenerator::instance();
    std::string result;
    result.reserve(format.size());

    for (char c : format) {
        if (c == 'X' || c == 'x') {
            result += state.charset[rng.next(state.charset.size())];
        } else {
            result += c;
        }
    }

    return result;
}

std::string addAffixes(const std::string& code, const std::string& prefix, const std::string& suffix) {
    return prefix + code + suffix;
}

char calculateLuhnCheck(const std::string& code, const std::string& charset) {
    if (code.empty() || charset.empty()) {
        return '\0';
    }

    int base = static_cast<int>(charset.size());
    int sum = 0;
    bool alternate = true;  // 从右往左，交替加倍

    for (int i = static_cast<int>(code.size()) - 1; i >= 0; i--) {
        size_t pos = charset.find(code[i]);
        if (pos == std::string::npos) {
            return '\0';  // 无效字符
        }

        int n = static_cast<int>(pos);
        if (alternate) {
            n *= 2;
            if (n >= base) {
                n = n - base + 1;  // 处理进位
            }
        }
        sum += n;
        alternate = !alternate;
    }

    int checkDigit = (base - (sum % base)) % base;
    return charset[checkDigit];
}

char calculateCRC16Check(const std::string& code, const std::string& charset) {
    if (code.empty() || charset.empty()) {
        return '\0';
    }

    int base = static_cast<int>(charset.size());
    unsigned short crc = 0;

    for (char c : code) {
        size_t pos = charset.find(c);
        if (pos == std::string::npos) {
            return '\0';
        }

        crc ^= static_cast<unsigned short>(pos);
        for (int i = 0; i < 8; i++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }

    return charset[crc % base];
}

char calculateSumModCheck(const std::string& code, const std::string& charset) {
    if (code.empty() || charset.empty()) {
        return '\0';
    }

    int base = static_cast<int>(charset.size());
    int sum = 0;

    for (char c : code) {
        size_t pos = charset.find(c);
        if (pos == std::string::npos) {
            return '\0';
        }
        sum += static_cast<int>(pos);
    }

    return charset[sum % base];
}

Status setChecksumAlgorithm(ChecksumAlgorithm algorithm) {
    state.checksumAlg = algorithm;
    return KCM_OK;
}

Status setCustomChecksum(ChecksumFunc calcFunc, VerifyFunc verifyFunc) {
    if (!calcFunc || !verifyFunc) {
        return KCM_ERR_INVALID_PARAM;
    }
    state.checksumAlg = CHECKSUM_CUSTOM;
    state.customCalcFunc = calcFunc;
    state.customVerifyFunc = verifyFunc;
    return KCM_OK;
}

ChecksumAlgorithm getChecksumAlgorithm() {
    return state.checksumAlg;
}

std::string generateWithChecksum(unsigned int length) {
    if (!isReady() || length == 0) {
        return "";
    }

    // 生成数据部分（长度-1，因为最后一位是校验码）
    unsigned int dataLen = length - 1;
    if (dataLen == 0) {
        return "";
    }

    auto& rng = RandomGenerator::instance();
    std::string data;
    data.reserve(dataLen);

    for (unsigned int i = 0; i < dataLen; i++) {
        data += state.charset[rng.next(state.charset.size())];
    }

    // 根据当前算法计算校验码
    char check = '\0';
    switch (state.checksumAlg) {
        case CHECKSUM_LUHN:
            check = calculateLuhnCheck(data, state.charset);
            break;
        case CHECKSUM_CRC16:
            check = calculateCRC16Check(data, state.charset);
            break;
        case CHECKSUM_SUM_MOD:
            check = calculateSumModCheck(data, state.charset);
            break;
        case CHECKSUM_CUSTOM:
            if (state.customCalcFunc) {
                check = state.customCalcFunc(data, state.charset);
            }
            break;
    }

    if (check == '\0') {
        return "";
    }

    std::string code = data + check;
    state.history.insert(code);
    return code;
}

bool verifyLuhnChecksum(const std::string& code, const std::string& charset) {
    if (code.size() < 2) {
        return false;
    }

    // 分离数据和校验码
    std::string data = code.substr(0, code.size() - 1);
    char expectedCheck = code.back();

    char calculatedCheck = calculateLuhnCheck(data, charset);
    return calculatedCheck != '\0' && calculatedCheck == expectedCheck;
}

bool verifyChecksum(const std::string& code, const std::string& charset) {
    if (code.size() < 2) {
        return false;
    }

    // 分离数据和校验码
    std::string data = code.substr(0, code.size() - 1);
    char expectedCheck = code.back();

    char calculatedCheck = '\0';
    switch (state.checksumAlg) {
        case CHECKSUM_LUHN:
            calculatedCheck = calculateLuhnCheck(data, charset);
            break;
        case CHECKSUM_CRC16:
            calculatedCheck = calculateCRC16Check(data, charset);
            break;
        case CHECKSUM_SUM_MOD:
            calculatedCheck = calculateSumModCheck(data, charset);
            break;
        case CHECKSUM_CUSTOM:
            if (state.customVerifyFunc) {
                return state.customVerifyFunc(code, charset);
            }
            break;
    }

    return calculatedCheck != '\0' && calculatedCheck == expectedCheck;
}

bool verifyFormat(const std::string& code, unsigned int expectedLength) {
    if (code.empty()) {
        return false;
    }

    if (expectedLength > 0 && code.size() != expectedLength) {
        return false;
    }

    for (char c : code) {
        if (state.charset.find(c) == std::string::npos) {
            return false;
        }
    }

    return true;
}

bool verifyExists(const std::string& code) {
    return state.history.count(code) > 0;
}

void clearHistory() {
    state.history.clear();
}

unsigned int getHistoryCount() {
    return state.history.size();
}

// ========== 码池管理 ==========

Status savePool(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return KCM_ERR_INVALID_PARAM;
    }

    // 写入头部信息
    file << "# KCM Pool File" << std::endl;
    file << "charset=" << state.charset << std::endl;
    file << "length=" << state.length << std::endl;
    file << "count=" << state.history.size() << std::endl;
    file << "---" << std::endl;

    // 写入所有验证码
    for (const auto& code : state.history) {
        file << code << std::endl;
    }

    file.close();
    return KCM_OK;
}

Status loadPool(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return KCM_ERR_INVALID_PARAM;
    }

    std::string line;
    bool dataSection = false;
    bool hasCharset = false;
    bool hasLength = false;

    while (std::getline(file, line)) {
        // 跳过空行和注释
        if (line.empty() || line[0] == '#') {
            continue;
        }

        if (line == "---") {
            dataSection = true;
            continue;
        }

        if (!dataSection) {
            // 解析头部
            if (line.compare(0, 8, "charset=") == 0) {
                state.charset = line.substr(8);
                hasCharset = true;
            } else if (line.compare(0, 7, "length=") == 0) {
                try {
                    int len = std::stoi(line.substr(7));
                    if (len > 0) {
                        state.length = static_cast<unsigned int>(len);
                        hasLength = true;
                    }
                } catch (const std::exception&) {
                    // 忽略无效的长度值
                }
            }
        } else {
            // 读取验证码
            if (!line.empty()) {
                state.history.insert(line);
            }
        }
    }

    file.close();

    // 如果文件中没有指定charset或length，使用默认值
    if (!hasCharset) {
        state.charset = DEFAULT_CHARSET;
    }
    if (!hasLength) {
        state.length = 16;
    }

    state.initialized = true;
    state.lastStatus = KCM_OK;
    return KCM_OK;
}

// ========== 多线程批量生成 ==========

std::vector<std::string> generateBatchParallel(unsigned int count, unsigned int threadCount) {
    std::vector<std::string> result;
    if (!isReady() || count == 0) {
        return result;
    }

    // 自动检测线程数
    if (threadCount == 0) {
        threadCount = std::thread::hardware_concurrency();
        if (threadCount == 0) {
            threadCount = 4;  // 默认4线程
        }
    }

    // 如果数量太少，使用单线程
    if (count < threadCount * 10) {
        return generateBatch(count);
    }

    result.reserve(count);
    std::vector<std::vector<std::string>> threadResults(threadCount);
    std::vector<std::thread> threads;

    // 每个线程生成的数量
    unsigned int perThread = count / threadCount;
    unsigned int remainder = count % threadCount;

    for (unsigned int t = 0; t < threadCount; t++) {
        unsigned int threadCount = perThread + (t < remainder ? 1 : 0);

        threads.emplace_back([&threadResults, t, threadCount]() {
            // 每个线程有自己的随机数生成器
            std::random_device rd;
            std::mt19937 rng(rd());
            std::uniform_int_distribution<size_t> dist(0, state.charset.size() - 1);

            auto& localResult = threadResults[t];
            localResult.reserve(threadCount);

            for (unsigned int i = 0; i < threadCount; i++) {
                std::string code;
                code.reserve(state.length);

                for (unsigned int j = 0; j < state.length; j++) {
                    code += state.charset[dist(rng)];
                }

                localResult.push_back(std::move(code));
            }
        });
    }

    // 等待所有线程完成
    for (auto& thread : threads) {
        thread.join();
    }

    // 合并结果并去重
    std::lock_guard<std::mutex> lock(state.mutex);
    for (auto& threadResult : threadResults) {
        for (auto& code : threadResult) {
            if (state.history.insert(code).second) {
                result.push_back(std::move(code));
            }
        }
    }

    return result;
}

// ========== 码池加密 ==========

Status savePoolEncrypted(const std::string& filename, const std::string& password) {
    if (password.empty()) {
        return KCM_ERR_INVALID_PARAM;
    }

    // 简单的XOR加密（生产环境应使用更强的加密算法）
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        return KCM_ERR_INVALID_PARAM;
    }

    // 写入头部
    file << "# KCM Encrypted Pool File" << std::endl;
    file << "charset=" << state.charset << std::endl;
    file << "length=" << state.length << std::endl;
    file << "count=" << state.history.size() << std::endl;
    file << "---" << std::endl;

    // 加密并写入数据
    for (const auto& code : state.history) {
        std::string encrypted = code;
        for (size_t i = 0; i < encrypted.size(); i++) {
            encrypted[i] ^= password[i % password.size()];
        }
        file << encrypted << std::endl;
    }

    file.close();
    return KCM_OK;
}

Status loadPoolEncrypted(const std::string& filename, const std::string& password) {
    if (password.empty()) {
        return KCM_ERR_INVALID_PARAM;
    }

    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        return KCM_ERR_INVALID_PARAM;
    }

    std::string line;
    bool dataSection = false;
    bool hasCharset = false;
    bool hasLength = false;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }

        if (line == "---") {
            dataSection = true;
            continue;
        }

        if (!dataSection) {
            if (line.compare(0, 8, "charset=") == 0) {
                state.charset = line.substr(8);
                hasCharset = true;
            } else if (line.compare(0, 7, "length=") == 0) {
                try {
                    int len = std::stoi(line.substr(7));
                    if (len > 0) {
                        state.length = static_cast<unsigned int>(len);
                        hasLength = true;
                    }
                } catch (const std::exception&) {
                    // 忽略
                }
            }
        } else {
            if (!line.empty()) {
                // 解密
                std::string decrypted = line;
                for (size_t i = 0; i < decrypted.size(); i++) {
                    decrypted[i] ^= password[i % password.size()];
                }
                state.history.insert(decrypted);
            }
        }
    }

    file.close();

    if (!hasCharset) {
        state.charset = DEFAULT_CHARSET;
    }
    if (!hasLength) {
        state.length = 16;
    }

    state.initialized = true;
    state.lastStatus = KCM_OK;
    return KCM_OK;
}

// ========== 查询功能 ==========

std::vector<std::string> getAllCodes() {
    return std::vector<std::string>(state.history.begin(), state.history.end());
}

std::vector<std::string> queryByPrefix(const std::string& prefix) {
    std::vector<std::string> result;
    for (const auto& code : state.history) {
        if (code.substr(0, prefix.size()) == prefix) {
            result.push_back(code);
        }
    }
    return result;
}

std::vector<std::string> queryBySuffix(const std::string& suffix) {
    std::vector<std::string> result;
    for (const auto& code : state.history) {
        if (code.size() >= suffix.size() &&
            code.substr(code.size() - suffix.size()) == suffix) {
            result.push_back(code);
        }
    }
    return result;
}

std::map<std::string, std::string> getPoolStats() {
    std::map<std::string, std::string> stats;
    stats["count"] = std::to_string(state.history.size());
    stats["charset"] = state.charset;
    stats["charset_size"] = std::to_string(state.charset.size());
    stats["length"] = std::to_string(state.length);
    stats["secure_random"] = state.secureRandom ? "true" : "false";
    stats["initialized"] = state.initialized ? "true" : "false";

    // 计算理论容量（使用log避免溢出）
    double logCapacity = state.length * std::log10(static_cast<double>(state.charset.size()));
    if (logCapacity < 15) {
        // 可以精确表示
        double capacity = 1;
        for (unsigned int i = 0; i < state.length; i++) {
            capacity *= state.charset.size();
        }
        stats["theoretical_capacity"] = std::to_string(static_cast<long long>(capacity));
    } else {
        // 使用科学计数法
        stats["theoretical_capacity"] = "10^" + std::to_string(static_cast<int>(logCapacity));
    }

    return stats;
}

std::string exportCSV(const std::string& separator) {
    std::ostringstream oss;
    oss << "code" << separator << std::endl;
    for (const auto& code : state.history) {
        oss << code << separator << std::endl;
    }
    return oss.str();
}

std::string exportJSON() {
    std::ostringstream oss;
    oss << "[\n";
    bool first = true;
    for (const auto& code : state.history) {
        if (!first) oss << ",\n";
        oss << "  \"" << code << "\"";
        first = false;
    }
    oss << "\n]";
    return oss.str();
}

// ========== 批量导入 ==========

unsigned int importFromCSV(const std::string& filename, const std::string& separator, bool hasHeader) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return 0;
    }

    std::string line;
    unsigned int count = 0;
    bool firstLine = true;

    while (std::getline(file, line)) {
        if (firstLine && hasHeader) {
            firstLine = false;
            continue;
        }
        firstLine = false;

        if (line.empty()) continue;

        // 解析 CSV 行
        std::istringstream lineStream(line);
        std::string cell;
        while (std::getline(lineStream, cell, separator[0])) {
            // 去除引号
            if (cell.size() >= 2 && cell.front() == '"' && cell.back() == '"') {
                cell = cell.substr(1, cell.size() - 2);
            }

            if (!cell.empty()) {
                state.history.insert(cell);
                count++;
            }
        }
    }

    file.close();
    return count;
}

unsigned int importFromJSON(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return 0;
    }

    std::string content((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
    file.close();

    unsigned int count = 0;
    size_t pos = 0;

    // 简单的 JSON 数组解析
    while ((pos = content.find('"', pos)) != std::string::npos) {
        size_t end = content.find('"', pos + 1);
        if (end == std::string::npos) break;

        std::string value = content.substr(pos + 1, end - pos - 1);
        if (!value.empty()) {
            state.history.insert(value);
            count++;
        }

        pos = end + 1;
    }

    return count;
}

unsigned int importFromText(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return 0;
    }

    std::string line;
    unsigned int count = 0;

    while (std::getline(file, line)) {
        // 去除空白字符
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ')) {
            line.pop_back();
        }

        if (!line.empty()) {
            state.history.insert(line);
            count++;
        }
    }

    file.close();
    return count;
}

// ========== 高级查询 ==========

std::vector<std::string> queryByRegex(const std::string& pattern) {
    std::vector<std::string> result;

    try {
        std::regex re(pattern);
        for (const auto& code : state.history) {
            if (std::regex_match(code, re)) {
                result.push_back(code);
            }
        }
    } catch (const std::regex_error&) {
        // 正则表达式错误，返回空结果
    }

    return result;
}

std::vector<std::string> queryByWildcard(const std::string& pattern) {
    std::vector<std::string> result;

    // 将通配符转换为正则表达式
    std::string regexPattern;
    for (char c : pattern) {
        switch (c) {
            case '*':
                regexPattern += ".*";
                break;
            case '?':
                regexPattern += ".";
                break;
            case '.':
            case '\\':
            case '^':
            case '$':
            case '+':
            case '(':
            case ')':
            case '[':
            case ']':
            case '{':
            case '}':
            case '|':
                regexPattern += '\\';
                regexPattern += c;
                break;
            default:
                regexPattern += c;
        }
    }

    return queryByRegex(regexPattern);
}

std::vector<std::string> queryAdvanced(const std::string& prefix,
                                       const std::string& suffix,
                                       unsigned int minLength,
                                       unsigned int maxLength) {
    std::vector<std::string> result;

    for (const auto& code : state.history) {
        // 检查长度
        if (minLength > 0 && code.size() < minLength) continue;
        if (maxLength > 0 && code.size() > maxLength) continue;

        // 检查前缀
        if (!prefix.empty() && code.substr(0, prefix.size()) != prefix) continue;

        // 检查后缀
        if (!suffix.empty() && code.size() >= suffix.size() &&
            code.substr(code.size() - suffix.size()) != suffix) continue;

        result.push_back(code);
    }

    return result;
}

// ========== 码池合并 ==========

unsigned int mergePool(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return 0;

    // 跳过头部行
    std::string line;
    std::getline(file, line); // 跳过 "# KCM Pool" 行
    std::getline(file, line); // 跳过 "# Count: ..." 行

    unsigned int merged = 0;
    while (std::getline(file, line)) {
        // 去除空白字符
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ')) {
            line.pop_back();
        }

        if (!line.empty() && state.history.find(line) == state.history.end()) {
            state.history.insert(line);
            merged++;
        }
    }

    file.close();
    return merged;
}

unsigned int mergePoolEncrypted(const std::string& filename, const std::string& password) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) return 0;

    // 读取所有数据
    std::vector<char> data((std::istreambuf_iterator<char>(file)),
                           std::istreambuf_iterator<char>());
    file.close();

    if (data.empty()) return 0;

    // 解密（简单 XOR）
    std::string key = password;
    for (size_t i = 0; i < data.size(); i++) {
        data[i] ^= key[i % key.size()];
    }

    // 解析解密后的数据
    std::string content(data.begin(), data.end());
    std::istringstream stream(content);
    std::string line;
    unsigned int merged = 0;

    while (std::getline(stream, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ')) {
            line.pop_back();
        }

        if (!line.empty() && state.history.find(line) == state.history.end()) {
            state.history.insert(line);
            merged++;
        }
    }

    return merged;
}

unsigned int deduplicatePool() {
    // history 本身就是 unordered_set，已经自动去重
    // 这个函数主要用于外部调用时返回 0
    return 0;
}

unsigned int getDuplicateCount() {
    // history 本身就是 unordered_set，没有重复
    return 0;
}

std::vector<std::string> getDuplicateCodes() {
    // history 本身就是 unordered_set，没有重复
    return {};
}

// ========== 码池版本管理 ==========

// 快照存储目录
static const std::string SNAPSHOTS_DIR = "kcm_snapshots";

Status saveSnapshot(const std::string& snapshotName) {
    // 创建快照目录
    std::string dirPath = SNAPSHOTS_DIR;
    std::string filePath = dirPath + "/" + snapshotName + ".snapshot";

    // 保存当前码池到快照文件
    std::ofstream file(filePath);
    if (!file.is_open()) {
        return KCM_ERR_INVALID_PARAM;
    }

    file << "# KCM Snapshot" << std::endl;
    file << "# Name: " << snapshotName << std::endl;
    file << "# Count: " << state.history.size() << std::endl;

    for (const auto& code : state.history) {
        file << code << std::endl;
    }

    file.close();
    return KCM_OK;
}

Status loadSnapshot(const std::string& snapshotName) {
    std::string filePath = SNAPSHOTS_DIR + "/" + snapshotName + ".snapshot";

    std::ifstream file(filePath);
    if (!file.is_open()) {
        return KCM_ERR_INVALID_PARAM;
    }

    // 清空当前历史
    state.history.clear();

    // 跳过头部行
    std::string line;
    std::getline(file, line); // "# KCM Snapshot"
    std::getline(file, line); // "# Name: ..."
    std::getline(file, line); // "# Count: ..."

    while (std::getline(file, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ')) {
            line.pop_back();
        }
        if (!line.empty()) {
            state.history.insert(line);
        }
    }

    file.close();
    return KCM_OK;
}

std::vector<std::string> listSnapshots() {
    std::vector<std::string> snapshots;

    // 使用系统命令列出目录内容
    std::string cmd = "ls " + SNAPSHOTS_DIR + " 2>/dev/null";
    FILE* pipe = popen(cmd.c_str(), "r");
    if (pipe) {
        char buffer[256];
        while (fgets(buffer, sizeof(buffer), pipe)) {
            std::string filename(buffer);
            // 去除换行符
            while (!filename.empty() && (filename.back() == '\n' || filename.back() == '\r')) {
                filename.pop_back();
            }
            // 检查是否是 .snapshot 文件
            if (filename.size() > 9 && filename.substr(filename.size() - 9) == ".snapshot") {
                snapshots.push_back(filename.substr(0, filename.size() - 9));
            }
        }
        pclose(pipe);
    }

    return snapshots;
}

Status deleteSnapshot(const std::string& snapshotName) {
    std::string filePath = SNAPSHOTS_DIR + "/" + snapshotName + ".snapshot";
    if (std::remove(filePath.c_str()) == 0) {
        return KCM_OK;
    }
    return KCM_ERR_INVALID_PARAM;
}

} // namespace kcm
