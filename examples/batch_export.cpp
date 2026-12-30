/**
 * 批量导出示例
 * 展示如何使用 KCM 库批量生成并导出验证码
 *
 * 编译: g++ -std=c++11 -o batch_export batch_export.cpp ../ForProject/kcm.cpp -I../ForProject
 */

#include <iostream>
#include <fstream>
#include <string>
#include "../ForProject/kcm.h"

using namespace std;

int main() {
    cout << "=== 批量导出示例 ===" << endl;

    // 初始化
    kcm::init();
    kcm::setCharset("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");
    kcm::setLength(12);

    // 生成验证码
    int count = 1000;
    cout << "\n生成 " << count << " 个验证码..." << endl;
    kcm::generateBatch(count);

    // 导出为 CSV
    cout << "\n导出为 CSV..." << endl;
    string csv = kcm::exportCSV();
    ofstream csvFile("codes.csv");
    csvFile << csv;
    csvFile.close();
    cout << "已保存到 codes.csv" << endl;

    // 导出为 JSON
    cout << "\n导出为 JSON..." << endl;
    string json = kcm::exportJSON();
    ofstream jsonFile("codes.json");
    jsonFile << json;
    jsonFile.close();
    cout << "已保存到 codes.json" << endl;

    // 保存码池
    cout << "\n保存码池..." << endl;
    kcm::savePool("codes.kcm");
    cout << "已保存到 codes.kcm" << endl;

    // 统计信息
    cout << "\n统计信息:" << endl;
    auto stats = kcm::getPoolStats();
    for (const auto& pair : stats) {
        cout << "  " << pair.first << ": " << pair.second << endl;
    }

    // 查询示例
    cout << "\n查询示例:" << endl;
    auto prefixed = kcm::queryByPrefix("A");
    cout << "  以'A'开头: " << prefixed.size() << " 个" << endl;

    auto suffixed = kcm::queryBySuffix("0");
    cout << "  以'0'结尾: " << suffixed.size() << " 个" << endl;

    // 格式化示例
    cout << "\n格式化示例:" << endl;
    auto allCodes = kcm::getAllCodes();
    for (int i = 0; i < 5 && i < allCodes.size(); i++) {
        cout << "  " << kcm::formatCode(allCodes[i], "-", 4) << endl;
    }

    cout << "\n=== 完成 ===" << endl;
    return 0;
}
