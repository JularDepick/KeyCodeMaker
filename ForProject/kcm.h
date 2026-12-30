/**
 * KCM - KeyCodeMaker 库
 * 用于生成一次性验证码（通行密钥、福利码、兑换码、邀请码等）
 *
 * 使用示例:
 *   kcm::init();
 *   kcm::setCharset("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");
 *   kcm::setLength(16);
 *   string code = kcm::generate();
 */

#ifndef KCM_H
#define KCM_H

#include <string>
#include <vector>
#include <map>
#include <functional>
#include <regex>

#ifdef __cplusplus
extern "C" {
#endif

namespace kcm {

// 默认字符集
const std::string DEFAULT_CHARSET = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// 预定义安全字符集（排除易混淆字符）
const std::string SAFE_CHARSET = "ABCDEFGHJKMNPQRSTUVWXYZ23456789";  // 排除 0/O, 1/I/L

// 状态码
enum Status {
    KCM_OK = 0,
    KCM_ERR_NOT_INIT,      // 未初始化
    KCM_ERR_INVALID_PARAM, // 参数无效
    KCM_ERR_CHARSET_EMPTY, // 字符集为空
    KCM_ERR_LENGTH_ZERO,   // 长度为0
    KCM_ERR_THREAD         // 线程错误
};

// 校验规则类型
enum ChecksumAlgorithm {
    CHECKSUM_LUHN = 0,      // Luhn 算法（默认）
    CHECKSUM_CRC16,         // CRC16
    CHECKSUM_SUM_MOD,       // 求和取模
    CHECKSUM_CUSTOM         // 自定义
};

// 自定义校验函数类型
// 参数: code(不含校验码), charset
// 返回: 校验字符
using ChecksumFunc = std::function<char(const std::string&, const std::string&)>;

// 自定义验证函数类型
// 参数: code(含校验码), charset
// 返回: 是否有效
using VerifyFunc = std::function<bool(const std::string&, const std::string&)>;

/**
 * 初始化库
 * @return 状态码
 */
Status init();

/**
 * 检查库是否已初始化且状态正常
 * @return true if OK
 */
bool isReady();

/**
 * 获取当前状态描述
 * @return 状态描述字符串
 */
std::string getStatusDesc();

/**
 * 设置字符集
 * @param charset 字符集字符串，如 "0123456789ABCDEF"
 * @return 状态码
 */
Status setCharset(const std::string& charset);

/**
 * 获取当前字符集
 * @return 字符集字符串
 */
std::string getCharset();

/**
 * 设置验证码长度
 * @param len 长度（必须>0）
 * @return 状态码
 */
Status setLength(unsigned int len);

/**
 * 获取当前验证码长度
 * @return 长度
 */
unsigned int getLength();

/**
 * 设置是否使用密码学安全随机数
 * @param secure true=使用系统熵源，false=使用普通随机数
 */
void setSecureRandom(bool secure);

/**
 * 获取当前是否使用密码学安全随机数
 * @return true if using secure random
 */
bool isSecureRandom();

/**
 * 设置是否排除易混淆字符
 * @param exclude true=排除 0/O/1/I/L
 * @return 状态码（可能需要重新设置字符集）
 */
Status setExcludeConfusable(bool exclude);

/**
 * 生成单个验证码
 * @return 验证码字符串，失败返回空串
 */
std::string generate();

/**
 * 批量生成验证码
 * @param count 数量
 * @return 验证码列表，失败返回空列表
 */
std::vector<std::string> generateBatch(unsigned int count);

/**
 * 批量生成验证码（多线程版本）
 * @param count 数量
 * @param threadCount 线程数量（0=自动检测）
 * @return 验证码列表，失败返回空列表
 */
std::vector<std::string> generateBatchParallel(unsigned int count, unsigned int threadCount = 0);

/**
 * 格式化验证码（添加分隔符）
 * @param code 原始验证码
 * @param separator 分隔符
 * @param groupSize 每组字符数
 * @return 格式化后的验证码
 * @example formatCode("ABCDEFGH", "-", 4) -> "ABCD-EFGH"
 */
std::string formatCode(const std::string& code, const std::string& separator = "-", unsigned int groupSize = 4);

/**
 * 使用格式模板生成验证码
 * @param format 模板字符串，X=随机字符，其他字符原样保留
 * @return 验证码字符串
 * @example generateWithFormat("XXXX-XXXX-XXXX") -> "A3B7-K9P2-M5N8"
 */
std::string generateWithFormat(const std::string& format);

/**
 * 添加前缀和后缀
 * @param code 原始验证码
 * @param prefix 前缀
 * @param suffix 后缀
 * @return 带前后缀的验证码
 */
std::string addAffixes(const std::string& code, const std::string& prefix = "", const std::string& suffix = "");

/**
 * 计算Luhn校验码
 * @param code 原始验证码
 * @param charset 字符集（用于确定字符值）
 * @return 校验字符
 */
char calculateLuhnCheck(const std::string& code, const std::string& charset = DEFAULT_CHARSET);

/**
 * 计算CRC16校验码
 * @param code 原始验证码
 * @param charset 字符集
 * @return 校验字符
 */
char calculateCRC16Check(const std::string& code, const std::string& charset = DEFAULT_CHARSET);

/**
 * 计算求和取模校验码
 * @param code 原始验证码
 * @param charset 字符集
 * @return 校验字符
 */
char calculateSumModCheck(const std::string& code, const std::string& charset = DEFAULT_CHARSET);

/**
 * 设置校验算法
 * @param algorithm 校验算法类型
 * @return 状态码
 */
Status setChecksumAlgorithm(ChecksumAlgorithm algorithm);

/**
 * 设置自定义校验函数
 * @param calcFunc 计算校验码函数
 * @param verifyFunc 验证校验码函数
 * @return 状态码
 */
Status setCustomChecksum(ChecksumFunc calcFunc, VerifyFunc verifyFunc);

/**
 * 获取当前校验算法
 * @return 校验算法类型
 */
ChecksumAlgorithm getChecksumAlgorithm();

/**
 * 生成带校验码的验证码
 * @param length 数据部分长度（不含校验码）
 * @return 带校验码的验证码
 */
std::string generateWithChecksum(unsigned int length);

/**
 * 验证校验码
 * @param code 带校验码的验证码
 * @param charset 字符集
 * @return true if checksum valid
 */
bool verifyChecksum(const std::string& code, const std::string& charset = DEFAULT_CHARSET);

/**
 * 验证Luhn校验码（兼容旧版本）
 * @param code 带校验码的验证码
 * @param charset 字符集
 * @return true if checksum valid
 */
bool verifyLuhnChecksum(const std::string& code, const std::string& charset = DEFAULT_CHARSET);

/**
 * 验证验证码格式
 * @param code 验证码
 * @param expectedLength 期望长度（0表示不检查长度）
 * @return true if valid format
 */
bool verifyFormat(const std::string& code, unsigned int expectedLength = 0);

/**
 * 校验验证码是否在已生成的集合中
 * @param code 验证码
 * @return true if exists
 */
bool verifyExists(const std::string& code);

/**
 * 清空已生成的验证码记录
 */
void clearHistory();

/**
 * 获取已生成的验证码数量
 * @return 数量
 */
unsigned int getHistoryCount();

// ========== 码池管理 ==========

/**
 * 保存码池到文件
 * @param filename 文件名
 * @return 状态码
 */
Status savePool(const std::string& filename);

/**
 * 从文件加载码池
 * @param filename 文件名
 * @return 状态码
 */
Status loadPool(const std::string& filename);

/**
 * 保存码池到文件（加密）
 * @param filename 文件名
 * @param password 加密密码
 * @return 状态码
 */
Status savePoolEncrypted(const std::string& filename, const std::string& password);

/**
 * 从文件加载码池（解密）
 * @param filename 文件名
 * @param password 解密密码
 * @return 状态码
 */
Status loadPoolEncrypted(const std::string& filename, const std::string& password);

/**
 * 获取所有已生成的验证码
 * @return 验证码列表
 */
std::vector<std::string> getAllCodes();

/**
 * 按前缀查询验证码
 * @param prefix 前缀
 * @return 匹配的验证码列表
 */
std::vector<std::string> queryByPrefix(const std::string& prefix);

/**
 * 按后缀查询验证码
 * @param suffix 后缀
 * @return 匹配的验证码列表
 */
std::vector<std::string> queryBySuffix(const std::string& suffix);

/**
 * 获取码池统计信息
 * @return 统计信息map（包含count, charset, length等）
 */
std::map<std::string, std::string> getPoolStats();

/**
 * 导出为CSV格式
 * @param separator 分隔符
 * @return CSV字符串
 */
std::string exportCSV(const std::string& separator = ",");

/**
 * 导出为JSON格式
 * @return JSON字符串
 */
std::string exportJSON();

// ========== 批量导入 ==========

/**
 * 从CSV文件导入
 * @param filename 文件名
 * @param separator 分隔符
 * @param hasHeader 是否有表头
 * @return 导入的数量
 */
unsigned int importFromCSV(const std::string& filename, const std::string& separator = ",", bool hasHeader = true);

/**
 * 从JSON文件导入
 * @param filename 文件名
 * @return 导入的数量
 */
unsigned int importFromJSON(const std::string& filename);

/**
 * 从文本文件导入（每行一个码）
 * @param filename 文件名
 * @return 导入的数量
 */
unsigned int importFromText(const std::string& filename);

// ========== 高级查询 ==========

/**
 * 正则表达式查询
 * @param pattern 正则表达式
 * @return 匹配的验证码列表
 */
std::vector<std::string> queryByRegex(const std::string& pattern);

/**
 * 模糊匹配查询
 * @param pattern 匹配模式（*匹配任意字符，?匹配单个字符）
 * @return 匹配的验证码列表
 */
std::vector<std::string> queryByWildcard(const std::string& pattern);

/**
 * 组合查询
 * @param prefix 前缀（空表示不检查）
 * @param suffix 后缀（空表示不检查）
 * @param minLength 最小长度（0表示不检查）
 * @param maxLength 最大长度（0表示不检查）
 * @return 匹配的验证码列表
 */
std::vector<std::string> queryAdvanced(const std::string& prefix = "",
                                       const std::string& suffix = "",
                                       unsigned int minLength = 0,
                                       unsigned int maxLength = 0);

// ========== 码池合并 ==========

/**
 * 合并另一个码池文件到当前码池
 * @param filename 码池文件路径
 * @return 合并的码数量（不包含重复）
 */
unsigned int mergePool(const std::string& filename);

/**
 * 合并另一个码池文件到当前码池（加密版本）
 * @param filename 码池文件路径
 * @param password 解密密码
 * @return 合并的码数量（不包含重复）
 */
unsigned int mergePoolEncrypted(const std::string& filename, const std::string& password);

/**
 * 去除码池中的重复码
 * @return 移除的重复码数量
 */
unsigned int deduplicatePool();

/**
 * 获取码池中的重复码数量
 * @return 重复码数量
 */
unsigned int getDuplicateCount();

/**
 * 获取码池中的重复码列表
 * @return 重复码列表
 */
std::vector<std::string> getDuplicateCodes();

/**
 * 码池版本管理 - 保存当前码池快照
 * @param snapshotName 快照名称
 * @return 状态码
 */
Status saveSnapshot(const std::string& snapshotName);

/**
 * 码池版本管理 - 加载快照
 * @param snapshotName 快照名称
 * @return 状态码
 */
Status loadSnapshot(const std::string& snapshotName);

/**
 * 码池版本管理 - 获取所有快照列表
 * @return 快照名称列表
 */
std::vector<std::string> listSnapshots();

/**
 * 码池版本管理 - 删除快照
 * @param snapshotName 快照名称
 * @return 状态码
 */
Status deleteSnapshot(const std::string& snapshotName);

} // namespace kcm

#ifdef __cplusplus
}
#endif

#endif // KCM_H
