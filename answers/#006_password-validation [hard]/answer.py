def has_sequence(s):
    s = s.lower()
    for i in range(len(s) - 2):
        a, b, c = s[i:i + 3]
        if ('a' <= a <= 'z' and 'a' <= b <= 'z' and 'a' <= c <= 'z') or ('0' <= a <= '9' and '0' <= b <= '9' and '0' <= c <= '9'):
            if ord(b) - ord(a) == ord(c) - ord(b) and abs(ord(b) - ord(a)) == 1:
                return True
    return False


def has_repeat(s):
    for k in range(2, len(s) // 2 + 1):
        for i in range(len(s) - 2 * k + 1):
            if s[i:i + k] == s[i + k:i + 2 * k]:
                return True
    return False


def sol(n, m, uid, s, blocked):
    checks = [
        not 8 <= n <= 32,
        not any('A' <= c <= 'Z' for c in s),
        not any('a' <= c <= 'z' for c in s),
        not any('0' <= c <= '9' for c in s),
        not any(not ('A' <= c <= 'Z' or 'a' <= c <= 'z' or '0' <= c <= '9' or c == ' ') for c in s),
        ' ' in s,
        any(s[i] == s[i - 1] == s[i - 2] for i in range(2, n)),
        uid.lower() in s.lower(),
        has_sequence(s),
        has_repeat(s),
        any(s.lower() == word.lower() for word in blocked)
    ]
    answer = " ".join(str(i + 1) for i in range(11) if checks[i])
    return answer or "0"


n, m = map(int, input().split())
uid = input()
s = input()
blocked = [input() for _ in range(m)]

print(sol(n, m, uid, s, blocked))
