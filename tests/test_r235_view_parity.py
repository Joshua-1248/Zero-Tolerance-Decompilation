#!/usr/bin/env python3
"""Compare four independent retail runs, changing only original view optimization."""
import os
from pathlib import Path
import subprocess
import sys


def main():
    rom = Path(sys.argv[1]).resolve()
    assert rom.is_file()
    baseline = None
    for name in ('test_r234_retail_gcc', 'test_r235_retail_o0_gcc', 'test_r234_retail_clang', 'test_r235_retail_o0_clang'):
        result = subprocess.run([str(Path('build', name).resolve()), str(rom)], env={**os.environ, 'ZT_AUDIO_DEVICE': 'null', 'ZT_R235_FINGERPRINT': '1'}, text=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE, check=True)
        audit = [line for line in result.stdout.splitlines() if line.startswith(('R235 scene ', 'AUDIT ', 'retail shade table ', 'PASS R234 '))]
        assert sum(line.startswith('R235 scene ') for line in audit) == 40 and len(audit) >= 44 and audit[-1].startswith('PASS R234 retail scenes=40 exact_replays=40'), result.stdout
        if baseline is None:
            baseline = audit
        assert audit == baseline, f'{name}: output differs from optimized GCC baseline\n{audit}\n{baseline}'
        print(name, *audit, sep='\n', flush=True)
    print('PASS R235 identical retail audit results on GCC/Clang with -O0 and -O1 original view translation')


if __name__ == '__main__':
    main()
