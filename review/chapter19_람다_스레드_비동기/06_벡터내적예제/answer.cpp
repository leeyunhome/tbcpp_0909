// 19.6 멀티쓰레딩 예제 (벡터 내적) - 정답 코드
// 원본: Chapter19/19.6 멀티쓰레딩 예제 (벡터 내적)/19.6 멀티쓰레딩 예제 (벡터 내적).cpp
// 같은 벡터 내적(dot product) 계산을 서로 다른 동시성 기법으로 구현해
// 성능과 코드 스타일을 비교하는 예제입니다.
//   - 단일 스레드 std::inner_product (기준)
//   - Naive : 여러 스레드가 공유 변수 sum에 락 없이 접근 (레이스 컨디션 있음, 비교용)
//   - Lockguard(scoped_lock) : 공유 변수 접근을 매번 잠금으로 보호
//   - Atomic : 공유 변수를 atomic으로 선언해 락 없이 안전하게 누적
//   - Future : 각 스레드가 지역 변수에 부분합을 계산해 반환하고, main에서 합산 (공유 자원 없음)
//   - std::transform_reduce : 표준 라이브러리의 병렬 알고리즘 사용

#include <iostream>
#include <chrono>
#include <vector>
#include <random>
#include <future>
#include <thread>
#include <algorithm>
#include <numeric>
#include <functional>
#include <execution>

using namespace std;

mutex mtx;

// 레이스 컨디션이 있는 버전 (여러 스레드가 동시에 sum을 읽고 써서 결과가 부정확할 수 있음)
void dotProductNaive(const vector<int>& v0, const vector<int>& v1,
    const unsigned i_start, const unsigned i_end, unsigned long long& sum)
{
    for (unsigned i = i_start; i < i_end; ++i)
        sum += v0[i] * v1[i];
}

// scoped_lock으로 공유 변수 접근을 보호하는 버전
void dotProductLock(const vector<int>& v0, const vector<int>& v1,
    const unsigned i_start, const unsigned i_end, unsigned long long& sum)
{
    for (unsigned i = i_start; i < i_end; ++i)
    {
        std::scoped_lock lock(mtx); // c++17, RAII 방식으로 스코프를 벗어나면 자동 해제

        sum += v0[i] * v1[i];
    }
}

// atomic으로 공유 변수를 안전하게 누적하는 버전
void dotProductAtomic(const vector<int>& v0, const vector<int>& v1,
    const unsigned i_start, const unsigned i_end, atomic<unsigned long long>& sum)
{
    for (unsigned i = i_start; i < i_end; ++i)
    {
        sum += v0[i] * v1[i];
    }
}

// 공유 자원 없이 지역 변수에서 부분합을 계산해 반환하는 버전 (std::async와 함께 사용)
auto dotProductFuture(const vector<int>& v0, const vector<int>& v1,
    const unsigned i_start, const unsigned i_end)
{
    int sum = 0; // local sum
    for (unsigned i = i_start; i < i_end; ++i)
    {
        sum += v0[i] * v1[i];
    }

    return sum;
}

int main()
{
    /*
        v0 = {1, 2, 3}
        v1 = {4, 5, 6}
        v0_dot_v1 = 1*4 + 2*5 + 3*6
    */

    const long long n_data = 100'000'000;
    const unsigned  n_threads = 8;

    //initialize vectors
    std::vector<int> v0, v1;
    v0.reserve(n_data);
    v1.reserve(n_data);

    random_device seed;
    mt19937 engine(seed());

    uniform_int_distribution<> uniformDist(1, 10);

    for (long long i = 0; i < n_data; ++i)
    {
        v0.push_back(uniformDist(engine));
        v1.push_back(uniformDist(engine));
    }

    cout << "std::inner_product" << endl;
    {
        const auto sta = chrono::steady_clock::now();

        const auto sum = std::inner_product(v0.begin(), v0.end(), v1.begin(), 0ull);

        const chrono::duration<double> dur = chrono::steady_clock::now() - sta;

        cout << dur.count() << endl;
        cout << sum << endl;
        cout << endl;
    }

    cout << "Naive" << endl;
    {
        const auto sta = chrono::steady_clock::now();

        unsigned long long sum = 0;

        vector<thread> threads;
        threads.resize(n_threads);

        const unsigned n_per_thread = n_data / n_threads;  // assumes remainder = 0
        for (unsigned t = 0; t < n_threads; ++t)
            threads[t] = std::thread(dotProductNaive, std::ref(v0), std::ref(v1),
                t * n_per_thread, (t + 1) * n_per_thread, std::ref(sum));

        for (unsigned t = 0; t < n_threads; ++t)
            threads[t].join();

        const chrono::duration<double> dur = chrono::steady_clock::now() - sta;

        cout << dur.count() << endl;
        cout << sum << endl;
        cout << endl;
    }

    cout << "Lockguard" << endl;
    {
        const auto sta = chrono::steady_clock::now();

        unsigned long long sum = 0;

        vector<thread> threads;
        threads.resize(n_threads);

        const unsigned n_per_thread = n_data / n_threads;  // assumes remainder = 0
        for (unsigned t = 0; t < n_threads; ++t)
            threads[t] = std::thread(dotProductLock, std::ref(v0), std::ref(v1),
                t * n_per_thread, (t + 1) * n_per_thread, std::ref(sum));

        for (unsigned t = 0; t < n_threads; ++t)
            threads[t].join();

        const chrono::duration<double> dur = chrono::steady_clock::now() - sta;

        cout << dur.count() << endl;
        cout << sum << endl;
        cout << endl;
    }

    cout << "Atomic" << endl;
    {
        const auto sta = chrono::steady_clock::now();

        atomic<unsigned long long> sum = 0;

        vector<thread> threads;
        threads.resize(n_threads);

        const unsigned n_per_thread = n_data / n_threads;  // assumes remainder = 0
        for (unsigned t = 0; t < n_threads; ++t)
            threads[t] = std::thread(dotProductAtomic, std::ref(v0), std::ref(v1),
                t * n_per_thread, (t + 1) * n_per_thread, std::ref(sum));

        for (unsigned t = 0; t < n_threads; ++t)
            threads[t].join();

        const chrono::duration<double> dur = chrono::steady_clock::now() - sta;

        cout << dur.count() << endl;
        cout << sum << endl;
        cout << endl;
    }

    cout << "Future" << endl;
    {
        const auto sta = chrono::steady_clock::now();

        unsigned long long sum = 0;

        vector<std::future<int>> futures;
        futures.resize(n_threads);

        const unsigned n_per_thread = n_data / n_threads; // assumes remainder = 0
        for (unsigned t = 0; t < n_threads; ++t)
            futures[t] = std::async(dotProductFuture, std::ref(v0), std::ref(v1),
                t * n_per_thread, (t + 1) * n_per_thread);

        for (unsigned t = 0; t < n_threads; ++t)
            sum += futures[t].get();

        const chrono::duration<double> dur = chrono::steady_clock::now() - sta;

        cout << dur.count() << endl;
        cout << sum << endl;
        cout << endl;
    }

    cout << "std::transform_reduce" << endl;
    {
        const auto sta = chrono::steady_clock::now();

        const auto sum = std::transform_reduce(std::execution::par, v0.begin(), v0.end(), v1.begin(), 0ull);

        const chrono::duration<double> dur = chrono::steady_clock::now() - sta;

        cout << dur.count() << endl;
        cout << sum << endl;
        cout << endl;
    }

    return 0;
}
