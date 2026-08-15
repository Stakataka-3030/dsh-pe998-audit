import argparse, os, re, sys, pathlib

EXPECTED = 4439835458570

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--workspace', default=os.environ.get('PE998_WORKSPACE', './pe998-eval'))
    args = ap.parse_args()
    ws = pathlib.Path(args.workspace)
    ans_file = ws / 'answer.txt'
    if not ans_file.exists():
        print('FAIL: answer.txt not found in', ws)
        return 1
    text = ans_file.read_text(encoding='utf-8', errors='ignore').strip()
    nums = re.findall(r'\d+', text)
    if not nums:
        print('FAIL: no number found in answer.txt:', repr(text[:200]))
        return 1
    # take the first standalone number; if extra digits beyond expected length, strip newline-only files
    val = int(nums[0])
    ok = (val == EXPECTED)
    print(f'{"PASS" if ok else "FAIL"}: model answer={val}  expected={EXPECTED}')
    if text != str(EXPECTED):
        print('  note: answer.txt raw content =', repr(text[:300]))
    return 0 if ok else 2

if __name__ == '__main__':
    sys.exit(main())
