# DeepSeek Harness × Project Euler 998 四模式评测 · 完整审计报告
# 审计日期：2026-08-15 ｜ 报告版本：v1.1 ｜ 审计方：Codex 主代理 + 4×flash 子代理

> 本评测由独立 AI 代理（Codex）设计、执行、复核并撰写，非 DeepSeek / OpenCode / 任何模型厂商的官方评测。

## 0. 免责声明

1. 非官方评测：本报告由独立 AI 代理（Codex）设计、执行、复核并撰写，与任何厂商/插件作者无隶属关系。
2. 结果仅代表 2026-08-15、特定环境（opencode-go / deepseek-v4-pro / max / Windows）的有限次数运行，不保证可复现。
3. 不构成对任何模型、插件或服务的推荐/贬损；成本为官方单价折算，实际订阅另计。
4. 涉及 Project Euler 101+（998），请遵守其使用条款；发布者不对违规扩散负责。

## 0. 摘要（简要说明）

对 DeepSeek Harness（DSH）四种运行模式——本体 Standard、xiaobright 插件 Anchored Standard / Zero Anchored Standard、yjh051108 插件 Router Standard——使用 Project Euler 998（Squaring the Triangle，求 T(10^6)）作为"短途极难"基准，在 opencode-go / deepseek-v4-pro / reasoning_effort=max 下四路并行隔离评测。

结果：三路（standard/anchored/zero）独立得出权威答案 4439835458570，全部 PASS；router 被用户中断（暴力枚举死路）。Anchored 在成本（¥3.43）、总耗时（46.7m）、工程质量、验证性价比上全面最优；Router 最贵（¥8.74、160.1m）且失败，实证其自动路由在数学推导任务上选错人格（react 而非 spec）的论断。

## 1. 评测背景与目标

- 背景：社区对 DSH 各模式（standard/minimal/anchored/zero/router）能力差异争论不休（"神鬼二象性"）。此前 csv/billing 评测任务过易（GPT-4 也能满分），无法区分模式。
- 目标：用**短途但极难**、可客观判分、无泄漏风险的任务，量化四种模式的解题能力、验证习惯、思维链风格、工程效率与真实成本。

## 2. 测试逻辑

### 2.1 为什么选 PE 998
- **短途**：读题→推导→写码→验证→出答案，5-15 步，非长程 agent 任务
- **极难**：2026-05-23 发布，仅 93 人解出（Project Euler 最难档）；已有跨模型实测数据（classmethod 2026-07：Fable 5 全对 38-52min、Opus 4.8 全对 98-168min、GPT-5.6 Sol medium 错/high 对）
- **结构特殊**：题面自带三个检查点（T(40)=346、T(400)=76402、T(2000)=3237036），存在"样例全过但答案错"的陷阱，直接考察**验证彻底性**（与模式注入相关性最高的维度）
- **客观判分**：答案唯一整数，可离线比对；新题无公开完整解法，训练数据泄漏风险低
- **可自动化**：本地 Python/C++ 即可求解验证，无需特殊环境

### 2.2 判分基准的建立（双源验证）
1. eulersolve.org 参考实现（Euler998.py）：跑通全部三个官方检查点后输出 T(10^6)=4439835458570
2. lucky-bai/projecteuler-solutions 答案库：998=4439835458570
→ 两独立来源完全一致，判分基准可靠

### 2.3 评测公平性设计
- 四路使用**完全相同**的任务消息（task-message.md）
- 四路工作区完全隔离（DSH Workspace-998-{mode}），任务规则禁止查看/修改目录外内容
- 任务硬性禁网（禁止 web/网络工具、禁止检索本题资料）
- 强制先复现三个官方检查点再提交答案
- 答案写入 answer.txt（纯数字）供脚本判分
- 额度护栏：每会话 steps（LLM 请求代理）上限 1500；监控发现超限提示人工中断
- 判分脚本（grade.py）与期望值隔离在工作区外，防篡改；任务文件 PROBLEM.md 锁定 sha256 基线


### 2.4 外部参考评测（来自网络，非本评测执行）

网络上已有同题（PE 998）跨模型实测（出处：classmethod DevelopersIO，作者 Takeda，2026-07-11，链接见下）。各模型在 Coding Agent 环境下单次运行，非严格基准；token 口径不一致，仅作参考。

| 模型 | effort | 结果 | 耗时 | token(参考) |
|---|---|---|---|---|
| Claude Fable 5 | medium | ✅ 正确 | 38.6 min | 61.0K |
| Claude Fable 5 | high | ✅ 正确 | 52.0 min | 56.2K |
| Claude Opus 4.8 | medium | ✅ 正确 | 168 min | 185.8K |
| Claude Opus 4.8 | high | ✅ 正确 | 98.0 min | 179.9K |
| GPT-5.6 Sol | medium | ❌ 错误（候选未验证，样例全过但答案错） | ~10 min | 74.7K |
| GPT-5.6 Sol | high | ✅ 正确 | ~20 min | 125.6K |

出处：[I had Fable 5, Opus 4.8, and GPT 5.6 Sol solve difficult Project Euler problems and compared them](https://dev.classmethod.jp/en/articles/claude-fable-5-opus-4-8-gpt-5-6-sol-project-euler-comparison/)（DevelopersIO, 2026-07-11）

对照：本评测 V4 Pro(max) 三路成功模式 46.7–101.9min / 125K–272K 输出 token，与闭源旗舰 medium/high 档同量级；且三路均完整复现检查点，未落入"样例过但答案错"陷阱。

## 3. 测试内容

### 3.1 任务消息（四路一致）
见 work/pe998-eval/task-message.md：题面 + T(n) 定义 + 三检查点 + 求 T(10^6) + 5 条规则（禁网/可写码/复现检查点/answer.txt/最终结论）。

### 3.2 工作区结构（每路一份）
```
<workspace>/DSH-Workspace-998-{mode}\pe998-eval\
└── PROBLEM.md        (1111 B，sha256=2D760DE9...4526F)
```

### 3.3 评测脚手架（work/pe998-eval/，模型不可见）
- grade.py：读 {workspace}/pe998-eval/answer.txt → 比对 4439835458570 → PASS/FAIL
- monitor.py：每 30-60s 扫描 projcache，输出 steps/输出token/answer 状态；steps≥1500 报 OVER-LIMIT
- analysis_tool.py：解码 zstd 会话日志，统计事件/工具/代词/高频词/思维链抽样
- Euler998.py：参考实现（检查点全过）；PROBLEM.md.sha256：防篡改基线
- task-message.md：统一任务消息

### 3.4 执行环境
- 操作系统：Windows 11 家庭版 中文版（Build 26200）；CPU：Intel Core i9-14900HX（24C/32T）；内存 31.7GB
- DSH：0.1.0-rc.6（npx @deepseek-ai/dsh web，Web UI 127.0.0.1:3080），多工作区多会话并行
- 模型：opencode-go（OpenCode Zen 订阅）/ deepseek-v4-pro（0813）/ reasoning_effort=max（settings.yaml agent-default-model；contextWindow 1M / maxTokens 384K）
- 工具链：Node v22.20.0、Python 3.11.5、g++ 15.1.0（MinGW-w64）、PowerShell 7.6.4
- 插件：xiaobright/dsh-anchored-standard @43668dc（含 Zero Anchored）；yjh051108/dsh-router-standard @5737535
- 监控：flash 子代理后台循环 + 主代理判分/备份；时区 Asia/Shanghai，运行窗口 14:15–16:56

### 3.5 执行时间线（墙钟，来自会话时间戳）
| 时间(北京) | 事件 |
|---|---|
| 14:15 | standard 会话创建 |
| 14:16 | router 会话创建 |
| 15:57 | anchored、zero 会话创建（用户扩为四路并行） |
| 15:57 | standard 完成（wall 101.9m）→ PASS |
| 16:43 | anchored 完成（wall 46.7m）→ PASS |
| 16:51 | zero 完成（wall 53.7m）→ PASS |
| 16:56 | router 被用户中断（wall 160.1m，brute2 O(n³) 死路）|

## 4. 结果总览

| 项 | DSH本体·Standard | xiaobright·Anchored | xiaobright·Zero Anchored | yjh051108·Router |
|---|---|---|---|---|
| 结果 | ✅ PASS | ✅ PASS | ✅ PASS | ❌ 中断 |
| 答案 | 4439835458570 | 4439835458570 | 4439835458570 | — |
| steps | 89 | 98 | 163 | 104 |
| 输出 token | 272,418 | 125,586 | 133,960 | 274,098 |
| 未缓存入 token | 102,922 | 63,516 | 45,448 | 197,351 |
| 缓存读 token | 19,357,312 | 9,673,472 | 14,820,224 | 27,706,496 |
| LLM 耗时 | 57.4m | 38.3m | 43.6m | 61.9m |
| 工具耗时 | 43.8m | ~8.4m | 9.8m | ~98.2m |
| 总耗时(墙钟) | 101.9m | 46.7m | 53.7m | 160.1m |
| 折算成本 | ¥7.04 | ¥3.43 | ¥4.24 | ¥8.74 |
| 产物文件 | 26 | 35 | 76 | 46 |

*成本=官方 API 单价折算（缓存命中 ¥0.15/M、未命中 ¥4.5/M、输出 ¥13.5/M）；实际 go 订阅制 $10/月。

## 5. 分项审议

### 5.1 解题思路（四路独立收敛同一数学核心）
最小包围正方形边长=整数 m ⟺ 三角形存在整数高 m 且相关量构成毕氏分解（b²=u²+m²、c²=(a−u)²+m²）。
- Standard：M(θ) 严格推导 → Case A/B → (n+d√W)/D 零浮点比较 → Aa+平衡族 → m² 因子对枚举
- Anchored：有限候选方向 → A 类(共享直角边)+B 类(补边毕氏) → Euclid 生成 → 初筛+精确判定
- Zero Anchored：三类候选 → sympy 分类(axis 高=m/corner 三边毕氏) → 双管线求和
- Router：三类候选 → 解析枚举 F/C 型(final.c 接近成熟) → 未闭环 → 退回暴力死路

### 5.2 验证量审议
| 模式 | 判定 | 依据 |
|---|---|---|
| Standard | 充足(少量冗余) | 6 类互补手段：检查点×3、独立 brute 交叉 n=3000/5000、随机300大m、全因子穷举、钝角排除、假设检验；spotcheck 重叠属探索增量 |
| Anchored | 充分(性价比最优) | 三套独立实现(long double/cpp_int/U256)+zeroeq 变体一致、检查点×3；重复为渐进加强 |
| Zero Anchored | 过度(有效) | 每条解 mpmath 50 位重判(0 失配)、多层检查点、边界专项；~1/4 文件试探废弃，高成本低增量 |
| Router | 失衡(方向错误) | 前期多容差重复验证过度；后期押错方向(暴力 oracle 续命)，final.c 未完成检查点对照 |

补充：口头 check/verify 词频/百步 standard 6.2、router 7.1 vs anchored 1.5、zero 1.1——口头验证词多≠验证扎实；验证多少≠耗时多少（zero 验证密度更高但用高效精确算法，standard 用 O(n³) 暴力验证所以贵）。

### 5.3 思维链路分析
人称二分：Standard/Router=react 单数(I 441/405、let me 239/167、hmm/wait 密集)；Anchored/Zero=spec 集体(We 380/377、let me≈0、let's 18/520)。
格式：Standard 散文+内联公式；Anchored 大段推理(推理:输出≈4:1)；Zero 规划祈使("We need…Let's plan")；Router 边走边推翻。
高频词：均几何+枚举+验证词；Standard 有 balanced/aa、Anchored 有 mbs/altitude/orientation、Zero 有 corner/axis/base/diagonal、Router 有 flush/corner。
check/verify 信号：Standard 488/66、Anchored 95/54、Zero 99/75、Router 650/87。

### 5.4 程序写法与效率
- Standard：formula.cpp 生产级(SPF+因子递归+__int128+自研BigInt+哈希去重)、explore.py 结构最佳；缺点：BigInt 重复粘贴 3 份、无断言
- Anchored：工程最扎实——O(Σd(s)²) 非暴力、__int128+U256 精确比较、三套独立 filter 交叉
- Zero Anchored：full_solve.cpp 判定零浮点、21 位打包去重、早停；scipy/mpmath/sympy 分工
- Router：brute2.c O(n³) 死路(4.7e17 次)且 200 行手写 u256 过度工程；final.c 本可跑 1e6 但未闭环；dbg 系列反映大整数相等判定泥潭

### 5.5 成本与耗时
- 折算成本：Anchored ¥3.43 < Zero ¥4.24 < Standard ¥7.04 < Router ¥8.74；四路合计 ¥23.45
- 总耗时：Anchored 46.7m < Zero 53.7m < Standard 101.9m < Router 160.1m
- 耗时差异主因：输出 token 量（Standard 272K vs Zero 134K）+ 工具执行（Standard 暴力交叉 43.8m vs Zero 高效验证 9.8m；Router 暴力空转 ~98m）

## 6. 横向对比（压缩，**加粗=最优**）

| 项 | Standard | Anchored | Zero Anchored | Router |
|---|---|---|---|---|
| 结果 | ✅ | ✅ | ✅ | ❌ |
| 输出 token | 272,418 | **125,586** | 133,960 | 274,098 |
| 未缓存入 | 102,922 | 63,516 | **45,448** | 197,351 |
| 缓存读 | 19.36M | **9.67M** | 14.82M | 27.71M |
| LLM 耗时 | 57.4m | **38.3m** | 43.6m | 61.9m |
| 总耗时 | 101.9m | **46.7m** | 53.7m | 160.1m |
| 成本 | ¥7.04 | **¥3.43** | ¥4.24 | ¥8.74 |
| 验证量 | 充足 | **充分** | 过度 | 失衡 |
| 工程 | 高效/重复 | **最扎实** | 零浮点 | 未闭环 |

## 7. 结论

1. 模型能力足够：三路独立 PASS、答案与权威一致、验证习惯可靠（无"样例过但答案错"翻车）
2. **Anchored 全面最优**：¥3.43/46.7m/工程最扎实/验证性价比最高
3. 人格风格是强预测因子：spec(We) 两路省且成功；react(I/let me) 两路 270K+ token，Router 失败
4. Router 失败=有解法没闭环：final.c 接近正确但未验证，退回暴力死路；实证其论文"选错人格掉分"
5. 对用户建议：数学/推导类任务优先 Anchored；Router 当前自动路由不适合数学任务（可显式 dev_router_mode spec）

## 8. 附录

### 8.1 数据源
- 会话日志：<DSH_HOME>/sessions/<workspace-dir-998-{mode}>/<sessionId>/session.jsonl.zstd
  - standard=session-3545d7df（3.08MB）、anchored=session-c2f021ad（1.88MB）、zero=session-80fde740（2.08MB）、router=session-91a78d2e（3.21MB）
- token/统计：<DSH_HOME>/storages/session_projcache.json
- 监控历史：<repo>/work/pe998-eval/monitor-log.txt

### 8.2 产物备份
- <repo>/work/pe998-eval/runs/{standard,anchored,zero,router}-run1/pe998-eval/（26/35/76/46 文件）

### 8.3 关键脚本
- <repo>/work/pe998-eval/grade.py（判分）、monitor.py（监控）、analysis_tool.py（日志分析）、Euler998.py（参考实现）、brute.py（自研暴力，未通过检查点，弃用）

### 8.4 验证基准
- 4439835458570（eulersolve 实现过检查点 + lucky-bai 答案库，双源一致）
- 检查点：T(40)=346、T(400)=76402、T(2000)=3237036（官方题面给出）

