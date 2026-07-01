// 이 파일을 채운 뒤 answer.cpp와 비교해보세요
// 16.3 STL 알고리즘 소개 - 빈칸채우기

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
    /* [빈칸 1] 힌트: auto itr에 min_element(container의 begin~end range)의 결과를 대입 */
    cout << *itr << endl;

    itr = max_element(container.begin(), container.end());
    /* [빈칸 2] 힌트: itr이 가리키는 값을 역참조하여 출력 */

    // find로 값 3의 위치를 찾은 뒤, 그 앞에 128을 삽입
    itr = find(container.begin(), container.end(), 3);
    /* [빈칸 3] 힌트: container에서 itr 위치 앞에 128을 삽입 (insert 사용) */

    for (auto& e : container) cout << e << " ";
    cout << endl;

    // list는 임의 접근 반복자를 지원하지 않으므로
    // std::sort(container.begin(), container.end()) 대신 멤버 함수 sort()를 사용한다.
    /* [빈칸 4] 힌트: container를 오름차순으로 정렬 (list의 멤버 함수 사용, 전역 std::sort 아님) */

    for (auto& e : container) cout << e << " ";
    cout << endl;

    // 마찬가지로 std::reverse 대신 list의 멤버 함수 reverse()를 사용한다.
    /* [빈칸 5] 힌트: container의 순서를 뒤집기 (list의 멤버 함수 사용) */

    for (auto& e : container) cout << e << " ";
    cout << endl;

    return 0;
}
