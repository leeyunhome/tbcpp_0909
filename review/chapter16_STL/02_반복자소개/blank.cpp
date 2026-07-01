// 이 파일을 채운 뒤 answer.cpp와 비교해보세요
// 16_2 STL 반복자 소개 - 빈칸채우기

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
    /* [빈칸 1] 힌트: itr이 container의 첫 원소를 가리키도록 대입 (begin 사용) */
    while (itr != container.end())
    {
        /* [빈칸 2] 힌트: itr이 가리키는 원소의 key(first)와 value(second)를 출력 */
        /* [빈칸 3] 힌트: itr을 다음 원소로 이동 (전위 증가 사용) */
    }
    cout << endl;

    return 0;
}
