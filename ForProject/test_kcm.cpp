/**
 * KCM 单元测试
 * 编译: g++ -std=c++11 -o test_kcm test_kcm.cpp kcm.cpp
 * 运行: ./test_kcm
 */

#include <iostream>
#include <fstream>
#include <cassert>
#include <string>
#include <vector>
#include <chrono>
#include "kcm.h"

using namespace std;

// 测试统计
static int passed = 0;
static int failed = 0;

// 测试宏
#define TEST(name) void test_##name()
#define RUN(name) do { \
    cout << "Testing " #name "... "; \
    try { \
        test_##name(); \
        cout << "PASS" << endl; \
        passed++; \
    } catch (...) { \
        cout << "FAIL" << endl; \
        failed++; \
    } \
} while(0)

#define ASSERT_EQ(a, b) assert((a) == (b))
#define ASSERT_NE(a, b) assert((a) != (b))
#define ASSERT_TRUE(a) assert(a)
#define ASSERT_FALSE(a) assert(!(a))
#define ASSERT_GT(a, b) assert((a) > (b))
#define ASSERT_GE(a, b) assert((a) >= (b))

// ========== 基础功能测试 ==========

TEST(init) {
    kcm::init();
    ASSERT_TRUE(kcm::isReady());
    ASSERT_EQ(kcm::getStatusDesc(), "OK");
}

TEST(charset) {
    kcm::init();
    kcm::setCharset("ABC");
    ASSERT_EQ(kcm::getCharset(), "ABC");

    // 空字符集应返回错误
    ASSERT_EQ(kcm::setCharset(""), kcm::KCM_ERR_CHARSET_EMPTY);
}

TEST(length) {
    kcm::init();
    kcm::setLength(8);
    ASSERT_EQ(kcm::getLength(), 8u);

    // 零长度应返回错误
    ASSERT_EQ(kcm::setLength(0), kcm::KCM_ERR_LENGTH_ZERO);
}

TEST(generate_basic) {
    kcm::init();
    kcm::setCharset("ABCD");
    kcm::setLength(10);

    string code = kcm::generate();
    ASSERT_EQ(code.size(), 10u);

    // 所有字符都应在字符集内
    for (char c : code) {
        ASSERT_TRUE(kcm::getCharset().find(c) != string::npos);
    }
}

TEST(generate_uniqueness) {
    kcm::init();
    kcm::setCharset("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    kcm::setLength(8);

    // 生成100个，应该都不重复
    vector<string> codes;
    for (int i = 0; i < 100; i++) {
        codes.push_back(kcm::generate());
    }

    // 检查是否有重复
    for (size_t i = 0; i < codes.size(); i++) {
        for (size_t j = i + 1; j < codes.size(); j++) {
            ASSERT_NE(codes[i], codes[j]);
        }
    }
}

TEST(batch_generate) {
    kcm::init();
    kcm::setCharset("0123456789");
    kcm::setLength(6);

    auto codes = kcm::generateBatch(10);
    ASSERT_EQ(codes.size(), 10u);

    // 检查长度
    for (const auto& code : codes) {
        ASSERT_EQ(code.size(), 6u);
    }
}

TEST(format_code) {
    ASSERT_EQ(kcm::formatCode("ABCDEFGH", "-", 4), "ABCD-EFGH");
    ASSERT_EQ(kcm::formatCode("123456", "-", 2), "12-34-56");
    ASSERT_EQ(kcm::formatCode("ABCD", "-", 4), "ABCD");
    ASSERT_EQ(kcm::formatCode("", "-", 4), "");
}

TEST(format_template) {
    kcm::init();
    kcm::setCharset("ABCD");

    string code = kcm::generateWithFormat("XX-XX");
    ASSERT_EQ(code.size(), 5u);
    ASSERT_EQ(code[2], '-');
    ASSERT_TRUE(kcm::getCharset().find(code[0]) != string::npos);
    ASSERT_TRUE(kcm::getCharset().find(code[1]) != string::npos);
    ASSERT_TRUE(kcm::getCharset().find(code[3]) != string::npos);
    ASSERT_TRUE(kcm::getCharset().find(code[4]) != string::npos);
}

TEST(affixes) {
    ASSERT_EQ(kcm::addAffixes("CODE", "PROMO-", ""), "PROMO-CODE");
    ASSERT_EQ(kcm::addAffixes("CODE", "", "!"), "CODE!");
    ASSERT_EQ(kcm::addAffixes("CODE", "[", "]"), "[CODE]");
}

TEST(luhn_checksum) {
    kcm::init();
    kcm::setCharset("0123456789");

    // 测试已知校验码
    char check = kcm::calculateLuhnCheck("7992739871", "0123456789");
    ASSERT_EQ(check, '3');

    // 生成带校验码的码
    string code = kcm::generateWithChecksum(10);
    ASSERT_EQ(code.size(), 10u);

    // 验证校验码
    ASSERT_TRUE(kcm::verifyLuhnChecksum(code, "0123456789"));

    // 篡改后应验证失败
    string tampered = code;
    tampered[0] = (tampered[0] == '0') ? '1' : '0';
    ASSERT_FALSE(kcm::verifyLuhnChecksum(tampered, "0123456789"));
}

TEST(verify_format) {
    kcm::init();
    kcm::setCharset("ABCDEF");

    ASSERT_TRUE(kcm::verifyFormat("ABCDEF"));
    ASSERT_TRUE(kcm::verifyFormat("ABC", 3));
    ASSERT_FALSE(kcm::verifyFormat("ABCG"));  // G不在字符集
    ASSERT_FALSE(kcm::verifyFormat("ABC", 4));  // 长度不匹配
    ASSERT_FALSE(kcm::verifyFormat(""));  // 空串
}

TEST(history) {
    kcm::init();
    kcm::setCharset("AB");
    kcm::setLength(2);

    kcm::clearHistory();
    ASSERT_EQ(kcm::getHistoryCount(), 0u);

    string code = kcm::generate();
    ASSERT_EQ(kcm::getHistoryCount(), 1u);
    ASSERT_TRUE(kcm::verifyExists(code));
    ASSERT_FALSE(kcm::verifyExists("XXXX"));

    kcm::clearHistory();
    ASSERT_EQ(kcm::getHistoryCount(), 0u);
}

TEST(secure_random) {
    kcm::init();
    kcm::setCharset("ABCDEF");
    kcm::setLength(20);

    kcm::setSecureRandom(true);
    ASSERT_TRUE(kcm::isSecureRandom());

    string code = kcm::generate();
    ASSERT_EQ(code.size(), 20u);

    kcm::setSecureRandom(false);
    ASSERT_FALSE(kcm::isSecureRandom());
}

TEST(confusable_chars) {
    kcm::init();
    kcm::setExcludeConfusable(true);

    string charset = kcm::getCharset();
    // 检查易混淆字符被排除
    ASSERT_TRUE(charset.find('0') == string::npos);
    ASSERT_TRUE(charset.find('O') == string::npos);
    ASSERT_TRUE(charset.find('1') == string::npos);
    ASSERT_TRUE(charset.find('I') == string::npos);
    ASSERT_TRUE(charset.find('L') == string::npos);

    // 生成的码不应包含这些字符
    string code = kcm::generate();
    for (char c : code) {
        ASSERT_TRUE(charset.find(c) != string::npos);
    }
}

// ========== 边界测试 ==========

TEST(min_length) {
    kcm::init();
    kcm::setCharset("A");
    kcm::setLength(1);

    string code = kcm::generate();
    ASSERT_EQ(code.size(), 1u);
    ASSERT_EQ(code, "A");
}

TEST(single_char_charset) {
    kcm::init();
    kcm::setCharset("X");
    kcm::setLength(5);

    string code = kcm::generate();
    ASSERT_EQ(code, "XXXXX");
}

TEST(large_batch) {
    kcm::init();
    kcm::setCharset("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    kcm::setLength(8);

    auto codes = kcm::generateBatch(1000);
    ASSERT_EQ(codes.size(), 1000u);

    // 检查所有码都不重复
    for (size_t i = 0; i < codes.size(); i++) {
        for (size_t j = i + 1; j < codes.size(); j++) {
            ASSERT_NE(codes[i], codes[j]);
        }
    }
}

TEST(checksum_edge_cases) {
    kcm::init();
    kcm::setCharset("0123456789");

    // 长度为2（最小有效长度）
    string code = kcm::generateWithChecksum(2);
    ASSERT_EQ(code.size(), 2u);
    ASSERT_TRUE(kcm::verifyLuhnChecksum(code, "0123456789"));

    // 长度为1（应失败，因为需要至少1位数据+1位校验码）
    string code1 = kcm::generateWithChecksum(1);
    ASSERT_EQ(code1, "");
}

TEST(format_edge_cases) {
    // groupSize为0
    ASSERT_EQ(kcm::formatCode("ABC", "-", 0), "ABC");

    // 空分隔符
    ASSERT_EQ(kcm::formatCode("ABCDEF", "", 3), "ABCDEF");

    // 单字符分隔符 - formatCode在每组后添加分隔符
    ASSERT_EQ(kcm::formatCode("ABCDEF", ".", 2), "AB.CD.EF");
}

// ========== 码池管理测试 ==========

TEST(pool_save_load) {
    kcm::init();
    kcm::setCharset("ABC");
    kcm::setLength(3);

    // 生成一些码
    kcm::generateBatch(5);
    ASSERT_EQ(kcm::getHistoryCount(), 5u);

    // 保存
    kcm::Status status = kcm::savePool("test_pool.kcm");
    ASSERT_EQ(status, kcm::KCM_OK);

    // 清空
    kcm::clearHistory();
    ASSERT_EQ(kcm::getHistoryCount(), 0u);

    // 加载
    status = kcm::loadPool("test_pool.kcm");
    ASSERT_EQ(status, kcm::KCM_OK);
    ASSERT_EQ(kcm::getHistoryCount(), 5u);
}

TEST(pool_query) {
    kcm::init();
    kcm::setCharset("AB");
    kcm::setLength(4);

    kcm::clearHistory();
    auto codes = kcm::generateBatch(20);

    // 查询所有
    auto all = kcm::getAllCodes();
    ASSERT_EQ(all.size(), codes.size());

    // 按前缀查询
    auto prefixed = kcm::queryByPrefix("A");
    ASSERT_GT(prefixed.size(), 0u);
    for (const auto& code : prefixed) {
        ASSERT_EQ(code[0], 'A');
    }
}

TEST(pool_stats) {
    kcm::init();
    kcm::setCharset("ABCDEF");
    kcm::setLength(8);

    auto stats = kcm::getPoolStats();
    ASSERT_EQ(stats["charset"], "ABCDEF");
    ASSERT_EQ(stats["charset_size"], "6");
    ASSERT_EQ(stats["length"], "8");
}

TEST(export_functions) {
    kcm::init();
    kcm::setCharset("AB");
    kcm::setLength(2);
    kcm::clearHistory();

    kcm::generateBatch(3);

    // CSV导出
    string csv = kcm::exportCSV();
    ASSERT_TRUE(csv.find("code") != string::npos);

    // JSON导出
    string json = kcm::exportJSON();
    ASSERT_TRUE(json.find("[") != string::npos);
    ASSERT_TRUE(json.find("]") != string::npos);
}

// ========== 压力测试 ==========

TEST(stress_generate) {
    kcm::init();
    kcm::setCharset("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");
    kcm::setLength(16);

    auto start = chrono::steady_clock::now();

    // 生成10000个码
    auto codes = kcm::generateBatch(10000);

    auto end = chrono::steady_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

    ASSERT_EQ(codes.size(), 10000u);
    cout << "(10000 codes in " << duration.count() << "ms) ";
}

TEST(stress_format) {
    kcm::init();
    kcm::setCharset("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    kcm::setLength(20);

    string code = kcm::generate();

    auto start = chrono::steady_clock::now();

    // 格式化10000次
    for (int i = 0; i < 10000; i++) {
        kcm::formatCode(code, "-", 4);
    }

    auto end = chrono::steady_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

    cout << "(10000 formats in " << duration.count() << "ms) ";
}

// ========== 新功能测试 ==========

TEST(checksum_algorithms) {
    kcm::init();
    kcm::setCharset("0123456789");
    kcm::setLength(10);

    // 测试Luhn算法
    kcm::setChecksumAlgorithm(kcm::CHECKSUM_LUHN);
    string code1 = kcm::generateWithChecksum(10);
    ASSERT_EQ(code1.size(), 10u);
    ASSERT_TRUE(kcm::verifyChecksum(code1, "0123456789"));

    // 测试CRC16算法
    kcm::setChecksumAlgorithm(kcm::CHECKSUM_CRC16);
    string code2 = kcm::generateWithChecksum(10);
    ASSERT_EQ(code2.size(), 10u);
    ASSERT_TRUE(kcm::verifyChecksum(code2, "0123456789"));

    // 测试求和取模算法
    kcm::setChecksumAlgorithm(kcm::CHECKSUM_SUM_MOD);
    string code3 = kcm::generateWithChecksum(10);
    ASSERT_EQ(code3.size(), 10u);
    ASSERT_TRUE(kcm::verifyChecksum(code3, "0123456789"));

    // 恢复默认
    kcm::setChecksumAlgorithm(kcm::CHECKSUM_LUHN);
}

TEST(parallel_generate) {
    kcm::init();
    kcm::setCharset("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    kcm::setLength(8);

    auto start = chrono::steady_clock::now();
    auto codes = kcm::generateBatchParallel(1000, 4);
    auto end = chrono::steady_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

    ASSERT_GT(codes.size(), 0u);
    cout << "(parallel 1000 codes in " << duration.count() << "ms, " << codes.size() << " unique) ";
}

TEST(encrypted_pool) {
    kcm::init();
    kcm::setCharset("AB");
    kcm::setLength(4);

    kcm::clearHistory();
    kcm::generateBatch(5);
    ASSERT_EQ(kcm::getHistoryCount(), 5u);

    // 保存加密
    kcm::Status status = kcm::savePoolEncrypted("test_encrypted.kcm", "password123");
    ASSERT_EQ(status, kcm::KCM_OK);

    // 清空
    kcm::clearHistory();
    ASSERT_EQ(kcm::getHistoryCount(), 0u);

    // 加载解密
    status = kcm::loadPoolEncrypted("test_encrypted.kcm", "password123");
    ASSERT_EQ(status, kcm::KCM_OK);
    ASSERT_EQ(kcm::getHistoryCount(), 5u);
}

TEST(import_export) {
    kcm::init();
    kcm::setCharset("AB");
    kcm::setLength(4);
    kcm::clearHistory();

    // 生成一些码
    auto codes = kcm::generateBatch(10);
    ASSERT_EQ(kcm::getHistoryCount(), 10u);

    // 导出到文本文件（只写码，不写头部）
    ofstream testFile("test_import.txt");
    for (const auto& code : codes) {
        testFile << code << endl;
    }
    testFile.close();

    // 清空
    kcm::clearHistory();
    ASSERT_EQ(kcm::getHistoryCount(), 0u);

    // 从文本文件导入
    unsigned int imported = kcm::importFromText("test_import.txt");
    ASSERT_EQ(imported, 10u);
    ASSERT_EQ(kcm::getHistoryCount(), 10u);
}

TEST(advanced_query) {
    kcm::init();
    kcm::setCharset("AB");
    kcm::setLength(4);
    kcm::clearHistory();

    kcm::generateBatch(20);

    // 按前缀查询
    auto prefixed = kcm::queryByPrefix("A");
    ASSERT_GT(prefixed.size(), 0u);

    // 按后缀查询
    auto suffixed = kcm::queryBySuffix("B");
    ASSERT_GT(suffixed.size(), 0u);

    // 通配符查询
    auto wildcard = kcm::queryByWildcard("A*");
    ASSERT_GT(wildcard.size(), 0u);

    // 高级查询
    auto advanced = kcm::queryAdvanced("A", "", 4, 4);
    ASSERT_GT(advanced.size(), 0u);
}

// ========== 主函数 ==========

int main() {
    cout << "=== KCM Unit Tests ===" << endl;

    // 基础功能测试
    cout << "\n--- Basic Tests ---" << endl;
    RUN(init);
    RUN(charset);
    RUN(length);
    RUN(generate_basic);
    RUN(generate_uniqueness);
    RUN(batch_generate);
    RUN(format_code);
    RUN(format_template);
    RUN(affixes);
    RUN(luhn_checksum);
    RUN(verify_format);
    RUN(history);
    RUN(secure_random);
    RUN(confusable_chars);

    // 边界测试
    cout << "\n--- Edge Case Tests ---" << endl;
    RUN(min_length);
    RUN(single_char_charset);
    RUN(large_batch);
    RUN(checksum_edge_cases);
    RUN(format_edge_cases);

    // 码池管理测试
    cout << "\n--- Pool Management Tests ---" << endl;
    RUN(pool_save_load);
    RUN(pool_query);
    RUN(pool_stats);
    RUN(export_functions);

    // 压力测试
    cout << "\n--- Stress Tests ---" << endl;
    RUN(stress_generate);
    RUN(stress_format);

    // 新功能测试
    cout << "\n--- New Feature Tests ---" << endl;
    RUN(checksum_algorithms);
    RUN(parallel_generate);
    RUN(encrypted_pool);
    RUN(import_export);
    RUN(advanced_query);

    cout << "\n=== Results ===" << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    cout << "Total:  " << passed + failed << endl;

    return failed > 0 ? 1 : 0;
}
