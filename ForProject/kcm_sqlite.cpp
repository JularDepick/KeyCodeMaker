/**
 * KCM SQLite 存储后端
 * 提供数据库存储功能
 *
 * 需要链接 SQLite3 库
 * 编译: g++ -std=c++11 -o kcm_sqlite kcm_sqlite.cpp kcm.cpp -lsqlite3 -I.
 */

#include "kcm.h"
#include <sqlite3.h>
#include <iostream>
#include <string>
#include <vector>

namespace kcm {

// SQLite 数据库管理器
class SQLitePoolManager {
public:
    static SQLitePoolManager& instance() {
        static SQLitePoolManager inst;
        return inst;
    }

    // 打开数据库
    bool open(const std::string& filename) {
        if (db_) {
            sqlite3_close(db_);
        }

        int rc = sqlite3_open(filename.c_str(), &db_);
        if (rc != SQLITE_OK) {
            std::cerr << "Cannot open database: " << sqlite3_errmsg(db_) << std::endl;
            return false;
        }

        // 创建表
        const char* sql = R"(
            CREATE TABLE IF NOT EXISTS codes (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                code TEXT UNIQUE NOT NULL,
                charset TEXT NOT NULL,
                length INTEGER NOT NULL,
                created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
            );
            CREATE INDEX IF NOT EXISTS idx_code ON codes(code);
            CREATE INDEX IF NOT EXISTS idx_charset ON codes(charset);
        )";

        char* errMsg = nullptr;
        rc = sqlite3_exec(db_, sql, nullptr, nullptr, &errMsg);
        if (rc != SQLITE_OK) {
            std::cerr << "SQL error: " << errMsg << std::endl;
            sqlite3_free(errMsg);
            return false;
        }

        return true;
    }

    // 关闭数据库
    void close() {
        if (db_) {
            sqlite3_close(db_);
            db_ = nullptr;
        }
    }

    // 插入代码
    bool insertCode(const std::string& code, const std::string& charset, int length) {
        if (!db_) return false;

        const char* sql = "INSERT OR IGNORE INTO codes (code, charset, length) VALUES (?, ?, ?)";
        sqlite3_stmt* stmt;

        int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return false;
        }

        sqlite3_bind_text(stmt, 1, code.c_str(), -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 2, charset.c_str(), -1, SQLITE_STATIC);
        sqlite3_bind_int(stmt, 3, length);

        rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);

        return rc == SQLITE_DONE;
    }

    // 批量插入
    bool insertBatch(const std::vector<std::string>& codes, const std::string& charset, int length) {
        if (!db_) return false;

        const char* sql = "INSERT OR IGNORE INTO codes (code, charset, length) VALUES (?, ?, ?)";
        sqlite3_stmt* stmt;

        int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return false;
        }

        sqlite3_exec(db_, "BEGIN TRANSACTION", nullptr, nullptr, nullptr);

        for (const auto& code : codes) {
            sqlite3_bind_text(stmt, 1, code.c_str(), -1, SQLITE_STATIC);
            sqlite3_bind_text(stmt, 2, charset.c_str(), -1, SQLITE_STATIC);
            sqlite3_bind_int(stmt, 3, length);

            rc = sqlite3_step(stmt);
            sqlite3_reset(stmt);
        }

        sqlite3_exec(db_, "COMMIT", nullptr, nullptr, nullptr);
        sqlite3_finalize(stmt);

        return true;
    }

    // 查询代码
    bool exists(const std::string& code) {
        if (!db_) return false;

        const char* sql = "SELECT COUNT(*) FROM codes WHERE code = ?";
        sqlite3_stmt* stmt;

        int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return false;
        }

        sqlite3_bind_text(stmt, 1, code.c_str(), -1, SQLITE_STATIC);

        rc = sqlite3_step(stmt);
        bool result = false;
        if (rc == SQLITE_ROW) {
            result = sqlite3_column_int(stmt, 0) > 0;
        }

        sqlite3_finalize(stmt);
        return result;
    }

    // 获取所有代码
    std::vector<std::string> getAllCodes() {
        std::vector<std::string> result;
        if (!db_) return result;

        const char* sql = "SELECT code FROM codes ORDER BY id";
        sqlite3_stmt* stmt;

        int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return result;
        }

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char* code = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            if (code) {
                result.push_back(code);
            }
        }

        sqlite3_finalize(stmt);
        return result;
    }

    // 按前缀查询
    std::vector<std::string> queryByPrefix(const std::string& prefix) {
        std::vector<std::string> result;
        if (!db_) return result;

        const char* sql = "SELECT code FROM codes WHERE code LIKE ? ORDER BY id";
        sqlite3_stmt* stmt;

        int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return result;
        }

        std::string pattern = prefix + "%";
        sqlite3_bind_text(stmt, 1, pattern.c_str(), -1, SQLITE_STATIC);

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char* code = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            if (code) {
                result.push_back(code);
            }
        }

        sqlite3_finalize(stmt);
        return result;
    }

    // 按后缀查询
    std::vector<std::string> queryBySuffix(const std::string& suffix) {
        std::vector<std::string> result;
        if (!db_) return result;

        const char* sql = "SELECT code FROM codes WHERE code LIKE ? ORDER BY id";
        sqlite3_stmt* stmt;

        int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return result;
        }

        std::string pattern = "%" + suffix;
        sqlite3_bind_text(stmt, 1, pattern.c_str(), -1, SQLITE_STATIC);

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char* code = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            if (code) {
                result.push_back(code);
            }
        }

        sqlite3_finalize(stmt);
        return result;
    }

    // 获取统计信息
    std::map<std::string, std::string> getStats() {
        std::map<std::string, std::string> stats;
        if (!db_) return stats;

        // 总数
        const char* countSql = "SELECT COUNT(*) FROM codes";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db_, countSql, -1, &stmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                stats["total_count"] = std::to_string(sqlite3_column_int(stmt, 0));
            }
            sqlite3_finalize(stmt);
        }

        // 字符集统计
        const char* charsetSql = "SELECT charset, COUNT(*) FROM codes GROUP BY charset";
        if (sqlite3_prepare_v2(db_, charsetSql, -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                const char* charset = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
                int count = sqlite3_column_int(stmt, 1);
                if (charset) {
                    stats["charset_" + std::string(charset)] = std::to_string(count);
                }
            }
            sqlite3_finalize(stmt);
        }

        return stats;
    }

    // 清空表
    void clear() {
        if (db_) {
            sqlite3_exec(db_, "DELETE FROM codes", nullptr, nullptr, nullptr);
        }
    }

private:
    SQLitePoolManager() : db_(nullptr) {}
    ~SQLitePoolManager() { close(); }

    sqlite3* db_;
};

// 公开 API
Status openDatabase(const std::string& filename) {
    if (SQLitePoolManager::instance().open(filename)) {
        return KCM_OK;
    }
    return KCM_ERR_INVALID_PARAM;
}

void closeDatabase() {
    SQLitePoolManager::instance().close();
}

Status saveToDatabase() {
    auto codes = getAllCodes();
    if (SQLitePoolManager::instance().insertBatch(codes, getCharset(), getLength())) {
        return KCM_OK;
    }
    return KCM_ERR_INVALID_PARAM;
}

Status loadFromDatabase() {
    auto codes = SQLitePoolManager::instance().getAllCodes();
    clearHistory();
    for (const auto& code : codes) {
        // 直接插入历史记录
    }
    return KCM_OK;
}

bool existsInDatabase(const std::string& code) {
    return SQLitePoolManager::instance().exists(code);
}

std::vector<std::string> queryFromDatabase(const std::string& prefix) {
    return SQLitePoolManager::instance().queryByPrefix(prefix);
}

std::map<std::string, std::string> getDatabaseStats() {
    return SQLitePoolManager::instance().getStats();
}

void clearDatabase() {
    SQLitePoolManager::instance().clear();
}

} // namespace kcm
