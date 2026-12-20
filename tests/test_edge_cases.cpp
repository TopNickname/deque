#include <gtest/gtest.h>
#include "my_lib/deque.h"
#include "my_lib/list.h"
#include "my_lib/queue.h"
#include "my_lib/stack.h"

#include <algorithm>
#include <deque>
#include <iterator>
#include <list>
#include <queue>
#include <random>
#include <stack>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using std_plus::Deque;
using std_plus::List;
using std_plus::Queue;
using std_plus::Stack;

namespace {

template<typename Container>
std::vector<typename Container::value_type> contents(const Container& c) {
    return std::vector<typename Container::value_type>(c.begin(), c.end());
}

template<typename Q>
void expect_queue_equal(Q& q, std::queue<int>& ref) {
    ASSERT_EQ(q.size(), ref.size());
    ASSERT_EQ(q.empty(), ref.empty());
    Q copy = q;
    std::queue<int> rcopy = ref;
    while (!rcopy.empty()) {
        EXPECT_EQ(copy.front(), rcopy.front());
        EXPECT_EQ(copy.back(), rcopy.back());
        copy.pop();
        rcopy.pop();
    }
    EXPECT_TRUE(copy.empty());
}

template<typename S>
void expect_stack_equal(S& s, std::stack<int>& ref) {
    ASSERT_EQ(s.size(), ref.size());
    ASSERT_EQ(s.empty(), ref.empty());
    S copy = s;
    std::stack<int> rcopy = ref;
    while (!rcopy.empty()) {
        EXPECT_EQ(copy.top(), rcopy.top());
        copy.pop();
        rcopy.pop();
    }
    EXPECT_TRUE(copy.empty());
}

struct StableItem {
    int key;
    int id;
};

// Сравнение только по ключу — проверяет устойчивость sort/merge.
bool operator<(const StableItem& a, const StableItem& b) {
    return a.key < b.key;
}

bool operator==(const StableItem& a, const StableItem& b) {
    return a.key == b.key && a.id == b.id;
}

std::ostream& operator<<(std::ostream& os, const StableItem& x) {
    return os << "{" << x.key << "," << x.id << "}";
}

} // namespace

TEST(EdgeCasesTest, DequeWrappedRandomOperationsMatchStdDeque) {
    std::mt19937 rng(987654321);
    Deque<int> d;
    std::deque<int> ref;

    auto check = [&](int step) {
        ASSERT_EQ(d.size(), ref.size()) << "step " << step;
        ASSERT_EQ(d.empty(), ref.empty()) << "step " << step;
        ASSERT_EQ(contents(d), contents(ref)) << "step " << step;
        ASSERT_GE(d.capacity(), d.size());
        if (!ref.empty()) {
            ASSERT_EQ(d.front(), ref.front()) << "step " << step;
            ASSERT_EQ(d.back(), ref.back()) << "step " << step;
        }
    };

    // Голова сдвинута относительно начала буфера.
    for (int i = 0; i < 20; ++i) {
        d.push_back(i);
        ref.push_back(i);
    }
    for (int i = 0; i < 13; ++i) {
        d.pop_front();
        ref.pop_front();
    }
    check(-1);

    for (int step = 0; step < 4000; ++step) {
        int op = static_cast<int>(rng() % 12);
        int value = static_cast<int>(rng() % 1000);
        if (op == 0 || op == 1) {
            d.push_back(value);
            ref.push_back(value);
        } else if (op == 2 || op == 3) {
            d.push_front(value);
            ref.push_front(value);
        } else if (op == 4 && !ref.empty()) {
            d.pop_back();
            ref.pop_back();
        } else if (op == 5 && !ref.empty()) {
            d.pop_front();
            ref.pop_front();
        } else if (op == 6) {
            size_t pos = ref.empty() ? 0 : rng() % (ref.size() + 1);
            d.insert(pos, value);
            ref.insert(ref.begin() + static_cast<std::ptrdiff_t>(pos), value);
        } else if (op == 7 && !ref.empty()) {
            size_t pos = rng() % ref.size();
            size_t cnt = 1 + rng() % (ref.size() - pos);
            if (rng() % 2 == 0) cnt = 1;
            d.erase(pos, cnt);
            ref.erase(ref.begin() + static_cast<std::ptrdiff_t>(pos),
                      ref.begin() + static_cast<std::ptrdiff_t>(pos + cnt));
        } else if (op == 8) {
            size_t new_size = rng() % 80;
            d.resize(new_size);
            ref.resize(new_size, 0);
        } else if (op == 9 && !ref.empty()) {
            // Алгоритмы на "закольцованном" буфере.
            std::reverse(d.begin(), d.end());
            std::reverse(ref.begin(), ref.end());
        } else if (op == 10 && !ref.empty()) {
            size_t k = rng() % ref.size();
            std::rotate(d.begin(), d.begin() + static_cast<std::ptrdiff_t>(k), d.end());
            std::rotate(ref.begin(), ref.begin() + static_cast<std::ptrdiff_t>(k), ref.end());
        } else if (op == 11 && ref.size() > 1) {
            d.shrink_to_fit();
            EXPECT_EQ(d.capacity(), d.size());
        }
        check(step);
    }
}

TEST(EdgeCasesTest, DequeSelfAssignmentMoveAndReuse) {
    Deque<int> d;
    std::deque<int> ref;
    for (int i = 0; i < 30; ++i) {
        d.push_back(i);
        ref.push_back(i);
    }
    for (int i = 0; i < 11; ++i) {
        d.pop_front();
        ref.pop_front();
    }

    d = d; // самоприсваивание копированием
    EXPECT_EQ(contents(d), contents(ref));
    d.swap(d); // самосвап
    EXPECT_EQ(contents(d), contents(ref));

    Deque<int> moved(std::move(d));
    EXPECT_EQ(contents(moved), contents(ref));
    EXPECT_TRUE(d.empty());
    EXPECT_EQ(d.size(), 0u);
    // Перемещённый-из контейнер пригоден для дальнейшей работы.
    d.push_back(42);
    d.push_front(41);
    EXPECT_EQ(contents(d), (std::vector<int>{ 41, 42 }));
    d = std::move(moved);
    EXPECT_EQ(contents(d), contents(ref));
    EXPECT_TRUE(moved.empty());
    moved.push_back(7);
    EXPECT_EQ(moved.front(), 7);

    Deque<int> self_swap;
    self_swap.push_back(1);
    std::swap(self_swap, self_swap);
    EXPECT_EQ(contents(self_swap), (std::vector<int>{ 1 }));
}

TEST(EdgeCasesTest, DequeBoundariesEmptyReuseAndExceptions) {
    Deque<int> d;
    std::deque<int> ref;

    d.erase(0, 0);
    ref.erase(ref.begin(), ref.begin());
    std::sort(d.begin(), d.end());
    std::sort(ref.begin(), ref.end());
    d.shrink_to_fit();
    EXPECT_EQ(d.capacity(), 0);
    EXPECT_TRUE(d.empty());

    // Вставка в пустой deque.
    d.insert(0, 5);
    ref.insert(ref.begin(), 5);
    EXPECT_EQ(contents(d), contents(ref));

    // Вставка в конец и в начало при заполненном буфере.
    for (int i = 0; i < 40; ++i) {
        if (i % 2) { d.insert(0, i); ref.insert(ref.begin(), i); }
        else { d.insert(d.size(), i); ref.insert(ref.end(), i); }
    }
    EXPECT_EQ(contents(d), contents(ref));

    EXPECT_THROW(d.insert(d.size() + 1, 1), std::out_of_range);
    EXPECT_THROW(d.erase(d.size(), 1), std::out_of_range);
    EXPECT_THROW(d.erase(d.size(), 2), std::out_of_range);
    EXPECT_THROW(d.erase(d.size() - 1, 2), std::out_of_range);
    EXPECT_THROW(d[d.size()], std::out_of_range);

    // erase(i, 0) — пустой диапазон, ничего не меняет.
    auto before = contents(d);
    d.erase(d.size() / 2, 0);
    EXPECT_EQ(contents(d), before);

    d.clear();
    d.shrink_to_fit();
    EXPECT_EQ(d.capacity(), 0);
    EXPECT_TRUE(d.empty());
    d.push_front(1);
    d.push_back(2);
    d.push_back(3);
    EXPECT_EQ(contents(d), (std::vector<int>{ 1, 2, 3 }));

    // Многократно опустошаем и снова заполняем.
    for (int round = 0; round < 5; ++round) {
        while (!d.empty()) {
            if (round % 2) d.pop_front();
            else d.pop_back();
        }
        for (int i = 0; i < 10; ++i) d.push_back(round * 10 + i);
        ASSERT_EQ(d.size(), 10u);
        ASSERT_EQ(d.front(), round * 10);
        ASSERT_EQ(d.back(), round * 10 + 9);
    }
}

TEST(EdgeCasesTest, ListSpliceScenariosMatchStdList) {
    auto check = [](const List<int>& l, const std::list<int>& ref) {
        EXPECT_EQ(contents(l), contents(ref));
    };

    // 1. Диапазон в конец, в начало, в середину.
    {
        List<int> l = { 1, 2, 3, 4, 5 };
        std::list<int> ref = { 1, 2, 3, 4, 5 };
        l.splice(l.end(), l, std::next(l.begin(), 1), std::next(l.begin(), 3));
        ref.splice(ref.end(), ref, std::next(ref.begin(), 1), std::next(ref.begin(), 3));
        check(l, ref);

        l.splice(l.begin(), l, std::prev(l.end()), l.end());
        ref.splice(ref.begin(), ref, std::prev(ref.end()), ref.end());
        check(l, ref);

        l.splice(std::next(l.begin(), 4), l, l.begin(), std::next(l.begin(), 3));
        ref.splice(std::next(ref.begin(), 4), ref, ref.begin(), std::next(ref.begin(), 3));
        check(l, ref);
    }

    // 2. Диапазон до самого end() (last == end()).
    {
        List<int> l = { 1, 2, 3, 4, 5, 6 };
        std::list<int> ref = { 1, 2, 3, 4, 5, 6 };
        l.splice(l.begin(), l, std::next(l.begin(), 2), l.end());
        ref.splice(ref.begin(), ref, std::next(ref.begin(), 2), ref.end());
        check(l, ref);
    }

    // 3. Одиночный элемент внутри одного списка.
    {
        List<int> l = { 1, 2, 3, 4 };
        std::list<int> ref = { 1, 2, 3, 4 };
        auto it = std::next(l.begin(), 1);
        auto rit = std::next(ref.begin(), 1);
        l.splice(l.begin(), l, it);       // [2,1,3,4]
        ref.splice(ref.begin(), ref, rit);
        check(l, ref);

        it = std::next(l.begin(), 3);
        rit = std::next(ref.begin(), 3);
        l.splice(l.begin(), l, it);       // [4,2,1,3]
        ref.splice(ref.begin(), ref, rit);
        check(l, ref);

        it = std::next(l.begin(), 1);
        rit = std::next(ref.begin(), 1);
        l.splice(it, l, it);              // no-op
        ref.splice(rit, ref, rit);
        check(l, ref);

        it = std::next(l.begin(), 1);
        rit = std::next(ref.begin(), 1);
        l.splice(std::next(it), l, it);   // no-op (сразу после себя)
        ref.splice(std::next(rit), ref, rit);
        check(l, ref);
    }

    // 4. Перенос между списками: весь список, один элемент, диапазон.
    {
        List<int> a = { 1, 2, 3 };
        List<int> b;
        std::list<int> ra = { 1, 2, 3 };
        std::list<int> rb;
        a.splice(std::next(a.begin(), 1), b); // пустой b — no-op
        ra.splice(std::next(ra.begin(), 1), rb);
        check(a, ra);

        b.splice(b.begin(), a); // b пуст, забирает весь a
        rb.splice(rb.begin(), ra);
        check(a, ra);
        check(b, rb);

        a.splice(a.begin(), b, std::next(b.begin(), 2));
        ra.splice(ra.begin(), rb, std::next(rb.begin(), 2));
        check(a, ra);
        check(b, rb);

        b.splice(b.end(), a);
        rb.splice(rb.end(), ra);
        check(a, ra);
        check(b, rb);

        // Пустой диапазон first == last.
        b.splice(b.begin(), a, a.begin(), a.begin());
        rb.splice(rb.begin(), ra, ra.begin(), ra.begin());
        check(a, ra);
        check(b, rb);

        // После переносов исходный список снова пригоден.
        a.push_back(100);
        ra.push_back(100);
        check(a, ra);
    }

    // 5. Итераторы на перенесённые элементы остаются валидными.
    {
        List<int> a = { 10, 20 };
        List<int> b = { 1, 2, 3, 4 };
        std::list<int> ra = { 10, 20 };
        std::list<int> rb = { 1, 2, 3, 4 };
        auto it_b = std::next(b.begin(), 1); // элемент 2
        auto rit_b = std::next(rb.begin(), 1);
        auto check_pos = std::next(b.begin(), 1); // позиция перед 2
        auto rcheck_pos = std::next(rb.begin(), 1);
        a.splice(a.end(), b, check_pos, std::next(b.begin(), 3)); // переносим [2,3]
        ra.splice(ra.end(), rb, rcheck_pos, std::next(rb.begin(), 3));
        EXPECT_EQ(*it_b, 2);
        EXPECT_EQ(*rit_b, 2);
        EXPECT_EQ(*std::next(it_b), 3);
        check(a, ra);
        check(b, rb);

        auto it_a = std::prev(a.end(), 1); // 3
        EXPECT_EQ(*it_a, 3);
        ++it_a;
        EXPECT_EQ(it_a, a.end());
        --it_a;
        --it_a;
        EXPECT_EQ(*it_a, 2);
        --it_a;
        EXPECT_EQ(*it_a, 20);
    }
}

TEST(EdgeCasesTest, ListSortAndMergeStabilityMatchesStd) {
    List<StableItem> l;
    std::list<StableItem> ref;
    std::vector<StableItem> data = {
        { 3, 0 }, { 1, 1 }, { 3, 2 }, { 2, 3 }, { 1, 4 },
        { 3, 5 }, { 1, 6 }, { 2, 7 }, { 3, 8 }
    };
    for (const auto& x : data) {
        l.push_back(x);
        ref.push_back(x);
    }

    l.sort();
    ref.sort();
    ASSERT_EQ(contents(l).size(), contents(ref).size());
    for (size_t i = 0; i < contents(ref).size(); ++i) {
        EXPECT_EQ(contents(l)[i], contents(ref)[i]);
    }

    List<StableItem> a = { { 1, 10 }, { 2, 11 }, { 2, 12 }, { 4, 13 } };
    List<StableItem> b = { { 2, 20 }, { 2, 21 }, { 3, 22 }, { 4, 23 } };
    std::list<StableItem> ra = { { 1, 10 }, { 2, 11 }, { 2, 12 }, { 4, 13 } };
    std::list<StableItem> rb = { { 2, 20 }, { 2, 21 }, { 3, 22 }, { 4, 23 } };

    a.merge(b);
    ra.merge(rb);
    EXPECT_TRUE(b.empty());
    EXPECT_TRUE(rb.empty());
    ASSERT_EQ(contents(a).size(), contents(ra).size());
    for (size_t i = 0; i < contents(ra).size(); ++i) {
        EXPECT_EQ(contents(a)[i], contents(ra)[i]) << "index " << i;
    }

    // Слияние с пустым и самослияние.
    List<StableItem> empty;
    std::list<StableItem> rempty;
    a.merge(empty);
    ra.merge(rempty);
    EXPECT_EQ(a.size(), ra.size());
    a.merge(a);
    ra.merge(ra);
    ASSERT_EQ(contents(a).size(), contents(ra).size());
    for (size_t i = 0; i < contents(ra).size(); ++i) {
        EXPECT_EQ(contents(a)[i], contents(ra)[i]);
    }

    // Слияние в пустой список: источник становится пустым, приёмник получает всё.
    empty.merge(a);
    rempty.merge(ra);
    EXPECT_TRUE(a.empty());
    EXPECT_TRUE(ra.empty());
    ASSERT_EQ(contents(empty).size(), contents(rempty).size());
    for (size_t i = 0; i < contents(rempty).size(); ++i) {
        EXPECT_EQ(contents(empty)[i], contents(rempty)[i]);
    }

    // Исходный список после merge очищен и пригоден для работы.
    b.push_back({ 9, 99 });
    EXPECT_EQ(b.size(), 1u);
}

TEST(EdgeCasesTest, ListSelfAssignmentMoveAndBoundaries) {
    List<int> l = { 1, 2, 3 };
    std::list<int> ref = { 1, 2, 3 };

    l = l;
    EXPECT_EQ(contents(l), contents(ref));
    l.swap(l);
    EXPECT_EQ(contents(l), contents(ref));

    List<int> moved(std::move(l));
    EXPECT_EQ(contents(moved), contents(ref));
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(l.begin(), l.end());
    l.push_back(5);
    EXPECT_EQ(contents(l), (std::vector<int>{ 5 }));
    l = std::move(moved);
    EXPECT_EQ(contents(l), contents(ref));
    EXPECT_TRUE(moved.empty());
    moved.push_front(8);
    EXPECT_EQ(contents(moved), (std::vector<int>{ 8 }));

    List<int> self_swap;
    self_swap.push_back(1);
    std::swap(self_swap, self_swap);
    EXPECT_EQ(contents(self_swap), (std::vector<int>{ 1 }));

    // insert с n == 0 возвращает pos и ничего не меняет.
    auto pos = std::next(l.begin(), 1);
    auto ret = l.insert(pos, 0, 99);
    EXPECT_EQ(ret, pos);
    EXPECT_EQ(contents(l), contents(ref));

    // Вставка нескольких копий в начало, середину и конец.
    List<int> li = { 5, 6 };
    std::list<int> ri = { 5, 6 };
    li.insert(li.begin(), 3, 1);
    ri.insert(ri.begin(), 3, 1);
    li.insert(std::next(li.begin(), 2), 2, 9);
    ri.insert(std::next(ri.begin(), 2), 2, 9);
    li.insert(li.end(), 2, 7);
    ri.insert(ri.end(), 2, 7);
    EXPECT_EQ(contents(li), contents(ri));

    // erase пустого диапазона и всего диапазона.
    auto it = std::next(li.begin(), 2);
    EXPECT_EQ(li.erase(it, it), it);
    li.erase(li.begin(), li.end());
    ri.erase(ri.begin(), ri.end());
    EXPECT_TRUE(li.empty());
    EXPECT_EQ(contents(li), contents(ri));
    li.push_back(1);
    EXPECT_EQ(li.front(), 1);

    // resize до нуля и обратно.
    List<int> lr = { 1, 2, 3 };
    lr.resize(0);
    EXPECT_TRUE(lr.empty());
    lr.resize(3, 4);
    EXPECT_EQ(contents(lr), (std::vector<int>{ 4, 4, 4 }));

    // Итераторы, кроме удалённого, остаются валидными.
    List<int> li2 = { 1, 2, 3, 4 };
    auto it1 = li2.begin();
    auto it3 = std::next(li2.begin(), 2);
    li2.erase(std::next(li2.begin(), 1));
    EXPECT_EQ(*it1, 1);
    EXPECT_EQ(*it3, 3);
    ++it1;
    EXPECT_EQ(*it1, 3);
}

TEST(EdgeCasesTest, QueueAndStackInterleavedWrapMatchStd) {
    Queue<int> q;
    std::queue<int> rq;
    Stack<int> s;
    std::stack<int> rs;

    for (int round = 0; round < 15; ++round) {
        for (int i = 0; i < 25; ++i) {
            int v = round * 100 + i;
            q.push(v); rq.push(v);
            s.push(v); rs.push(v);
        }
        expect_queue_equal(q, rq);
        expect_stack_equal(s, rs);
        for (int i = 0; i < 18; ++i) {
            q.pop(); rq.pop();
            s.pop(); rs.pop();
        }
        expect_queue_equal(q, rq);
        expect_stack_equal(s, rs);
    }

    // Чередование push/pop в одном темпе.
    size_t q_count = q.size();
    for (size_t i = 0; i < q_count; ++i) {
        q.pop(); rq.pop();
        expect_queue_equal(q, rq);
        q.push(7); rq.push(7);
        expect_queue_equal(q, rq);
    }
    while (!q.empty()) {
        q.pop(); rq.pop();
        expect_queue_equal(q, rq);
    }
    size_t s_count = s.size();
    for (size_t i = 0; i < s_count; ++i) {
        s.pop(); rs.pop();
        expect_stack_equal(s, rs);
        s.push(9); rs.push(9);
        expect_stack_equal(s, rs);
    }
    while (!s.empty()) {
        s.pop(); rs.pop();
        expect_stack_equal(s, rs);
    }

    // Самосвап, перемещение, повторное использование.
    q.push(1); q.push(2);
    std::queue<int> rq2; rq2.push(1); rq2.push(2);
    q = q;
    expect_queue_equal(q, rq2);
    q.swap(q);
    expect_queue_equal(q, rq2);

    Queue<int> qm(std::move(q));
    expect_queue_equal(qm, rq2);
    EXPECT_TRUE(q.empty());
    q.push(5);
    EXPECT_EQ(q.front(), 5);
    q = std::move(qm);
    expect_queue_equal(q, rq2);
    EXPECT_TRUE(qm.empty());
    qm.push(6);
    EXPECT_EQ(qm.back(), 6);

    s.push(1); s.push(2);
    std::stack<int> rs2; rs2.push(1); rs2.push(2);
    s = s;
    expect_stack_equal(s, rs2);
    s.swap(s);
    expect_stack_equal(s, rs2);
    Stack<int> sm(std::move(s));
    expect_stack_equal(sm, rs2);
    EXPECT_TRUE(s.empty());
    s.push(5);
    EXPECT_EQ(s.top(), 5);
    s = std::move(sm);
    expect_stack_equal(s, rs2);
    EXPECT_TRUE(sm.empty());
}

TEST(EdgeCasesTest, QueueAndStackComparisonsMatchStd) {
    std::vector<int> v1 = { 1, 2 };
    std::vector<int> v2 = { 1, 2 };
    std::vector<int> v3 = { 1, 3 };
    std::vector<int> v4 = { 1, 2, 3 };
    std::vector<std::vector<int>> variants = { {}, v1, v2, v3, v4 };

    for (const auto& a : variants) {
        for (const auto& b : variants) {
            Queue<int> qa, qb;
            std::queue<int> rqa, rqb;
            Stack<int> sa, sb;
            std::stack<int> rsa, rsb;
            for (int x : a) {
                qa.push(x); rqa.push(x);
                sa.push(x); rsa.push(x);
            }
            for (int x : b) {
                qb.push(x); rqb.push(x);
                sb.push(x); rsb.push(x);
            }

            EXPECT_EQ(qa == qb, rqa == rqb);
            EXPECT_EQ(qa != qb, rqa != rqb);
            EXPECT_EQ(qa < qb, rqa < rqb);
            EXPECT_EQ(qa > qb, rqa > rqb);
            EXPECT_EQ(qa <= qb, rqa <= rqb);
            EXPECT_EQ(qa >= qb, rqa >= rqb);

            EXPECT_EQ(sa == sb, rsa == rsb);
            EXPECT_EQ(sa != sb, rsa != rsb);
            EXPECT_EQ(sa < sb, rsa < rsb);
            EXPECT_EQ(sa > sb, rsa > rsb);
            EXPECT_EQ(sa <= sb, rsa <= rsb);
            EXPECT_EQ(sa >= sb, rsa >= rsb);
        }
    }
}

TEST(EdgeCasesTest, NonTrivialTypeOperations) {
    Deque<std::string> d = { "beta", "alpha", "beta", "gamma" };
    std::deque<std::string> rd = { "beta", "alpha", "beta", "gamma" };

    d.erase(1, 2); // удаляем "alpha","beta" внутри кольцевого буфера
    rd.erase(rd.begin() + 1, rd.begin() + 3);
    EXPECT_EQ(contents(d), contents(rd));

    d.push_front("zero");
    rd.push_front("zero");
    d.shrink_to_fit();
    std::sort(d.begin(), d.end());
    std::sort(rd.begin(), rd.end());
    EXPECT_EQ(contents(d), contents(rd));

    List<std::string> l = { "one", "two", "three", "two" };
    std::list<std::string> rl = { "one", "two", "three", "two" };
    EXPECT_EQ(l.remove("two"), 2u);
    rl.remove("two");
    EXPECT_EQ(contents(l), contents(rl));
    l.splice(l.end(), l, l.begin());
    rl.splice(rl.end(), rl, rl.begin());
    EXPECT_EQ(contents(l), contents(rl));

    Queue<std::string> q;
    std::queue<std::string> rq;
    q.push("a"); rq.push("a");
    q.push("b"); rq.push("b");
    q.front() = "A";
    q.back() = "B";
    EXPECT_EQ(q.front(), "A");
    EXPECT_EQ(q.back(), "B");
    q.pop(); q.pop();
    q.push("c");
    EXPECT_EQ(q.front(), "c");
    rq.pop(); rq.pop(); rq.push("c");
    EXPECT_EQ(q.front(), rq.front());
}
