#!/usr/bin/env bash

test()
{
	local s="./computor \"$1\""
	echo "$s"
	bash -c "$s"
	echo "-------------"
}

test "5 * X^0 + 4 * X^1 - 9.3 * X^2 = 1 * X^0"

test "5 * X^0 + 4 * X^1 = 4 * X^0"

test "8 * X^0 - 6 * X^1 + 0 * X^2 - 5.6 * X^3 = 3 * X^0"

test "6 * X^0 = 6 * X^0"

test "10 * X^0 = 15 * X^0"

test "1 * X^0 + 2 * X^1 + 5 * X^2 = 0"

test "1 * X^0 - 3 * X^0 + 2X^2 = 0"

test "1 * X^2 = 0"

test "1 * X^2 + 1 * X^0 = 0"

# Cubic with three distinct real roots: 1, 2, 3.
test "X^3 - 6 * X^2 + 11 * X - 6 = 0"

# Cubic with one real root and a complex conjugate pair.
test "X^3 + X + 1 = 0"

# Cubic with one simple root and one repeated root: -2, 1, 1.
test "X^3 - 3 * X + 2 = 0"

# Cubic with a triple root at zero.
test "X^3 = 0"

# Non-monic cubic with three distinct roots: -2, 1, 2.
test "2 * X^3 - 2 * X^2 - 8 * X + 8 = 0"

# Cubic with missing terms and one real root: 1.
test "X^3 - 1 = 0"
