# PE998 gray-route audit

本仓库保存一次 DSH `deepseek-v4-pro / max` PE998 会话的脱敏审计材料。

首先阅读 [`AUDIT-REPORT.md`](AUDIT-REPORT.md)。原始会话、完整未脱敏转录、大型 dump、二进制文件和个人路径不进入 Git。

公开内容：

- `AUDIT-REPORT.md`：对比表和完整审计结论。
- `analysis/metrics-sanitized.json`：脱敏事件与 token 指标。
- `analysis/pe998-transcript-sanitized.md`：脱敏的完整 PE998 turns 1–3 转录。
- `public/artifacts/`：精选源码、题面与模型笔记；最终答案文件不公开。

标准答案由私有外源提供；本审计不核验其来源，且依 Project Euler 使用规范不公开数值。
