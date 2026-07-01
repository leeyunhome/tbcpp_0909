// 16_2 STL 반복자 소개 - 정답 코드
// 원본: Chapter16/16_2 STL 반복자 소개/16_2 STL 반복자 소개.cpp
// 원본에는 map의 반복자를 *itr로 직접 역참조해보려던 시도가 주석으로 남아 있었지만,
// map의 원소는 pair<const Key, Value>이므로 first/second로 접근해야 합니다.

#include <iostream>
#include <vector>
#include <list>
#include <set>
#include <map>

using namespace std;

int main()
{
    map<int, char> container;
    for (int i = 0; i < 10; ++i)
        container.insert(make_pair(i, 65 + i));

    // map의 원소는 pair<const int, char> 이므로,
    // const_iterator로 순회하며 first/second로 key/value에 접근한다.
    map<int, char>::const_iterator itr;
    itr = container.begin();
    while (itr != container.end())
    {
        cout << itr->first << " " << itr->second << endl;
        ++itr;
    }
    cout << endl;

    return 0;
}
