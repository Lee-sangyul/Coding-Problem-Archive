#include <stdio.h>

int sol(int n, char* s) {
    int answer = 0;
    int upper = 0, lower = 0, digit = 0;
    int special = 0, space = 0, repeat = 0;

    for (int i = 0; i < n; i++) {
        if (s[i] >= 'A' && s[i] <= 'Z')
            upper = 1;
        else if (s[i] >= 'a' && s[i] <= 'z')
            lower = 1;
        else if (s[i] >= '0' && s[i] <= '9')
            digit = 1;
        else if (s[i] == ' ')
            space = 1;
        else
            special = 1;

        if (i >= 2 && s[i] == s[i - 1] && s[i] == s[i - 2])
            repeat = 1;
    }

    if (n < 8 || n > 32) answer++;
    if (!upper) answer++;
    if (!lower) answer++;
    if (!digit) answer++;
    if (!special) answer++;
    if (space) answer++;
    if (repeat) answer++;

    return answer;
}

int main(void) {
    int n;
    char s[100001];

    scanf("%d", &n);
    scanf("%*c%100000[^\n]", s);

    printf("%d\n", sol(n, s));

    return 0;
}
