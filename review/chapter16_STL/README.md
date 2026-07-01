# Chapter 16 복습 자료 - STL 컨테이너, 반복자, 알고리즘

이 폴더는 `Chapter16` (16.1 ~ 16.3)의 내용을 빈칸채우기(fill-in-the-blank) 형식으로
복습하기 위한 실습 자료입니다. 실제 코드 수정 없이도 핵심 문법을 손으로 다시 써보면서
확인할 수 있도록 구성했습니다.

## 왜 이 챕터인가

이 챕터의 원본 소스 3개 파일은 죽은 주석(시행착오 후 주석 처리된 코드)의 비율이
파일당 평균 37.7%로, 전체 챕터 중 가장 높았습니다. 즉 STL을 처음 접할 때 실제로
가장 여러 번 고쳐 쓰고 헷갈렸던 구간이라는 뜻이므로, 그 지점들을 복습의 핵심
재료로 삼았습니다.

## 핵심 개념 요약

### 1. 컨테이너 (16.1)
- **시퀀스 컨테이너** (`vector`, `deque`, ...): 순서가 있는 데이터 저장. `vector`는
  뒤쪽 삽입/삭제가 빠르고, `deque`는 양쪽 끝 모두 빠름.
- **연관 컨테이너** (`set`, `multiset`, `map`, `multimap`): 키 기반으로 자동 정렬되어
  저장됨. `set`/`map`은 중복 키를 허용하지 않고, `multiset`/`multimap`은 허용.
- **컨테이너 어댑터** (`stack`, `queue`, `priority_queue`): 다른 컨테이너를 감싸서
  제한된 인터페이스(LIFO, FIFO, 우선순위)만 제공. `push()`는 값을 복사해서 넣고,
  `emplace()`는 그 자리에서 객체를 직접 생성한다는 차이가 있음.

### 2. 반복자 (16.2)
- 반복자는 컨테이너 내부 구조를 몰라도 원소를 순회할 수 있게 해주는 추상화.
- `begin()` / `end()`로 시작과 "끝의 다음" 위치를 얻고, `++itr`로 다음 원소로 이동.
- **map/multimap의 반복자가 가리키는 원소는 `pair<const Key, Value>`** 이므로
  `*itr`로 통째로 출력하면 원하는 형태로 나오지 않는다. `itr->first`(키),
  `itr->second`(값)로 나눠서 접근해야 함.

### 3. 알고리즘 (16.3)
- `<algorithm>`의 전역 함수(`min_element`, `max_element`, `find`, `sort`, `reverse`, ...)는
  반복자 범위 `(begin, end)`를 받아 컨테이너 종류에 상관없이 동작하도록 설계됨.
- 단, **`std::sort` / `std::reverse`는 임의 접근 반복자(random access iterator)가
  필요**하기 때문에 `list`처럼 임의 접근을 지원하지 않는 컨테이너에는 쓸 수 없다.
  이런 경우 `list`가 자체 제공하는 멤버 함수 `sort()` / `reverse()`를 사용해야 함.
- `find`로 찾은 반복자를 `insert(itr, value)`에 그대로 넘겨서 특정 원소 앞에
  값을 끼워 넣을 수 있다.

## 원본에서 특히 헷갈렸던 지점 (시행착오 요약)

- **16.1**: `sequence_containers()`와 `container_adapters()` 함수 자체를 통째로
  주석 처리해 `main()`에서 호출하지 않은 채 방치한 부분이 많았음. `set`/`multiset`,
  `map`/`multimap`처럼 "중복 허용 여부"만 다른 컨테이너 쌍을 번갈아 주석 처리하며
  비교해본 흔적이 있었음.
- **16.2**: map의 반복자를 다른 컨테이너처럼 `*itr`로 바로 역참조해보려다 주석으로
  남기고, 결국 `itr->first`/`itr->second`로 바꾼 시행착오가 있었음. map 반복자의
  원소 타입이 `pair`라는 점이 핵심 학습 포인트.
- **16.3**: iterator를 `auto`로 받을지 `list<int>::const_iterator`로 명시할지
  갈팡질팡한 흔적, 그리고 `std::sort`/`std::reverse`를 `list`에 그대로 썼다가
  (list는 임의 접근 반복자가 없어 컴파일이 안 되므로) 멤버 함수 `sort()`/`reverse()`로
  바꾼 흔적이 남아 있었음.

## 실습 목록 및 사용법

각 폴더에는 `blank.cpp`(빈칸 채우기용)와 `answer.cpp`(정답)가 있습니다.

| 폴더 | 원본 대응 | 다루는 내용 |
|---|---|---|
| `01_컨테이너소개/` | 16.1 | vector/deque 선언, multiset 선언, pair 템플릿 인자 추론, stack의 emplace, priority_queue의 top 출력 |
| `02_반복자소개/` | 16_2 | const_iterator를 begin()으로 초기화, `itr->first`/`itr->second` 접근, `++itr`로 순회 |
| `03_알고리즘소개/` | 16.3 | `min_element`/`max_element`에 iterator range 전달, `*itr` 역참조, `insert`, list의 `sort()`/`reverse()` 멤버 함수 |

### 사용 방법

1. 원하는 폴더에서 `blank.cpp`를 엽니다.
2. `/* [빈칸 N] 힌트: ... */` 주석이 있는 위치에 알맞은 코드를 채웁니다.
3. 컴파일해서 원하는 출력이 나오는지 확인합니다. (예: `g++ -std=c++17 blank.cpp -o blank && ./blank`)
4. 막히면 같은 폴더의 `answer.cpp`를 열어 비교합니다.

빈칸 형식은 모든 실습에서 아래와 같이 통일되어 있습니다.

```cpp
/* [빈칸 N] 힌트: <한 줄 힌트> */
```

각 `answer.cpp`는 원본에 있던 죽은 주석(시행착오/대안 코드)을 모두 제거하고,
최종적으로 올바르게 동작하는 코드만 남긴 컴파일 가능한 완성 버전입니다.
