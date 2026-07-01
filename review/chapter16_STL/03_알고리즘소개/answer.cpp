// 16.3 STL 알고리즘 소개 - 정답 코드
// 원본: Chapter16/16.3 STL 알고리즘 소개/16.3 STL 알고리즘 소개.cpp
// 원본에는 iterator를 auto로 받을지 const_iterator로 직접 타입을 쓸지 시행착오가 있었고,
// list를 정렬/역순할 때 전역 알고리즘(std::sort/std::reverse)을 시도했다가
// list는 임의접근 반복자를 지원하지 않아 멤버 함수(sort()/reverse())로 바꾼 흔적이 있었습니다.

#include <iostream>
#include <vector>
#include <list>
#include <algorithm>

using namespace std;

int main()
{
    list<int> container;
    for (int i = 0; i < 10; ++i)
        container.push_back(i);

    // 컨테이너에 상관없이 동작하는 전역 알고리즘: min_element / max_element
    auto itr = min_element(container.begin(), container.end());
    cout << *itr << endl;

    itr = max_element(container.begin(), container.end());
    cout << *itr << endl;

    // find로 값 3의 위치를 찾은 뒤, 그 앞에 128을 삽입
    itr = find(container.begin(), container.end(), 3);
    container.insert(itr, 128);

    for (auto& e : container) cout << e << " ";
    cout << endl;

    // list는 임의 접근 반복자를 지원하지 않으므로
    // std::sort(container.begin(), container.end()) 대신 멤버 함수 sort()를 사용한다.
    container.sort();

    for (auto& e : container) cout << e << " ";
    cout << endl;

    // 마찬가지로 std::reverse 대신 list의 멤버 함수 reverse()를 사용한다.
    container.reverse();

    for (auto& e : container) cout << e << " ";
    cout << endl;

    return 0;
}
