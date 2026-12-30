using System;
using System.Runtime.InteropServices;

namespace KeyCodeMaker
{
    /// <summary>
    /// KeyCodeMaker .NET 绑定
    /// 使用 P/Invoke 调用 C 包装器
    /// </summary>
    public static class KCM
    {
        private const string LibraryName = "kcm";

        // 字符集常量
        public const string CHARSET_NUM = "0123456789";
        public const string CHARSET_ABC = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        public const string CHARSET_HEX = "0123456789ABCDEF";
        public const string CHARSET_ALL = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

        // 校验算法常量
        public const int CHECKSUM_LUHN = 0;
        public const int CHECKSUM_CRC16 = 1;
        public const int CHECKSUM_SUM_MOD = 2;
        public const int CHECKSUM_CUSTOM = 3;

        #region P/Invoke 声明

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern int kcm_init();

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern bool kcm_is_ready();

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern IntPtr kcm_get_status_desc();

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern int kcm_set_charset(IntPtr charset);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern IntPtr kcm_get_charset();

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern int kcm_set_length(uint len);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern uint kcm_get_length();

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern void kcm_set_secure_random(bool secure);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern bool kcm_is_secure_random();

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern int kcm_set_exclude_confusable(bool exclude);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern IntPtr kcm_generate();

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern IntPtr kcm_generate_with_format(IntPtr format);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern IntPtr kcm_generate_with_checksum(uint length);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern IntPtr kcm_format_code(IntPtr code, IntPtr separator, uint group_size);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern IntPtr kcm_add_affixes(IntPtr code, IntPtr prefix, IntPtr suffix);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern char kcm_calculate_luhn_check(IntPtr code, IntPtr charset);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern bool kcm_verify_luhn_checksum(IntPtr code, IntPtr charset);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern bool kcm_verify_checksum(IntPtr code, IntPtr charset);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern int kcm_set_checksum_algorithm(int algorithm);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern int kcm_get_checksum_algorithm();

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern bool kcm_verify_format(IntPtr code, uint expected_length);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern bool kcm_verify_exists(IntPtr code);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern void kcm_clear_history();

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern uint kcm_get_history_count();

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern int kcm_save_pool(IntPtr filename);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern int kcm_load_pool(IntPtr filename);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern int kcm_save_pool_encrypted(IntPtr filename, IntPtr password);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern int kcm_load_pool_encrypted(IntPtr filename, IntPtr password);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern IntPtr kcm_export_csv(IntPtr separator);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern IntPtr kcm_export_json();

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern uint kcm_import_from_csv(IntPtr filename, IntPtr separator, bool has_header);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern uint kcm_import_from_json(IntPtr filename);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern uint kcm_import_from_text(IntPtr filename);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern uint kcm_merge_pool(IntPtr filename);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern uint kcm_merge_pool_encrypted(IntPtr filename, IntPtr password);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern uint kcm_deduplicate_pool();

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern uint kcm_get_duplicate_count();

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern int kcm_save_snapshot(IntPtr snapshot_name);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern int kcm_load_snapshot(IntPtr snapshot_name);

        [DllImport(LibraryName, CallingConvention = CallingConvention.Cdecl)]
        private static extern int kcm_delete_snapshot(IntPtr snapshot_name);

        #endregion

        #region Helper Methods

        private static IntPtr StringToHGlobalAnsi(string str)
        {
            if (str == null) return IntPtr.Zero;
            return Marshal.StringToHGlobalAnsi(str);
        }

        private static string PtrToString(IntPtr ptr)
        {
            if (ptr == IntPtr.Zero) return null;
            return Marshal.PtrToStringAnsi(ptr);
        }

        #endregion

        #region Public API

        /// <summary>
        /// 初始化 KCM
        /// </summary>
        /// <returns>状态码 (0 = 成功)</returns>
        public static int Init()
        {
            return kcm_init();
        }

        /// <summary>
        /// 检查是否已初始化
        /// </summary>
        public static bool IsReady()
        {
            return kcm_is_ready();
        }

        /// <summary>
        /// 获取状态描述
        /// </summary>
        public static string GetStatusDesc()
        {
            return PtrToString(kcm_get_status_desc());
        }

        /// <summary>
        /// 设置字符集
        /// </summary>
        /// <param name="charset">字符集字符串</param>
        /// <returns>状态码</returns>
        public static int SetCharset(string charset)
        {
            IntPtr ptr = StringToHGlobalAnsi(charset);
            try
            {
                return kcm_set_charset(ptr);
            }
            finally
            {
                if (ptr != IntPtr.Zero) Marshal.FreeHGlobal(ptr);
            }
        }

        /// <summary>
        /// 获取当前字符集
        /// </summary>
        public static string GetCharset()
        {
            return PtrToString(kcm_get_charset());
        }

        /// <summary>
        /// 设置验证码长度
        /// </summary>
        /// <param name="length">长度</param>
        /// <returns>状态码</returns>
        public static int SetLength(uint length)
        {
            return kcm_set_length(length);
        }

        /// <summary>
        /// 获取当前长度
        /// </summary>
        public static uint GetLength()
        {
            return kcm_get_length();
        }

        /// <summary>
        /// 设置是否使用安全随机数
        /// </summary>
        public static void SetSecureRandom(bool secure)
        {
            kcm_set_secure_random(secure);
        }

        /// <summary>
        /// 获取是否使用安全随机数
        /// </summary>
        public static bool IsSecureRandom()
        {
            return kcm_is_secure_random();
        }

        /// <summary>
        /// 设置是否排除易混淆字符
        /// </summary>
        public static int SetExcludeConfusable(bool exclude)
        {
            return kcm_set_exclude_confusable(exclude);
        }

        /// <summary>
        /// 生成单个验证码
        /// </summary>
        public static string Generate()
        {
            return PtrToString(kcm_generate());
        }

        /// <summary>
        /// 使用格式模板生成验证码
        /// </summary>
        /// <param name="format">格式模板 (X=随机字符)</param>
        public static string GenerateWithFormat(string format)
        {
            IntPtr ptr = StringToHGlobalAnsi(format);
            try
            {
                return PtrToString(kcm_generate_with_format(ptr));
            }
            finally
            {
                if (ptr != IntPtr.Zero) Marshal.FreeHGlobal(ptr);
            }
        }

        /// <summary>
        /// 生成带校验码的验证码
        /// </summary>
        /// <param name="length">数据部分长度</param>
        public static string GenerateWithChecksum(uint length)
        {
            return PtrToString(kcm_generate_with_checksum(length));
        }

        /// <summary>
        /// 格式化验证码
        /// </summary>
        /// <param name="code">原始验证码</param>
        /// <param name="separator">分隔符</param>
        /// <param name="groupSize">每组字符数</param>
        public static string FormatCode(string code, string separator = "-", uint groupSize = 4)
        {
            IntPtr codePtr = StringToHGlobalAnsi(code);
            IntPtr sepPtr = StringToHGlobalAnsi(separator);
            try
            {
                return PtrToString(kcm_format_code(codePtr, sepPtr, groupSize));
            }
            finally
            {
                if (codePtr != IntPtr.Zero) Marshal.FreeHGlobal(codePtr);
                if (sepPtr != IntPtr.Zero) Marshal.FreeHGlobal(sepPtr);
            }
        }

        /// <summary>
        /// 添加前后缀
        /// </summary>
        public static string AddAffixes(string code, string prefix = "", string suffix = "")
        {
            IntPtr codePtr = StringToHGlobalAnsi(code);
            IntPtr prefixPtr = StringToHGlobalAnsi(prefix);
            IntPtr suffixPtr = StringToHGlobalAnsi(suffix);
            try
            {
                return PtrToString(kcm_add_affixes(codePtr, prefixPtr, suffixPtr));
            }
            finally
            {
                if (codePtr != IntPtr.Zero) Marshal.FreeHGlobal(codePtr);
                if (prefixPtr != IntPtr.Zero) Marshal.FreeHGlobal(prefixPtr);
                if (suffixPtr != IntPtr.Zero) Marshal.FreeHGlobal(suffixPtr);
            }
        }

        /// <summary>
        /// 计算 Luhn 校验位
        /// </summary>
        public static char CalculateLuhnCheck(string code, string charset = CHARSET_ALL)
        {
            IntPtr codePtr = StringToHGlobalAnsi(code);
            IntPtr charsetPtr = StringToHGlobalAnsi(charset);
            try
            {
                return kcm_calculate_luhn_check(codePtr, charsetPtr);
            }
            finally
            {
                if (codePtr != IntPtr.Zero) Marshal.FreeHGlobal(codePtr);
                if (charsetPtr != IntPtr.Zero) Marshal.FreeHGlobal(charsetPtr);
            }
        }

        /// <summary>
        /// 验证 Luhn 校验码
        /// </summary>
        public static bool VerifyLuhnChecksum(string code, string charset = CHARSET_ALL)
        {
            IntPtr codePtr = StringToHGlobalAnsi(code);
            IntPtr charsetPtr = StringToHGlobalAnsi(charset);
            try
            {
                return kcm_verify_luhn_checksum(codePtr, charsetPtr);
            }
            finally
            {
                if (codePtr != IntPtr.Zero) Marshal.FreeHGlobal(codePtr);
                if (charsetPtr != IntPtr.Zero) Marshal.FreeHGlobal(charsetPtr);
            }
        }

        /// <summary>
        /// 验证校验码
        /// </summary>
        public static bool VerifyChecksum(string code, string charset = CHARSET_ALL)
        {
            IntPtr codePtr = StringToHGlobalAnsi(code);
            IntPtr charsetPtr = StringToHGlobalAnsi(charset);
            try
            {
                return kcm_verify_checksum(codePtr, charsetPtr);
            }
            finally
            {
                if (codePtr != IntPtr.Zero) Marshal.FreeHGlobal(codePtr);
                if (charsetPtr != IntPtr.Zero) Marshal.FreeHGlobal(charsetPtr);
            }
        }

        /// <summary>
        /// 设置校验算法
        /// </summary>
        public static int SetChecksumAlgorithm(int algorithm)
        {
            return kcm_set_checksum_algorithm(algorithm);
        }

        /// <summary>
        /// 获取当前校验算法
        /// </summary>
        public static int GetChecksumAlgorithm()
        {
            return kcm_get_checksum_algorithm();
        }

        /// <summary>
        /// 验证验证码格式
        /// </summary>
        public static bool VerifyFormat(string code, uint expectedLength = 0)
        {
            IntPtr ptr = StringToHGlobalAnsi(code);
            try
            {
                return kcm_verify_format(ptr, expectedLength);
            }
            finally
            {
                if (ptr != IntPtr.Zero) Marshal.FreeHGlobal(ptr);
            }
        }

        /// <summary>
        /// 检查验证码是否存在
        /// </summary>
        public static bool VerifyExists(string code)
        {
            IntPtr ptr = StringToHGlobalAnsi(code);
            try
            {
                return kcm_verify_exists(ptr);
            }
            finally
            {
                if (ptr != IntPtr.Zero) Marshal.FreeHGlobal(ptr);
            }
        }

        /// <summary>
        /// 清空历史记录
        /// </summary>
        public static void ClearHistory()
        {
            kcm_clear_history();
        }

        /// <summary>
        /// 获取历史记录数量
        /// </summary>
        public static uint GetHistoryCount()
        {
            return kcm_get_history_count();
        }

        /// <summary>
        /// 保存码池到文件
        /// </summary>
        public static int SavePool(string filename)
        {
            IntPtr ptr = StringToHGlobalAnsi(filename);
            try
            {
                return kcm_save_pool(ptr);
            }
            finally
            {
                if (ptr != IntPtr.Zero) Marshal.FreeHGlobal(ptr);
            }
        }

        /// <summary>
        /// 从文件加载码池
        /// </summary>
        public static int LoadPool(string filename)
        {
            IntPtr ptr = StringToHGlobalAnsi(filename);
            try
            {
                return kcm_load_pool(ptr);
            }
            finally
            {
                if (ptr != IntPtr.Zero) Marshal.FreeHGlobal(ptr);
            }
        }

        /// <summary>
        /// 加密保存码池
        /// </summary>
        public static int SavePoolEncrypted(string filename, string password)
        {
            IntPtr filePtr = StringToHGlobalAnsi(filename);
            IntPtr passPtr = StringToHGlobalAnsi(password);
            try
            {
                return kcm_save_pool_encrypted(filePtr, passPtr);
            }
            finally
            {
                if (filePtr != IntPtr.Zero) Marshal.FreeHGlobal(filePtr);
                if (passPtr != IntPtr.Zero) Marshal.FreeHGlobal(passPtr);
            }
        }

        /// <summary>
        /// 加密加载码池
        /// </summary>
        public static int LoadPoolEncrypted(string filename, string password)
        {
            IntPtr filePtr = StringToHGlobalAnsi(filename);
            IntPtr passPtr = StringToHGlobalAnsi(password);
            try
            {
                return kcm_load_pool_encrypted(filePtr, passPtr);
            }
            finally
            {
                if (filePtr != IntPtr.Zero) Marshal.FreeHGlobal(filePtr);
                if (passPtr != IntPtr.Zero) Marshal.FreeHGlobal(passPtr);
            }
        }

        /// <summary>
        /// 导出为 CSV
        /// </summary>
        public static string ExportCSV(string separator = ",")
        {
            IntPtr ptr = StringToHGlobalAnsi(separator);
            try
            {
                return PtrToString(kcm_export_csv(ptr));
            }
            finally
            {
                if (ptr != IntPtr.Zero) Marshal.FreeHGlobal(ptr);
            }
        }

        /// <summary>
        /// 导出为 JSON
        /// </summary>
        public static string ExportJSON()
        {
            return PtrToString(kcm_export_json());
        }

        /// <summary>
        /// 从 CSV 导入
        /// </summary>
        public static uint ImportFromCSV(string filename, string separator = ",", bool hasHeader = true)
        {
            IntPtr filePtr = StringToHGlobalAnsi(filename);
            IntPtr sepPtr = StringToHGlobalAnsi(separator);
            try
            {
                return kcm_import_from_csv(filePtr, sepPtr, hasHeader);
            }
            finally
            {
                if (filePtr != IntPtr.Zero) Marshal.FreeHGlobal(filePtr);
                if (sepPtr != IntPtr.Zero) Marshal.FreeHGlobal(sepPtr);
            }
        }

        /// <summary>
        /// 从 JSON 导入
        /// </summary>
        public static uint ImportFromJSON(string filename)
        {
            IntPtr ptr = StringToHGlobalAnsi(filename);
            try
            {
                return kcm_import_from_json(ptr);
            }
            finally
            {
                if (ptr != IntPtr.Zero) Marshal.FreeHGlobal(ptr);
            }
        }

        /// <summary>
        /// 从文本导入
        /// </summary>
        public static uint ImportFromText(string filename)
        {
            IntPtr ptr = StringToHGlobalAnsi(filename);
            try
            {
                return kcm_import_from_text(ptr);
            }
            finally
            {
                if (ptr != IntPtr.Zero) Marshal.FreeHGlobal(ptr);
            }
        }

        /// <summary>
        /// 合并码池
        /// </summary>
        public static uint MergePool(string filename)
        {
            IntPtr ptr = StringToHGlobalAnsi(filename);
            try
            {
                return kcm_merge_pool(ptr);
            }
            finally
            {
                if (ptr != IntPtr.Zero) Marshal.FreeHGlobal(ptr);
            }
        }

        /// <summary>
        /// 合并加密码池
        /// </summary>
        public static uint MergePoolEncrypted(string filename, string password)
        {
            IntPtr filePtr = StringToHGlobalAnsi(filename);
            IntPtr passPtr = StringToHGlobalAnsi(password);
            try
            {
                return kcm_merge_pool_encrypted(filePtr, passPtr);
            }
            finally
            {
                if (filePtr != IntPtr.Zero) Marshal.FreeHGlobal(filePtr);
                if (passPtr != IntPtr.Zero) Marshal.FreeHGlobal(passPtr);
            }
        }

        /// <summary>
        /// 去重
        /// </summary>
        public static uint DeduplicatePool()
        {
            return kcm_deduplicate_pool();
        }

        /// <summary>
        /// 获取重复码数量
        /// </summary>
        public static uint GetDuplicateCount()
        {
            return kcm_get_duplicate_count();
        }

        /// <summary>
        /// 保存快照
        /// </summary>
        public static int SaveSnapshot(string snapshotName)
        {
            IntPtr ptr = StringToHGlobalAnsi(snapshotName);
            try
            {
                return kcm_save_snapshot(ptr);
            }
            finally
            {
                if (ptr != IntPtr.Zero) Marshal.FreeHGlobal(ptr);
            }
        }

        /// <summary>
        /// 加载快照
        /// </summary>
        public static int LoadSnapshot(string snapshotName)
        {
            IntPtr ptr = StringToHGlobalAnsi(snapshotName);
            try
            {
                return kcm_load_snapshot(ptr);
            }
            finally
            {
                if (ptr != IntPtr.Zero) Marshal.FreeHGlobal(ptr);
            }
        }

        /// <summary>
        /// 删除快照
        /// </summary>
        public static int DeleteSnapshot(string snapshotName)
        {
            IntPtr ptr = StringToHGlobalAnsi(snapshotName);
            try
            {
                return kcm_delete_snapshot(ptr);
            }
            finally
            {
                if (ptr != IntPtr.Zero) Marshal.FreeHGlobal(ptr);
            }
        }

        #endregion
    }
}
