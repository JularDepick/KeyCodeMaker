/**
 * KeyCodeMaker WebAssembly JavaScript API
 */

const KCM = {
    // Character set constants
    CHARSET_NUM: 0,
    CHARSET_ABC: 1,
    CHARSET_HEX: 2,
    CHARSET_ALL: 3,

    // Checksum algorithm constants
    CHECKSUM_LUHN: 0,
    CHECKSUM_CRC16: 1,
    CHECKSUM_SUM_MOD: 2,
    CHECKSUM_CUSTOM: 3,

    /**
     * Initialize KCM
     * @param {number} length - Code length
     * @param {number} charset - Character set type
     * @returns {number} 0 on success
     */
    init(length, charset) {
        return Module._kcm_init(length, charset);
    },

    /**
     * Generate a single code
     * @returns {string} Generated code
     */
    generate() {
        const ptr = Module._kcm_generate();
        return Module.UTF8ToString(ptr);
    },

    /**
     * Generate batch of codes
     * @param {number} count - Number of codes to generate
     * @returns {string[]} Array of generated codes
     */
    generateBatch(count) {
        const resultCount = Module._kcm_generate_batch(count);
        const jsonPtr = Module._kcm_get_result();
        const json = Module.UTF8ToString(jsonPtr);
        return JSON.parse(json);
    },

    /**
     * Generate code with format template
     * @param {string} format - Format template (e.g., "XXXX-XXXX-XXXX")
     * @returns {string} Generated code
     */
    generateWithFormat(format) {
        const formatPtr = Module.allocateUTF8(format);
        const ptr = Module._kcm_generate_with_format(formatPtr);
        Module._free(formatPtr);
        return Module.UTF8ToString(ptr);
    },

    /**
     * Generate code with checksum
     * @param {number} algorithm - Checksum algorithm
     * @returns {string} Generated code with checksum
     */
    generateWithChecksum(algorithm) {
        const ptr = Module._kcm_generate_with_checksum(algorithm);
        return Module.UTF8ToString(ptr);
    },

    /**
     * Format code with grouping
     * @param {string} code - Input code
     * @param {number} groupSize - Group size
     * @param {string} separator - Separator string
     * @returns {string} Formatted code
     */
    formatCode(code, groupSize, separator) {
        const codePtr = Module.allocateUTF8(code);
        const sepPtr = Module.allocateUTF8(separator);
        const ptr = Module._kcm_format_code(codePtr, groupSize, sepPtr);
        Module._free(codePtr);
        Module._free(sepPtr);
        return Module.UTF8ToString(ptr);
    },

    /**
     * Add prefix and suffix to code
     * @param {string} code - Input code
     * @param {string} prefix - Prefix
     * @param {string} suffix - Suffix
     * @returns {string} Code with affixes
     */
    addAffixes(code, prefix, suffix) {
        const codePtr = Module.allocateUTF8(code);
        const prefixPtr = Module.allocateUTF8(prefix);
        const suffixPtr = Module.allocateUTF8(suffix);
        const ptr = Module._kcm_add_affixes(codePtr, prefixPtr, suffixPtr);
        Module._free(codePtr);
        Module._free(prefixPtr);
        Module._free(suffixPtr);
        return Module.UTF8ToString(ptr);
    },

    /**
     * Calculate Luhn check digit
     * @param {string} code - Input code
     * @returns {string} Check digit
     */
    calculateLuhnCheck(code) {
        const codePtr = Module.allocateUTF8(code);
        const ptr = Module._kcm_calculate_luhn_check(codePtr);
        Module._free(codePtr);
        return Module.UTF8ToString(ptr);
    },

    /**
     * Calculate CRC16 check digit
     * @param {string} code - Input code
     * @returns {string} Check digit
     */
    calculateCRC16Check(code) {
        const codePtr = Module.allocateUTF8(code);
        const ptr = Module._kcm_calculate_crc16_check(codePtr);
        Module._free(codePtr);
        return Module.UTF8ToString(ptr);
    },

    /**
     * Verify checksum
     * @param {string} code - Code to verify
     * @param {number} algorithm - Checksum algorithm
     * @returns {boolean} Whether checksum is valid
     */
    verifyChecksum(code, algorithm) {
        const codePtr = Module.allocateUTF8(code);
        const result = Module._kcm_verify_checksum(codePtr, algorithm);
        Module._free(codePtr);
        return result === 1;
    },

    /**
     * Get pool size
     * @returns {number} Number of codes in pool
     */
    getPoolSize() {
        return Module._kcm_get_pool_size();
    },

    /**
     * Get all codes from pool
     * @returns {string[]} Array of all codes
     */
    getAllCodes() {
        const ptr = Module._kcm_get_all_codes();
        const json = Module.UTF8ToString(ptr);
        return JSON.parse(json);
    },

    /**
     * Query codes by regex
     * @param {string} pattern - Regex pattern
     * @returns {string[]} Matching codes
     */
    queryByRegex(pattern) {
        const patternPtr = Module.allocateUTF8(pattern);
        Module._kcm_query_by_regex(patternPtr);
        const jsonPtr = Module._kcm_get_result();
        const json = Module.UTF8ToString(jsonPtr);
        Module._free(patternPtr);
        return JSON.parse(json);
    },

    /**
     * Export codes as CSV
     * @returns {string} CSV content
     */
    exportCSV() {
        const ptr = Module._kcm_export_csv();
        return Module.UTF8ToString(ptr);
    },

    /**
     * Export codes as JSON
     * @returns {string} JSON content
     */
    exportJSON() {
        const ptr = Module._kcm_export_json();
        return Module.UTF8ToString(ptr);
    },

    /**
     * Clear the code pool
     */
    clearPool() {
        Module._kcm_clear_pool();
    },

    /**
     * Set secure random mode
     * @param {boolean} secure - Use secure random
     */
    setSecureRandom(secure) {
        Module._kcm_set_secure_random(secure ? 1 : 0);
    },

    /**
     * Set exclude confusable characters
     * @param {boolean} exclude - Exclude confusable chars
     */
    setExcludeConfusable(exclude) {
        Module._kcm_set_exclude_confusable(exclude ? 1 : 0);
    }
};

// Export for different module systems
if (typeof module !== 'undefined' && module.exports) {
    module.exports = KCM;
}
if (typeof window !== 'undefined') {
    window.KCM = KCM;
}
