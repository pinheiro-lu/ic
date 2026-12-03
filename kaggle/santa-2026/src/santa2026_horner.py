#!/usr/bin/env python3
"""Fixed-base Horner construction, ascending targets, bases 2..74."""
import argparse, csv, json, hashlib
from pathlib import Path

def solve(starts, targets, limit, base, registers=48):
    assert 2 <= base <= 74 and registers == 48 and starts
    r = starts[:] + [None] * (48-len(starts))
    remaining = set(targets)-set(starts)
    program = []
    if not remaining: return program
    def emit(op, a, b, dst):
        x, y = r[a], r[b]
        assert x is not None and y is not None
        if op == '+': z = x+y
        elif op == '*': z = x*y
        elif op == '/':
            assert y and x % y == 0
            z = x//y
        else: raise ValueError(op)
        assert 1 <= z <= limit
        r[dst] = z
        remaining.discard(z)
        program.append([op,a,b,dst])
    emit('/',0,0,0)
    if not remaining: return program
    maximum = max(remaining)
    # r46 scratch, r47 accumulator, one slot for base if needed.
    C = min(base-1,45 if maximum >= base else 46,maximum)
    for c in range(2,C+1): emit('+',c-2,0,c-1)
    if not remaining: return program
    base_reg = C
    if maximum >= base:
        assert 1 <= base-C <= C
        emit('+',C-1,base-C-1,base_reg)
    def coeff(d):
        assert d > 0
        if d <= C: return d-1
        assert d-C <= C
        emit('+',C-1,d-C-1,46)
        return 46
    for target in sorted(set(targets)):
        if target not in remaining: continue
        n, digits = target, []
        while n:
            n,d = divmod(n,base)
            digits.append(d)
        # Start from the leading coefficient register; no copy needed.
        acc = coeff(digits.pop())
        for d in reversed(digits):
            emit('*',acc,base_reg,47)
            acc = 47
            if d: emit('+',47,coeff(d),47)
        assert target not in remaining
    assert not remaining
    assert len(program) <= 4096
    return program

def verify(starts, targets, limit, registers, program):
    assert len(program) <= 4096
    assert len(json.dumps(program,separators=(',',':')).encode()) <= 131072
    state = starts[:] + [None]*(registers-len(starts))
    covered = set(starts)
    for op,a,b,dst in program:
        assert 0<=a<registers and 0<=b<registers and 0<=dst<registers
        x,y=state[a],state[b]
        assert x is not None and y is not None
        if op=='+': z=x+y
        elif op=='-': z=x-y
        elif op=='*': z=x*y
        elif op=='/':
            assert y and x%y==0
            z=x//y
        else: raise ValueError(op)
        assert 1<=z<=limit
        state[dst]=z
        covered.add(z)
    assert set(targets)<=covered

def load(path):
    with path.open(newline='') as f:
        return [(r['id'],json.loads(r['starting_values']),json.loads(r['targets']),int(r['value_limit']),int(r['registers'])) for r in csv.DictReader(f)]

def read_programs(path):
    with path.open(newline='') as f:
        return {r['id']:json.loads(r['program']) for r in csv.DictReader(f)}

def write_programs(path, programs):
    with path.open('w',newline='') as f:
        w=csv.writer(f); w.writerow(['id','program'])
        for pid,program in programs.items(): w.writerow([pid,json.dumps(program,separators=(',',':'))])

def benchmark(data_path, baseline_path, output_dir, label):
    puzzles=load(data_path); baseline=read_programs(baseline_path)
    assert set(baseline)=={p[0] for p in puzzles}
    totals=dict.fromkeys(range(2,75),0)
    best,hybrid,rows={},{},[]
    for pid,starts,targets,limit,registers in puzzles:
        original=baseline[pid]
        verify(starts,targets,limit,registers,original)
        shortest,winning=None,None
        for b in totals:
            candidate=solve(starts,targets,limit,b,registers)
            # Each candidate is checked for coverage and value range during generation.
            # Independent simulation of the selected portfolios is done below.
            totals[b]+=len(candidate)
            if shortest is None or len(candidate)<len(shortest): shortest,winning=candidate,b
        best[pid]=shortest
        hybrid[pid]=shortest if len(shortest)<len(original) else original
        rows.append([pid,len(targets),winning,len(original),len(shortest),len(hybrid[pid])])
    for name,programs in [('horner',best),('hybrid',hybrid)]:
        path=output_dir/f'{label}_{name}.csv'; write_programs(path,programs)
        saved=read_programs(path)
        for pid,starts,targets,limit,registers in puzzles: verify(starts,targets,limit,registers,saved[pid])
        print(label,name,sum(map(len,saved.values())), 'max',max(map(len,saved.values())), 'sha256',hashlib.sha256(path.read_bytes()).hexdigest(),flush=True)
    with (output_dir/f'{label}_per_puzzle.csv').open('w',newline='') as f:
        w=csv.writer(f); w.writerow(['id','targets','horner_base','v0.2.0','horner','hybrid']); w.writerows(rows)
    with (output_dir/f'{label}_base_scores.csv').open('w',newline='') as f:
        w=csv.writer(f); w.writerow(['base','instructions']); w.writerows(totals.items())
    print(label,'baseline',sum(r[3] for r in rows),'win/tie/loss',sum(r[4]<r[3] for r in rows),sum(r[4]==r[3] for r in rows),sum(r[4]>r[3] for r in rows),'best bases',sorted(totals.items(),key=lambda p:p[1])[:5],flush=True)

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('data',type=Path); p.add_argument('baseline',type=Path)
    p.add_argument('--output-dir',type=Path,default=Path('results')); p.add_argument('--label',default='scored')
    a=p.parse_args(); a.output_dir.mkdir(parents=True,exist_ok=True)
    benchmark(a.data,a.baseline,a.output_dir,a.label)
