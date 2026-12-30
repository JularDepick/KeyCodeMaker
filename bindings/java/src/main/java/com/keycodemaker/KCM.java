package com.keycodemaker;

/**
 * KeyCodeMaker - 高性能批量码生成库
 */
public class KCM {
    static {
        System.loadLibrary("kcm_jni");
    }

    // 字符集常量
    public static final int CHARSET_NUM = 0;
    public static final int CHARSET_ABC = 1;
    public static final int CHARSET_HEX = 2;
    public static final int CHARSET_ALL = 3;

    // 校验算法常量
    public static final int CHECKSUM_LUHN = 0;
    public static final int CHECKSUM_CRC16 = 1;
    public static final int CHECKSUM_SUM_MOD = 2;
    public static final int CHECKSUM_CUSTOM = 3;

    // 原生方法
    private static native int nativeInit(int length, int charset);
    private static native String nativeGenerate();
    private static native String[] nativeGenerateBatch(int count);
    private static native String[] nativeGenerateBatchParallel(int count, int threads);
    private static native String nativeGenerateWithFormat(String format);
    private static native String nativeGenerateWithChecksum(int algorithm);
    private static native String nativeFormatCode(String code, int groupSize, String separator);
    private static native String nativeAddAffixes(String code, String prefix, String suffix);
    private static native String nativeCalculateLuhnCheck(String code);
    private static native String nativeCalculateCRC16Check(String code);
    private static native String nativeCalculateSumModCheck(String code, int mod);
    private static native boolean nativeVerifyChecksum(String code, int algorithm);
    private static native int nativeSavePool(String path);
    private static native int nativeLoadPool(String path);
    private static native int nativeSavePoolEncrypted(String path, String key);
    private static native int nativeLoadPoolEncrypted(String path, String key);
    private static native int nativeImportFromCSV(String path);
    private static native int nativeImportFromJSON(String path);
    private static native int nativeImportFromText(String path);
    private static native String[] nativeQueryByRegex(String pattern);
    private static native String[] nativeQueryByWildcard(String pattern);
    private static native int nativeGetPoolSize();
    private static native String nativeExportCSV(String path);
    private static native String nativeExportJSON(String path);
    private static native String[] nativeGetAllCodes();
    private static native void nativeClearPool();
    private static native void nativeSetSecureRandom(boolean secure);
    private static native void nativeSetExcludeConfusable(boolean exclude);

    /**
     * 初始化 KCM
     * @param length 码长度
     * @param charset 字符集类型
     * @return 0 成功，负数失败
     */
    public static int init(int length, int charset) {
        return nativeInit(length, charset);
    }

    /**
     * 生成单个码
     * @return 生成的码
     */
    public static String generate() {
        return nativeGenerate();
    }

    /**
     * 批量生成
     * @param count 数量
     * @return 码数组
     */
    public static String[] generateBatch(int count) {
        return nativeGenerateBatch(count);
    }

    /**
     * 并行批量生成
     * @param count 数量
     * @param threads 线程数
     * @return 码数组
     */
    public static String[] generateBatchParallel(int count, int threads) {
        return nativeGenerateBatchParallel(count, threads);
    }

    /**
     * 使用格式模板生成
     * @param format 格式模板（如 XXXX-XXXX-XXXX）
     * @return 生成的码
     */
    public static String generateWithFormat(String format) {
        return nativeGenerateWithFormat(format);
    }

    /**
     * 生成带校验和的码
     * @param algorithm 校验算法
     * @return 生成的码（含校验位）
     */
    public static String generateWithChecksum(int algorithm) {
        return nativeGenerateWithChecksum(algorithm);
    }

    /**
     * 格式化码
     * @param code 原始码
     * @param groupSize 分组大小
     * @param separator 分隔符
     * @return 格式化后的码
     */
    public static String formatCode(String code, int groupSize, String separator) {
        return nativeFormatCode(code, groupSize, separator);
    }

    /**
     * 添加前后缀
     * @param code 原始码
     * @param prefix 前缀
     * @param suffix 后缀
     * @return 添加前后缀后的码
     */
    public static String addAffixes(String code, String prefix, String suffix) {
        return nativeAddAffixes(code, prefix, suffix);
    }

    /**
     * 计算 Luhn 校验位
     * @param code 码
     * @return 校验位
     */
    public static String calculateLuhnCheck(String code) {
        return nativeCalculateLuhnCheck(code);
    }

    /**
     * 计算 CRC16 校验位
     * @param code 码
     * @return 校验位
     */
    public static String calculateCRC16Check(String code) {
        return nativeCalculateCRC16Check(code);
    }

    /**
     * 计算 SumMod 校验位
     * @param code 码
     * @param mod 模数
     * @return 校验位
     */
    public static String calculateSumModCheck(String code, int mod) {
        return nativeCalculateSumModCheck(code, mod);
    }

    /**
     * 验证校验和
     * @param code 码
     * @param algorithm 校验算法
     * @return 是否有效
     */
    public static boolean verifyChecksum(String code, int algorithm) {
        return nativeVerifyChecksum(code, algorithm);
    }

    /**
     * 保存码池
     * @param path 文件路径
     * @return 保存的码数量
     */
    public static int savePool(String path) {
        return nativeSavePool(path);
    }

    /**
     * 加载码池
     * @param path 文件路径
     * @return 加载的码数量
     */
    public static int loadPool(String path) {
        return nativeLoadPool(path);
    }

    /**
     * 加密保存码池
     * @param path 文件路径
     * @param key 加密密钥
     * @return 保存的码数量
     */
    public static int savePoolEncrypted(String path, String key) {
        return nativeSavePoolEncrypted(path, key);
    }

    /**
     * 加密加载码池
     * @param path 文件路径
     * @param key 解密密钥
     * @return 加载的码数量
     */
    public static int loadPoolEncrypted(String path, String key) {
        return nativeLoadPoolEncrypted(path, key);
    }

    /**
     * 从 CSV 导入
     * @param path 文件路径
     * @return 导入的码数量
     */
    public static int importFromCSV(String path) {
        return nativeImportFromCSV(path);
    }

    /**
     * 从 JSON 导入
     * @param path 文件路径
     * @return 导入的码数量
     */
    public static int importFromJSON(String path) {
        return nativeImportFromJSON(path);
    }

    /**
     * 从文本导入
     * @param path 文件路径
     * @return 导入的码数量
     */
    public static int importFromText(String path) {
        return nativeImportFromText(path);
    }

    /**
     * 正则查询
     * @param pattern 正则表达式
     * @return 匹配的码数组
     */
    public static String[] queryByRegex(String pattern) {
        return nativeQueryByRegex(pattern);
    }

    /**
     * 通配符查询
     * @param pattern 通配符模式
     * @return 匹配的码数组
     */
    public static String[] queryByWildcard(String pattern) {
        return nativeQueryByWildcard(pattern);
    }

    /**
     * 获取码池大小
     * @return 码池中的码数量
     */
    public static int getPoolSize() {
        return nativeGetPoolSize();
    }

    /**
     * 导出为 CSV
     * @param path 文件路径
     * @return 导出结果
     */
    public static String exportCSV(String path) {
        return nativeExportCSV(path);
    }

    /**
     * 导出为 JSON
     * @param path 文件路径
     * @return 导出结果
     */
    public static String exportJSON(String path) {
        return nativeExportJSON(path);
    }

    /**
     * 获取所有码
     * @return 码数组
     */
    public static String[] getAllCodes() {
        return nativeGetAllCodes();
    }

    /**
     * 清空码池
     */
    public static void clearPool() {
        nativeClearPool();
    }

    /**
     * 设置安全随机数生成器
     * @param secure 是否使用安全随机数
     */
    public static void setSecureRandom(boolean secure) {
        nativeSetSecureRandom(secure);
    }

    /**
     * 设置排除易混淆字符
     * @param exclude 是否排除
     */
    public static void setExcludeConfusable(boolean exclude) {
        nativeSetExcludeConfusable(exclude);
    }
}
