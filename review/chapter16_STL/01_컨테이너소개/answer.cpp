// 16.1 표준 템플릿 라이브러리, 컨테이너 소개 - 정답 코드
// 원본: Chapter16/16.1 표준 템플릿 라이브러리, 컨테이너 소개/16.1 표준 템플릿 라이브러리, 컨테이너 소개.cpp
// 원본에서 주석으로 죽어있던 시행착오 코드를 정리하고, 모든 컨테이너 종류가
// 실제로 실행되도록 main()에서 순서대로 호출하는 완성 버전입니다.

#include <iostream>
#include <vector>
#include <deque>
#include <stack>
#include <queue>
#include <set>
#include <map>
#include <string>

using namespace std;

void sequence_containers();
void associative_containers();
void container_adapters();

int main()
{
    sequence_containers();
    associative_containers();
    container_adapters();

    return 0;
}

void sequence_containers()
{
    cout << "== sequence containers ==" << endl;

    // vector : 동적 배열, 뒤쪽 삽입/삭제가 빠름
    {
        vector<int> vec;
        for (int i = 0; i < 10; ++i)
            vec.push_back(i);

        for (auto& e : vec)
            cout << e << " ";
        cout << endl;
    }

    // deque : 양쪽 끝 삽입/삭제가 모두 빠른 컨테이너
    {
        deque<int> deq;
        for (int i = 0; i < 10; ++i)
        {
            deq.push_back(i);
            deq.push_front(i);
        }

        for (auto& e : deq)
            cout << e << " ";
        cout << endl;
    }
}

void associative_containers()
{
    cout << "== associative containers ==" << endl;

    // set : 중복을 허용하지 않는 집합, 자동 정렬
    {
        set<string> str_set;

        str_set.insert("Hello");
        str_set.insert("World");
        str_set.insert("Hello"); // 중복 삽입은 무시된다

        cout << str_set.size() << endl; // 2

        for (auto& e : str_set)
            cout << e << " ";
        cout << endl;
    }

    // multiset : 중복을 허용하는 집합
    {
        multiset<string> str_set;

        str_set.insert("Hello");
        str_set.insert("World");
        str_set.insert("Hello");

        cout << str_set.size() << endl; // 3

        for (auto& e : str_set)
            cout << e << " ";
        cout << endl;
    }

    // map : key/value 쌍을 저장 (json과 유사한 구조)
    {
        map<char, int> m;
        m['c'] = 50;
        m['b'] = 20;
        m['a'] = 10;

        cout << m['a'] << endl; // 10

        m['a'] = 100; // 갱신

        cout << m['a'] << endl; // 100

        for (auto& e : m)
            cout << e.first << " " << e.second << " ";
        cout << endl;
    }

    // multimap : 중복 키를 허용하는 map
    {
        multimap<char, int> m;
        m.insert(pair<char, int>('a', 10)); // C++14 이전 방식
        m.insert(pair('b', 10));            // C++17부터 템플릿 인자 추론 가능
        m.insert(pair('c', 10));
        m.insert(pair('b', 100));

        cout << m.count('a') << endl; // 1

        for (auto& e : m)
            cout << e.first << " " << e.second << " ";
        cout << endl;
    }
}

void container_adapters()
{
    cout << "== container adapters ==" << endl;

    // stack : LIFO
    {
        cout << "Stack" << endl;

        stack<int> stk;
        stk.push(1);    // push는 값을 복사해서 넣는다
        stk.emplace(2); // emplace는 새 객체를 그 자리에서 생성한다
        stk.emplace(3);
        cout << stk.top() << endl;
        stk.pop();
        cout << stk.top() << endl;
    }

    // queue : FIFO
    {
        cout << "Queue" << endl;

        queue<int> q;
        q.push(1);
        q.push(2);
        q.push(3);
        cout << q.front() << " " << q.back() << endl;
        q.pop();
        cout << q.front() << " " << q.back() << endl;
    }

    // priority_queue : 항상 가장 큰(우선순위가 높은) 값이 top
    {
        cout << "Priority queue" << endl;

        priority_queue<int> pq;

        for (const int n : { 1, 8, 5, 6, 3, 4, 0, 9, 7, 2 })
            pq.push(n);

        for (int i = 0; i < 10; ++i)
        {
            cout << pq.top() << endl;
            pq.pop();
        }
    }
}
