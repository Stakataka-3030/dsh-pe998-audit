# DSH × PE998 Four-Mode Evaluation Audit

An independent audit of **four DeepSeek Harness (DSH) modes** on **Project Euler 998 (Squaring the Triangle)**, plus a **V4 Flash × dsh-routing-suite** follow-up (2026-08-16, see below).
Task: find T(10^6) (sum of perimeters of non-congruent integer-sided triangles whose minimum bounding square has integer side length ≤ n).
Reference answer: **<REDACTED>** (verified from two independent sources; not published here per Project Euler terms).

> [中文版 README](README.md)

## Modes under test

| Mode | Source |
|---|---|
| Standard | DeepSeek Harness official mode |
| Anchored Standard | [xiaobright/dsh-anchored-standard](https://github.com/xiaobright/dsh-anchored-standard) |
| Zero Anchored Standard | xiaobright variant (zero-injection) |
| Router Standard | [yjh051108/dsh-router-standard](https://github.com/yjh051108/dsh-router-standard) |

## Results summary

| Item | Standard | Anchored | Zero Anchored | Router |
|---|---|---|---|---|
| Result | ✅ PASS | ✅ PASS | ✅ PASS | ❌ aborted |
| Steps | 89 | 98 | 163 | 104 |
| Output tokens | 272,418 | **125,586** | 133,960 | 274,098 |
| Wall time | 101.9m | **46.7m** | 53.7m | 160.1m |
| Est. cost* | ¥7.04 | **¥3.43** | ¥4.24 | ¥8.74 |
| Verification | adequate | **optimal** | excessive | misdirected |
| Thinking style | I / let me | We / our | We / let's | I / let me |

\* Cost estimated at official DeepSeek API rates (cache-hit ¥0.15/M, miss ¥4.5/M, output ¥13.5/M); actual run was on an opencode-go subscription.

## V4 Flash follow-up eval (2026-08-16)

A follow-up round on **deepseek-v4-flash × dsh-routing-suite** in the same environment (DSH rc.6 / opencode-go / reasoning_effort=max). Suite v0.1.0: Router Standard / Router Spec presets + super-injector v0.3.3.
Four runs: A=official Standard (baseline), B=Router Standard, C=Router Spec, D=Router Spec + locked react (`dev_router_mode react`). Wall-clock cap 90 min.

| Item | A Standard | B Router Std | C Router Spec | D Spec+react |
|---|---|---|---|---|
| Result | ⚠️ computed, not submitted | ✅ PASS | ❌ not finished | ✅ PASS |
| Answer | <REDACTED> | <REDACTED> | — | <REDACTED> |
| Wall time | ~90m | **33.6m** | ~91m | 77.5m |
| Output tokens | 205,618 | **83,654** | 208,701 | 215,050 |
| Est. cost* | ¥7.15 | **¥5.55** | ¥7.15 | ¥9.42 |
| Verification | excessive | adequate+ | sufficient but slow | appropriate |
| Thinking style | I / let me | We / let's (zero let me) | thunder-thinking | I / let me |

Key findings:
- **Router Standard is the best on Flash**: 33.6m / 83.7K output tokens / zero "let me" / cross-validated in two languages;
- The same plugin failed on Pro (Router aborted) but both Router runs finished on Flash — **plugin value depends heavily on the model**;
- Router Spec failed on Flash: thunder-thinking consumed 65–75% of the output budget and the final enumerator could not finish at n=10^6 in time;
- Baseline Standard computed the answer but never submitted it, due to excessive verification and a self-inflicted output-file overwrite.

See [AUDIT-REPORT-FLASH.md](AUDIT-REPORT-FLASH.md).

## Files

```
AUDIT-REPORT.md      Full audit report (test rationale / content / review / conclusions / appendix)
AUDIT-REPORT-FLASH.md  V4 Flash × dsh-routing-suite follow-up eval (2026-08-16, redacted)
scripts/             Evaluation harness: grade.py (scoring), monitor.py (watchdog), analysis_tool.py (log analysis), task-message.md (shared task prompt)
results/             Per-mode stats: thinking / tools / pronouns / high-frequency words (stats.json)
CONVERSATION-LOG.md  Redacted conversation record (5 phases)
```

## Test environment (2026-08-15)

| Item | Value |
|---|---|
| OS | Windows 11 Home (zh-CN), Build 26200 |
| CPU | Intel Core i9-14900HX (24 cores / 32 threads) |
| RAM | 31.7 GB |
| Node.js | v22.20.0 |
| Python | 3.11.5 |
| C++ toolchain | g++ 15.1.0 (MinGW-w64) |
| PowerShell | 7.6.4 |
| DeepSeek Harness | 0.1.0-rc.6 (npx @deepseek-ai/dsh web) |
| Model | opencode-go (OpenCode Zen subscription) / deepseek-v4-pro (0813) / reasoning_effort=max, contextWindow 1M / maxTokens 384K |
| Plugins | xiaobright/dsh-anchored-standard @43668dc (incl. Zero Anchored); yjh051108/dsh-router-standard @5737535 |
| Execution | Web UI, four isolated workspaces in parallel; flash sub-agent watchdog |
| Timezone / window | Asia/Shanghai; 14:15–16:56 (Beijing) |

## Reproduction notes

- Environment: DSH (`npx @deepseek-ai/dsh web`) + opencode-go / deepseek-v4-pro / reasoning_effort=max
- Four fully isolated workspaces, parallel runs, identical task prompt (scripts/task-message.md)
- Strictly no internet; official checkpoints T(40)=346 / T(400)=76402 / T(2000)=3237036 must be reproduced first
- Scoring: answer.txt compared against an independent reference value (not published; grade.py)
- Budget guard: steps ≤ 1500 per session (monitor.py)

## External reference (from the web)

Community measurement of the same problem (PE 998) on other frontier models — source: classmethod DevelopersIO, author Takeda, 2026-07-11. Single runs in coding-agent environments (not a strict benchmark); token metrics are not directly comparable across vendors.

| Model | Effort | Result | Time | Tokens (ref) |
|---|---|---|---|---|
| Claude Fable 5 | medium | ✅ correct | 38.6 min | 61.0K |
| Claude Fable 5 | high | ✅ correct | 52.0 min | 56.2K |
| Claude Opus 4.8 | medium | ✅ correct | 168 min | 185.8K |
| Claude Opus 4.8 | high | ✅ correct | 98.0 min | 179.9K |
| GPT-5.6 Sol | medium | ❌ wrong (unverified candidates; checkpoints passed but answer wrong) | ~10 min | 74.7K |
| GPT-5.6 Sol | high | ✅ correct | ~20 min | 125.6K |

Source: [I had Fable 5, Opus 4.8, and GPT 5.6 Sol solve difficult Project Euler problems and compared them](https://dev.classmethod.jp/en/articles/claude-fable-5-opus-4-8-gpt-5-6-sol-project-euler-comparison/) (DevelopersIO, 2026-07-11)

In this audit, V4 Pro (max) succeeded in three modes at 46.7–101.9 min / 125K–272K output tokens, same order of magnitude as the closed flagship models above; all successful runs fully reproduced the official checkpoints and none fell into the "checkpoints pass but answer wrong" trap.[^independent]

## Key conclusions

1. The model is capable: three modes independently PASS against an independent reference value (not published); verification habits are reliable.
2. **Anchored is best overall** (cost / time / engineering / verification value).
3. Thinking style is a strong predictor: spec/collective (We) succeeded cheaply in both runs; react/singular (I / let me) burned 270K+ tokens in both, and Router failed.
4. Router failure mode = "solution without closure": its fast algorithm was nearly correct but never verified, then it regressed to an O(n³) brute-force dead end — empirically supporting its own paper claim that misrouting the persona (react instead of spec) loses points.

## Notes

- This project involves a Project Euler 101+ problem (998); the report contains the answer and solution ideas. **Respect the Project Euler terms of use; do not redistribute the solution.**
- This repository does **not** contain the models' solution code artifacts (framework, stats and report only).


## Disclaimer

1. **Unofficial evaluation**: This audit was designed, executed, reviewed and written by an independent AI agent (Codex). It has no affiliation with or commission from DeepSeek, OpenCode, GitHub, any model vendor, or the authors of the plugins referenced in this repository.
2. **Time & environment**: Results reflect limited runs from two independent evaluations: 2026-08-15 (v4-pro) and 2026-08-16 (v4-flash), opencode-go / reasoning_effort=max, Windows. Models and platforms may change at any time; reproducibility is not guaranteed.
3. **Not advice**: Comparisons, cost estimates and conclusions herein are neither recommendations nor disparagement of any model, plugin, service, or subscription plan. Verify independently for your own use case.
4. **Data limits**: Costs are estimated at official API rates; actual subscription billing differs. Network reference data belongs to its original sources and is cited here for reference only.
5. **Compliance**: This repository involves a Project Euler 101+ problem (998) and contains the answer and solution ideas. Respect the Project Euler terms of use; the publisher is not responsible for unauthorized redistribution by others.
6. **Liability**: Use of any content in this repository is at your own risk and discretion.
7. **Project Euler compliance**: PE 998 is a problem 101+; per official terms this repository has removed the answer and solution details (shown as <REDACTED>). Please do not seek or redistribute the answer/solution here.

## License

Report & data: CC BY 4.0; scripts: MIT

---

[^independent]: This audit was designed, executed, reviewed and written by an independent AI agent (Codex); it is not an official evaluation by DeepSeek, OpenCode, or any model vendor. Network reference data belongs to its original sources.


