# -*- coding: utf-8 -*-
"""PE998 四路评测监控：请求数(以 steps 为代理)/token/完成/超限检测。
用法: python monitor.py [--interval 30] [--limit 1500] [--once]
"""
import argparse, json, os, pathlib, sys, time

DSH_HOME = pathlib.Path(os.environ.get('DSH_HOME', pathlib.Path.home() / '.dsh'))
PROJCACHE = DSH_HOME / 'storages' / 'session_projcache.json'
WORKSPACE_DB = DSH_HOME / 'storages' / 'workspace.json'
MODES = {'standard', 'anchored', 'zero', 'router'}

def load_json(p):
    try:
        return json.load(open(p, encoding='utf-8'))
    except Exception:
        return None

def workspace_to_mode(path):
    p = path.replace('\\', '/')
    for m in MODES:
        if f'DSH Workspace-998-{m}' in p:
            return m
    return None

def snapshot():
    out = {}
    proj = load_json(PROJCACHE)
    wsdb = load_json(WORKSPACE_DB)
    # map sessionId -> workspace path
    ws_of = {}
    if wsdb:
        for wid, w in (wsdb.get('tables', {}).get('workspaces', {}) or {}).items():
            for sid in w.get('sessionIds', []):
                ws_of[sid] = w.get('path', '')
    if not proj:
        return out
    sessions = proj.get('tables', {}).get('sessions', {}) or {}
    for sid, ent in sessions.items():
        ws = ws_of.get(sid, '')
        mode = workspace_to_mode(ws)
        rows = ent.get('rows', {})
        stats = (rows.get('sessionStats') or {}).get('val', {})
        usage = (rows.get('tokenUsage') or {}).get('val', {})
        totals = usage.get('totals', {})
        out[sid] = {
            'mode': mode,
            'workspace': ws,
            'steps': stats.get('steps', 0),
            'turns': stats.get('turns', 0),
            'outputTokens': totals.get('outputTokens', 0),
            'inputTokens': totals.get('uncachedInputTokens', 0),
            'title': (rows.get('title') or {}).get('val', ''),
        }
    return out

def check_answer(mode):
    p = pathlib.Path(os.environ.get('PE998_WS_ROOT', 'DSH Workspace-998-')) / f'{mode}' / 'pe998-eval' / 'answer.txt'
    if p.exists():
        return p.read_text(encoding='utf-8', errors='ignore').strip()[:80]
    return None

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--interval', type=int, default=30)
    ap.add_argument('--limit', type=int, default=1500, help='每会话请求上限(以 steps 计)')
    ap.add_argument('--once', action='store_true')
    args = ap.parse_args()
    while True:
        t = time.strftime('%H:%M:%S')
        snaps = snapshot()
        lines = [f'[{t}] PE998 监控 (limit={args.limit} steps)']
        for sid, s in sorted(snaps.items(), key=lambda kv: (kv[1]['mode'] or 'zz', kv[0])):
            if s['mode'] is None:
                continue
            ans = check_answer(s['mode'])
            flag = 'DONE' if ans else ('OVER-LIMIT!' if s['steps'] >= args.limit else '')
            lines.append(
                f"  {s['mode']:<9} steps={s['steps']:>5} out={s['outputTokens']:>9} "
                f"in={s['inputTokens']:>10} ans={ans!r} {flag}"
            )
        print('\n'.join(lines), flush=True)
        # 检查所有四路 answer
        for m in MODES:
            a = check_answer(m)
            if a:
                print(f'  * {m}: answer.txt = {a!r}', flush=True)
        if args.once:
            return
        time.sleep(args.interval)

if __name__ == '__main__':
    main()
