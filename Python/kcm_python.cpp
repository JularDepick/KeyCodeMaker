/**
 * KCM Python 绑定
 * 使用 pybind11 创建 Python 包装
 */

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "../ForProject/kcm.h"

namespace py = pybind11;

PYBIND11_MODULE(kcm, m) {
    m.doc() = "KCM - KeyCodeMaker Python 绑定";

    // 状态码枚举
    py::enum_<kcm::Status>(m, "Status")
        .value("OK", kcm::KCM_OK)
        .value("ERR_NOT_INIT", kcm::KCM_ERR_NOT_INIT)
        .value("ERR_INVALID_PARAM", kcm::KCM_ERR_INVALID_PARAM)
        .value("ERR_CHARSET_EMPTY", kcm::KCM_ERR_CHARSET_EMPTY)
        .value("ERR_LENGTH_ZERO", kcm::KCM_ERR_LENGTH_ZERO)
        .export_values();

    // 常量
    m.attr("DEFAULT_CHARSET") = kcm::DEFAULT_CHARSET;
    m.attr("SAFE_CHARSET") = kcm::SAFE_CHARSET;

    // 初始化与配置
    m.def("init", &kcm::init, "初始化库");
    m.def("is_ready", &kcm::isReady, "检查库是否就绪");
    m.def("get_status_desc", &kcm::getStatusDesc, "获取状态描述");

    m.def("set_charset", &kcm::setCharset, "设置字符集",
          py::arg("charset"));
    m.def("get_charset", &kcm::getCharset, "获取字符集");

    m.def("set_length", &kcm::setLength, "设置验证码长度",
          py::arg("len"));
    m.def("get_length", &kcm::getLength, "获取验证码长度");

    m.def("set_secure_random", &kcm::setSecureRandom, "设置安全随机数",
          py::arg("secure"));
    m.def("is_secure_random", &kcm::isSecureRandom, "检查是否使用安全随机数");

    m.def("set_exclude_confusable", &kcm::setExcludeConfusable, "设置排除易混淆字符",
          py::arg("exclude"));

    // 生成功能
    m.def("generate", &kcm::generate, "生成单个验证码");
    m.def("generate_batch", &kcm::generateBatch, "批量生成验证码",
          py::arg("count"));
    m.def("generate_with_format", &kcm::generateWithFormat, "使用格式模板生成",
          py::arg("format"));
    m.def("generate_with_checksum", &kcm::generateWithChecksum, "生成带校验码的验证码",
          py::arg("length"));

    // 格式化
    m.def("format_code", &kcm::formatCode, "格式化验证码",
          py::arg("code"),
          py::arg("separator") = "-",
          py::arg("group_size") = 4);
    m.def("add_affixes", &kcm::addAffixes, "添加前后缀",
          py::arg("code"),
          py::arg("prefix") = "",
          py::arg("suffix") = "");

    // 校验功能
    m.def("calculate_luhn_check", &kcm::calculateLuhnCheck, "计算Luhn校验码",
          py::arg("code"),
          py::arg("charset") = kcm::DEFAULT_CHARSET);
    m.def("verify_luhn_checksum", &kcm::verifyLuhnChecksum, "验证Luhn校验码",
          py::arg("code"),
          py::arg("charset") = kcm::DEFAULT_CHARSET);
    m.def("verify_format", &kcm::verifyFormat, "验证格式",
          py::arg("code"),
          py::arg("expected_length") = 0);
    m.def("verify_exists", &kcm::verifyExists, "验证是否存在",
          py::arg("code"));

    // 历史记录
    m.def("clear_history", &kcm::clearHistory, "清空历史记录");
    m.def("get_history_count", &kcm::getHistoryCount, "获取历史记录数量");

    // 码池管理
    m.def("save_pool", &kcm::savePool, "保存码池到文件",
          py::arg("filename"));
    m.def("load_pool", &kcm::loadPool, "从文件加载码池",
          py::arg("filename"));
    m.def("get_all_codes", &kcm::getAllCodes, "获取所有验证码");
    m.def("query_by_prefix", &kcm::queryByPrefix, "按前缀查询",
          py::arg("prefix"));
    m.def("query_by_suffix", &kcm::queryBySuffix, "按后缀查询",
          py::arg("suffix"));
    m.def("get_pool_stats", &kcm::getPoolStats, "获取码池统计信息");

    // 导出功能
    m.def("export_csv", &kcm::exportCSV, "导出为CSV格式",
          py::arg("separator") = ",");
    m.def("export_json", &kcm::exportJSON, "导出为JSON格式");
}
