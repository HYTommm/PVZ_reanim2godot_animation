// R2Ga —— PvZ .reanim → Godot 动画资源转换器
// C++ 重写版。行为基准：同一提交中的 C 实现（verify.sh 逐字节比对）。
//
// 本文件集中放置版本号与各种长度上限，取值必须与原 C 实现一致，
// 因为它们直接参与输出文件名、字符串截断与容量判断。

#pragma once

#include <string>
#include <string_view>

namespace r2ga {

// 写进 .tres/.tscn 注释行的版本号（ResourceFile.c 里用的是这个宏）
inline constexpr const char* VERSION = "4.1-dev4";

inline constexpr int MAX_PARAMS      = 100;   // 配置文件最大键值对数量
inline constexpr int MAX_TOKENS      = 50;    // 单条配置文件命令的最大 token 数
inline constexpr int NAME_LENGTH     = 256;   // 名称最大长度
inline constexpr int PATH_LENGTH     = 512;   // 路径最大长度
inline constexpr int EXT_LENGTH      = 10;    // 扩展名最大长度
inline constexpr int MAX_TIMES_NUM   = 4096;  // 最大时间数量
inline constexpr int MAX_TEXTURE_NUM = 1000;  // 最大贴图数量
inline constexpr int MAX_TRACKS_NUM  = 1000;  // 最大轨道数量
// 动画槽位数（含下标 0 的伪动画 "all"），即一个 reanim 最多 63 个 anim_* 段。
// 原值 50 只够 49 段：`treeofWisdom.reanim`（52 段）在 C 实现里会写穿指针数组，0xC0000005 退出。
// 这里与 C 实现的 MAX_ANIM_NUM 保持一致（槽位数参与 `anim_nums + 1` 的容量判断）。
inline constexpr int MAX_ANIM_NUM    = 64;    // 最大动画数量（含伪动画 "all"）

// 注意：这是 double 字面量，原实现的 kx/ky 角度归一化里与 float 混算，
// 改成 float 会改变舍入。保持 double。
inline constexpr double PI = 3.1415926;

// ------------------------------------------------ 轨道属性排除位
//
// 配置文件 ExcludeTracks 的每条规则用这些位表示要排除哪些属性。
// 整条轨道 = EXCLUDE_ALL。
inline constexpr unsigned EXCLUDE_VISIBLE   = 1u << 0;
inline constexpr unsigned EXCLUDE_POSITION  = 1u << 1;
inline constexpr unsigned EXCLUDE_ROTATION  = 1u << 2;
inline constexpr unsigned EXCLUDE_SCALE     = 1u << 3;
inline constexpr unsigned EXCLUDE_SKEW      = 1u << 4;
inline constexpr unsigned EXCLUDE_TRANSFORM = 1u << 5;
inline constexpr unsigned EXCLUDE_TEXTURE   = 1u << 6;
inline constexpr unsigned EXCLUDE_ALPHA     = 1u << 7;
inline constexpr unsigned EXCLUDE_ALL       = (1u << 8) - 1;
inline constexpr unsigned EXCLUDE_XFORM_GROUP =
    EXCLUDE_POSITION | EXCLUDE_ROTATION | EXCLUDE_SCALE | EXCLUDE_SKEW;

// ANSI 颜色（终端输出用，必须原样保留转义序列）
inline constexpr const char* COL_TITLE  = "\033[1;96m";  // 亮青色加粗（标题）
inline constexpr const char* COL_HEADER = "\033[1;95m";  // 亮紫色加粗（小标题）
inline constexpr const char* COL_CMD    = "\033[93m";    // 亮黄色（命令/参数）
inline constexpr const char* COL_OPT    = "\033[96m";    // 亮青色（选项标识）
inline constexpr const char* COL_VAL    = "\033[92m";    // 亮绿色（参数值）
inline constexpr const char* COL_ERR    = "\033[31m";    // 亮红色（错误信息）
inline constexpr const char* COL_WARN   = "\033[93m";    // 亮黄色（警告信息）
inline constexpr const char* COL_RESET  = "\033[0m";     // 重置所有样式

// ------------------------------------------------------------ 按上限截断
//
// 原实现往定长缓冲里写用的是 strncpy/snprintf/sprintf_s，超过上限就截断；
// 这里统一成一组函数，避免同一个概念在多处各写一遍。

/// 截断到至多 n 个字符。
inline std::string clamp_len(std::string_view s, std::size_t n)
{
    return std::string(s.substr(0, n));
}

/// 截断到名称上限（NAME_LENGTH - 1，留一个位置给结尾）。
inline std::string clamp_name(std::string_view s) { return clamp_len(s, NAME_LENGTH - 1); }

/// 截断到路径上限。
inline std::string clamp_path(std::string_view s) { return clamp_len(s, PATH_LENGTH - 1); }

}  // namespace r2ga
