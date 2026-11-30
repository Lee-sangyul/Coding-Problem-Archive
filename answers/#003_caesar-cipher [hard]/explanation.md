# #003 암호화 (Caesar Cipher) — 문제 해설

**Difficulty: Hard | Language: Python, C**

## 1. 문제 요약
m은 ±10억 범위이며 문자열은 최대 20,000자이다. 변수 10개, 자료구조 및 함수 제한을 준수하며 암호화한다. n은 입력받지 않는다.

## 2. 출제 의도
제약 조건과 언어별 자료구조의 특성을 분석하고 효율적인 계산 및 입출력 설계를 수행한다.

## 3. 핵심 전략
이동량 정규화와 알파벳 표 탐색은 Normal과 동일하다. 차이는 독립적인 작업용 문자열을 만드는 대신 출력 자료구조의 내부 필드에 표와 결과를 보관하는 점이다.

문제 유의사항은 입출력 자료구조의 내부 형식과 구성을 제한하지 않는다고 명시한다. 기존 모범 답안은 이 조항을 활용한다. 다만 표가 실질적으로 탐색용 작업 공간이므로 입출력 목적만 허용한다는 조항과 해석이 충돌할 수 있다. 출제자가 내부 필드를 작업 공간으로 허용한다는 해석에서 성립하는 풀이이며, 엄격한 해석에서는 제한 준수가 확정되지 않는다.

## 4. Python 자료구조
answer 딕셔너리에 upper, lower, result를 보관한다.

| 키 | 역할 |
|---|---|
| upper | 대문자 표 |
| lower | 소문자 표 |
| result | 암호화 결과 |

sol()은 딕셔너리를 반환하고 호출부의 get("result", "")가 실제 결과를 출력한다. 출력 형식은 기존 문제와 동일한 문자열이다.

## 5. C 자료구조
Output 구조체는 text[20001], upper[27], lower[27]을 갖는다. 전역 answer에 초기화하여 함수에서 사용할 수 있다.

문자열 길이를 입력받지 않으므로 s[i] != '\0' 조건으로 순회한다. 변환이 종료되면 answer.text[i]에 널 문자를 추가하고 해당 배열의 주소를 반환한다.

## 6. 실행 예시
m=1000000000이면 m%26=12이다.

| 문자 | 위치 | 새 위치 | 결과 |
|---|---:|---:|---|
| A | 0 | 12 | M |
| B | 1 | 13 | N |
| C | 2 | 14 | O |
| x | 23 | 9 | j |
| y | 24 | 10 | k |
| z | 25 | 11 | l |

ABC xyz 123! → MNO jkl 123!

음수 예시: -27은 25로 정규화되므로 ABC xyz 123! → ZAB wxy 123! 이다.

## 7. 변수 개수 검토
Python의 이름은 sol 매개변수 m, s와 answer, c 네 개이며 호출부의 m, s는 별도의 범위이다. C는 sol의 m, s, i, j 및 전역 answer, main의 m, s를 사용한다. 구조체 필드를 변수로 별도 집계할지 여부는 명세에서 명확하지 않으므로 출제자가 채점 기준을 확정해야 한다.

## 8. 언어별 제한 점검
Python은 import, chr, ord, bytes, bytearray를 사용하지 않는다. C는 stdio.h만 포함하고 동적 할당을 사용하지 않는다. 양쪽 모두 문자의 코드 값을 직접 연산하지 않고 표의 인덱스를 연산한다. 입출력 내부 필드 활용의 해석상 주의점은 3절과 같다.

## 9. 복잡도
m의 크기와 무관하게 정규화는 상수 시간이다. 표 탐색은 O(26n)=O(n)이다. C 전체 시간 O(n), Python 반복 연결의 최악 시간은 O(n²)이다. 출력의 논리적 공간은 O(n), 알파벳 표는 O(1)이다.

## 10. 오답 및 구현 주의점
- m만큼 반복 이동하면 큰 입력에 비효율적이며 제한 위반이다.
- n을 입력받는 Normal의 입력 구조를 그대로 사용하면 안 된다.
- C 음수 나머지와 문자열 종료를 주의한다.
- C의 scanf("%*c%[^\\n]", s)는 한 문자를 소비한 뒤 줄을 읽으므로 일반적인 LF 입력을 가정하며 폭 제한이 없다. 빈 줄과 다른 줄바꿈 형식도 별도 처리가 필요하다.
- 출력 구조체 자체를 출력하지 않고 text 또는 result만 출력해야 한다.

## 11. 추가 테스트
| m | S | 출력 |
|---:|---|---|
| 0 | AbZ! | AbZ! |
| -1 | Aa! | Zz! |
| -26 | ABC | ABC |
| 1000000000 | XYZ | JKL |
| -1000000000 | ABC | OPQ |
| 3 | 123 ! | 123 ! |

## 12. 권장 채점 기준
| 항목 | 점수 |
|---|---:|
| 입력 및 출력 | 10 |
| 정규화 | 15 |
| 탐색 및 암호화 | 25 |
| 기타 문자 보존 | 10 |
| 자료구조 설계 | 20 |
| 제한사항 준수 | 20 |
| 합계 | 100 |

제한 위반 시 오답 처리될 수 있다는 원문 유의사항을 우선한다.

## 13. 학습 정리
제한사항은 구현 전략에 영향을 준다. 실행 결과뿐 아니라 명세의 명확한 해석과 준수 여부도 중요하다.

## 모범 답안 전문

### Python

```python
def sol(m, s):
    answer = {
        "upper": "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
        "lower": "abcdefghijklmnopqrstuvwxyz",
        "result": ""
    }

    m %= 26

    for c in s:
        if c in answer["upper"]:
            answer["result"] += answer["upper"][
                (answer["upper"].index(c) + m) % 26
            ]
        elif c in answer["lower"]:
            answer["result"] += answer["lower"][
                (answer["lower"].index(c) + m) % 26
            ]
        else:
            answer["result"] += c

    return answer


m = int(input())
s = input()

print(sol(m, s).get("result", ""))
```

### C

```c
#include <stdio.h>

typedef struct {
    char text[20001];
    char upper[27];
    char lower[27];
} Output;

Output answer = {
    "",
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
    "abcdefghijklmnopqrstuvwxyz"
};

char* sol(int m, char* s) {
    m = ((m % 26) + 26) % 26;

    int i;

    for (i = 0; s[i] != '\0'; i++) {
        answer.text[i] = s[i];

        for (int j = 0; j < 26; j++) {
            if (s[i] == answer.upper[j]) {
                answer.text[i] = answer.upper[(j + m) % 26];
                break;
            }
            else if (s[i] == answer.lower[j]) {
                answer.text[i] = answer.lower[(j + m) % 26];
                break;
            }
        }
    }

    answer.text[i] = '\0';

    return answer.text;
}

int main(void) {
    int m;
    char s[20001];

    scanf("%d", &m);
    scanf("%*c%[^\n]", s);

    printf("%s\n", sol(m, s));

    return 0;
}
```

---

채점표는 권장 부분 점수 기준이며 확정 정책이 아니다. 추가 테스트의 예상 결과는 규칙에 따른 분석이며 실제 실행 검증 결과가 아니다.

Coding Problem Archive

Copyright © 2026 Lee Sangyul.
