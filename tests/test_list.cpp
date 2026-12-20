#include <gtest/gtest.h>
#include "my_lib/list.h"

#include <algorithm>
#include <list>
#include <memory>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using std_plus::List;

namespace {

template<typename ListT>
typename ListT::iterator advance_it(typename ListT::iterator it, size_t n) {
    while (n--) ++it;
    return it;
}

template<typename ListT>
std::vector<typename ListT::value_type> to_vec(const ListT& l) {
    std::vector<typename ListT::value_type> out;
    for (const auto& x : l) out.push_back(x);
    return out;
}

template<typename T>
std::vector<T> to_vec_std(const std::list<T>& l) {
    return std::vector<T>(l.begin(), l.end());
}

// Тип со счётчиком живых объектов.
struct Tracked {
    static int alive;
    int value;

    explicit Tracked(int v = 0) : value(v) { ++alive; }
    Tracked(const Tracked& o) : value(o.value) { ++alive; }
    Tracked(Tracked&& o) noexcept : value(o.value) { ++alive; }
    Tracked& operator=(const Tracked&) = default;
    Tracked& operator=(Tracked&&) noexcept = default;
    ~Tracked() { --alive; }

    bool operator==(const Tracked& o) const { return value == o.value; }
    bool operator!=(const Tracked& o) const { return value != o.value; }
    bool operator<(const Tracked& o) const { return value < o.value; }
};

int Tracked::alive = 0;

// Тип без конструктора по умолчанию.
struct NoDefault {
    int value;
    explicit NoDefault(int v) : value(v) {}
    NoDefault(const NoDefault&) = default;
    NoDefault(NoDefault&&) noexcept = default;
    NoDefault& operator=(const NoDefault&) = default;
    NoDefault& operator=(NoDefault&&) noexcept = default;
    bool operator==(const NoDefault& o) const { return value == o.value; }
    bool operator<(const NoDefault& o) const { return value < o.value; }
};

// Тип, копирование которого можно заставить бросить исключение.
struct ThrowingCopy {
    static int alive;
    static bool should_throw;
    int value;

    explicit ThrowingCopy(int v = 0) : value(v) { ++alive; }
    ThrowingCopy(const ThrowingCopy& o) : value(o.value) {
        if (should_throw) {
            throw std::runtime_error("ThrowingCopy: copy failed");
        }
        ++alive;
    }
    ThrowingCopy(ThrowingCopy&& o) noexcept : value(o.value) { ++alive; }
    ThrowingCopy& operator=(const ThrowingCopy&) = default;
    ThrowingCopy& operator=(ThrowingCopy&&) noexcept = default;
    ~ThrowingCopy() { --alive; }

    bool operator==(const ThrowingCopy& o) const { return value == o.value; }
    bool operator<(const ThrowingCopy& o) const { return value < o.value; }
};

int ThrowingCopy::alive = 0;
bool ThrowingCopy::should_throw = false;

} // namespace

TEST(ListTest, DefaultIsEmpty) {
    List<int> l;
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(l.size(), 0u);
    EXPECT_EQ(l.begin(), l.end());
    EXPECT_THROW(l.front(), std::out_of_range);
    EXPECT_THROW(l.back(), std::out_of_range);
    EXPECT_THROW(l.pop_front(), std::out_of_range);
    EXPECT_THROW(l.pop_back(), std::out_of_range);
}

TEST(ListTest, PushPopBothEnds) {
    List<int> l;
    l.push_back(2);
    l.push_back(3);
    l.push_front(1);
    l.push_front(0);

    EXPECT_EQ(l.size(), 4u);
    EXPECT_EQ(l.front(), 0);
    EXPECT_EQ(l.back(), 3);
    EXPECT_EQ(to_vec(l), (std::vector<int>{0, 1, 2, 3}));

    l.front() = 10;
    l.back() = 30;
    l.pop_front();
    l.pop_back();
    EXPECT_EQ(to_vec(l), (std::vector<int>{1, 2}));
}

TEST(ListTest, Constructors) {
    List<int> filled(3, 7);
    EXPECT_EQ(to_vec(filled), (std::vector<int>{7, 7, 7}));

    List<int> zeroes(3);
    EXPECT_EQ(to_vec(zeroes), (std::vector<int>{0, 0, 0}));

    List<int> init = { 1, 2, 3 };
    EXPECT_EQ(to_vec(init), (std::vector<int>{1, 2, 3}));

    int arr[] = { 4, 5, 6 };
    List<int> from_arr(arr);
    EXPECT_EQ(to_vec(from_arr), (std::vector<int>{4, 5, 6}));

    List<int> copy(from_arr);
    EXPECT_EQ(copy, from_arr);
    copy.front() = 100;
    EXPECT_EQ(from_arr.front(), 4);

    List<int> moved(std::move(copy));
    EXPECT_EQ(to_vec(moved), (std::vector<int>{100, 5, 6}));
    EXPECT_TRUE(copy.empty());
    EXPECT_EQ(copy.begin(), copy.end());

    List<int> assigned;
    assigned = moved;
    EXPECT_EQ(assigned, moved);
    assigned = std::move(moved);
    EXPECT_EQ(to_vec(assigned), (std::vector<int>{100, 5, 6}));
    EXPECT_TRUE(moved.empty());
}

TEST(ListTest, InsertAndErase) {
    List<int> l = { 1, 4 };
    auto it = l.insert(l.begin(), 0);
    EXPECT_EQ(*it, 0);
    l.insert(advance_it<List<int>>(l.begin(), 3), 5);
    l.insert(advance_it<List<int>>(l.begin(), 2), 2, 99);
    EXPECT_EQ(to_vec(l), (std::vector<int>{0, 1, 99, 99, 4, 5}));

    it = l.erase(advance_it<List<int>>(l.begin(), 2));
    EXPECT_EQ(*it, 99);
    EXPECT_EQ(to_vec(l), (std::vector<int>{0, 1, 99, 4, 5}));

    auto last = l.erase(advance_it<List<int>>(l.begin(), 1),
                        advance_it<List<int>>(l.begin(), 4));
    EXPECT_EQ(*last, 5);
    EXPECT_EQ(to_vec(l), (std::vector<int>{0, 5}));

    EXPECT_THROW(l.erase(l.end()), std::out_of_range);
}

TEST(ListTest, ResizeAndClear) {
    List<int> l = { 1, 2, 3 };
    l.resize(5);
    EXPECT_EQ(to_vec(l), (std::vector<int>{1, 2, 3, 0, 0}));
    l.resize(2);
    EXPECT_EQ(to_vec(l), (std::vector<int>{1, 2}));
    l.resize(4, 8);
    EXPECT_EQ(to_vec(l), (std::vector<int>{1, 2, 8, 8}));

    l.clear();
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(l.size(), 0u);
    l.push_back(42);
    EXPECT_EQ(to_vec(l), (std::vector<int>{42}));
}

TEST(ListTest, ReverseSortUniqueRemove) {
    List<int> l = { 3, 1, 2, 2, 1, 5 };
    l.reverse();
    EXPECT_EQ(to_vec(l), (std::vector<int>{5, 1, 2, 2, 1, 3}));

    l.sort();
    EXPECT_EQ(to_vec(l), (std::vector<int>{1, 1, 2, 2, 3, 5}));

    size_t removed = l.unique();
    EXPECT_EQ(removed, 2u);
    EXPECT_EQ(to_vec(l), (std::vector<int>{1, 2, 3, 5}));

    removed = l.remove(2);
    EXPECT_EQ(removed, 1u);
    EXPECT_EQ(to_vec(l), (std::vector<int>{1, 3, 5}));
    EXPECT_EQ(l.remove(100), 0u);

    List<int> empty;
    empty.reverse();
    empty.sort();
    EXPECT_TRUE(empty.empty());
}

TEST(ListTest, Merge) {
    List<int> a = { 1, 3, 5, 7 };
    List<int> b = { 2, 4, 6 };
    a.merge(b);
    EXPECT_TRUE(b.empty());
    EXPECT_EQ(to_vec(a), (std::vector<int>{1, 2, 3, 4, 5, 6, 7}));

    List<int> same = { 2, 2 };
    a.merge(same);
    EXPECT_EQ(to_vec(a), (std::vector<int>{1, 2, 2, 2, 3, 4, 5, 6, 7}));

    a.merge(a); // самослияние — без изменений
    EXPECT_EQ(a.size(), 9u);
}

TEST(ListTest, Splice) {
    List<int> a = { 1, 2, 3 };
    List<int> b = { 4, 5, 6 };

    a.splice(advance_it<List<int>>(a.begin(), 1), b);
    EXPECT_TRUE(b.empty());
    EXPECT_EQ(to_vec(a), (std::vector<int>{1, 4, 5, 6, 2, 3}));

    List<int> c = { 10, 20, 30 };
    a.splice(a.begin(), c, advance_it<List<int>>(c.begin(), 1));
    EXPECT_EQ(to_vec(a), (std::vector<int>{20, 1, 4, 5, 6, 2, 3}));
    EXPECT_EQ(to_vec(c), (std::vector<int>{10, 30}));

    List<int> d = { 100, 200, 300, 400 };
    a.splice(advance_it<List<int>>(a.begin(), 2), d,
             advance_it<List<int>>(d.begin(), 1),
             advance_it<List<int>>(d.begin(), 3));
    EXPECT_EQ(to_vec(a), (std::vector<int>{20, 1, 200, 300, 4, 5, 6, 2, 3}));
    EXPECT_EQ(to_vec(d), (std::vector<int>{100, 400}));

    // Перестановка внутри одного списка.
    auto first = advance_it<List<int>>(a.begin(), 0);
    auto last = advance_it<List<int>>(a.begin(), 3);
    a.splice(advance_it<List<int>>(a.begin(), 4), a, first, last);
    EXPECT_EQ(to_vec(a), (std::vector<int>{300, 20, 1, 200, 4, 5, 6, 2, 3}));

    // Вставка диапазона в позицию внутри него — no-op.
    auto before = to_vec(a);
    a.splice(advance_it<List<int>>(a.begin(), 1), a,
             advance_it<List<int>>(a.begin(), 0),
             advance_it<List<int>>(a.begin(), 3));
    EXPECT_EQ(to_vec(a), before);

    EXPECT_THROW(a.splice(a.begin(), d, d.end()), std::out_of_range);
}

TEST(ListTest, FindRfindCount) {
    List<int> l = { 1, 2, 3, 2, 4, 2 };
    EXPECT_EQ(l.find(2), 1);
    EXPECT_EQ(l.rfind(2), 5);
    EXPECT_EQ(l.find(9), -1);
    EXPECT_EQ(l.rfind(9), -1);
    EXPECT_EQ(l.count(2), 3u);
    EXPECT_EQ(l.count(9), 0u);
}

TEST(ListTest, IteratorsBidirectional) {
    List<int> l = { 1, 2, 3 };
    auto it = l.begin();
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    it++;
    EXPECT_EQ(*it, 3);
    --it;
    EXPECT_EQ(*it, 2);
    it--;
    EXPECT_EQ(*it, 1);
    it = l.end();
    --it;
    EXPECT_EQ(*it, 3);
    *it = 30;
    EXPECT_EQ(l.back(), 30);

    int expected = 1;
    std::vector<int> expected_values = { 1, 2, 30 };
    for (int x : l) EXPECT_EQ(x, expected_values[expected++ - 1]);

    // std::distance работает благодаря iterator_traits.
    EXPECT_EQ(std::distance(l.begin(), l.end()), 3);
}

TEST(ListTest, ComparisonsAndOutput) {
    List<int> a = { 1, 2, 3 };
    List<int> b = { 1, 2, 4 };
    List<int> c = { 1, 2 };
    EXPECT_TRUE(a == a);
    EXPECT_TRUE(a != b);
    EXPECT_TRUE(a < b);
    EXPECT_TRUE(b > a);
    EXPECT_TRUE(a <= b);
    EXPECT_TRUE(b >= a);
    EXPECT_TRUE(c < a);
    EXPECT_TRUE(a > c);
    EXPECT_FALSE(a < c);

    std::ostringstream os;
    os << a;
    EXPECT_EQ(os.str(), "[1, 2, 3]");
    std::ostringstream empty_os;
    empty_os << List<int>();
    EXPECT_EQ(empty_os.str(), "[]");
}

TEST(ListTest, NonTrivialType) {
    List<std::string> l;
    l.push_back("beta");
    l.push_front("alpha");
    l.insert(advance_it<List<std::string>>(l.begin(), 1), "mid");
    l.push_back("alpha");
    l.sort();
    EXPECT_EQ(l.front(), "alpha");
    EXPECT_EQ(l.back(), "mid");

    List<std::string> copy = l;
    copy.pop_front();
    EXPECT_EQ(l.size(), 4u);
    EXPECT_EQ(copy.size(), 3u);

    l.reverse();
    std::ostringstream os;
    os << l;
    EXPECT_EQ(os.str(), "[mid, beta, alpha, alpha]");
}

TEST(ListTest, RandomStressAgainstStdList) {
    std::mt19937 rng(777);
    List<int> l;
    std::list<int> ref;

    for (int step = 0; step < 3000; ++step) {
        int op = static_cast<int>(rng() % 10);
        int value = static_cast<int>(rng() % 50);
        if (op == 0) {
            l.push_back(value);
            ref.push_back(value);
        } else if (op == 1) {
            l.push_front(value);
            ref.push_front(value);
        } else if (op == 2 && !ref.empty()) {
            l.pop_back();
            ref.pop_back();
        } else if (op == 3 && !ref.empty()) {
            l.pop_front();
            ref.pop_front();
        } else if (op == 4) {
            size_t pos = ref.empty() ? 0 : rng() % (ref.size() + 1);
            l.insert(advance_it<List<int>>(l.begin(), pos), value);
            ref.insert(std::next(ref.begin(), static_cast<std::ptrdiff_t>(pos)), value);
        } else if (op == 5 && !ref.empty()) {
            size_t pos = rng() % ref.size();
            auto lit = advance_it<List<int>>(l.begin(), pos);
            auto rit = std::next(ref.begin(), static_cast<std::ptrdiff_t>(pos));
            l.erase(lit);
            ref.erase(rit);
        } else if (op == 6) {
            l.reverse();
            ref.reverse();
        } else if (op == 7) {
            l.sort();
            ref.sort();
        } else if (op == 8) {
            l.unique();
            ref.unique();
        } else if (op == 9) {
            l.remove(value);
            ref.remove(value);
        }

        ASSERT_EQ(l.size(), ref.size()) << "step " << step;
        if (step % 20 == 0) {
            ASSERT_EQ(to_vec(l), to_vec_std(ref)) << "step " << step;
        }
    }

    ASSERT_EQ(to_vec(l), to_vec_std(ref));
}

TEST(ListTest, FrontBackReturnReferences) {
    static_assert(std::is_same_v<decltype(std::declval<List<int>&>().front()), int&>);
    static_assert(std::is_same_v<decltype(std::declval<const List<int>&>().front()), const int&>);
    static_assert(std::is_same_v<decltype(std::declval<List<int>&>().back()), int&>);
    static_assert(std::is_same_v<decltype(std::declval<const List<int>&>().back()), const int&>);

    List<int> l = { 1, 2, 3 };
    l.front() = 10;
    l.back() = 30;
    EXPECT_EQ(to_vec(l), (std::vector<int>{ 10, 2, 30 }));

    const List<int>& cl = l;
    EXPECT_EQ(cl.front(), 10);
    EXPECT_EQ(cl.back(), 30);
}

TEST(ListTest, ConstIteratorsAreReallyConst) {
    List<int> l = { 1, 2, 3 };
    const List<int>& cl = l;

    static_assert(std::is_same_v<decltype(cl.begin()), List<int>::const_iterator>);
    static_assert(std::is_same_v<decltype(cl.end()), List<int>::const_iterator>);
    static_assert(std::is_same_v<decltype(*cl.begin()), const int&>);
    static_assert(std::is_same_v<decltype(*l.begin()), int&>);

    List<int>::const_iterator ci = l.begin(); // iterator -> const_iterator
    EXPECT_EQ(*ci, 1);
    EXPECT_EQ(std::distance(cl.begin(), cl.end()), 3);
    EXPECT_EQ(cl.cbegin(), cl.begin());
    EXPECT_EQ(cl.cend(), cl.end());

    *l.begin() = 42;
    EXPECT_EQ(cl.front(), 42);
}

TEST(ListTest, MoveConstructorIsNoexceptAndDoesNotAllocateSentinel) {
    static_assert(std::is_nothrow_move_constructible_v<List<int>>);

    List<int> l = { 1, 2, 3 };
    List<int> moved(std::move(l));
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(l.begin(), l.end());
    EXPECT_EQ(to_vec(moved), (std::vector<int>{ 1, 2, 3 }));

    // Перемещённый-из список снова пригоден.
    l.push_back(7);
    EXPECT_EQ(to_vec(l), (std::vector<int>{ 7 }));
}

TEST(ListTest, DestroysValuesOnClearErasePopResize) {
    Tracked::alive = 0;

    {
        List<Tracked> l = { Tracked(1), Tracked(2), Tracked(3), Tracked(4) };
        EXPECT_EQ(l.size(), 4u);
        EXPECT_EQ(Tracked::alive, 4);

        l.erase(advance_it<List<Tracked>>(l.begin(), 1));
        EXPECT_EQ(l.size(), 3u);
        EXPECT_EQ(Tracked::alive, 3);

        l.pop_front();
        EXPECT_EQ(l.size(), 2u);
        EXPECT_EQ(Tracked::alive, 2);

        l.resize(5, Tracked(9));
        EXPECT_EQ(l.size(), 5u);
        EXPECT_EQ(Tracked::alive, 5);

        l.resize(2);
        EXPECT_EQ(l.size(), 2u);
        EXPECT_EQ(Tracked::alive, 2);

        l.clear();
        EXPECT_EQ(Tracked::alive, 0);

        l.push_back(Tracked(7));
        EXPECT_EQ(Tracked::alive, 1);
    }

    EXPECT_EQ(Tracked::alive, 0);
}

TEST(ListTest, SortAndMergeDoNotCreateExtraValues) {
    Tracked::alive = 0;

    {
        List<Tracked> l = { Tracked(3), Tracked(1), Tracked(2) };
        EXPECT_EQ(Tracked::alive, 3);

        l.sort(); // O(1) дополнительной памяти: значения не копируются
        EXPECT_EQ(Tracked::alive, 3);
        EXPECT_EQ(l.front().value, 1);
        EXPECT_EQ(l.back().value, 3);

        List<Tracked> other = { Tracked(0), Tracked(4) };
        EXPECT_EQ(Tracked::alive, 5);
        l.merge(other);
        EXPECT_TRUE(other.empty());
        EXPECT_EQ(Tracked::alive, 5);
        EXPECT_EQ(l.size(), 5u);
        EXPECT_EQ(l.front().value, 0);
        EXPECT_EQ(l.back().value, 4);
    }

    EXPECT_EQ(Tracked::alive, 0);
}

TEST(ListTest, SupportsNonDefaultConstructibleType) {
    List<NoDefault> l;
    l.push_back(NoDefault(2));
    l.push_front(NoDefault(0));
    l.insert(std::next(l.begin()), NoDefault(1));

    ASSERT_EQ(l.size(), 3u);
    EXPECT_EQ(l.front().value, 0);
    EXPECT_EQ(l.back().value, 2);

    l.sort();
    EXPECT_EQ(l.front().value, 0);
    EXPECT_EQ(l.back().value, 2);

    List<NoDefault> copy = l;
    EXPECT_EQ(copy.size(), 3u);

    List<NoDefault> moved(std::move(copy));
    EXPECT_TRUE(copy.empty());
    EXPECT_EQ(moved.size(), 3u);
    EXPECT_EQ(moved.front().value, 0);
}

TEST(ListTest, SupportsMoveOnlyType) {
    List<std::unique_ptr<int>> l;
    l.push_back(std::make_unique<int>(1));
    l.push_front(std::make_unique<int>(0));
    l.push_back(std::make_unique<int>(2));

    ASSERT_EQ(l.size(), 3u);
    EXPECT_EQ(*l.front(), 0);
    EXPECT_EQ(*l.back(), 2);

    List<std::unique_ptr<int>> moved(std::move(l));
    ASSERT_EQ(moved.size(), 3u);
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(*moved.front(), 0);
    EXPECT_EQ(*moved.back(), 2);

    l.push_back(std::make_unique<int>(7)); // moved-from список снова пригоден
    EXPECT_EQ(l.size(), 1u);
    EXPECT_EQ(*l.front(), 7);
}

TEST(ListTest, ExceptionSafetyOnPushAndInsert) {
    ThrowingCopy::alive = 0;
    ThrowingCopy::should_throw = false;

    {
        List<ThrowingCopy> l;
        l.push_back(ThrowingCopy(1));
        l.push_back(ThrowingCopy(2));
        ASSERT_EQ(l.size(), 2u);
        const int alive_before = ThrowingCopy::alive;

        ThrowingCopy value(99);
        ThrowingCopy::should_throw = true;
        EXPECT_THROW(l.push_back(value), std::runtime_error);
        EXPECT_THROW(l.insert(l.begin(), value), std::runtime_error);
        EXPECT_EQ(l.size(), 2u);
        EXPECT_EQ(ThrowingCopy::alive, alive_before + 1); // +1 — сам value
        EXPECT_EQ(l.front().value, 1);
        EXPECT_EQ(l.back().value, 2);

        ThrowingCopy::should_throw = false;
        l.push_back(value);
        EXPECT_EQ(l.size(), 3u);
        EXPECT_EQ(ThrowingCopy::alive, alive_before + 2);
    }

    EXPECT_EQ(ThrowingCopy::alive, 0);
    ThrowingCopy::should_throw = false;
}
