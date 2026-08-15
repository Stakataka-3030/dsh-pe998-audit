# -*- coding: utf-8 -*-
"""PE998 会话日志分析工具。用法: python analysis_tool.py --mode standard"""
import argparse, json, os, re
from collections import Counter
import zstandard as zstd

import os, glob as _glob
BASE = os.path.join(os.path.expanduser(os.environ.get('DSH_HOME', '~/.dsh')), 'sessions')
SESSIONS = {
    'standard': 'session-3545d7df-880b-4c94-9df1-44481eda48c4',
    'anchored': 'session-c2f021ad-74b8-422e-a4ff-7aab9a34b0e2',
    'zero': 'session-80fde740-a167-4cc3-b18d-b2adaa030a3e',
    'router': 'session-91a78d2e-098c-4158-8792-5eabd23e4a93',
}
OUT = os.environ.get('ANALYSIS_OUT', './analysis')
STOP = set('''the a an and or but if then else of to in on for with as at by from is are was were be been being this that these those it its it's have has had do does did not no nor so such only just about into over under out up down all any can could should would will may might must shall your you yours we our ours us i me my mine he she they them their theirs who whom whose what which when where why how there here than then'''.split())

def decode_log(mode):
    sid = SESSIONS[mode]
    cands = _glob.glob(os.path.join(BASE, f'*998-{mode}*', sid, 'session.jsonl.zstd'))
    if not cands:
        raise FileNotFoundError(f'no session log for {mode}')
    f = cands[0]
    dctx = zstd.ZstdDecompressor()
    with open(f, 'rb') as fh:
        data = dctx.stream_reader(fh).read()
    lines = [l for l in data.decode('utf-8', 'ignore').splitlines() if l.strip()]
    return [json.loads(l) for l in lines]

def text_of(event):
    d = event.get('data', {})
    msg = d.get('message', {})
    parts = []
    for c in msg.get('content', []):
        t = c.get('type')
        if t in ('text', 'reasoning', 'thinking'):
            parts.append(str(c.get('text', '')))
    return '\n'.join(parts)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--mode', required=True)
    ap.add_argument('--sample', type=int, default=3)
    args = ap.parse_args()
    mode = args.mode
    events = decode_log(mode)
    outdir = os.path.join(OUT, mode)
    os.makedirs(outdir, exist_ok=True)

    counter = Counter(e.get('type') for e in events)
    assistant_texts = []
    tool_calls = []
    user_msgs = []
    for e in events:
        t = e.get('type')
        if t == 'assistant/message':
            txt = text_of(e)
            if txt.strip():
                assistant_texts.append(txt)
        elif t == 'tool/call':
            d = e.get('data', {})
            tool_calls.append((d.get('name', '?'), d.get('seq', 0)))
        elif t == 'user/message':
            user_msgs.append(text_of(e)[:500])

    all_text = '\n'.join(assistant_texts)
    words = re.findall(r"[A-Za-z']+", all_text)
    wc = Counter(w.lower() for w in words)
    highfreq = [(w, c) for w, c in wc.most_common(80) if w not in STOP and len(w) > 1][:30]

    signals = {}
    for pat, label in [
        (r'\bwe\b', 'we(lower)'), (r'\bWe\b', 'We(cap)'), (r'\blet me\b', 'let me'),
        (r"\blet's\b", "let's"), (r'\bour\b', 'our'), (r'\bThe\b', 'The(cap)'),
        (r'\bI\b', 'I(cap)'), (r"\bI'm\b", "I'm"), (r"\bI'll\b", "I'll"),
        (r'\byou\b', 'you'), (r"\bwe'll\b", "we'll"), (r"\bwe're\b", "we're"),
        (r'\bthe model\b', 'the model'), (r'\bassistant\b', 'assistant'),
        (r'\buser\b', 'user'), (r'\bthink\b', 'think'), (r'\bverify\b', 'verify'),
        (r'\bcheck\b', 'check'), (r'\bguess\b', 'guess'), (r'\bhypothes', 'hypothes'),
    ]:
        signals[label] = len(re.findall(pat, all_text))

    tool_names = [n for n, _ in tool_calls]
    tool_counter = Counter(tool_names)

    n = len(assistant_texts)
    idxs = sorted(set(list(range(min(args.sample, n))) + list(range(max(0, n - args.sample), n))))
    if n > 2 * args.sample:
        idxs = sorted(set(idxs + [n // 2]))
    sample_texts = [(i, assistant_texts[i][:800]) for i in idxs]

    with open(os.path.join(outdir, 'stats.json'), 'w', encoding='utf-8') as f:
        json.dump({
            'mode': mode, 'event_count': len(events), 'event_types': dict(counter),
            'assistant_messages': n, 'total_assistant_chars': len(all_text),
            'tool_calls': len(tool_calls), 'tool_counter': dict(tool_counter),
            'signals': signals, 'highfreq': highfreq,
        }, f, ensure_ascii=False, indent=1)
    with open(os.path.join(outdir, 'tool_sequence.txt'), 'w', encoding='utf-8') as f:
        f.write(' '.join(f'{i}:{name}' for i, name in enumerate(tool_names)))
    with open(os.path.join(outdir, 'thoughts_sample.txt'), 'w', encoding='utf-8') as f:
        for i, txt in sample_texts:
            f.write(f'===== msg #{i} =====\n{txt}\n\n')
    with open(os.path.join(outdir, 'user_msgs.txt'), 'w', encoding='utf-8') as f:
        for i, u in enumerate(user_msgs):
            f.write(f'===== user #{i} =====\n{u}\n\n')

    print(f'[{mode}] events={len(events)} assistant_msgs={n} chars={len(all_text)} tool_calls={len(tool_calls)}')
    print('  event_types:', dict(counter))
    print('  tools:', dict(tool_counter))
    print('  signals:', signals)
    print('  top20:', highfreq[:20])
    print('  output ->', outdir)

if __name__ == '__main__':
    main()
