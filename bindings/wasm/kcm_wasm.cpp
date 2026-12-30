#include <emscripten/emscripten.h>
#include "kcm.h"
#include <vector>
#include <string>
#include <cstring>

// Global buffer for returning strings
static std::string g_result_buffer;

extern "C" {

// Helper: copy string to buffer and return pointer
EMSCRIPTEN_KEEPALIVE
const char* kcm_get_result() {
    return g_result_buffer.c_str();
}

// Initialize KCM
EMSCRIPTEN_KEEPALIVE
int kcm_init(int length, int charset) {
    kcm::init();
    switch (charset) {
        case 0: kcm::setCharset("0123456789"); break;
        case 1: kcm::setCharset("ABCDEFGHIJKLMNOPQRSTUVWXYZ"); break;
        case 2: kcm::setCharset("0123456789ABCDEF"); break;
        case 3: kcm::setCharset("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"); break;
        default: kcm::setCharset("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"); break;
    }
    kcm::setLength(length);
    return 0;
}

// Generate single code
EMSCRIPTEN_KEEPALIVE
const char* kcm_generate() {
    g_result_buffer = kcm::generate();
    return g_result_buffer.c_str();
}

// Generate batch (returns count, use kcm_get_result to get JSON)
EMSCRIPTEN_KEEPALIVE
int kcm_generate_batch(int count) {
    std::vector<std::string> codes = kcm::generateBatch(count);

    // Build JSON array
    g_result_buffer = "[";
    for (size_t i = 0; i < codes.size(); i++) {
        if (i > 0) g_result_buffer += ",";
        g_result_buffer += "\"" + codes[i] + "\"";
    }
    g_result_buffer += "]";

    return codes.size();
}

// Generate with format
EMSCRIPTEN_KEEPALIVE
const char* kcm_generate_with_format(const char* format) {
    g_result_buffer = kcm::generateWithFormat(format);
    return g_result_buffer.c_str();
}

// Generate with checksum
EMSCRIPTEN_KEEPALIVE
const char* kcm_generate_with_checksum(int algorithm) {
    kcm::setChecksumAlgorithm(static_cast<kcm::ChecksumAlgorithm>(algorithm));
    g_result_buffer = kcm::generateWithChecksum(8);
    return g_result_buffer.c_str();
}

// Format code
EMSCRIPTEN_KEEPALIVE
const char* kcm_format_code(const char* code, int group_size, const char* separator) {
    g_result_buffer = kcm::formatCode(code, separator, group_size);
    return g_result_buffer.c_str();
}

// Add affixes
EMSCRIPTEN_KEEPALIVE
const char* kcm_add_affixes(const char* code, const char* prefix, const char* suffix) {
    g_result_buffer = kcm::addAffixes(code, prefix, suffix);
    return g_result_buffer.c_str();
}

// Calculate Luhn check
EMSCRIPTEN_KEEPALIVE
const char* kcm_calculate_luhn_check(const char* code) {
    char result = kcm::calculateLuhnCheck(code);
    g_result_buffer = std::string(1, result);
    return g_result_buffer.c_str();
}

// Calculate CRC16 check
EMSCRIPTEN_KEEPALIVE
const char* kcm_calculate_crc16_check(const char* code) {
    char result = kcm::calculateCRC16Check(code);
    g_result_buffer = std::string(1, result);
    return g_result_buffer.c_str();
}

// Verify checksum
EMSCRIPTEN_KEEPALIVE
int kcm_verify_checksum(const char* code, int algorithm) {
    kcm::setChecksumAlgorithm(static_cast<kcm::ChecksumAlgorithm>(algorithm));
    return kcm::verifyChecksum(code) ? 1 : 0;
}

// Get pool size
EMSCRIPTEN_KEEPALIVE
int kcm_get_pool_size() {
    return kcm::getAllCodes().size();
}

// Get all codes as JSON
EMSCRIPTEN_KEEPALIVE
const char* kcm_get_all_codes() {
    std::vector<std::string> codes = kcm::getAllCodes();

    g_result_buffer = "[";
    for (size_t i = 0; i < codes.size(); i++) {
        if (i > 0) g_result_buffer += ",";
        g_result_buffer += "\"" + codes[i] + "\"";
    }
    g_result_buffer += "]";

    return g_result_buffer.c_str();
}

// Query by regex (returns count, use kcm_get_result to get JSON)
EMSCRIPTEN_KEEPALIVE
int kcm_query_by_regex(const char* pattern) {
    std::vector<std::string> results = kcm::queryByRegex(pattern);

    g_result_buffer = "[";
    for (size_t i = 0; i < results.size(); i++) {
        if (i > 0) g_result_buffer += ",";
        g_result_buffer += "\"" + results[i] + "\"";
    }
    g_result_buffer += "]";

    return results.size();
}

// Export as CSV
EMSCRIPTEN_KEEPALIVE
const char* kcm_export_csv() {
    g_result_buffer = kcm::exportCSV(",");
    return g_result_buffer.c_str();
}

// Export as JSON
EMSCRIPTEN_KEEPALIVE
const char* kcm_export_json() {
    g_result_buffer = kcm::exportJSON();
    return g_result_buffer.c_str();
}

// Clear pool
EMSCRIPTEN_KEEPALIVE
void kcm_clear_pool() {
    kcm::clearHistory();
}

// Set secure random
EMSCRIPTEN_KEEPALIVE
void kcm_set_secure_random(int secure) {
    kcm::setSecureRandom(secure != 0);
}

// Set exclude confusable
EMSCRIPTEN_KEEPALIVE
void kcm_set_exclude_confusable(int exclude) {
    kcm::setExcludeConfusable(exclude != 0);
}

} // extern "C"
