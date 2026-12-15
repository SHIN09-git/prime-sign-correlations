#!/usr/bin/env python3
"""Build absent fine bands from scratch and optionally compare an independent sieve."""
from argparse import ArgumentParser
from pathlib import Path
import json
import subprocess
import sys
from verify import HERE, load_band, require


def compare_stream(output,command):
    with subprocess.Popen(command,stdout=subprocess.PIPE) as process, output.open("rb") as f:
        while True:
            a = f.read(1<<20)
            b = process.stdout.read(1<<20)
            require(a==b, f"independent sieve differs at or before byte {f.tell()}")
            if not a:
                break
        require(process.wait()==0,"independent sieve failed")


if __name__=="__main__":
    p = ArgumentParser(description=__doc__)
    p.add_argument("--dir",type=Path,default=HERE/"data")
    p.add_argument("--from-k",type=int,default=32)
    p.add_argument("--to-k",type=int,default=39)
    p.add_argument("--odd-through",type=int,default=34,
                   help="also run the independent odd-coordinate sieve up to this k")
    a = p.parse_args()
    if not 32<=a.from_k<=a.to_k<=39:
        p.error("require 32 <= from-k <= to-k <= 39")
    z = json.loads((HERE/"bands.json").read_text())
    a.dir.mkdir(parents=True,exist_ok=True)
    for k in range(a.from_k,a.to_k+1):
        row = z[str(k)]
        f = a.dir/f"test{k}.bin"
        params = [str(row[name]) for name in ("lo","g","n")]
        if not f.exists():
            print("wheel",k,file=sys.stderr,flush=True)
            with f.open("xb") as out:
                subprocess.run([str(HERE/"wheel"),*params],stdout=out,check=True)
        load_band(f,row)
        if k<=a.odd_through:
            print("odd",k,file=sys.stderr,flush=True)
            compare_stream(f,[str(HERE/"odd"),*params])
        print("checked",k,file=sys.stderr,flush=True)
