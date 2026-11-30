# #005 비밀번호 검증 (Password Validation) — 문제 해설

**Difficulty: Normal | Language: Python, C**

## 1. 문제 요약
길이, 대문자, 소문자, 숫자, 특수문자, 공백, 동일 문자 3회 연속이라는 7개 조건을 독립적으로 검사하여 위반 개수를 출력한다.

## 2. 출제 의도
여러 상태를 동시에 기록하고 문자 분류와 패턴 탐색을 한 번의 순회에서 처리하는 능력을 평가한다.

## 3. 상태 변수
| 변수 | 참의 의미 | 위반 판정 |
|---|---|---|
| upper | 대문자 발견 | 거짓일 때 |
| lower | 소문자 발견 | 거짓일 때 |
| digit | 숫자 발견 | 거짓일 때 |
| special | 특수문자 발견 | 거짓일 때 |
| space | 공백 발견 | 참일 때 |
| repeat | 동일 문자 3연속 발견 | 참일 때 |

길이는 별도로 검사한다. 공백은 특수문자가 아니다.

## 4. 연속 문자 검사
현재 위치 i가 2 이상일 때 s[i], s[i-1], s[i-2]를 비교한다. 세 문자가 모두 같다면 repeat를 참으로 설정한다. 4회 이상 연속되는 경우도 세 문자 구간을 포함하므로 검출된다. 대소문자는 구분한다.

## 5. 풀이 과정
1. 여섯 플래그를 초기화한다.
2. 각 문자를 상호 배타적인 종류로 분류한다.
3. 별도의 조건문으로 연속 문자 여부를 검사한다.
4. 순회가 끝난 뒤 일곱 조건의 위반 여부를 각각 합산한다.
5. 0~7 범위의 정수를 반환한다.

## 6. 실행 예시
S=AAA12345, n=8

| 조건 | 판정 |
|---|---|
| 길이 | 충족 |
| 대문자 | 충족 |
| 소문자 | 위반 |
| 숫자 | 충족 |
| 특수문자 | 위반 |
| 공백 금지 | 충족 |
| 3연속 금지 | 위반 |

출력은 3이다. 반복 구간이 여러 개라도 조건 7은 한 번만 계산한다.

## 7. Python 해설
if/elif/else로 문자를 분류한다. 연속 검사에는 i>=2를 먼저 사용하여 음수 인덱스에 따른 잘못된 비교를 방지한다. 마지막 일곱 if는 독립 조건이므로 elif로 연결하면 안 된다.

## 8. C 해설
플래그에 int 0/1을 사용한다. 세 문자 비교는 두 개의 == 비교를 &&로 연결한다. Python의 연쇄 비교를 C에 그대로 쓰면 잘못된 결과가 된다.

scanf("%*c%100000[^\\n]", s)는 한 문자를 소비하고 최대 100000자를 읽는다. 일반적인 LF 입력과 n이 버퍼 범위에 있다는 가정이 필요하다. 선행 공백을 유지하지만 빈 줄은 읽지 못하며, 문제는 비어 있지 않은 문자열을 전제로 한다.

## 9. 복잡도
각 문자를 한 번만 순회하고 최종 조건 수가 고정되어 있으므로 시간 O(n), 작업 공간 O(1)이다.

## 10. 자주 발생하는 오류
- 공백을 특수문자로 계산함.
- 반복된 문자마다 answer를 증가시킴.
- 대소문자를 무시하고 반복을 검사함.
- 길이 8 또는 32를 경계 밖으로 처리함.
- 최종 위반 조건을 elif로 연결함.

## 11. 추가 테스트
| n | S | 출력 | 이유 |
|---:|---|---:|---|
| 8 | Aa12345! | 0 | 전부 충족 |
| 9 | AAAaaa11! | 1 | 반복 |
| 6 | aaa111 | 4 | 길이, 대문자, 특수문자, 반복 |
| 8 | AAAAAAAA | 4 | 소문자, 숫자, 특수문자, 반복 |
| 8 | password | 3 | 대문자, 숫자, 특수문자 |
| 9 | Abc 1234! | 1 | 공백 |

## 12. 권장 채점 기준
| 항목 | 점수 |
|---|---:|
| 입출력 및 sol | 5 |
| 길이 검사 | 5 |
| 네 문자 종류 검사 | 20 |
| 공백 검사 | 5 |
| 연속 문자 검사 | 10 |
| 독립적인 위반 합산 | 5 |
| 합계 | 50 |

## 13. 학습 정리
조건의 존재 여부를 기록하는 단계와 위반 개수를 계산하는 단계를 분리하면 중복 계산을 방지할 수 있다.

## 모범 답안 전문

### Python

```python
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
```

### C

```c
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
```

---

채점표는 권장 부분 점수 기준이며 확정 정책이 아니다. 추가 테스트의 예상 결과는 규칙에 따른 분석이며 실제 실행 검증 결과가 아니다.

Coding Problem Archive

Copyright © 2026 Lee Sangyul.
