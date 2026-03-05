### This code had a naive implementation of matrix rotation, which would overwrite some 
### of the values without caching them first.

### N.B.: I decided that this is intended to be a "pure python" exercise, so I avoided using packages like numpy or
### Pandas that would let me do the rotation in one line :) (I still used itertools for the tests.)
### I changed it to fully rotate a set of 4 values at each stage. This implementation has a caveat with
### any matrix that has an odd-numbered size, since the central value gets "rotated" on itself 4 times.
### This could be checked for and avaoided, but with larger matrices the cost of doing one more check at 
### every step of the loop would add up. I could also make it have separate operations for the middle row+column
### to avoid the extra rotation without a performance hit, but it would make the code messier, so I havent done it :)

### Additionally, I added a way to make this work on any rectangular matrixes. It wasn't clear from the spec if this was needed,
### In-place rotation of non-square matrixes should really be done with more flexible data types. My hacky solution is a mix of
### list comprehension and padding the matrix so it becomes square. This has some extra operations in it compared to just making
### a new data structure (at which point it's no longer in-place rotation).

import math
from itertools import zip_longest

def rotate_in_place(matrix):
    n = len(matrix)
    m = len(matrix[0])
    for r in range(n):
        # check matrix is rectangular, throw out malformed inputs
        assert(len(matrix[r]) == m)
    diff = n-m
    # we pad empty rows to allow for rectangular transforms
    for k in range(-diff):
        matrix.append([0 for _ in range(m)])
    for k in range(diff):
        for r in range(n):
            matrix[r].append(0)
    size = max(n,m)
    # actually rotate the matrix
    for r in range(math.ceil(size/2)):
        for c in range(math.floor(size/2)):
            temp = matrix[r][c]
            matrix[r][c] = matrix[size-c-1][r]
            matrix[size-c-1][r] = matrix[size-r-1][size-c-1]
            matrix[size-r-1][size-c-1] = matrix[c][size-r-1]
            matrix[c][size-r-1] = temp
    # remove empty rows
    for _ in range(diff):
        matrix.pop()
    if diff < 0:
        for r in range(m):
            matrix[r] = matrix[r][-diff:]



MATRIX1 = [
    [ 1,  2,  3,  4],
    [ 5,  6,  7,  8],
    [ 9, 10, 11, 12],
    [13, 14, 15, 16]
]

EXPECTED1 = [
    [13,  9,  5,  1],
    [14, 10,  6,  2],
    [15, 11,  7,  3],
    [16, 12,  8,  4]
]

MATRIX2 = [
    [ 1,  2,  3,  4,  5,  6,  7],
    [ 8,  9, 10, 11, 12, 13, 14],
    [15, 16, 17, 18, 19, 20, 21],
    [22, 23, 24, 25, 26, 27, 28],
    [29, 30, 31, 32, 33, 34, 35],
    [36, 37, 38, 39, 40, 41, 42],
    [43, 44, 45, 46, 47, 48, 49]
]

EXPECTED2 = [
    [43, 36, 29, 22, 15,  8,  1],
    [44, 37, 30, 23, 16,  9,  2],
    [45, 38, 31, 24, 17, 10,  3],
    [46, 39, 32, 25, 18, 11,  4],
    [47, 40, 33, 26, 19, 12,  5],
    [48, 41, 34, 27, 20, 13,  6],
    [49, 42, 35, 28, 21, 14,  7]
]

MATRIX3 = [
    [ 1,  2,  3,  4, 17],
    [ 5,  6,  7,  8, 18],
    [ 9, 10, 11, 12, 19],
    [13, 14, 15, 16, 20]
]

EXPECTED3 = [
    [13,  9,  5,  1],
    [14, 10,  6,  2],
    [15, 11,  7,  3],
    [16, 12,  8,  4],
    [20, 19, 18, 17]
]

MATRIX4 = [
    [13,  9,  5,  1],
    [14, 10,  6,  2],
    [15, 11,  7,  3],
    [16, 12,  8,  4],
    [20, 19, 18, 17]
]

EXPECTED4 = [
    [20, 16, 15, 14, 13],
    [19, 12, 11, 10, 9],
    [18, 8, 7, 6, 5],
    [17, 4, 3, 2, 1]
]

MATRIX5 = [
    [ 1,  2,  3,  4,  5,  6,  7],
    [ 8,  9, 10, 11, 12, 13, 14],
    [15, 16, 17, 18, 19, 20, 21],
    [22, 23, 24, 25, 26, 27, 28],
    [29, 30, 31, 32, 33, 34, 35],
    [36, 37, 38, 39, 40, 41, 42],
    [43, 44, 45, 46, 47, 48, 49],
    [50, 51, 52, 53, 54, 55, 56]
]

EXPECTED5 = [
    [50, 43, 36, 29, 22, 15,  8,  1],
    [51, 44, 37, 30, 23, 16,  9,  2],
    [52, 45, 38, 31, 24, 17, 10,  3],
    [53, 46, 39, 32, 25, 18, 11,  4],
    [54, 47, 40, 33, 26, 19, 12,  5],
    [55, 48, 41, 34, 27, 20, 13,  6],
    [56, 49, 42, 35, 28, 21, 14,  7]
]

MATRIX6 = [
    [50, 43, 36, 29, 22, 15,  8,  1],
    [51, 44, 37, 30, 23, 16,  9,  2],
    [52, 45, 38, 31, 24, 17, 10,  3],
    [53, 46, 39, 32, 25, 18, 11,  4],
    [54, 47, 40, 33, 26, 19, 12,  5],
    [55, 48, 41, 34, 27, 20, 13,  6],
    [56, 49, 42, 35, 28, 21, 14,  7]
]

EXPECTED6 = [
    [56, 55, 54, 53, 52, 51, 50], 
    [49, 48, 47, 46, 45, 44, 43], 
    [42, 41, 40, 39, 38, 37, 36], 
    [35, 34, 33, 32, 31, 30, 29], 
    [28, 27, 26, 25, 24, 23, 22], 
    [21, 20, 19, 18, 17, 16, 15], 
    [14, 13, 12, 11, 10, 9, 8], 
    [7, 6, 5, 4, 3, 2, 1]
]

for testcase, expected in ((MATRIX1, EXPECTED1), (MATRIX2, EXPECTED2), (MATRIX3, EXPECTED3), (MATRIX4, EXPECTED4), (MATRIX5, EXPECTED5), (MATRIX6, EXPECTED6)):
    rotate_in_place(testcase)
    if testcase != expected:
        print(expected)
        print('Testcase failed. Actual vs. Expected:')
        n = len(expected)
        for r1, r2 in zip_longest(testcase, expected, fillvalue=''):
            print(f'{str(r1):<{4*n}} {r2}')
        print(testcase)
    else:
        print('Testcase OK!')
