
#include <stdio.h>

char* sol(int n, char* s) {
    char* answer = "INVALID";
    int has_alpha = 0;
    int has_digit = 0;

    for (int i = 0; i < n; i++) {
        if ((s[i] >= 'A' && s[i] <= 'Z') ||
            (s[i] >= 'a' && s[i] <= 'z')) {
            has_alpha = 1;
        }
        else if (s[i] >= '0' && s[i] <= '9') {
            has_digit = 1;
        }
    }

    if (n >= 8 && has_alpha && has_digit) {
        answer = "VALID";
    }

    return answer;
}

int main(void) {
    int n;
    char s[100001];

    scanf("%d", &n);
    scanf("%s", s);

    printf("%s\n", sol(n, s));

    return 0;
}
