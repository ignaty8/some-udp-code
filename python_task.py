import math

def rotate_in_place(matrix):
    n = len(matrix)
    m = len(matrix[0])
    for r in range(n):
        # check matrix is rectangular
        assert(len(matrix[r]) == m)
    diff = n-m
    # we pad empty rows to allow for rectangular transforms
    for k in range(-diff):
        matrix.append([0 for _ in range(m)])
    for k in range(diff):
        for r in range(n):
            matrix[r].append(0)
    size = max(n,m)
    for r in range(math.ceil(size/2)):
        for c in range(math.floor(size/2)):
            temp = matrix[r][c]
            matrix[r][c] = matrix[size-c-1][r]
            matrix[size-c-1][r] = matrix[size-r-1][size-c-1]
            matrix[size-r-1][size-c-1] = matrix[c][size-r-1]
            matrix[c][size-r-1] = temp
    # remove empty rows
    for k in range(diff):
        matrix.pop()
    for k in range(-diff):
        for r in range(m):
            matrix[r] = matrix[r][1:] # not ideal, as it is O(n) - better performance would be found by copying into a new structure, or using libs like numpy or pandas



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

for testcase, expected in ((MATRIX1, EXPECTED1), (MATRIX2, EXPECTED2), (MATRIX3, EXPECTED3), (MATRIX4, EXPECTED4)):
    rotate_in_place(testcase)
    if testcase != expected:
        print('Testcase failed. Actual vs. Expected:')
        n = len(expected)
        for r1, r2 in zip(testcase, expected):
            print(f'{str(r1):<{4*n}} {r2}')
        print()
    else:
        print('Testcase OK!')
