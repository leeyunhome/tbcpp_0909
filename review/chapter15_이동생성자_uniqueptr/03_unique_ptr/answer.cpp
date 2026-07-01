// 15_5 unique_ptr - 정답 코드
// 원본: Chapter15/15_5 unique_ptr/15_5 unique_ptr.cpp

#include <iostream>
#include <memory>
#include "Resource.h"

// make_unique는 new보다 안전하다 (예외 안전성, 코드 간결함).
auto doSomething()
{
    return std::make_unique<Resource>(5);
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
        auto res1 = std::make_unique<Resource>(5);
        res1->setAll(1);
        res1->print();

        std::cout << std::boolalpha;
        std::cout << static_cast<bool>(res1) << std::endl;

        // doSomething2로 소유권을 넘기고(std::move), 함수가 반환한 unique_ptr을
        // 다시 res1에 대입해서 소유권을 되돌려 받는다.
        res1 = doSomething2(std::move(res1));

        std::cout << std::boolalpha;
        std::cout << static_cast<bool>(res1) << std::endl;

        res1->print();
    }

    return 0;
}
