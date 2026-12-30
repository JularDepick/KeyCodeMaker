#include <jni.h>
#include "kcm.h"
#include <vector>
#include <string>

// Helper: convert jstring to std::string
static std::string jstringToString(JNIEnv* env, jstring jStr) {
    if (!jStr) return "";
    const char* chars = env->GetStringUTFChars(jStr, nullptr);
    std::string result(chars);
    env->ReleaseStringUTFChars(jStr, chars);
    return result;
}

// Helper: convert std::vector<std::string> to jobjectArray
static jobjectArray vectorToArray(JNIEnv* env, const std::vector<std::string>& vec) {
    jclass stringClass = env->FindClass("java/lang/String");
    jobjectArray array = env->NewObjectArray(vec.size(), stringClass, nullptr);
    for (size_t i = 0; i < vec.size(); i++) {
        jstring jStr = env->NewStringUTF(vec[i].c_str());
        env->SetObjectArrayElement(array, i, jStr);
        env->DeleteLocalRef(jStr);
    }
    return array;
}

// JNI implementations
extern "C" {

JNIEXPORT jint JNICALL Java_com_keycodemaker_KCM_nativeInit(
    JNIEnv* env, jclass cls, jint length, jint charset) {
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

JNIEXPORT jstring JNICALL Java_com_keycodemaker_KCM_nativeGenerate(
    JNIEnv* env, jclass cls) {
    std::string code = kcm::generate();
    return env->NewStringUTF(code.c_str());
}

JNIEXPORT jobjectArray JNICALL Java_com_keycodemaker_KCM_nativeGenerateBatch(
    JNIEnv* env, jclass cls, jint count) {
    std::vector<std::string> codes = kcm::generateBatch(count);
    return vectorToArray(env, codes);
}

JNIEXPORT jobjectArray JNICALL Java_com_keycodemaker_KCM_nativeGenerateBatchParallel(
    JNIEnv* env, jclass cls, jint count, jint threads) {
    std::vector<std::string> codes = kcm::generateBatchParallel(count, threads);
    return vectorToArray(env, codes);
}

JNIEXPORT jstring JNICALL Java_com_keycodemaker_KCM_nativeGenerateWithFormat(
    JNIEnv* env, jclass cls, jstring format) {
    std::string code = kcm::generateWithFormat(jstringToString(env, format));
    return env->NewStringUTF(code.c_str());
}

JNIEXPORT jstring JNICALL Java_com_keycodemaker_KCM_nativeGenerateWithChecksum(
    JNIEnv* env, jclass cls, jint algorithm) {
    kcm::setChecksumAlgorithm(static_cast<kcm::ChecksumAlgorithm>(algorithm));
    std::string code = kcm::generateWithChecksum(8);
    return env->NewStringUTF(code.c_str());
}

JNIEXPORT jstring JNICALL Java_com_keycodemaker_KCM_nativeFormatCode(
    JNIEnv* env, jclass cls, jstring code, jint groupSize, jstring separator) {
    std::string result = kcm::formatCode(
        jstringToString(env, code),
        jstringToString(env, separator),
        groupSize
    );
    return env->NewStringUTF(result.c_str());
}

JNIEXPORT jstring JNICALL Java_com_keycodemaker_KCM_nativeAddAffixes(
    JNIEnv* env, jclass cls, jstring code, jstring prefix, jstring suffix) {
    std::string result = kcm::addAffixes(
        jstringToString(env, code),
        jstringToString(env, prefix),
        jstringToString(env, suffix)
    );
    return env->NewStringUTF(result.c_str());
}

JNIEXPORT jstring JNICALL Java_com_keycodemaker_KCM_nativeCalculateLuhnCheck(
    JNIEnv* env, jclass cls, jstring code) {
    char result = kcm::calculateLuhnCheck(jstringToString(env, code));
    std::string str(1, result);
    return env->NewStringUTF(str.c_str());
}

JNIEXPORT jstring JNICALL Java_com_keycodemaker_KCM_nativeCalculateCRC16Check(
    JNIEnv* env, jclass cls, jstring code) {
    char result = kcm::calculateCRC16Check(jstringToString(env, code));
    std::string str(1, result);
    return env->NewStringUTF(str.c_str());
}

JNIEXPORT jstring JNICALL Java_com_keycodemaker_KCM_nativeCalculateSumModCheck(
    JNIEnv* env, jclass cls, jstring code, jint mod) {
    // Note: SumMod uses charset-based calculation, mod parameter not directly used in current API
    char result = kcm::calculateSumModCheck(jstringToString(env, code));
    std::string str(1, result);
    return env->NewStringUTF(str.c_str());
}

JNIEXPORT jboolean JNICALL Java_com_keycodemaker_KCM_nativeVerifyChecksum(
    JNIEnv* env, jclass cls, jstring code, jint algorithm) {
    kcm::setChecksumAlgorithm(static_cast<kcm::ChecksumAlgorithm>(algorithm));
    return kcm::verifyChecksum(jstringToString(env, code));
}

JNIEXPORT jint JNICALL Java_com_keycodemaker_KCM_nativeSavePool(
    JNIEnv* env, jclass cls, jstring path) {
    return kcm::savePool(jstringToString(env, path));
}

JNIEXPORT jint JNICALL Java_com_keycodemaker_KCM_nativeLoadPool(
    JNIEnv* env, jclass cls, jstring path) {
    return kcm::loadPool(jstringToString(env, path));
}

JNIEXPORT jint JNICALL Java_com_keycodemaker_KCM_nativeSavePoolEncrypted(
    JNIEnv* env, jclass cls, jstring path, jstring key) {
    return kcm::savePoolEncrypted(jstringToString(env, path), jstringToString(env, key));
}

JNIEXPORT jint JNICALL Java_com_keycodemaker_KCM_nativeLoadPoolEncrypted(
    JNIEnv* env, jclass cls, jstring path, jstring key) {
    return kcm::loadPoolEncrypted(jstringToString(env, path), jstringToString(env, key));
}

JNIEXPORT jint JNICALL Java_com_keycodemaker_KCM_nativeImportFromCSV(
    JNIEnv* env, jclass cls, jstring path) {
    return kcm::importFromCSV(jstringToString(env, path));
}

JNIEXPORT jint JNICALL Java_com_keycodemaker_KCM_nativeImportFromJSON(
    JNIEnv* env, jclass cls, jstring path) {
    return kcm::importFromJSON(jstringToString(env, path));
}

JNIEXPORT jint JNICALL Java_com_keycodemaker_KCM_nativeImportFromText(
    JNIEnv* env, jclass cls, jstring path) {
    return kcm::importFromText(jstringToString(env, path));
}

JNIEXPORT jobjectArray JNICALL Java_com_keycodemaker_KCM_nativeQueryByRegex(
    JNIEnv* env, jclass cls, jstring pattern) {
    std::vector<std::string> results = kcm::queryByRegex(jstringToString(env, pattern));
    return vectorToArray(env, results);
}

JNIEXPORT jobjectArray JNICALL Java_com_keycodemaker_KCM_nativeQueryByWildcard(
    JNIEnv* env, jclass cls, jstring pattern) {
    std::vector<std::string> results = kcm::queryByWildcard(jstringToString(env, pattern));
    return vectorToArray(env, results);
}

JNIEXPORT jint JNICALL Java_com_keycodemaker_KCM_nativeGetPoolSize(
    JNIEnv* env, jclass cls) {
    return kcm::getAllCodes().size();
}

JNIEXPORT jstring JNICALL Java_com_keycodemaker_KCM_nativeExportCSV(
    JNIEnv* env, jclass cls, jstring path) {
    std::string result = kcm::exportCSV(",");
    return env->NewStringUTF(result.c_str());
}

JNIEXPORT jstring JNICALL Java_com_keycodemaker_KCM_nativeExportJSON(
    JNIEnv* env, jclass cls, jstring path) {
    std::string result = kcm::exportJSON();
    return env->NewStringUTF(result.c_str());
}

JNIEXPORT jobjectArray JNICALL Java_com_keycodemaker_KCM_nativeGetAllCodes(
    JNIEnv* env, jclass cls) {
    std::vector<std::string> codes = kcm::getAllCodes();
    return vectorToArray(env, codes);
}

JNIEXPORT void JNICALL Java_com_keycodemaker_KCM_nativeClearPool(
    JNIEnv* env, jclass cls) {
    kcm::clearHistory();
}

JNIEXPORT void JNICALL Java_com_keycodemaker_KCM_nativeSetSecureRandom(
    JNIEnv* env, jclass cls, jboolean secure) {
    kcm::setSecureRandom(secure);
}

JNIEXPORT void JNICALL Java_com_keycodemaker_KCM_nativeSetExcludeConfusable(
    JNIEnv* env, jclass cls, jboolean exclude) {
    kcm::setExcludeConfusable(exclude);
}

} // extern "C"
