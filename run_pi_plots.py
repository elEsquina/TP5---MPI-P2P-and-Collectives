import argparse
import os
import re
import subprocess
import csv
import matplotlib.pyplot as plt

def run(cmd):
    p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, check=True)
    return p.stdout

def parse_time(s):
    m = re.search(r'time=([0-9\.eE+-]+)', s)
    if not m:
        raise ValueError('time not found')
    return float(m.group(1))

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--n', type=int, default=100000000)
    ap.add_argument('--procs', type=str, default='1,2,4,8,16')
    ap.add_argument('--out_dir', type=str, default='TP5')
    args = ap.parse_args()
    os.makedirs(args.out_dir, exist_ok=True)
    bin_path = os.path.join(args.out_dir, 'ex5_pi')
    subprocess.run(['mpicc', '-O2', 'TP5/ex5_pi.c', '-o', bin_path], check=True)
    procs = [int(x) for x in args.procs.split(',') if x.strip()]
    rows = []
    for p in procs:
        out = run(['mpirun', '-np', str(p), bin_path, str(args.n)])
        tm = parse_time(out)
        rows.append((p, tm))
    csv_path = os.path.join(args.out_dir, 'pi_bench.csv')
    with open(csv_path, 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['procs', 'time'])
        for r in rows:
            w.writerow(r)
    times = {p: tm for p, tm in rows}
    if 1 not in times:
        return
    base = times[1]
    xs = []
    speed = []
    eff = []
    for p in procs:
        if p in times:
            s = base / times[p]
            xs.append(p)
            speed.append(s)
            eff.append(s / p)
    plt.figure()
    plt.plot(xs, speed, marker='o')
    plt.xscale('log', base=2)
    plt.xticks(xs, [str(x) for x in xs])
    plt.xlabel('Processes')
    plt.ylabel('Speedup')
    plt.title('MPI Pi Speedup')
    plt.tight_layout()
    plt.savefig(os.path.join(args.out_dir, 'tp5_pi_speedup.png'), dpi=150)
    plt.close()
    plt.figure()
    plt.plot(xs, eff, marker='o')
    plt.xscale('log', base=2)
    plt.xticks(xs, [str(x) for x in xs])
    plt.xlabel('Processes')
    plt.ylabel('Efficiency')
    plt.title('MPI Pi Efficiency')
    plt.tight_layout()
    plt.savefig(os.path.join(args.out_dir, 'tp5_pi_efficiency.png'), dpi=150)
    plt.close()

if __name__ == '__main__':
    main()
