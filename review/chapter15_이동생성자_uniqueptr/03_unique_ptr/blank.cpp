// 이 파일을 채운 뒤 answer.cpp와 비교해보세요
// 15_5 unique_ptr - 빈칸채우기

#include <iostream>
#include <memory>
#include "Resource.h"

// make_unique는 new보다 안전하다 (예외 안전성, 코드 간결함).
auto doSomething()
{
    /* [빈칸 1] 힌트: new Resource(5) 대신 std::make_unique<Resource>(5)를 사용해서 unique_ptr을 만들어 반환한다 */
}

// unique_ptr은 복사할 수 없으므로 함수 매개변수로 값 전달을 받으면
// 호출하는 쪽에서 반드시 std::move로 소유권을 넘겨줘야 한다.
// 함수 안에서 다 쓴 뒤에는 다시 반환해서 호출자가 소유권을 되돌려 받을 수 있다.
auto doSomething2(std::unique_ptr<Resource> res)
{
    res->setAll(100);
    res->print();

    return res;
}

int main()
{
    {
        /* [빈칸 2] 힌트: std::make_unique<Resource>(5)로 res1을 만든다 (auto res1 = ...) */
        res1->setAll(1);
        res1->print();

        std::cout << std::boolalpha;
        std::cout << static_cast<bool>(res1) << std::endl;

        // doSomething2로 소유권을 넘기고(std::move), 함수가 반환한 unique_ptr을
        // 다시 res1에 대입해서 소유권을 되돌려 받는다.
        /* [빈칸 3] 힌트: unique_ptr은 복사가 금지되어 있으므로 doSomething2(res1)처럼 그냥 넘기면 컴파일 에러가 난다. std::move로 소유권을 넘기고, 반환값을 다시 res1에 대입해서 돌려받는 패턴을 완성하라: res1 = doSomething2( ... ); */

        std::cout << std::boolalpha;
        std::cout << static_cast<bool>(res1) << std::endl; // std::move 후 함수에서 되돌려 받았으므로 다시 true여야 한다

        res1->print();
    }

    return 0;
}
