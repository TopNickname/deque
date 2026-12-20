#include <gtest/gtest.h>
#include "my_lib/deque.h"
#include "my_lib/list.h"
#include "my_lib/queue.h"
#include "my_lib/stack.h"

#include <algorithm>
#include <deque>
#include <iterator>
#include <list>
#include <numeric>
#include <queue>
#include <random>
#include <stack>
#include <string>
#include <type_traits>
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

} // namespace

TEST(AlgorithmsTest, IteratorCategoriesMatchStd) {
    using DequeCat = typename std::iterator_traits<Deque<int>::iterator>::iterator_category;
    using ListCat = typename std::iterator_traits<List<int>::iterator>::iterator_category;
    using StdDequeCat = typename std::iterator_traits<std::deque<int>::iterator>::iterator_category;
    using StdListCat = typename std::iterator_traits<std::list<int>::iterator>::iterator_category;

    static_assert(std::is_same_v<DequeCat, StdDequeCat>, "Deque iterator must be random access");
    static_assert(std::is_same_v<ListCat, StdListCat>, "List iterator must be bidirectional");
    SUCCEED();
}

TEST(AlgorithmsTest, DequeRandomAccessAlgorithmsMatchStdDeque) {
    Deque<int> d;
    std::deque<int> ref;

    auto fill = [](auto& c) {
        for (int i = 0; i < 60; ++i) c.push_back(i);
        for (int i = 0; i < 30; ++i) c.pop_front();
        for (int i = 0; i < 100; ++i) c.push_back((i * 37) % 101);
        for (int i = 0; i < 50; ++i) c.push_front((i * 53) % 97);
    };
    fill(d);
    fill(ref);
    ASSERT_EQ(contents(d), contents(ref));

    std::sort(d.begin(), d.end());
    std::sort(ref.begin(), ref.end());
    EXPECT_EQ(contents(d), contents(ref));

    std::reverse(d.begin(), d.end());
    std::reverse(ref.begin(), ref.end());
    EXPECT_EQ(contents(d), contents(ref));

    std::rotate(d.begin(), d.begin() + 47, d.end());
    std::rotate(ref.begin(), ref.begin() + 47, ref.end());
    EXPECT_EQ(contents(d), contents(ref));

    std::stable_sort(d.begin(), d.end(),
        [](int a, int b) { return (a % 10) < (b % 10); });
    std::stable_sort(ref.begin(), ref.end(),
        [](int a, int b) { return (a % 10) < (b % 10); });
    EXPECT_EQ(contents(d), contents(ref));

    std::mt19937 g1(2026), g2(2026);
    std::shuffle(d.begin(), d.end(), g1);
    std::shuffle(ref.begin(), ref.end(), g2);
    EXPECT_EQ(contents(d), contents(ref));

    std::nth_element(d.begin(), d.begin() + 33, d.end());
    std::nth_element(ref.begin(), ref.begin() + 33, ref.end());
    EXPECT_EQ(contents(d), contents(ref));

    std::partition(d.begin(), d.end(), [](int x) { return x % 2 == 0; });
    std::partition(ref.begin(), ref.end(), [](int x) { return x % 2 == 0; });
    EXPECT_EQ(contents(d), contents(ref));

    std::make_heap(d.begin(), d.end());
    std::make_heap(ref.begin(), ref.end());
    EXPECT_TRUE(std::is_heap(d.begin(), d.end()));
    EXPECT_EQ(d.front(), ref.front());
    std::sort_heap(d.begin(), d.end());
    std::sort_heap(ref.begin(), ref.end());
    EXPECT_EQ(contents(d), contents(ref));
}

TEST(AlgorithmsTest, DequeQueriesAndModifiersMatchStdDeque) {
    Deque<int> d;
    std::deque<int> ref;
    auto fill = [](auto& c) {
        for (int i = 0; i < 41; ++i) c.push_back(i % 6);
        for (int i = 0; i < 13; ++i) c.pop_front();
        for (int i = 0; i < 17; ++i) c.push_back((i * 3) % 6);
    };
    fill(d);
    fill(ref);
    ASSERT_EQ(contents(d), contents(ref));
    ASSERT_GT(d.size(), 10u);

    EXPECT_EQ(std::distance(d.begin(), d.end()), std::distance(ref.begin(), ref.end()));
    EXPECT_EQ(std::find(d.begin(), d.end(), 4) - d.begin(),
              std::find(ref.begin(), ref.end(), 4) - ref.begin());
    EXPECT_EQ(std::find(d.begin(), d.end(), 123) - d.begin(),
              std::find(ref.begin(), ref.end(), 123) - ref.begin());
    EXPECT_EQ(std::count(d.begin(), d.end(), 3), std::count(ref.begin(), ref.end(), 3));
    EXPECT_EQ(std::count_if(d.begin(), d.end(), [](int x) { return x > 2; }),
              std::count_if(ref.begin(), ref.end(), [](int x) { return x > 2; }));
    EXPECT_EQ(std::accumulate(d.begin(), d.end(), 0),
              std::accumulate(ref.begin(), ref.end(), 0));
    EXPECT_EQ(*std::min_element(d.begin(), d.end()), *std::min_element(ref.begin(), ref.end()));
    EXPECT_EQ(*std::max_element(d.begin(), d.end()), *std::max_element(ref.begin(), ref.end()));
    EXPECT_EQ(std::adjacent_find(d.begin(), d.end()) - d.begin(),
              std::adjacent_find(ref.begin(), ref.end()) - ref.begin());

    // Итераторная арифметика.
    auto it = d.begin();
    auto rit = ref.begin();
    it += 5; rit += 5;
    EXPECT_EQ(*it, *rit);
    EXPECT_EQ(it[3], rit[3]);
    EXPECT_EQ(*(it + 2), *(rit + 2));
    EXPECT_EQ(*(3 + it), *(3 + rit));
    it -= 2; rit -= 2;
    EXPECT_EQ(*it, *rit);
    EXPECT_EQ((d.end() - d.begin()), (ref.end() - ref.begin()));
    EXPECT_LT(d.begin(), d.end());
    EXPECT_GT(d.end(), d.begin());
    EXPECT_LE(d.begin(), d.begin());
    EXPECT_GE(d.end(), d.begin());
    EXPECT_EQ(*(std::next(d.begin(), 4)), *(std::next(ref.begin(), 4)));
    EXPECT_EQ(*(std::prev(d.end(), 4)), *(std::prev(ref.end(), 4)));
    std::advance(it, 3);
    std::advance(rit, 3);
    EXPECT_EQ(*it, *rit);

    std::iter_swap(d.begin(), d.begin() + 2);
    std::iter_swap(ref.begin(), ref.begin() + 2);
    EXPECT_EQ(contents(d), contents(ref));

    std::transform(d.begin(), d.end(), d.begin(), [](int x) { return x * 2 + 1; });
    std::transform(ref.begin(), ref.end(), ref.begin(), [](int x) { return x * 2 + 1; });
    EXPECT_EQ(contents(d), contents(ref));

    std::replace(d.begin(), d.end(), 3, 100);
    std::replace(ref.begin(), ref.end(), 3, 100);
    EXPECT_EQ(contents(d), contents(ref));

    std::fill(d.begin() + 2, d.begin() + 6, -1);
    std::fill(ref.begin() + 2, ref.begin() + 6, -1);
    EXPECT_EQ(contents(d), contents(ref));

    std::sort(d.begin(), d.end());
    std::sort(ref.begin(), ref.end());
    for (int key : { -100, -1, 0, 1, 3, 5, 7, 11, 1000 }) {
        auto dl = std::lower_bound(d.begin(), d.end(), key);
        auto rl = std::lower_bound(ref.begin(), ref.end(), key);
        EXPECT_EQ(dl - d.begin(), rl - ref.begin()) << "key " << key;
        auto du = std::upper_bound(d.begin(), d.end(), key);
        auto ru = std::upper_bound(ref.begin(), ref.end(), key);
        EXPECT_EQ(du - d.begin(), ru - ref.begin()) << "key " << key;
        EXPECT_EQ(std::binary_search(d.begin(), d.end(), key),
                  std::binary_search(ref.begin(), ref.end(), key)) << "key " << key;
        auto dr = std::equal_range(d.begin(), d.end(), key);
        auto rr = std::equal_range(ref.begin(), ref.end(), key);
        EXPECT_EQ(dr.first - d.begin(), rr.first - ref.begin());
        EXPECT_EQ(dr.second - d.begin(), rr.second - ref.begin());
    }

    // remove/remove_if/unique не меняют размер, возвращают новый логический конец.
    auto d_rem = d;
    auto r_rem = ref;
    auto d_new_end = std::remove(d_rem.begin(), d_rem.end(), -1);
    auto r_new_end = std::remove(r_rem.begin(), r_rem.end(), -1);
    EXPECT_EQ(d_new_end - d_rem.begin(), r_new_end - r_rem.begin());
    std::vector<int> d_prefix(d_rem.begin(), d_new_end);
    std::vector<int> r_prefix(r_rem.begin(), r_new_end);
    EXPECT_EQ(d_prefix, r_prefix);

    auto d_uniq_end = std::unique(d_rem.begin(), d_rem.end());
    auto r_uniq_end = std::unique(r_rem.begin(), r_rem.end());
    EXPECT_EQ(d_uniq_end - d_rem.begin(), r_uniq_end - r_rem.begin());
    d_prefix.assign(d_rem.begin(), d_uniq_end);
    r_prefix.assign(r_rem.begin(), r_uniq_end);
    EXPECT_EQ(d_prefix, r_prefix);
}

TEST(AlgorithmsTest, DequeAutoBackInserterAndStrings) {
    Deque<std::string> d;
    std::deque<std::string> ref;
    std::vector<std::string> source = { "pear", "apple", "fig", "banana", "apple", "kiwi" };
    std::copy(source.begin(), source.end(), std::back_inserter(d));
    std::copy(source.begin(), source.end(), std::back_inserter(ref));
    EXPECT_EQ(contents(d), contents(ref));

    // Сдвигаем голову и сортируем алгоритмом.
    d.pop_front();
    ref.pop_front();
    d.push_back("zucchini");
    ref.push_back("zucchini");
    std::sort(d.begin(), d.end());
    std::sort(ref.begin(), ref.end());
    EXPECT_EQ(contents(d), contents(ref));

    auto d_end = std::unique(d.begin(), d.end());
    auto r_end = std::unique(ref.begin(), ref.end());
    EXPECT_EQ(d_end - d.begin(), r_end - ref.begin());
    EXPECT_EQ(std::vector<std::string>(d.begin(), d_end),
              std::vector<std::string>(ref.begin(), r_end));

    // Deque<bool> — не битовая упаковка, но алгоритмы должны работать как у std::deque<bool>.
    Deque<bool> bd;
    std::deque<bool> br;
    for (int i = 0; i < 40; ++i) {
        bd.push_back((i * 7) % 3 == 0);
        br.push_back((i * 7) % 3 == 0);
    }
    std::reverse(bd.begin(), bd.end());
    std::reverse(br.begin(), br.end());
    EXPECT_EQ(std::count(bd.begin(), bd.end(), true), std::count(br.begin(), br.end(), true));
    std::sort(bd.begin(), bd.end());
    std::sort(br.begin(), br.end());
    EXPECT_EQ(contents(bd), contents(br));
}

TEST(AlgorithmsTest, EmptyAndSingletonDequeAlgorithms) {
    Deque<int> d;
    std::deque<int> ref;

    std::sort(d.begin(), d.end());
    std::sort(ref.begin(), ref.end());
    std::reverse(d.begin(), d.end());
    std::reverse(ref.begin(), ref.end());
    std::rotate(d.begin(), d.begin(), d.end());
    std::rotate(ref.begin(), ref.begin(), ref.end());
    EXPECT_EQ(std::min_element(d.begin(), d.end()), d.end());
    EXPECT_EQ(std::find(d.begin(), d.end(), 1), d.end());
    EXPECT_EQ(std::lower_bound(d.begin(), d.end(), 1), d.begin());
    EXPECT_EQ(std::distance(d.begin(), d.end()), 0);
    EXPECT_EQ(contents(d), contents(ref));

    d.push_back(5);
    ref.push_back(5);
    std::sort(d.begin(), d.end());
    std::sort(ref.begin(), ref.end());
    std::reverse(d.begin(), d.end());
    std::reverse(ref.begin(), ref.end());
    std::rotate(d.begin(), d.begin(), d.end());
    std::rotate(ref.begin(), ref.begin(), ref.end());
    auto du = std::unique(d.begin(), d.end());
    auto ru = std::unique(ref.begin(), ref.end());
    EXPECT_EQ(du - d.begin(), ru - ref.begin());
    EXPECT_EQ(contents(d), contents(ref));
    EXPECT_EQ(std::count(d.begin(), d.end(), 5), 1);
}

TEST(AlgorithmsTest, ListAlgorithmsMatchStdList) {
    List<int> l;
    std::list<int> ref;
    auto fill = [](auto& c) {
        for (int i = 0; i < 35; ++i) c.push_back((i * 11) % 13);
    };
    fill(l);
    fill(ref);
    ASSERT_EQ(contents(l), contents(ref));

    EXPECT_EQ(std::distance(l.begin(), l.end()), std::distance(ref.begin(), ref.end()));
    EXPECT_EQ(std::distance(l.begin(), std::find(l.begin(), l.end(), 7)),
              std::distance(ref.begin(), std::find(ref.begin(), ref.end(), 7)));
    EXPECT_EQ(std::count(l.begin(), l.end(), 4), std::count(ref.begin(), ref.end(), 4));
    EXPECT_EQ(std::count_if(l.begin(), l.end(), [](int x) { return x % 2 == 0; }),
              std::count_if(ref.begin(), ref.end(), [](int x) { return x % 2 == 0; }));
    EXPECT_EQ(std::accumulate(l.begin(), l.end(), 0),
              std::accumulate(ref.begin(), ref.end(), 0));
    EXPECT_EQ(*std::min_element(l.begin(), l.end()), *std::min_element(ref.begin(), ref.end()));
    EXPECT_EQ(*std::max_element(l.begin(), l.end()), *std::max_element(ref.begin(), ref.end()));
    EXPECT_EQ(std::distance(l.begin(), std::adjacent_find(l.begin(), l.end())),
              std::distance(ref.begin(), std::adjacent_find(ref.begin(), ref.end())));

    auto it = l.begin();
    auto rit = ref.begin();
    std::advance(it, 9);
    std::advance(rit, 9);
    EXPECT_EQ(*it, *rit);
    EXPECT_EQ(*std::next(l.begin(), 5), *std::next(ref.begin(), 5));
    EXPECT_EQ(*std::prev(std::next(l.begin(), 12), 4), *std::prev(std::next(ref.begin(), 12), 4));

    std::reverse(l.begin(), l.end());
    std::reverse(ref.begin(), ref.end());
    EXPECT_EQ(contents(l), contents(ref));

    std::rotate(l.begin(), std::next(l.begin(), 13), l.end());
    std::rotate(ref.begin(), std::next(ref.begin(), 13), ref.end());
    EXPECT_EQ(contents(l), contents(ref));

    std::transform(l.begin(), l.end(), l.begin(), [](int x) { return x * 3 - 1; });
    std::transform(ref.begin(), ref.end(), ref.begin(), [](int x) { return x * 3 - 1; });
    EXPECT_EQ(contents(l), contents(ref));

    std::replace(l.begin(), l.end(), 5, 555);
    std::replace(ref.begin(), ref.end(), 5, 555);
    EXPECT_EQ(contents(l), contents(ref));

    std::partition(l.begin(), l.end(), [](int x) { return x % 2 == 0; });
    std::partition(ref.begin(), ref.end(), [](int x) { return x % 2 == 0; });
    EXPECT_EQ(contents(l), contents(ref));

    auto l_compact = l;
    auto r_compact = ref;
    auto l_end = std::remove(l_compact.begin(), l_compact.end(), 555);
    auto r_end = std::remove(r_compact.begin(), r_compact.end(), 555);
    EXPECT_EQ(std::distance(l_compact.begin(), l_end), std::distance(r_compact.begin(), r_end));
    EXPECT_EQ(std::vector<int>(l_compact.begin(), l_end),
              std::vector<int>(r_compact.begin(), r_end));
    l_compact.erase(l_end, l_compact.end());
    r_compact.erase(r_end, r_compact.end());
    EXPECT_EQ(contents(l_compact), contents(r_compact));

    auto l_unique_end = std::unique(l_compact.begin(), l_compact.end());
    auto r_unique_end = std::unique(r_compact.begin(), r_compact.end());
    EXPECT_EQ(std::distance(l_compact.begin(), l_unique_end),
              std::distance(r_compact.begin(), r_unique_end));
    EXPECT_EQ(std::vector<int>(l_compact.begin(), l_unique_end),
              std::vector<int>(r_compact.begin(), r_unique_end));

    std::vector<int> copied;
    std::copy(l_compact.begin(), l_unique_end, std::back_inserter(copied));
    std::vector<int> ref_copied;
    std::copy(r_compact.begin(), r_unique_end, std::back_inserter(ref_copied));
    EXPECT_EQ(copied, ref_copied);

    int sum = 0;
    std::for_each(l.begin(), l.end(), [&](int x) { sum += x; });
    int ref_sum = 0;
    std::for_each(ref.begin(), ref.end(), [&](int x) { ref_sum += x; });
    EXPECT_EQ(sum, ref_sum);
}

TEST(AlgorithmsTest, ListAlgorithmsWithStringsAndEmpty) {
    List<std::string> l = { "delta", "alpha", "charlie", "bravo", "echo" };
    std::list<std::string> ref = { "delta", "alpha", "charlie", "bravo", "echo" };

    auto lit = std::find_if(l.begin(), l.end(), [](const std::string& s) { return s.size() > 5; });
    auto rit = std::find_if(ref.begin(), ref.end(), [](const std::string& s) { return s.size() > 5; });
    EXPECT_EQ(*lit, *rit);
    EXPECT_EQ(lit->size(), rit->size());

    std::reverse(l.begin(), l.end());
    std::reverse(ref.begin(), ref.end());
    std::rotate(l.begin(), std::next(l.begin(), 2), l.end());
    std::rotate(ref.begin(), std::next(ref.begin(), 2), ref.end());
    EXPECT_EQ(contents(l), contents(ref));

    std::vector<std::string> out;
    std::transform(l.begin(), l.end(), std::back_inserter(out),
        [](const std::string& s) { return s + "!"; });
    std::vector<std::string> ref_out;
    std::transform(ref.begin(), ref.end(), std::back_inserter(ref_out),
        [](const std::string& s) { return s + "!"; });
    EXPECT_EQ(out, ref_out);

    List<int> empty;
    std::list<int> ref_empty;
    std::reverse(empty.begin(), empty.end());
    std::reverse(ref_empty.begin(), ref_empty.end());
    std::rotate(empty.begin(), empty.begin(), empty.end());
    std::rotate(ref_empty.begin(), ref_empty.begin(), ref_empty.end());
    EXPECT_EQ(std::find(empty.begin(), empty.end(), 1), empty.end());
    EXPECT_EQ(std::count(empty.begin(), empty.end(), 1), 0);
    EXPECT_EQ(contents(empty), contents(ref_empty));
}

TEST(AlgorithmsTest, StdSwapOnContainersAndAdaptors) {
    Deque<int> d1 = { 1, 2, 3 };
    Deque<int> d2 = { 4, 5 };
    std::deque<int> r1 = { 1, 2, 3 };
    std::deque<int> r2 = { 4, 5 };
    std::swap(d1, d2);
    std::swap(r1, r2);
    EXPECT_EQ(contents(d1), contents(r1));
    EXPECT_EQ(contents(d2), contents(r2));

    List<int> l1 = { 1, 2, 3 };
    List<int> l2 = { 4, 5 };
    std::list<int> s1 = { 1, 2, 3 };
    std::list<int> s2 = { 4, 5 };
    std::swap(l1, l2);
    std::swap(s1, s2);
    EXPECT_EQ(contents(l1), contents(s1));
    EXPECT_EQ(contents(l2), contents(s2));

    Queue<int> q1, q2;
    std::queue<int> rq1, rq2;
    for (int v : { 1, 2, 3 }) { q1.push(v); rq1.push(v); }
    for (int v : { 4, 5 }) { q2.push(v); rq2.push(v); }
    std::swap(q1, q2);
    std::swap(rq1, rq2);
    ASSERT_EQ(q1.size(), rq1.size());
    ASSERT_EQ(q2.size(), rq2.size());
    while (!rq1.empty()) {
        EXPECT_EQ(q1.front(), rq1.front());
        EXPECT_EQ(q1.back(), rq1.back());
        q1.pop(); rq1.pop();
    }
    while (!rq2.empty()) {
        EXPECT_EQ(q2.front(), rq2.front());
        EXPECT_EQ(q2.back(), rq2.back());
        q2.pop(); rq2.pop();
    }

    Stack<int> st1, st2;
    std::stack<int> rst1, rst2;
    for (int v : { 1, 2, 3 }) { st1.push(v); rst1.push(v); }
    for (int v : { 4, 5 }) { st2.push(v); rst2.push(v); }
    std::swap(st1, st2);
    std::swap(rst1, rst2);
    ASSERT_EQ(st1.size(), rst1.size());
    ASSERT_EQ(st2.size(), rst2.size());
    while (!rst1.empty()) {
        EXPECT_EQ(st1.top(), rst1.top());
        st1.pop(); rst1.pop();
    }
    while (!rst2.empty()) {
        EXPECT_EQ(st2.top(), rst2.top());
        st2.pop(); rst2.pop();
    }
}
