#pragma once
#include <stdbool.h>
#include "Tomy/include/data_type/vector.h"

#define FROM(base) base
#define CLASS typedef struct
#define VTABLE typedef struct

#define VERSION "4.1-dev4"

#define MAX_PARAMS 100       // 最大参数数量
#define MAX_TOKENS 50        // 单个命令最大token数
#define MAX_CONFIG_FILES 8   // 最多可叠加的配置文件数量
#define MAX_EXCLUDE_RULES 256 // ExcludeTracks 最大规则数
#define NAME_LENGTH 256       // 名称最大长度
#define PATH_LENGTH 512       // 路径最大长度

// ExcludeTracks 的属性掩码
#define EXCLUDE_VISIBLE     (1u << 0)
#define EXCLUDE_POSITION    (1u << 1)
#define EXCLUDE_ROTATION    (1u << 2)
#define EXCLUDE_SCALE       (1u << 3)
#define EXCLUDE_SKEW        (1u << 4)
#define EXCLUDE_TRANSFORM   (1u << 5)
#define EXCLUDE_TEXTURE     (1u << 6)
#define EXCLUDE_ALPHA       (1u << 7)
#define EXCLUDE_ALL         ((1u << 8) - 1)
#define EXCLUDE_XFORM_GROUP (EXCLUDE_POSITION | EXCLUDE_ROTATION | EXCLUDE_SCALE | EXCLUDE_SKEW)
#define EXT_LENGTH 10         // 扩展名最大长度
#define MAX_TIMES_NUM 4096   // 最大时间数量
#define MAX_TEXTURE_NUM 1000 // 最大贴图数量
#define MAX_TRACKS_NUM 1000  // 最大轨道数量
// 最大动画槽位数（含下标 0 的伪动画 "all"），因此一个 reanim 最多 63 个 anim_* 段。
// 原值 50 只够 49 段：`treeofWisdom.reanim`（anim_start + anim_grow1..51 共 52 段）会写穿
// `pvz_animations[MAX_ANIM_NUM]` 与随后的 `resource_files[MAX_ANIM_NUM]`，进程 0xC0000005 直接退出。
// 不能再调太大：每个 PvzAnimation 自带 texture_filename/track_name 两张 MAX_*×NAME_LENGTH 表，
// 一个约 512KB，64 个已经吃 32MB 堆。
#define MAX_ANIM_NUM 64      // 最大动画数量（含伪动画 "all"）
#define MAX_ANIM_NAME_NUM 50 // ExcludeAnims 白 / 黑名单最多能列多少条（与动画槽位无关）
#define PI 3.1415926

#define COL_TITLE    "\033[1;96m"  // 亮青色加粗 (标题)
#define COL_HEADER   "\033[1;95m"  // 亮紫色加粗 (小标题)
#define COL_CMD      "\033[93m"    // 亮黄色 (命令/参数)
#define COL_OPT      "\033[96m"    // 亮青色 (选项标识)
#define COL_VAL      "\033[92m"    // 亮绿色 (参数值)
#define COL_ERR      "\033[31m"    // 亮红色 (错误信息)
#define COL_WARN     "\033[93m"    // 亮黄色 (警告信息)
#define COL_RESET    "\033[0m"     // 重置所有样式

#define MODE_TSCN_STR "tscn"
#define MODE_TSCN_STR_CAMEL "Tscn"
#define MODE_TSCN_BY_ANIM_STR "tscn_by_anim"
#define MODE_TSCN_BY_ANIM_STR_CAMEL "TscnByAnim"
#define MODE_ANIM_TRES_STR "anim_tres"
#define MODE_ANIM_TRES_STR_CAMEL "AnimTres"
#define MODE_AUTO_STR "auto"
#define MODE_AUTO_STR_CAMEL "Auto"

#define UPDATE_MODE_CONTINUOUS_STR "continuous" // 连续
#define UPDATE_MODE_DISCRETE_STR "discrete" // 离散
#define UPDATE_MODE_CAPTURE_STR "capture" // 捕获

#define INTERPOLATION_MODE_NEAREST_STR "nearest"
#define INTERPOLATION_MODE_LINEAR_STR "linear"
#define INTERPOLATION_MODE_CUBIC_STR "cubic"

#define FRAME_MODE_INHERIT_STR "inherit"
#define FRAME_MODE_INHERIT_STR_CAMEL "Inherit"
#define FRAME_MODE_KEYFRAME_STR "keyframe"
#define FRAME_MODE_KEYFRAME_STR_CAMEL "Keyframe"

#define TRACK_MODE_SEPARATE_STR "separate"
#define TRACK_MODE_SEPARATE_STR_CAMEL "Separate"
#define TRACK_MODE_TRANSFORM_STR "transform"
#define TRACK_MODE_TRANSFORM_STR_CAMEL "Transform"

/// <summary>
/// 错误码
/// </summary>
typedef enum ErrorCode
{
    /// <summary>
    /// 成功
    /// </summary>
    ErrorCode_Success,
    /// <summary>
    /// 打开输入文件失败
    /// </summary>
    ErrorCode_CannotOpenInputFile = 3,
    /// <summary>
    /// 打开输出文件失败
    /// </summary>
    ErrorCode_CannotOpenOutputFile,
    /// <summary>
    /// 打开ext输出文件失败
    /// </summary>
    ErrorCode_CannotOpenExtOutputFile,
    /// <summary>
    /// 打开anim输出文件失败
    /// </summary>
    ErrorCode_CannotOpenAnimOutputFile,
    /// <summary>
    /// 打开track输出文件失败
    /// </summary>
    ErrorCode_CannotOpenTrackOutputFile,
    /// <summary>
    /// 打开node输出文件失败
    /// </summary>
    ErrorCode_CannotOpenNodeOutputFile,
    /// <summary>
    /// 打开config文件失败
    /// </summary>
    ErrorCode_CannotOpenConfigFile,
    /// <summary>
    /// 读取config文件失败
    /// </summary>
    ErrorCode_CannotReadConfigFile,
    /// <summary>
    /// 解析config文件失败
    /// </summary>
    ErrorCode_CannotParseConfigFile,
    /// <summary>
    /// 文件里的 anim_* 段超过 MAX_ANIM_NUM - 1 个
    /// </summary>
    ErrorCode_TooManyAnimations,
}ErrorCode;

typedef enum Result
{
    Result_Success,
    Result_Failed
}Result;

typedef enum OutputMode
{
    OutputMode_Tscn,
    OutputMode_TscnByAnim,
    OutputMode_AnimTres,
    OutputMode_Auto
}OutputMode;

typedef enum UpdateMode
{
    UPDATE_MODE_CONTINUOUS, // 连续
    UPDATE_MODE_DISCRETE,   // 离散
    UPDATE_MODE_CAPTURE    // 捕获
}UpdateMode;

// 取值必须与 Godot 的 Animation::InterpolationType 一致，因为它被直接写进
// `tracks/N/interp = %d`。后两个是 Godot 里存在、但编辑器 UI 点不出来的隐藏值：
// 它们与 LINEAR / CUBIC 的唯一区别是**角度走最短路径**（内部用 lerp_angle）。
typedef enum InterpolationMode
{
    INTERPOLATION_MODE_NEAREST,      // 临近
    INTERPOLATION_MODE_LINEAR,       // 线性
    INTERPOLATION_MODE_CUBIC,        // 三次方
    INTERPOLATION_MODE_LINEAR_ANGLE, // 线性，角度走最短路径
    INTERPOLATION_MODE_CUBIC_ANGLE   // 三次方，角度走最短路径
}InterpolationMode;

typedef enum BlendMode
{
    BLEND_MODE_NORMAL,
    BLEND_MODE_ADD
}BlendMode;

VECTOR_IMPL(BlendMode);

typedef enum FrameMode
{
    FRAME_MODE_INHERIT,  // 旧行为：空字段=继承上一帧
    FRAME_MODE_KEYFRAME  // 新行为：空字段=留空，引擎插值
}FrameMode;

typedef enum TrackMode
{
    TRACK_MODE_SEPARATE,  // 旧行为：pos/rot/scale/skew 分开轨道
    TRACK_MODE_TRANSFORM  // 新行为：合并为 Transform2D 轨道
}TrackMode;

//#define UPDATE_MODE UPDATE_MODE_CONTINUOUS
//#define INTERPOLATION_MODE INTERPOLATION_MODE_LINEAR

typedef enum DictionaryIndex
{
    FPS_INDEX,
    TRACK_INDEX,
    NAME_INDEX,

    T_INDEX,
    F_INDEX,
    I_INDEX,
    X_INDEX,
    Y_INDEX,

    SX_INDEX,
    SY_INDEX,
    KX_INDEX,
    KY_INDEX,

    A_INDEX,

    BM_INDEX
}DictionaryIndex;

static const char* dictionary[] =
{
    "fps", "track", "name",

    "t", "f", "i", "x", "y",

    "sx", "sy", "kx", "ky",

    "a",

    "bm"
};

/// <summary>
/// ExcludeTracks 的一条规则：动画模式 × 轨道模式 × 属性掩码
/// animPattern 为 "*" 表示所有动画
/// </summary>
typedef struct R2GAExcludeRule
{
    char animPattern[NAME_LENGTH];
    char trackPattern[NAME_LENGTH];
    unsigned properties;
    int line;
} R2GAExcludeRule;

/// <summary>
/// R2GA启动参数
/// </summary>
typedef struct R2GAStartParam
{
    /// <summary>
    /// 是否显示帮助信息
    /// </summary>
    bool help;

    /// <summary>
    /// 是否打印最终生效配置（--print-config）
    /// </summary>
    bool printConfig;
    /// <summary>
    /// 是否输出配置模板（--init-config）
    /// </summary>
    bool initConfig;

    /// <summary>
    /// 输出文件是否被指定
    /// </summary>
    bool inputFileSpecified;
    /// <summary>
    /// 完整的输入文件路径（包含文件名）
    /// </summary>
    char inputFileWholePath[PATH_LENGTH];
    /// <summary>
    /// 输入文件路径（不包含文件名）
    /// </summary>
    char inputFilePath[PATH_LENGTH];
    /// <summary>
    /// 输入文件名（不包含扩展名）
    /// </summary>
    char inputFileName[NAME_LENGTH];

    /// <summary>
    /// 输出文件是否被指定
    /// </summary>
    bool outputFileSpecified;
    /// <summary>
    /// 完整的输出文件路径（包含文件名）
    /// </summary>
    char outputFileWholePath[PATH_LENGTH];
    /// <summary>
    /// 输出文件路径（不包含文件名）
    /// </summary>
    char outputFilePath[PATH_LENGTH];
    /// <summary>
    /// 输出文件名（不包含扩展名）
    /// </summary>
    char outputFileName[NAME_LENGTH];

    /// <summary>
    /// Godot动画存放路径是否被指定
    /// </summary>
    bool animOutputGodotPathSpecified;
    /// <summary>
    /// Godot动画存放路径
    /// </summary>
    char animOutputGodotPath[PATH_LENGTH];

    /// <summary>
    /// Godot资源存放路径是否被指定
    /// </summary>
    bool resourceGodotPathSpecified;
    /// <summary>
    /// Godot资源存放路径
    /// </summary>
    char resourceGodotPath[PATH_LENGTH];

    /// <summary>
    /// 输出模式是否被指定
    /// </summary>
    bool outputModeSpecified;
    /// <summary>
    /// 输出模式
    /// </summary>
    OutputMode outputMode;
    /// <summary>
    /// 插值模式是否被指定
    /// </summary>
    bool interpolationModeSpecified;
    /// <summary>
    /// 插值模式，默认为线性插值
    /// </summary>
    InterpolationMode interpolationMode;
    /// <summary>
    /// 更新模式是否被指定
    /// </summary>
    bool updateModeSpecified;
    /// <summary>
    /// 更新模式，默认为连续更新
    /// </summary>
    UpdateMode updateMode;

    /// <summary>
    /// 帧模式是否被指定
    /// </summary>
    bool frameModeSpecified;
    /// <summary>
    /// 帧模式，默认为继承模式
    /// </summary>
    FrameMode frameMode;

    /// <summary>
    /// 轨道模式是否被指定
    /// </summary>
    bool trackModeSpecified;
    /// <summary>
    /// 轨道模式，默认为分开轨道
    /// </summary>
    TrackMode trackMode;

    /// <summary>
    /// 配置文件是否被指定
    /// </summary>
    bool configFileSpecified;
    /// <summary>
    /// 配置文件路径（多个时取最后一个）
    /// </summary>
    char configFileWholePath[PATH_LENGTH];
    /// <summary>
    /// 待加载的配置文件路径列表（按命令行顺序）
    /// </summary>
    char configFiles[MAX_CONFIG_FILES][PATH_LENGTH];
    /// <summary>
    /// 待加载的配置文件数量
    /// </summary>
    int configFileCount;
    /// <summary>
    /// 配置文件所在目录（相对路径的基准）
    /// </summary>
    char configFileDir[PATH_LENGTH];

    /// <summary>
    /// 命令行显式指定的配置项（规范名，用于 --print-config 标注来源）
    /// </summary>
    char cliSpecifiedKeys[MAX_PARAMS][NAME_LENGTH];
    int cliSpecifiedKeyCount;
    /// <summary>
    /// 配置文件中出现并生效的配置项（规范名，用于 --print-config 标注来源）
    /// </summary>
    char configSpecifiedKeys[MAX_PARAMS][NAME_LENGTH];
    int configSpecifiedKeyCount;

    /// ExcludeTracks 规则（多个配置文件累加）
    R2GAExcludeRule excludeRules[MAX_EXCLUDE_RULES];
    int excludeRuleCount;

    /// <summary>
    /// 是否启用混合模式是否被指定
    /// </summary>
    bool blendModeTrackEnabledSpecified;
    /// <summary>
    /// 是否启用混合模式轨道
    /// </summary>
    bool blendModeTrackEnabled;
    /// <summary>
    /// 是否启用visible属性轨道是否被指定
    /// </summary>
    bool visibleTrackEnabledSpecified;
    /// <summary>
    /// 是否启用visible属性轨道
    /// </summary>
    bool visibleTrackEnabled;
    /// <summary>
    /// 是否启用texture属性轨道是否被指定
    /// </summary>
    bool textureTrackEnabledSpecified;
    /// <summary>
    /// 是否启用texture属性轨道
    /// </summary>
    bool textureTrackEnabled;
    /// <summary>
    /// 是否启用alpha属性轨道是否被指定
    /// </summary>
    bool alphaTrackEnabledSpecified;
    /// <summary>
    /// 是否启用alpha属性轨道
    /// </summary>
    bool alphaTrackEnabled;

    /// <summary>
    /// 根节点类型是否被指定
    /// </summary>
    bool rootnodeTypeSpecified;
    /// <summary>
    /// 根节点类型
    /// </summary>
    char rootnodeType[NAME_LENGTH];
    /// <summary>
    /// 根节点名称是否被指定
    /// </summary>
    bool rootNodeNameSpecified;
    /// <summary>
    /// 根节点名称（默认为空，用资源名）
    /// </summary>
    char rootNodeName[NAME_LENGTH];
    /// <summary>
    /// 动画名称是否被指定
    /// </summary>
    bool animNameSpecified;
    /// <summary>
    /// 动画名称
    /// </summary>
    char animName[NAME_LENGTH];

    /// <summary>
    /// 动画白名单是否被指定
    /// </summary>
    bool animWhitelistSpecified;
    /// <summary>
    /// 动画白名单(二维数组)
    /// </summary>
    char animWhitelist[MAX_ANIM_NAME_NUM][NAME_LENGTH];
    /// <summary>
    /// 动画白名单数量
    /// </summary>
    int animWhitelistNum;
    /// <summary>
    /// 动画黑名单是否被指定
    /// </summary>
    bool animBlacklistSpecified;
    /// <summary>
    /// 动画黑名单(二维数组)
    /// </summary>
    char animBlacklist[MAX_ANIM_NAME_NUM][NAME_LENGTH];
    /// <summary>
    /// 动画黑名单数量
    /// </summary>
    int animBlacklistNum;

    /// <summary>
    /// 更新模式字典是否被指定
    /// </summary>
    bool updateModeDicSpecified;
    /// <summary>
    /// 更新模式字典条目数量
    /// </summary>
    int updateModeDicCount;
    /// <summary>
    /// 更新模式字典 - 轨道名列表
    /// </summary>
    char updateModeDicKeys[MAX_TRACKS_NUM][NAME_LENGTH];
    /// <summary>
    /// 更新模式字典 - 对应的更新模式
    /// </summary>
    UpdateMode updateModeDicValues[MAX_TRACKS_NUM];
} R2GAStartParam;

/// <summary>
/// 配置参数
/// </summary>
typedef struct R2GAConfigParam
{
    /// <summary>
    /// 等号前的第一部分
    /// </summary>
    char key[NAME_LENGTH];
    /// <summary>
    /// 等号后面的部分
    /// </summary>
    char value[PATH_LENGTH];
    /// <summary>
    /// 该条目所在的行号（用于诊断信息）
    /// </summary>
    int line;
} R2GAConfigParam;
