/**
 * KCM C 包装器
 * 提供 C 接口供 Python ctypes 调用
 */

#include "kcm.h"

// 导出函数声明
#ifdef _WIN32
#define KCM_EXPORT __declspec(dllexport)
#else
#define KCM_EXPORT
#endif

extern "C" {

KCM_EXPORT int kcm_init() {
    return static_cast<int>(kcm::init());
}

KCM_EXPORT bool kcm_is_ready() {
    return kcm::isReady();
}

KCM_EXPORT const char* kcm_get_status_desc() {
    static std::string desc;
    desc = kcm::getStatusDesc();
    return desc.c_str();
}

KCM_EXPORT int kcm_set_charset(const char* charset) {
    return static_cast<int>(kcm::setCharset(charset));
}

KCM_EXPORT const char* kcm_get_charset() {
    static std::string charset;
    charset = kcm::getCharset();
    return charset.c_str();
}

KCM_EXPORT int kcm_set_length(unsigned int len) {
    return static_cast<int>(kcm::setLength(len));
}

KCM_EXPORT unsigned int kcm_get_length() {
    return kcm::getLength();
}

KCM_EXPORT void kcm_set_secure_random(bool secure) {
    kcm::setSecureRandom(secure);
}

KCM_EXPORT bool kcm_is_secure_random() {
    return kcm::isSecureRandom();
}

KCM_EXPORT int kcm_set_exclude_confusable(bool exclude) {
    return static_cast<int>(kcm::setExcludeConfusable(exclude));
}

KCM_EXPORT const char* kcm_generate() {
    static std::string code;
    code = kcm::generate();
    return code.c_str();
}

KCM_EXPORT const char* kcm_generate_with_format(const char* format) {
    static std::string code;
    code = kcm::generateWithFormat(format);
    return code.c_str();
}

KCM_EXPORT const char* kcm_generate_with_checksum(unsigned int length) {
    static std::string code;
    code = kcm::generateWithChecksum(length);
    return code.c_str();
}

KCM_EXPORT const char* kcm_format_code(const char* code, const char* separator, unsigned int group_size) {
    static std::string result;
    result = kcm::formatCode(code, separator, group_size);
    return result.c_str();
}

KCM_EXPORT const char* kcm_add_affixes(const char* code, const char* prefix, const char* suffix) {
    static std::string result;
    result = kcm::addAffixes(code, prefix, suffix);
    return result.c_str();
}

KCM_EXPORT char kcm_calculate_luhn_check(const char* code, const char* charset) {
    return kcm::calculateLuhnCheck(code, charset);
}

KCM_EXPORT bool kcm_verify_luhn_checksum(const char* code, const char* charset) {
    return kcm::verifyLuhnChecksum(code, charset);
}

KCM_EXPORT bool kcm_verify_checksum(const char* code, const char* charset) {
    return kcm::verifyChecksum(code, charset);
}

KCM_EXPORT int kcm_set_checksum_algorithm(int algorithm) {
    return static_cast<int>(kcm::setChecksumAlgorithm(static_cast<kcm::ChecksumAlgorithm>(algorithm)));
}

KCM_EXPORT int kcm_get_checksum_algorithm() {
    return static_cast<int>(kcm::getChecksumAlgorithm());
}

KCM_EXPORT bool kcm_verify_format(const char* code, unsigned int expected_length) {
    return kcm::verifyFormat(code, expected_length);
}

KCM_EXPORT bool kcm_verify_exists(const char* code) {
    return kcm::verifyExists(code);
}

KCM_EXPORT void kcm_clear_history() {
    kcm::clearHistory();
}

KCM_EXPORT unsigned int kcm_get_history_count() {
    return kcm::getHistoryCount();
}

KCM_EXPORT int kcm_save_pool(const char* filename) {
    return static_cast<int>(kcm::savePool(filename));
}

KCM_EXPORT int kcm_load_pool(const char* filename) {
    return static_cast<int>(kcm::loadPool(filename));
}

KCM_EXPORT int kcm_save_pool_encrypted(const char* filename, const char* password) {
    return static_cast<int>(kcm::savePoolEncrypted(filename, password));
}

KCM_EXPORT int kcm_load_pool_encrypted(const char* filename, const char* password) {
    return static_cast<int>(kcm::loadPoolEncrypted(filename, password));
}

KCM_EXPORT const char* kcm_export_csv(const char* separator) {
    static std::string result;
    result = kcm::exportCSV(separator);
    return result.c_str();
}

KCM_EXPORT const char* kcm_export_json() {
    static std::string result;
    result = kcm::exportJSON();
    return result.c_str();
}

// ========== 批量导入 ==========

KCM_EXPORT unsigned int kcm_import_from_csv(const char* filename, const char* separator, bool has_header) {
    return kcm::importFromCSV(filename, separator, has_header);
}

KCM_EXPORT unsigned int kcm_import_from_json(const char* filename) {
    return kcm::importFromJSON(filename);
}

KCM_EXPORT unsigned int kcm_import_from_text(const char* filename) {
    return kcm::importFromText(filename);
}

// ========== 码池合并 ==========

KCM_EXPORT unsigned int kcm_merge_pool(const char* filename) {
    return kcm::mergePool(filename);
}

KCM_EXPORT unsigned int kcm_merge_pool_encrypted(const char* filename, const char* password) {
    return kcm::mergePoolEncrypted(filename, password);
}

KCM_EXPORT unsigned int kcm_deduplicate_pool() {
    return kcm::deduplicatePool();
}

KCM_EXPORT unsigned int kcm_get_duplicate_count() {
    return kcm::getDuplicateCount();
}

// ========== 码池版本管理 ==========

KCM_EXPORT int kcm_save_snapshot(const char* snapshot_name) {
    return static_cast<int>(kcm::saveSnapshot(snapshot_name));
}

KCM_EXPORT int kcm_load_snapshot(const char* snapshot_name) {
    return static_cast<int>(kcm::loadSnapshot(snapshot_name));
}

KCM_EXPORT int kcm_delete_snapshot(const char* snapshot_name) {
    return static_cast<int>(kcm::deleteSnapshot(snapshot_name));
}

} // extern "C"
