# #004 비밀번호 검증 (Password Validation) — 문제 해설

**Difficulty: Easy | Language: Python, C**

## 1. 문제 요약
길이 8 이상, 영문자 한 개 이상, 숫자 한 개 이상이면 VALID, 아니면 INVALID를 출력한다.

## 2. 출제 의도
조건문, 반복문, 논리 연산, 플래그 변수의 기초를 평가한다.

## 3. 핵심 개념
플래그는 특정 조건이 한 번이라도 만족되었는지를 기록한다. has_alpha와 has_digit을 처음에는 거짓으로 두고 해당 문자를 발견하면 참으로 바꾼다. 이후 다른 문자가 등장해도 다시 거짓으로 초기화하지 않는다.

영문자는 A~Z 또는 a~z이며 숫자는 0~9이다. 특수문자는 허용하지만 영문자나 숫자의 존재 조건을 대신하지 않는다.

## 4. 풀이 순서
1. n과 S를 입력받는다.
2. 두 플래그를 초기화한다.
3. 각 문자를 검사하여 플래그를 갱신한다.
4. 길이 조건과 두 플래그를 AND로 결합한다.
5. 결과를 반환한다.

## 5. 실행 예시
S=A1!!!!!!, n=8

| 처리 문자 | has_alpha | has_digit |
|---|---|---|
| 초기 | False | False |
| A | True | False |
| 1 | True | True |
| ! (6회) | True | True |

길이 조건도 참이므로 VALID이다.

## 6. Python 해설
for c in s로 전체 문자열을 순회한다. 대소문자 범위를 or로 결합하고 마지막 조건은 and로 결합한다. answer의 초기값 INVALID는 하나라도 실패한 경우 그대로 반환된다.

## 7. C 해설
0과 1을 논리 플래그로 사용한다. &&는 논리 AND, ||는 논리 OR이다. answer는 문자열 리터럴을 가리키는 포인터이며 문자열 자체를 수정하지 않는다.

문제는 공백을 허용하지 않아 %s로 입력할 수 있다. 단, 기존 답안에는 폭 제한이 없으므로 입력이 배열에 들어가고 n과 실제 길이가 같다는 가정이 필요하다.

## 8. 복잡도
문자열을 한 번 검사하므로 시간 O(n), 입력과 출력 저장을 제외한 작업 공간 O(1)이다.

## 9. 오답 유형
- or로 최종 조건을 연결해 한 조건만 참이어도 통과시킴.
- 특수문자를 숫자 또는 영문자로 계산함.
- 8자 초과만 허용하여 정확히 8자를 거부함.
- 플래그를 매 반복마다 초기화함.

## 10. 추가 테스트
| n | S | 출력 |
|---:|---|---|
| 7 | Abc123! | INVALID |
| 8 | A1!!!!!! | VALID |
| 8 | abcdefg1 | VALID |
| 8 | 12345678 | INVALID |
| 8 | !!!!!!!! | INVALID |

## 11. 권장 채점 기준
| 항목 | 점수 |
|---|---:|
| 입출력 | 3 |
| 문자열 순회 | 3 |
| 영문자 검사 | 4 |
| 숫자 검사 | 4 |
| 길이 및 최종 판정 | 6 |
| 합계 | 20 |

## 12. 학습 정리
존재 여부 검사에서는 플래그를 사용하면 문자 개수를 따로 저장하지 않아도 된다. 문제의 정책은 교육용이며 실제 보안 권장 사항은 아니다.

## 모범 답안 전문

### Python

```python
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
```

### C

```c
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
```

---

채점표는 권장 부분 점수 기준이며 확정 정책이 아니다. 추가 테스트의 예상 결과는 규칙에 따른 분석이며 실제 실행 검증 결과가 아니다.

Coding Problem Archive

Copyright © 2026 Lee Sangyul.
