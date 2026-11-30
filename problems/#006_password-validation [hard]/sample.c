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

char* sol(int n, int m, char* uid, char* s, char blocked[][202]) {
    // Write your code here.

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
