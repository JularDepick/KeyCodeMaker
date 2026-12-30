/**
 * 邀请码系统示例
 * 展示如何使用 KCM 库构建带校验码的邀请码系统
 *
 * 编译: g++ -std=c++11 -o invite_system invite_system.cpp ../ForProject/kcm.cpp -I../ForProject
 */

#include <iostream>
#include <vector>
#include <string>
#include "../ForProject/kcm.h"

using namespace std;

// 邀请码配置
struct InviteConfig {
    int dataLength;     // 数据部分长度
    int totalCount;     // 总生成数量
    bool secure;        // 是否安全随机
};

// 生成邀请码
vector<string> generateInviteCodes(const InviteConfig& config) {
    kcm::init();
    kcm::setCharset("0123456789");
    kcm::setLength(config.dataLength + 1);  // +1 for checksum
    kcm::setSecureRandom(config.secure);

    vector<string> codes;
    for (int i = 0; i < config.totalCount; i++) {
        string code = kcm::generateWithChecksum(config.dataLength + 1);
        if (!code.empty()) {
            codes.push_back(code);
        }
    }

    return codes;
}

// 验证邀请码
bool validateInviteCode(const string& code) {
    // 检查长度
    if (code.length() < 2) {
        return false;
    }

    // 检查字符
    string charset = "0123456789";
    for (char c : code) {
        if (charset.find(c) == string::npos) {
            return false;
        }
    }

    // 验证校验码
    return kcm::verifyLuhnChecksum(code, "0123456789");
}

// 格式化邀请码
string formatInviteCode(const string& code) {
    return kcm::formatCode(code, "-", 4);
}

int main() {
    cout << "=== 邀请码系统示例 ===" << endl;

    // 配置
    InviteConfig config;
    config.dataLength = 9;  // 9位数据 + 1位校验码 = 10位
    config.totalCount = 50;
    config.secure = true;

    cout << "\n配置:" << endl;
    cout << "  数据长度: " << config.dataLength << endl;
    cout << "  总长度: " << config.dataLength + 1 << endl;
    cout << "  数量: " << config.totalCount << endl;
    cout << "  安全模式: " << (config.secure ? "是" : "否") << endl;

    // 生成邀请码
    cout << "\n生成邀请码..." << endl;
    auto codes = generateInviteCodes(config);
    cout << "生成完成: " << codes.size() << " 个" << endl;

    // 显示前5个
    cout << "\n前5个邀请码:" << endl;
    for (int i = 0; i < 5 && i < codes.size(); i++) {
        cout << "  " << formatInviteCode(codes[i]) << " (原始: " << codes[i] << ")" << endl;
    }

    // 验证示例
    cout << "\n验证示例:" << endl;

    // 测试有效邀请码
    string validCode = codes[0];
    cout << "  测试: " << formatInviteCode(validCode) << endl;
    cout << "  结果: " << (validateInviteCode(validCode) ? "有效" : "无效") << endl;

    // 测试无效邀请码（篡改）
    string tamperedCode = validCode;
    tamperedCode[0] = (tamperedCode[0] == '0') ? '1' : '0';
    cout << "  测试: " << formatInviteCode(tamperedCode) << " (篡改)" << endl;
    cout << "  结果: " << (validateInviteCode(tamperedCode) ? "有效" : "无效") << endl;

    // 测试无效邀请码（随机字符串）
    string fakeCode = "1234567890";
    cout << "  测试: " << formatInviteCode(fakeCode) << " (随机)" << endl;
    cout << "  结果: " << (validateInviteCode(fakeCode) ? "有效" : "无效") << endl;

    // 统计
    cout << "\n统计:" << endl;
    cout << "  有效邀请码: " << codes.size() << endl;

    // 验证所有邀请码
    int validCount = 0;
    for (const auto& code : codes) {
        if (validateInviteCode(code)) {
            validCount++;
        }
    }
    cout << "  校验通过: " << validCount << endl;
    cout << "  校验失败: " << (codes.size() - validCount) << endl;

    cout << "\n=== 完成 ===" << endl;
    return 0;
}
