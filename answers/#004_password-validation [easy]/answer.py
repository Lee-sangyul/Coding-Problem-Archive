
def sol(n, s):
    answer = "INVALID"
    has_alpha = False
    has_digit = False

    for c in s:
        if 'A' <= c <= 'Z' or 'a' <= c <= 'z':
            has_alpha = True
        elif '0' <= c <= '9':
            has_digit = True

    if n >= 8 and has_alpha and has_digit:
        answer = "VALID"

    return answer


n = int(input())
s = input()

print(sol(n, s))
