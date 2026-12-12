#!/usr/bin/env python3
"""Small deterministic correctness checks for the P||C_max CLI."""

import random
import subprocess
import sys
import tempfile
from pathlib import Path


def run(binary, algorithm, machines, jobs, epsilon=None):
    data = f"{machines} {len(jobs)}\n" + " ".join(map(str, jobs)) + "\n"
    command = [str(binary), "solve", "--algorithm", algorithm, "--input", "-"]
    if epsilon is not None:
        command += ["--epsilon", epsilon]
    result = subprocess.run(command, input=data, text=True, capture_output=True, check=True)
    fields = dict(line.split("=", 1) for line in result.stdout.splitlines())
    assignment = [int(x) - 1 for x in fields["assignment"].split(",")]
    assert fields["valid"] == "true"
    assert len(assignment) == len(jobs)
    loads = [0] * machines
    for j, machine in enumerate(assignment):
        assert 0 <= machine < machines
        loads[machine] += jobs[j]
    makespan = max(loads)
    assert makespan == int(fields["makespan"])
    return fields, makespan


def optimum(machines, jobs):
    best = sum(jobs)
    loads = [0] * machines

    def visit(j):
        nonlocal best
        if j == len(jobs):
            best = min(best, max(loads))
            return
        seen = set()
        for machine in range(machines):
            if loads[machine] in seen:
                continue
            seen.add(loads[machine])
            loads[machine] += jobs[j]
            if max(loads) < best:
                visit(j + 1)
            loads[machine] -= jobs[j]

    visit(0)
    return best


def main():
    binary = Path(sys.argv[1]).resolve()
    cases = [
        (1, [8, 3, 5]),
        (2, [1, 9, 2, 8, 3]),
        (3, [4, 4, 4, 4, 4]),
        (5, [7, 2, 9]),
        (3, [10, 1, 1, 1, 1, 1]),
    ]
    rng = random.Random(20261212)
    for _ in range(12):
        n = rng.randint(2, 7)
        m = rng.randint(1, 4)
        cases.append((m, [rng.randint(1, 15) for _ in range(n)]))

    for machines, jobs in cases:
        opt = optimum(machines, jobs)
        for algorithm in ("ls", "lpt"):
            run(binary, algorithm, machines, jobs)
        for algorithm in ("bnb", "dp"):
            _, value = run(binary, algorithm, machines, jobs)
            assert value == opt, (algorithm, machines, jobs, value, opt)

    fptas_cases = [(2, [8, 7, 6, 5, 4]), (3, [9, 8, 7, 6, 5, 4]),
                   (2, [13, 8, 8, 4, 3])]
    eps_num, eps_den = 1, 10
    for machines, jobs in fptas_cases:
        _, value = run(binary, "fptas", machines, jobs, "1/10")
        opt = optimum(machines, jobs)
        assert value * eps_den <= opt * (eps_den + eps_num), (machines, jobs, value, opt)

    machines, jobs = 3, [8, 7, 6, 5, 4]
    data = f"{machines} {len(jobs)}\n" + " ".join(map(str, jobs)) + "\n"
    with tempfile.TemporaryDirectory() as temp_dir:
        instance_path = Path(temp_dir) / "instance.txt"
        solution_path = Path(temp_dir) / "solution.txt"
        instance_path.write_text(data)
        solved = subprocess.run([str(binary), "solve", "--algorithm", "lpt",
                                 "--input", str(instance_path)],
                                text=True, capture_output=True, check=True)
        solution_path.write_text(solved.stdout)
        verified = subprocess.run([str(binary), "verify", "--input", str(instance_path),
                                   "--solution", str(solution_path)],
                                  text=True, capture_output=True, check=True)
        assert "valid=true" in verified.stdout

    print(f"OK: {len(cases)} instancias; LS/LPT factibles, B&B/PD óptimos, "
          f"FPTAS con cota (1+epsilon) y CLI verify.")


if __name__ == "__main__":
    main()
