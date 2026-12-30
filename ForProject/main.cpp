/**
 * KCM 库使用示例
 * 编译: g++ -std=c++11 -o kcm_demo main.cpp kcm.cpp
 * 运行: ./kcm_demo
 */

#include <iostream>
#include "kcm.h"

using namespace std;

int main() {
    cout << "=== KCM Library Demo ===" << endl;

    // 初始化库
    kcm::init();
    cout << "Status: " << kcm::getStatusDesc() << endl;

    // 1. 基本生成
    cout << "\n--- 1. Basic Generation ---" << endl;
    kcm::setCharset("0123456789ABCDEF");
    kcm::setLength(8);
    cout << "Charset: " << kcm::getCharset() << endl;

    for (int i = 0; i < 5; i++) {
        cout << "Code: " << kcm::generate() << endl;
    }

    // 2. 批量生成
    cout << "\n--- 2. Batch Generate ---" << endl;
    kcm::clearHistory();
    kcm::setCharset("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    kcm::setLength(6);
    auto codes = kcm::generateBatch(5);
    for (const auto& c : codes) {
        cout << kcm::formatCode(c, "-", 3) << endl;
    }

    // 3. 码池统计
    cout << "\n--- 3. Pool Statistics ---" << endl;
    auto stats = kcm::getPoolStats();
    for (const auto& pair : stats) {
        cout << pair.first << ": " << pair.second << endl;
    }

    // 4. 查询功能
    cout << "\n--- 4. Query Functions ---" << endl;
    cout << "All codes: " << kcm::getAllCodes().size() << endl;

    // 5. 导出功能
    cout << "\n--- 5. Export Functions ---" << endl;
    cout << "CSV:\n" << kcm::exportCSV() << endl;
    cout << "JSON:\n" << kcm::exportJSON() << endl;

    // 6. 保存/加载
    cout << "\n--- 6. Save/Load ---" << endl;
    kcm::Status status = kcm::savePool("test_pool.kcm");
    cout << "Save status: " << (status == kcm::KCM_OK ? "OK" : "ERROR") << endl;

    // 清空后重新加载
    kcm::clearHistory();
    cout << "After clear: " << kcm::getHistoryCount() << endl;

    status = kcm::loadPool("test_pool.kcm");
    cout << "Load status: " << (status == kcm::KCM_OK ? "OK" : "ERROR") << endl;
    cout << "After load: " << kcm::getHistoryCount() << endl;

    return 0;
}
