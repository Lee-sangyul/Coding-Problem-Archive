#include <stdio.h>

int sol(int n, char* s) {
    int answer = 0;

    // Write your code here.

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
