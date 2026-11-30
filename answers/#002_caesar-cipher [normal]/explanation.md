# #002 암호화 (Caesar Cipher) — 문제 해설

**Difficulty: Normal | Language: Python, C**

## 1. 문제 요약
양수, 음수, 0의 이동량을 처리한다. 문자 코드 직접 연산 및 한 칸씩 반복 이동하는 방식은 금지된다.

## 2. 출제 의도
문자 코드와 알파벳의 순서가 별개의 개념임을 이해하고, 탐색과 모듈러 연산을 조합한다.

## 3. 핵심 원리
대문자와 소문자 알파벳 표를 각각 준비한다. 현재 문자의 인덱스 j를 찾아 (j+m)%26 위치의 문자를 선택한다. 찾지 못하면 원래 문자를 유지한다.

Python에서 양의 제수 26에 대한 나머지는 0~25이다. C는 음수 피제수의 나머지가 음수일 수 있으므로 ((m%26)+26)%26을 사용한다.

| m | Python m%26 | C 정규화 결과 |
|---:|---:|---:|
| -27 | 25 | 25 |
| -1 | 25 | 25 |
| 0 | 0 | 0 |
| 26 | 0 | 0 |
| 28 | 2 | 2 |

## 4. 풀이 과정
1. 이동량을 0~25로 정규화한다.
2. 각 문자를 알파벳 표에서 찾는다.
3. 발견한 인덱스를 이동시킨다.
4. 표에 없는 문자는 그대로 복사한다.
5. 결과를 반환하고 출력한다.

## 5. 실행 예시
m=-1, S=AbZ!이면 정규화 결과는 25이다.

| 문자 | 인덱스 | 이동 후 | 결과 |
|---|---:|---:|---|
| A | 0 | 25 | Z |
| b | 1 | 0 | a |
| Z | 25 | 24 | Y |
| ! | - | - | ! |

출력: ZaY!

## 6. Python 해설
upper와 lower는 알파벳 표이다. in으로 존재 여부를 확인하고 index()로 위치를 얻는다. chr(), ord()를 사용하지 않는다. 존재하지 않는 문자에 index()를 호출하면 ValueError가 발생할 수 있으므로 먼저 검사한다.

## 7. C 해설
answer[i]에 원본을 먼저 복사한다. j를 0~25까지 탐색하며 upper[j] 또는 lower[j]와 같은 경우 결과를 갱신하고 break한다. 문자 코드가 아니라 배열 인덱스를 계산하므로 제한에 맞는다.

기존 scanf 방식은 선행 공백을 제거할 수 있고 길이 제한이 없다. n과 실제 길이가 일치하며 버퍼에 들어간다고 가정하는 답안이다.

## 8. 제한사항 점검
- sol() 구현: 충족.
- Python chr(), ord() 미사용: 충족.
- C 문자 코드 직접 산술 연산 미사용: 충족.
- 한 칸씩 m회 이동하지 않음: 충족. 26회 이하의 탐색은 이동 반복과 다르다.

## 9. 복잡도
알파벳 표 크기는 상수 26이므로 탐색은 O(26n)=O(n)이다. C 시간 O(n), Python 문자열 연결의 최악 시간은 O(n²)이다. 표와 작업 변수는 O(1), 논리적인 출력 공간은 O(n)이다.

## 10. 오답 유형
- C에서 음수 나머지를 인덱스로 사용함.
- 이동량 0을 처리하지 못함.
- 영문자가 아닌 문자도 index()로 찾음.
- 직접 문자 코드 연산을 사용하여 제한 위반.

## 11. 추가 테스트
| n | m | S | 출력 |
|---:|---:|---|---|
| 4 | -1 | AbZ! | ZaY! |
| 3 | -27 | ABC | ZAB |
| 3 | 0 | XYZ | XYZ |
| 3 | 28 | XYZ | ZAB |
| 4 | -26 | A 1! | A 1! |

## 12. 권장 채점 기준
| 항목 | 점수 |
|---|---:|
| 입출력 및 sol | 5 |
| 이동량 정규화 | 10 |
| 알파벳 탐색 | 15 |
| 대소문자 및 기타 문자 처리 | 10 |
| 순환 및 제한 준수 | 10 |
| 합계 | 50 |

## 13. 학습 정리
언어별 나머지 연산의 차이와 인덱스 기반 접근을 이해하는 문제이다.

## 모범 답안 전문

### Python

```python
def sol(n, m, s):
    answer = ""
    upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    lower = "abcdefghijklmnopqrstuvwxyz"

    m %= 26

    for i in range(n):
        if s[i] in upper:
            answer += upper[(upper.index(s[i]) + m) % 26]
        elif s[i] in lower:
            answer += lower[(lower.index(s[i]) + m) % 26]
        else:
            answer += s[i]

    return answer


n, m = map(int, input().split())
s = input()

print(sol(n, m, s))
```

### C

```c
#include <stdio.h>

char answer[100001];

char* sol(int n, int m, char* s) {
    char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char lower[] = "abcdefghijklmnopqrstuvwxyz";

    m = ((m % 26) + 26) % 26;

    for (int i = 0; i < n; i++) {
        answer[i] = s[i];

        for (int j = 0; j < 26; j++) {
            if (s[i] == upper[j]) {
                answer[i] = upper[(j + m) % 26];
                break;
            }
            else if (s[i] == lower[j]) {
                answer[i] = lower[(j + m) % 26];
                break;
            }
        }
    }

    answer[n] = '\0';

    return answer;
}

int main(void) {
    int n, m;
    char s[100001];

    scanf("%d %d", &n, &m);
    scanf(" %[^\n]", s);

    printf("%s\n", sol(n, m, s));

    return 0;
}
```

---

채점표는 권장 부분 점수 기준이며 확정 정책이 아니다. 추가 테스트의 예상 결과는 규칙에 따른 분석이며 실제 실행 검증 결과가 아니다.

Coding Problem Archive

Copyright © 2026 Lee Sangyul.
