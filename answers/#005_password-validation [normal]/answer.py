def sol(n, s):
    answer = 0

    upper = False
    lower = False
    digit = False
    special = False
    space = False
    repeat = False

    for i in range(n):
        if 'A' <= s[i] <= 'Z':
            upper = True
        elif 'a' <= s[i] <= 'z':
            lower = True
        elif '0' <= s[i] <= '9':
            digit = True
        elif s[i] == ' ':
            space = True
        else:
            special = True

        if i >= 2 and s[i] == s[i - 1] == s[i - 2]:
            repeat = True

    if n < 8 or n > 32:
        answer += 1
    if not upper:
        answer += 1
    if not lower:
        answer += 1
    if not digit:
        answer += 1
    if not special:
        answer += 1
    if space:
        answer += 1
    if repeat:
        answer += 1

    return answer


n = int(input())
s = input()

print(sol(n, s))
