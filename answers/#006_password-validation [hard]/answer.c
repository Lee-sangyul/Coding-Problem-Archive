#include <stdio.h>

char answer[32];

void trim_newline(char *s) {
    for (int i = 0; s[i]; i++) {
        if (s[i] == '\n') {
            s[i] = '\0';
            break;
        }
    }
}

int lower(char c) {
    return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c;
}

int kind(char c) {
    if (c >= 'A' && c <= 'Z') return 1;
    if (c >= 'a' && c <= 'z') return 2;
    if (c >= '0' && c <= '9') return 3;
    if (c == ' ') return 4;
    return 5;
}

int contains(char *s, char *t) {
    for (int i = 0; s[i]; i++) {
        int j = 0;
        while (s[i + j] && t[j] && lower(s[i + j]) == lower(t[j])) j++;
        if (!t[j]) return 1;
    }
    return 0;
}

int equal_ignore_case(char *s, char *t) {
    int i = 0;
    while (s[i] && t[i] && lower(s[i]) == lower(t[i])) i++;
    return !s[i] && !t[i];
}

int has_sequence(int n, char *s) {
    for (int i = 0; i + 2 < n; i++) {
        int a = lower(s[i]), b = lower(s[i + 1]), c = lower(s[i + 2]);
        if ((kind(a) == 2 && kind(b) == 2 && kind(c) == 2) ||
            (kind(a) == 3 && kind(b) == 3 && kind(c) == 3)) {
            if (b - a == c - b && (b - a == 1 || b - a == -1)) return 1;
        }
    }
    return 0;
}

int has_repeat(int n, char *s) {
    for (int k = 2; k <= n / 2; k++) {
        for (int i = 0; i + 2 * k <= n; i++) {
            int j = 0;
            while (j < k && s[i + j] == s[i + k + j]) j++;
            if (j == k) return 1;
        }
    }
    return 0;
}

char* sol(int n, int m, char* uid, char* s, char blocked[][202]) {
    int bad[12] = {0};
    int seen[6] = {0};
    int i, pos = 0;

    bad[1] = n < 8 || n > 32;
    for (i = 0; i < n; i++) {
        seen[kind(s[i])] = 1;
        if (i >= 2 && s[i] == s[i - 1] && s[i] == s[i - 2])
            bad[7] = 1;
    }
    bad[2] = !seen[1];
    bad[3] = !seen[2];
    bad[4] = !seen[3];
    bad[5] = !seen[5];
    bad[6] = seen[4];
    bad[8] = contains(s, uid);
    bad[9] = has_sequence(n, s);
    bad[10] = has_repeat(n, s);
    for (i = 0; i < m; i++)
        if (equal_ignore_case(s, blocked[i])) bad[11] = 1;

    for (i = 1; i <= 11; i++) {
        if (bad[i]) {
            if (pos) answer[pos++] = ' ';
            pos += sprintf(answer + pos, "%d", i);
        }
    }
    if (!pos) answer[pos++] = '0';
    answer[pos] = '\0';
    return answer;
}

int main(void) {
    int n, m;
    char uid[202], s[202], blocked[100][202];

    scanf("%d %d", &n, &m);
    getchar();
    fgets(uid, sizeof(uid), stdin);
    fgets(s, sizeof(s), stdin);
    trim_newline(uid);
    trim_newline(s);
    for (int i = 0; i < m; i++) {
        fgets(blocked[i], sizeof(blocked[i]), stdin);
        trim_newline(blocked[i]);
    }

    printf("%s\n", sol(n, m, uid, s, blocked));
    return 0;
}
