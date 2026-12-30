/**
 * 优惠券系统示例
 * 展示如何使用 KCM 库构建优惠券生成系统
 *
 * 编译: g++ -std=c++11 -o coupon_system coupon_system.cpp ../ForProject/kcm.cpp -I../ForProject
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ctime>
#include "../ForProject/kcm.h"

using namespace std;

// 优惠券配置
struct CouponConfig {
    string prefix;          // 前缀，如 "SALE"
    int length;             // 长度
    int count;              // 数量
    string charset;         // 字符集
    bool secure;            // 是否安全随机
    bool excludeConfusable; // 排除易混淆字符
    double discount;        // 折扣
    string expiry;          // 过期日期
};

// 生成优惠券
vector<string> generateCoupons(const CouponConfig& config) {
    kcm::init();
    kcm::setCharset(config.charset);
    kcm::setLength(config.length);
    kcm::setSecureRandom(config.secure);

    if (config.excludeConfusable) {
        kcm::setExcludeConfusable(true);
    }

    auto codes = kcm::generateBatch(config.count);

    // 添加前缀
    vector<string> coupons;
    for (auto& code : codes) {
        string coupon = config.prefix + "-" + code;
        coupons.push_back(coupon);
    }

    return coupons;
}

// 保存优惠券到文件
void saveCoupons(const vector<string>& coupons, const string& filename,
                 const CouponConfig& config) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "无法打开文件: " << filename << endl;
        return;
    }

    // 写入头部
    file << "# 优惠券列表" << endl;
    file << "# 生成时间: " << time(nullptr) << endl;
    file << "# 折扣: " << config.discount << endl;
    file << "# 过期时间: " << config.expiry << endl;
    file << "# 数量: " << coupons.size() << endl;
    file << "---" << endl;

    // 写入优惠券
    for (const auto& coupon : coupons) {
        file << coupon << endl;
    }

    file.close();
    cout << "已保存 " << coupons.size() << " 个优惠券到 " << filename << endl;
}

// 验证优惠券
bool validateCoupon(const vector<string>& validCoupons, const string& coupon) {
    for (const auto& valid : validCoupons) {
        if (valid == coupon) {
            return true;
        }
    }
    return false;
}

int main() {
    cout << "=== 优惠券系统示例 ===" << endl;

    // 配置
    CouponConfig config;
    config.prefix = "SALE";
    config.length = 8;
    config.count = 100;
    config.charset = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789"; // 排除易混淆字符
    config.secure = true;
    config.excludeConfusable = true;
    config.discount = 0.8;
    config.expiry = "2026-12-31";

    cout << "\n配置:" << endl;
    cout << "  前缀: " << config.prefix << endl;
    cout << "  长度: " << config.length << endl;
    cout << "  数量: " << config.count << endl;
    cout << "  折扣: " << config.discount << endl;
    cout << "  过期: " << config.expiry << endl;

    // 生成优惠券
    cout << "\n生成优惠券..." << endl;
    auto coupons = generateCoupons(config);
    cout << "生成完成: " << coupons.size() << " 个" << endl;

    // 显示前5个
    cout << "\n前5个优惠券:" << endl;
    for (int i = 0; i < 5 && i < coupons.size(); i++) {
        cout << "  " << coupons[i] << endl;
    }

    // 保存到文件
    saveCoupons(coupons, "coupons.txt", config);

    // 验证示例
    cout << "\n验证示例:" << endl;
    string testCoupon = coupons[0];
    cout << "  测试: " << testCoupon << endl;
    cout << "  结果: " << (validateCoupon(coupons, testCoupon) ? "有效" : "无效") << endl;

    string fakeCoupon = "SALE-FAKE123";
    cout << "  测试: " << fakeCoupon << endl;
    cout << "  结果: " << (validateCoupon(coupons, fakeCoupon) ? "有效" : "无效") << endl;

    cout << "\n=== 完成 ===" << endl;
    return 0;
}
