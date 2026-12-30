/**
 * DHM - 独立版验证码生成器
 * 使用 KCM 库实现
 *
 * 命令行参数:
 *   -n <数量>         生成的验证码数量
 *   -l <长度>         每个验证码的长度
 *   -f                输出到文件(dhm-output-latest.txt)
 *   -all              字符集: [0-9A-Z] (默认)
 *   -num              字符集: [0-9]
 *   -abc              字符集: [A-Z]
 *   -hex              字符集: [0-9A-F] (十六进制)
 *   -safe             字符集: 排除易混淆字符
 *   -secure           使用密码学安全随机数
 *   -fmt <模板>       使用格式模板 (X=随机字符)
 *   -checksum         生成带校验码的验证码
 *   -prefix <前缀>    添加前缀
 *   -suffix <后缀>    添加后缀
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstring>
#include <chrono>

// 包含 KCM 库
#include "../ForProject/kcm.h"

using namespace std;

// 配置参数
struct Config {
    int count = 1;
    int length = 16;
    bool toFile = false;
    int mode = 0;  // 0=all, 1=num, 2=abc, 3=hex
    bool safe = false;
    bool secure = false;
    bool checksum = false;
    string format = "";
    string prefix = "";
    string suffix = "";
};

// 字符集定义
const string CHARSET_ALL = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const string CHARSET_NUM = "0123456789";
const string CHARSET_ABC = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const string CHARSET_HEX = "0123456789ABCDEF";
const string MODE_STR[] = {"-all", "-num", "-abc", "-hex"};

// 解析命令行参数
bool parseArgs(int argc, char* argv[], Config& config) {
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];

        if (arg == "-n") {
            if (i + 1 >= argc) {
                cerr << "ERROR: -n requires a number argument" << endl;
                return false;
            }
            try {
                config.count = stoi(argv[++i]);
                if (config.count <= 0) {
                    cerr << "ERROR: -n argument must be positive" << endl;
                    return false;
                }
            } catch (...) {
                cerr << "ERROR: Invalid number for -n: " << argv[i] << endl;
                return false;
            }
        }
        else if (arg == "-l") {
            if (i + 1 >= argc) {
                cerr << "ERROR: -l requires a number argument" << endl;
                return false;
            }
            try {
                config.length = stoi(argv[++i]);
                if (config.length <= 0) {
                    cerr << "ERROR: -l argument must be positive" << endl;
                    return false;
                }
            } catch (...) {
                cerr << "ERROR: Invalid number for -l: " << argv[i] << endl;
                return false;
            }
        }
        else if (arg == "-f") {
            config.toFile = true;
        }
        else if (arg == "-all") {
            config.mode = 0;
        }
        else if (arg == "-num") {
            config.mode = 1;
        }
        else if (arg == "-abc") {
            config.mode = 2;
        }
        else if (arg == "-hex") {
            config.mode = 3;
        }
        else if (arg == "-safe") {
            config.safe = true;
        }
        else if (arg == "-secure") {
            config.secure = true;
        }
        else if (arg == "-checksum") {
            config.checksum = true;
        }
        else if (arg == "-fmt") {
            if (i + 1 >= argc) {
                cerr << "ERROR: -fmt requires a format string" << endl;
                return false;
            }
            config.format = argv[++i];
        }
        else if (arg == "-prefix") {
            if (i + 1 >= argc) {
                cerr << "ERROR: -prefix requires a string" << endl;
                return false;
            }
            config.prefix = argv[++i];
        }
        else if (arg == "-suffix") {
            if (i + 1 >= argc) {
                cerr << "ERROR: -suffix requires a string" << endl;
                return false;
            }
            config.suffix = argv[++i];
        }
        else {
            cerr << "ERROR: Unknown option: " << arg << endl;
            return false;
        }
    }
    return true;
}

// 获取字符集
string getCharset(int mode, bool safe) {
    if (safe) {
        return kcm::SAFE_CHARSET;
    }
    switch (mode) {
        case 1: return CHARSET_NUM;
        case 2: return CHARSET_ABC;
        case 3: return CHARSET_HEX;
        default: return CHARSET_ALL;
    }
}

// 显示进度条
void showProgress(int current, int total) {
    int width = 40;
    float progress = (float)current / total;
    int filled = (int)(progress * width);

    cout << "\rRUNNING: [";
    for (int i = 0; i < width; i++) {
        cout << (i < filled ? '=' : '#');
    }
    cout << "] " << (int)(progress * 100) << "%" << flush;
}

int main(int argc, char* argv[]) {
    Config config;

    // 解析参数
    if (!parseArgs(argc, argv, config)) {
        return 1;
    }

    // 初始化 KCM 库
    kcm::init();
    kcm::setCharset(getCharset(config.mode, config.safe));
    kcm::setLength(config.length);
    kcm::setSecureRandom(config.secure);

    // 打开输出文件
    ofstream fout;
    if (config.toFile) {
        fout.open("dhm-output-latest.txt", ios::out);
        if (!fout.is_open()) {
            cerr << "ERROR: Cannot open output file" << endl;
            return 1;
        }
    }

    // 记录开始时间
    auto startTime = chrono::steady_clock::now();

    // 生成验证码
    for (int i = 0; i < config.count; i++) {
        string code;

        if (!config.format.empty()) {
            // 使用格式模板
            code = kcm::generateWithFormat(config.format);
        } else if (config.checksum) {
            // 生成带校验码
            code = kcm::generateWithChecksum(config.length);
        } else {
            // 普通生成
            code = kcm::generate();
        }

        // 添加前后缀
        if (!config.prefix.empty() || !config.suffix.empty()) {
            code = kcm::addAffixes(code, config.prefix, config.suffix);
        }

        // 输出
        if (config.toFile) {
            fout << code << endl;
            showProgress(i + 1, config.count);
        } else {
            cout << code << endl;
        }
    }

    // 完成
    if (config.toFile) {
        cout << endl;
    }

    auto endTime = chrono::steady_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(endTime - startTime);

    cout << "SUCCESS: -n " << config.count << " -l " << config.length
         << " " << MODE_STR[config.mode]
         << (config.safe ? " -safe" : "")
         << (config.secure ? " -secure" : "")
         << (config.checksum ? " -checksum" : "")
         << (!config.format.empty() ? " -fmt \"" + config.format + "\"" : "")
         << (!config.prefix.empty() ? " -prefix \"" + config.prefix + "\"" : "")
         << (!config.suffix.empty() ? " -suffix \"" + config.suffix + "\"" : "")
         << (config.toFile ? " -f" : "") << endl;
    cout << "LOG: COST TIME = " << duration.count() / 1000.0 << "s" << endl;

    return 0;
}
