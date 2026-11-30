# #006 비밀번호 검증 (Password Validation) — 문제 해설

**Difficulty: Hard | Language: Python, C**

## 1. 문제 요약
Normal의 일곱 조건에 ID 포함 금지, 연속 증가·감소 금지, 인접 부분 문자열 반복 금지, 금지 목록 일치 금지를 추가한다. 위반 조건 번호를 오름차순으로 출력하며 없으면 0을 출력한다.

## 2. 출제 의도
문자열 분류, 부분 문자열 탐색, 패턴 검출, 보조 함수 설계 및 제한된 변수 활용 능력을 평가한다.

## 3. 조건별 비교 방식
| 조건 | 비교 대상 | 대소문자 처리 |
|---|---|---|
| 7 | 동일 문자 3연속 | 구분 |
| 8 | ID 부분 문자열 | 무시 |
| 9 | 같은 종류의 문자 3연속 증감 | 무시 |
| 10 | 길이 2 이상인 인접 반복 구간 | 구분 |
| 11 | 금지 목록과 전체 일치 | 무시 |

조건 1~6은 Normal과 동일하다. 동일한 조건을 여러 번 위반해도 한 번만 출력한다.

## 4. ID와 금지 목록
ID는 비밀번호 내부의 임의 위치에서 찾으면 위반이다. 금지 목록은 비밀번호 전체가 항목과 일치해야 위반이다. 예를 들어 ID가 admin이면 XAdmin!도 조건 8에 위반한다. 금지 목록이 admin이라면 XAdmin!은 조건 11만 놓고 볼 때 일치하지 않는다.

Python은 lower()와 in 및 ==를 활용한다. C는 lower()로 ASCII 대문자를 소문자로 변환하며 contains()는 가능한 시작점을, equal_ignore_case()는 두 문자열의 끝까지 비교한다.

## 5. 연속 증가·감소 패턴
3문자 구간 a,b,c의 종류가 모두 알파벳이거나 모두 숫자인지 확인한다. 대소문자를 정규화한 뒤 b-a와 c-b가 모두 1이거나 모두 -1이면 위반이다.

| 구간 | 차이 | 위반 |
|---|---|---|
| aBc | +1,+1 | 예 |
| 321 | -1,-1 | 예 |
| 789 | +1,+1 | 예 |
| xyz | +1,+1 | 예 |
| yza | +1,-25 | 아니오 |
| 890 | +1,-9 | 아니오 |
| aaa | 0,0 | 아니오 (조건 7에 해당) |

길이 4 이상의 증가·감소 구간도 길이 3의 구간을 포함한다. 순환은 허용하지 않으며 서로 다른 문자 종류를 연결하여 계산하지 않는다.

## 6. 인접 부분 문자열 반복
반복 단위 길이 k를 2부터 floor(n/2)까지 선택한다. 가능한 시작점 i마다 s[i:i+k]와 s[i+k:i+2k]가 같은지 검사한다.

예: AaAa111!에서 k=2, i=0이면 Aa와 Aa가 일치하므로 조건 10 위반이다. 떨어져 있는 두 문자열은 인접 반복이 아니다. 한 문자 반복은 조건 7에서 별도로 처리한다.

C는 슬라이싱 대신 j를 0부터 k-1까지 이동하며 대응 위치의 문자를 비교한다. 모두 일치하면 즉시 참을 반환한다.

## 7. 전체 실행 과정
입력:
```
9 1
admin
Admin123!
admin123!
```
조건 1~7은 충족한다. ID가 대소문자 무시 비교로 포함되어 8 위반, 123이 증가 패턴이므로 9 위반, 인접 반복은 없고, 금지 목록 전체 일치로 11 위반이다.

출력: 8 9 11

다른 예시 AaAa111!은 111에 의해 조건 7, AaAa에 의해 조건 10을 위반한다. 111은 증가 또는 감소가 아니므로 조건 9는 위반하지 않는다.

## 8. Python 답안 설계
has_sequence()와 has_repeat()를 별도로 정의한다. sol()은 checks 리스트에 조건 1~11의 위반 여부를 순서대로 저장한다. any()는 하나 이상의 참을 검출한다. 마지막 join()은 위반 인덱스에 1을 더하여 공백으로 연결하며 빈 결과면 "0"을 반환한다.

sol의 이름을 보수적으로 집계하면 매개변수 n,m,uid,s,blocked와 checks,answer, 제너레이터 변수 c,i,word 총 10개이다. 보조 함수 변수는 원문의 sol 범위 제한 밖이다. import, re, islower(), isupper(), isdigit()을 사용하지 않는다.

## 9. C 답안 설계
kind()는 대문자 1, 소문자 2, 숫자 3, 공백 4, 특수문자 5를 반환한다. seen[6]에 종류 존재 여부를, bad[12]에 위반 번호별 여부를 기록한다. 0번 인덱스는 사용하지 않는다.

| 함수 | 역할 |
|---|---|
| trim_newline | 입력 줄바꿈 제거 |
| lower | ASCII 대문자를 소문자로 변환 |
| kind | 문자 분류 |
| contains | ID 포함 검사 |
| equal_ignore_case | 금지 목록 전체 일치 검사 |
| has_sequence | 3문자 증가·감소 검사 |
| has_repeat | 인접 반복 단위 탐색 |

sol의 변수는 매개변수 5개, bad, seen, i, pos로 총 9개이다. 전역 answer는 별도로 허용되며 이를 포함해도 10개이다. stdio.h 이외의 헤더 및 동적 할당을 사용하지 않는다.

sprintf()로 위반 번호를 문자열에 기록한다. 모든 번호를 나열할 때 최대 23문자(숫자 13개와 공백 10개)이므로 answer[32]에 널 문자까지 들어간다. 실제로 동시에 발생할 수 없는 위반도 포함한 보수적인 상한이다.

입력 배열은 202바이트로 200자와 줄바꿈 및 널 문자를 수용한다. getchar()는 헤더 뒤에 즉시 LF가 온다는 일반 입력 형식을 가정한다. CRLF 또는 추가 헤더 공백은 별도 대응이 필요하다.

## 10. 복잡도
n은 비밀번호 길이, L은 ID 길이, m은 금지 목록 수, B는 금지 항목 최대 길이이다.

| 단계 | 최악 시간 |
|---|---|
| 기본 분류와 3연속 검사 | O(n) |
| 단순 ID 부분 문자열 탐색 | O(nL) 상한 |
| 증가·감소 검사 | O(n) |
| 인접 반복 탐색 | O(n³) |
| 금지 목록 검사 | O(m(n+B)) 상한 |

Python의 실제 부분 문자열 검색 구현은 단순 탐색보다 효율적일 수 있다. 반복 탐색에서 길이별 시작점마다 최대 k개의 문자를 비교하므로 양쪽 모범 답안의 보수적 최악 시간은 O(n³+nL+m(n+B))이다. n≤200이므로 단순 탐색 전략을 채택했으나 실제 시간 측정은 별도로 필요하다.

Python은 lower()와 슬라이스에 O(n+B) 임시 공간이 필요할 수 있다. C는 고정 입력 배열 외에 상수 크기 작업 배열 및 결과 배열을 사용한다. 입력 목록 저장 공간은 논리적으로 O(mB+n+L)이다.

## 11. 자주 발생하는 오류
- 조건 7과 10에도 소문자 변환을 적용함.
- ID 검색과 금지 목록 전체 비교를 혼동함.
- z→a 또는 9→0을 연속 증가로 계산함.
- 반복 단위 길이를 2로만 고정함.
- 겹치거나 떨어진 문자열을 인접 반복으로 판정함.
- 같은 위반 번호를 여러 번 출력하거나 오름차순을 지키지 않음.
- 변수 제한 범위와 보조 함수 허용 여부를 확인하지 않음.

## 12. 추가 테스트
| n | m | ID | S | 금지 목록 | 출력 |
|---:|---:|---|---|---|---|
| 8 | 0 | user | Q7!m2#Rx | 없음 | 0 |
| 8 | 0 | user | AaAa111! | 없음 | 7 10 |
| 8 | 1 | user | Q7!m2#Rx | q7!M2#rX | 11 |
| 8 | 0 | RX | Q7!m2#Rx | 없음 | 8 |
| 8 | 0 | user | Q7!321Rx | 없음 | 9 |
| 6 | 0 | user | abc 12 | 없음 | 1 2 5 6 9 |

## 13. 권장 채점 기준
| 항목 | 점수 |
|---|---:|
| 입출력 및 기본 조건 1~7 | 25 |
| ID 포함 검사 | 10 |
| 연속 증가·감소 검사 | 15 |
| 인접 반복 검사 | 20 |
| 금지 목록 검사 | 10 |
| 위반 번호 출력 | 10 |
| 제한사항 준수 | 10 |
| 합계 | 100 |

## 14. 학습 정리
복잡한 검증 문제에서는 규칙마다 비교 범위와 대소문자 처리 기준을 분리하고, 보조 함수를 활용하여 역할을 명확하게 나누는 것이 중요하다. 이 정책은 실제 보안 기준이 아닌 교육용 규칙이다.

## 모범 답안 전문

### Python

```python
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
```

### C

```c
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
```

---

채점표는 권장 부분 점수 기준이며 확정 정책이 아니다. 추가 테스트의 예상 결과는 규칙에 따른 분석이며 실제 실행 검증 결과가 아니다.

Coding Problem Archive

Copyright © 2026 Lee Sangyul.
