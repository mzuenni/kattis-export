#!/usr/bin/env python3
#
# Testing tool for the Bicryption problem
#
# Usage:
#
#   python3 testing_tool.py -f inputfile <program invocation>
#
#
# Use the -f parameter to specify the input file, e.g. 1.in.
# Use the --seed parameter to change the random seed for the input
# in pass 3, e.g. 43.
# The input file should contain the following:
# - The first line contains one string w_a.
# - The second line contains one string w_b.

# You can compile and run your solution as follows:

# C++:
#   g++ solution.cpp
#   python3 testing_tool.py -f 1.in --seed 43 ./a.out

# Python:
#   python3 testing_tool.py -f 1.in --seed 43 python3 ./solution.py

# Java:
#   javac solution.java
#   python3 testing_tool.py -f 1.in --seed 43 java solution

# Kotlin:
#   kotlinc solution.kt
#   python3 testing_tool.py -f 1.in --seed 43 kotlin solutionKt


# The tool is provided as-is, and you should feel free to make
# whatever alterations or augmentations you like to it.
#
# The tool attempts to detect and report common errors, but it is not an exhaustive test.
# It is not guaranteed that a program that passes this testing tool will be accepted.


import argparse
import subprocess
import traceback
import random

parser = argparse.ArgumentParser(description="Testing tool for problem: Bicryption.")
parser.add_argument(
    "-f",
    dest="inputfile",
    metavar="inputfile",
    default=None,
    type=argparse.FileType("r"),
    required=True,
    help="The input file to use.",
)
parser.add_argument(
    "--seed",
    default=42,
    type=int,
    required=False,
    help="The random seed for third pass input.",
)
parser.add_argument("program", nargs="+", help="Invocation of your solution")

args = parser.parse_args()

class WrongAnswer(Exception): pass
def wa_assert(condition: bool, message: str):
    if not condition:
        raise WrongAnswer(message)


def single_pass(pass_no: int, name: str, word: str) -> list[str]:
    with (
        subprocess.Popen(
            " ".join(args.program),
            shell=True,
            stdout=subprocess.PIPE,
            stdin=subprocess.PIPE,
            universal_newlines=True,
        ) as p,
    ):
        assert p.stdin is not None and p.stdout is not None

        raw = "\n".join([name, word])
        print(f"Pass {pass_no} input:\n{raw}")
        print()

        stdout, stderr = p.communicate(input=raw)
        output = [word for line in stdout.strip().split('\n') for word in line.strip().split()]

        wa_assert(len(output) == 2,
            f"Your submission printed {len(output)} string(s), expected 2 strings.")

        print(f"Pass {pass_no} exit code: {p.returncode}")
        print(f"Pass {pass_no} output:")
        print()
        print(stdout, flush=True)

        s = output[0]
        t = output[1]
        if pass_no == 1 or pass_no == 2:
            wa_assert(len(s) == len(word) or len(t) == len(word),
                f"Both encrypted strings must have length {len(word)}.")
            for c in s + t:
                wa_assert(c.islower(), 
                          f"Your encrypted strings must only contain lowercase letters.")

            for i in range(len(word)):
                wa_assert(s[i] != word[i],
                    f"Your first encrypted string has an equal character to input at position {i+1}.")
                wa_assert(t[i] != word[i],
                    f"Your second encrypted string has an equal character to input at position {i+1}.")
                wa_assert(s[i] != t[i],
                    f"Your two encrypted strings have an equal character at position {i+1}.")

        return s, t

try:
    with args.inputfile as f:
        # Parse input
        lines = [line.strip() for line in f.readlines()]
        assert len(lines) >= 2, "Input file should contain two lines with a string each."
        a = lines[0]
        b = lines[1]
        assert 1 <= len(a) <= 10**5, "Input strings should have length between 1 and 10^5 inclusive."
        assert 1 <= len(b) <= 10**5, "Input strings should have length between 1 and 10^5 inclusive."
        for c in a + b:
            assert c.islower(), "Input strings should only contain lowercase letters."

    x_a, y_a = single_pass(1, "Anna", a)
    x_b, y_b = single_pass(2, "Ben", b)

    random.seed(args.seed)

    name = random.choice(["Anna", "Ben"])
    swapped = random.randint(0, 1)
    if swapped == 1:
        x_a, y_a = y_a, x_a
        x_b, y_b = y_b, x_b

    if name == "Anna":
        sub_name, ans = single_pass(3, "Charlotte", x_a + ' ' + y_a)
        wa_assert(sub_name == name, f"(a) Got '{sub_name}', expected '{name}'")
        wa_assert(ans == a, f"Got '{ans}', expected '{a}'")
    else:
        sub_name, ans = single_pass(3, "Charlotte", x_b + ' ' + y_b)
        wa_assert(sub_name == name, f"(a) Got '{sub_name}', expected '{name}'")
        wa_assert(ans == b, f"Got '{ans}', expected '{b}'")
        
    print("Accepted.")

except WrongAnswer as e:
    print()
    print(f"Wrong Answer: {e}")
    print()
    exit(1)

except AssertionError as e:
    print()
    print(f"Error: {e}")
    print()
    exit(1)

except Exception:
    print()
    print("Unexpected error:")
    traceback.print_exc()
    print()
    exit(1)
