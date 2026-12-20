#include <gtest/gtest.h>
#include "my_lib/list.h"

#include <algorithm>
#include <list>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

using std_plus::List;

namespace {

using IntList = List<int>;

std::vector<int> to_vec(const IntList& l) {
    return std::vector<int>(l.begin(), l.end());
}

IntList digits(const std::string& s) {
    IntList l;
    for (char c : s) {
        l.push_back(c - '0');
    }
    return l;
}

std::string digits_str(const IntList& l) {
    std::string s;
    for (int d : l) {
        s.push_back(static_cast<char>('0' + d));
    }
    return s;
}

// ============================================================
// Задача 1. Вставить в упорядоченный список элемент,
// не изменяя порядка, за один проход. O(n), O(1).
// ============================================================
void task01_insert_ordered(IntList& list, int value) {
    auto it = list.begin();
    while (it != list.end() && *it <= value) {
        ++it;
    }
    list.insert(it, value);
}

// ============================================================
// Задача 2. Удалить последнее вхождение заданного элемента
// в списке за один проход. O(n), O(1).
// ============================================================
void task02_remove_last_occurrence(IntList& list, int value) {
    auto target = list.end();
    for (auto it = list.begin(); it != list.end(); ++it) {
        if (*it == value) {
            target = it;
        }
    }
    if (target != list.end()) {
        list.erase(target);
    }
}

// ============================================================
// Задача 3. Найти k-ый элемент с конца списка за один проход.
// k >= 1. O(n), O(1).
// ============================================================
int task03_kth_from_end(const IntList& list, size_t k) {
    if (k == 0) {
        throw std::out_of_range("k must be >= 1");
    }
    auto fast = list.begin();
    for (size_t i = 0; i < k; ++i) {
        if (fast == list.end()) {
            throw std::out_of_range("k exceeds list size");
        }
        ++fast;
    }
    auto slow = list.begin();
    while (fast != list.end()) {
        ++fast;
        ++slow;
    }
    return *slow;
}

// ============================================================
// Задача 4. Найти средний элемент в списке за один проход.
// Для чётного числа элементов вернуть два средних.
// O(n), O(1).
// ============================================================
std::vector<int> task04_middle_elements(const IntList& list) {
    std::vector<int> result;
    if (list.empty()) {
        return result;
    }
    auto slow = list.begin();
    auto fast = list.begin();
    auto prev = list.end();
    while (fast != list.end()) {
        ++fast;
        if (fast == list.end()) {
            result.push_back(*slow);
            return result;
        }
        prev = slow;
        ++slow;
        ++fast;
        if (fast == list.end()) {
            result.push_back(*prev);
            result.push_back(*slow);
            return result;
        }
    }
    return result;
}

// ============================================================
// Задача 5. Удалить средний элемент списка за один проход.
// Для чётного числа узлов удалить два средних.
// O(n), O(1).
// ============================================================
void task05_delete_middle(IntList& list) {
    if (list.empty()) {
        return;
    }
    auto slow = list.begin();
    auto fast = list.begin();
    auto prev = list.end();
    while (fast != list.end()) {
        ++fast;
        if (fast == list.end()) {
            list.erase(slow);
            return;
        }
        prev = slow;
        ++slow;
        ++fast;
        if (fast == list.end()) {
            list.erase(prev);
            list.erase(slow);
            return;
        }
    }
}

// ============================================================
// Задача 6. Циклический сдвиг списка на k элементов вправо
// за один проход. O(n), O(1).
// ============================================================
void task06_rotate_right(IntList& list, size_t k) {
    if (list.empty()) {
        return;
    }
    k %= list.size();
    if (k == 0) {
        return;
    }
    auto split = list.begin();
    for (size_t i = 0; i < list.size() - k; ++i) {
        ++split;
    }
    list.splice(list.begin(), list, split, list.end());
}

// ============================================================
// Задача 7. Перевернуть произвольные k узлов в списке за один
// проход. Размер блока и узел начала блока заданы. O(n), O(1).
// ============================================================
void task07_reverse_block(IntList& list, IntList::iterator start, size_t k) {
    if (k <= 1 || start == list.end()) {
        return;
    }
    auto head = start;
    auto cur = start;
    ++cur;
    for (size_t i = 1; i < k && cur != list.end(); ++i) {
        auto next = cur;
        ++next;
        list.splice(head, list, cur);
        head = cur;
        cur = next;
    }
}

// ============================================================
// Задача 8. Удалить дубликаты из неотсортированного связного
// списка. Вариант 1: O(n) времени, O(n) дополнительной памяти.
// ============================================================
void task08_remove_duplicates(IntList& list) {
    std::unordered_set<int> seen;
    auto it = list.begin();
    while (it != list.end()) {
        if (!seen.insert(*it).second) {
            it = list.erase(it);
        }
        else {
            ++it;
        }
    }
}

// ============================================================
// Задача 9. Инвертировать список за один проход. O(n), O(1).
// ============================================================
void task09_reverse(IntList& list) {
    for (auto it = list.begin(); it != list.end();) {
        auto next = it;
        ++next;
        list.splice(list.begin(), list, it);
        it = next;
    }
}

// ============================================================
// Задача 10. Вывести элементы списка в обратном порядке.
// O(n), O(1).
// ============================================================
void task10_print_reverse(const IntList& list, std::ostream& os) {
    bool first = true;
    for (auto it = list.end(); it != list.begin();) {
        --it;
        if (!first) {
            os << ' ';
        }
        first = false;
        os << *it;
    }
}

// ============================================================
// Задача 11. Добавить к целому положительному числу,
// записанному цифрами в списке, произвольное положительное
// число. Результат записать в тот же список. O(n), O(1).
// ============================================================
void task11_add_number(IntList& number, long long addend) {
    if (addend < 0) {
        throw std::invalid_argument("addend must be non-negative");
    }
    long long carry = addend;
    auto it = number.end();
    while (carry > 0 && it != number.begin()) {
        --it;
        long long sum = *it + carry;
        *it = static_cast<int>(sum % 10);
        carry = sum / 10;
    }
    while (carry > 0) {
        number.push_front(static_cast<int>(carry % 10));
        carry /= 10;
    }
}

// Вспомогательная функция: прибавить digit к числу result,
// записанному в обратном порядке (младшая цифра в начале).
void add_digit_at(IntList& result, IntList::iterator pos, int digit) {
    int carry = digit;
    auto it = pos;
    while (carry > 0) {
        if (it == result.end()) {
            result.insert(result.end(), carry % 10);
            carry /= 10;
            it = result.end();
        }
        else {
            int sum = *it + carry;
            *it = sum % 10;
            carry = sum / 10;
            ++it;
        }
    }
}

// ============================================================
// Задача 12. Умножить целое положительное число, записанное
// цифрами в списке, на произвольное целое положительное число.
// Результат записать в отдельный список.
// O(k * n), где k — число цифр множителя; O(1) доп. памяти
// (не считая результирующего списка).
// ============================================================
IntList task12_multiply_number(const IntList& number, long long multiplier) {
    if (multiplier < 0) {
        throw std::invalid_argument("multiplier must be non-negative");
    }
    IntList result; // пока храним в обратном порядке: младшая цифра первая
    size_t shift = 0;
    long long m = multiplier;
    while (m > 0) {
        int d = static_cast<int>(m % 10);
        m /= 10;
        if (d != 0) {
            size_t need = shift + number.size() + 1;
            while (result.size() < need) {
                result.push_back(0);
            }
            auto ri = result.begin();
            for (size_t i = 0; i < shift; ++i) {
                ++ri;
            }
            int carry = 0;
            for (auto ni = number.end(); ni != number.begin();) {
                --ni;
                int prod = *ni * d + carry;
                int digit = prod % 10;
                carry = prod / 10;
                add_digit_at(result, ri, digit);
                ++ri;
            }
            while (carry > 0) {
                add_digit_at(result, ri, carry % 10);
                carry /= 10;
                ++ri;
            }
        }
        ++shift;
    }
    if (result.empty()) {
        result.push_back(0);
    }
    while (result.size() > 1 && result.back() == 0) {
        result.pop_back();
    }
    result.reverse();
    return result;
}

// ============================================================
// Задача 13. Слияние двух отсортированных списков за один
// проход так, чтобы результат был также отсортирован. O(n), O(1).
// ============================================================
void task13_merge_sorted(IntList& a, IntList& b) {
    auto it = a.begin();
    while (!b.empty()) {
        while (it != a.end() && !(b.front() < *it)) {
            ++it;
        }
        a.splice(it, b, b.begin());
    }
}

// ============================================================
// Задача 14. Сортировка связного списка O(n log n), O(1).
// Итеративная (bottom-up) сортировка слиянием; узлы только
// переставляются, новых узлов под элементы не выделяется.
// ============================================================
void task14_sort_list(IntList& list) {
    size_t n = list.size();
    if (n < 2) {
        return;
    }
    IntList source;
    IntList dest;
    source.splice(source.end(), list);
    size_t width = 1;
    while (width < n) {
        size_t remaining = n;
        while (remaining > 0) {
            size_t r1 = std::min(width, remaining);
            size_t r2 = std::min(width, remaining - r1);
            auto a = source.begin();
            auto b = a;
            for (size_t i = 0; i < r1; ++i) {
                ++b;
            }
            size_t n1 = r1;
            size_t n2 = r2;
            while (n1 > 0 || n2 > 0) {
                bool take_a = n1 > 0 && (n2 == 0 || !(*b < *a));
                if (take_a) {
                    auto next = a;
                    ++next;
                    dest.splice(dest.end(), source, a);
                    a = next;
                    --n1;
                }
                else {
                    auto next = b;
                    ++next;
                    dest.splice(dest.end(), source, b);
                    b = next;
                    --n2;
                }
            }
            remaining -= r1 + r2;
        }
        source.swap(dest);
        width *= 2;
    }
    list.splice(list.end(), source);
}

// ============================================================
// Задачи 15–16. Циклы в List невозможны по устройству класса
// (инварианты двусвязного списка с sentinel), поэтому проверка
// цикла и поиск начала петли реализованы для односвязного
// списка из узлов SNode — как в условии задач.
// ============================================================
struct SNode {
    int value;
    SNode* next;
    explicit SNode(int v = 0, SNode* n = nullptr) : value(v), next(n) {}
};

// Задача 15. Проверить список на наличие цикла. O(n), O(1).
bool task15_has_cycle(const SNode* head) {
    const SNode* slow = head;
    const SNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            return true;
        }
    }
    return false;
}

// Задача 16. Найти начало петли в зацикленном списке. O(n), O(1).
const SNode* task16_cycle_start(const SNode* head) {
    const SNode* slow = head;
    const SNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            slow = head;
            while (slow != fast) {
                slow = slow->next;
                fast = fast->next;
            }
            return slow;
        }
    }
    return nullptr;
}

// ============================================================
// Задача 17. Есть односвязный список из структур Node с полем
// data, указывающим на другой элемент того же списка. Нужно
// скопировать список с сохранением структуры. O(n), O(1).
// ============================================================
struct DataNode {
    int value;
    DataNode* data;
    DataNode* next;
    explicit DataNode(int v = 0, DataNode* d = nullptr, DataNode* n = nullptr)
        : value(v), data(d), next(n) {}
};

DataNode* task17_copy_structure(const DataNode* head) {
    if (head == nullptr) {
        return nullptr;
    }
    // 1. Вставляем копию каждого узла сразу после оригинала.
    for (DataNode* cur = const_cast<DataNode*>(head); cur != nullptr; cur = cur->next->next) {
        DataNode* copy = new DataNode(cur->value, nullptr, cur->next);
        cur->next = copy;
    }
    // 2. Настраиваем data у копий: data оригинала указывает на оригинал,
    //    значит копия должна указывать на копию этого оригинала.
    for (DataNode* orig = const_cast<DataNode*>(head); orig != nullptr; orig = orig->next->next) {
        DataNode* copy = orig->next;
        copy->data = (orig->data != nullptr) ? orig->data->next : nullptr;
    }
    // 3. Разделяем два списка: восстанавливаем next у оригиналов
    //    и выстраиваем next у копий.
    DataNode* new_head = head->next;
    DataNode* orig = const_cast<DataNode*>(head);
    DataNode* copy = new_head;
    while (orig != nullptr) {
        DataNode* next_orig = copy->next;
        orig->next = next_orig;
        copy->next = (next_orig != nullptr) ? next_orig->next : nullptr;
        orig = next_orig;
        copy = copy->next;
    }
    return new_head;
}

// ============================================================
// Тесты
// ============================================================

TEST(ListTasksTest, Task01_InsertIntoOrderedList) {
    IntList empty;
    task01_insert_ordered(empty, 5);
    EXPECT_EQ(to_vec(empty), (std::vector<int>{ 5 }));

    IntList l = { 1, 3, 5, 7 };
    task01_insert_ordered(l, 4);
    EXPECT_EQ(to_vec(l), (std::vector<int>{ 1, 3, 4, 5, 7 }));

    task01_insert_ordered(l, 0);
    EXPECT_EQ(to_vec(l), (std::vector<int>{ 0, 1, 3, 4, 5, 7 }));

    task01_insert_ordered(l, 100);
    EXPECT_EQ(to_vec(l), (std::vector<int>{ 0, 1, 3, 4, 5, 7, 100 }));

    // Равный элемент не нарушает порядок.
    task01_insert_ordered(l, 5);
    EXPECT_EQ(to_vec(l), (std::vector<int>{ 0, 1, 3, 4, 5, 5, 7, 100 }));
    EXPECT_TRUE(std::is_sorted(l.begin(), l.end()));
}

TEST(ListTasksTest, Task02_RemoveLastOccurrence) {
    IntList l = { 2, 5, 3, 2, 2, 5 };
    task02_remove_last_occurrence(l, 2);
    EXPECT_EQ(to_vec(l), (std::vector<int>{ 2, 5, 3, 2, 5 }));

    task02_remove_last_occurrence(l, 5);
    EXPECT_EQ(to_vec(l), (std::vector<int>{ 2, 5, 3, 2 }));

    task02_remove_last_occurrence(l, 42);
    EXPECT_EQ(to_vec(l), (std::vector<int>{ 2, 5, 3, 2 }));

    IntList single = { 7 };
    task02_remove_last_occurrence(single, 7);
    EXPECT_TRUE(single.empty());

    IntList same = { 7, 7, 7 };
    task02_remove_last_occurrence(same, 7);
    EXPECT_EQ(to_vec(same), (std::vector<int>{ 7, 7 }));

    IntList empty;
    task02_remove_last_occurrence(empty, 1);
    EXPECT_TRUE(empty.empty());
}

TEST(ListTasksTest, Task03_KthElementFromEnd) {
    IntList l = { 10, 20, 30, 40, 50 };
    EXPECT_EQ(task03_kth_from_end(l, 1), 50);
    EXPECT_EQ(task03_kth_from_end(l, 2), 40);
    EXPECT_EQ(task03_kth_from_end(l, 3), 30);
    EXPECT_EQ(task03_kth_from_end(l, 4), 20);
    EXPECT_EQ(task03_kth_from_end(l, 5), 10);

    EXPECT_THROW(task03_kth_from_end(l, 0), std::out_of_range);
    EXPECT_THROW(task03_kth_from_end(l, 6), std::out_of_range);

    IntList single = { 99 };
    EXPECT_EQ(task03_kth_from_end(single, 1), 99);
    EXPECT_THROW(task03_kth_from_end(single, 2), std::out_of_range);

    IntList empty;
    EXPECT_THROW(task03_kth_from_end(empty, 1), std::out_of_range);
}

TEST(ListTasksTest, Task04_FindMiddleElements) {
    for (size_t n = 0; n <= 9; ++n) {
        IntList l;
        for (size_t i = 1; i <= n; ++i) {
            l.push_back(static_cast<int>(i));
        }
        std::vector<int> expected;
        if (n % 2 == 1) {
            expected.push_back(static_cast<int>(n / 2 + 1));
        }
        else if (n > 0) {
            expected.push_back(static_cast<int>(n / 2));
            expected.push_back(static_cast<int>(n / 2 + 1));
        }
        EXPECT_EQ(task04_middle_elements(l), expected) << "n = " << n;
    }
}

TEST(ListTasksTest, Task05_DeleteMiddleElements) {
    for (size_t n = 0; n <= 9; ++n) {
        IntList l;
        std::vector<int> expected;
        for (size_t i = 1; i <= n; ++i) {
            l.push_back(static_cast<int>(i));
            expected.push_back(static_cast<int>(i));
        }
        if (n % 2 == 1) {
            expected.erase(expected.begin() + static_cast<std::ptrdiff_t>(n / 2));
        }
        else if (n > 0) {
            expected.erase(expected.begin() + static_cast<std::ptrdiff_t>(n / 2 - 1),
                           expected.begin() + static_cast<std::ptrdiff_t>(n / 2 + 1));
        }
        task05_delete_middle(l);
        EXPECT_EQ(to_vec(l), expected) << "n = " << n;
    }
}

TEST(ListTasksTest, Task06_RotateRight) {
    for (size_t k = 0; k <= 12; ++k) {
        IntList l = { 1, 2, 3, 4, 5 };
        task06_rotate_right(l, k);
        std::vector<int> expected = { 1, 2, 3, 4, 5 };
        size_t s = k % expected.size();
        std::rotate(expected.rbegin(), expected.rbegin() + static_cast<std::ptrdiff_t>(s),
                    expected.rend());
        EXPECT_EQ(to_vec(l), expected) << "k = " << k;
    }

    IntList empty;
    task06_rotate_right(empty, 3);
    EXPECT_TRUE(empty.empty());

    IntList single = { 42 };
    task06_rotate_right(single, 5);
    EXPECT_EQ(to_vec(single), (std::vector<int>{ 42 }));
}

TEST(ListTasksTest, Task07_ReverseBlock) {
    IntList l = { 1, 2, 3, 4, 5, 6, 7 };
    task07_reverse_block(l, std::next(l.begin()), 4);
    EXPECT_EQ(to_vec(l), (std::vector<int>{ 1, 5, 4, 3, 2, 6, 7 }));

    IntList whole = { 1, 2, 3, 4, 5 };
    task07_reverse_block(whole, whole.begin(), 5);
    EXPECT_EQ(to_vec(whole), (std::vector<int>{ 5, 4, 3, 2, 1 }));

    IntList tail = { 1, 2, 3, 4, 5 };
    task07_reverse_block(tail, std::next(tail.begin(), 2), 100);
    EXPECT_EQ(to_vec(tail), (std::vector<int>{ 1, 2, 5, 4, 3 }));

    IntList noop = { 1, 2, 3 };
    task07_reverse_block(noop, noop.begin(), 0);
    EXPECT_EQ(to_vec(noop), (std::vector<int>{ 1, 2, 3 }));
    task07_reverse_block(noop, noop.begin(), 1);
    EXPECT_EQ(to_vec(noop), (std::vector<int>{ 1, 2, 3 }));
    task07_reverse_block(noop, noop.end(), 3);
    EXPECT_EQ(to_vec(noop), (std::vector<int>{ 1, 2, 3 }));
}

TEST(ListTasksTest, Task08_RemoveDuplicatesFromUnsortedList) {
    IntList l = { 1, 3, 3, 2, 3, 1, 4 };
    task08_remove_duplicates(l);
    EXPECT_EQ(to_vec(l), (std::vector<int>{ 1, 3, 2, 4 }));

    IntList empty;
    task08_remove_duplicates(empty);
    EXPECT_TRUE(empty.empty());

    IntList single = { 5 };
    task08_remove_duplicates(single);
    EXPECT_EQ(to_vec(single), (std::vector<int>{ 5 }));

    IntList same = { 9, 9, 9, 9 };
    task08_remove_duplicates(same);
    EXPECT_EQ(to_vec(same), (std::vector<int>{ 9 }));

    IntList unique = { 4, 2, 7, 1 };
    task08_remove_duplicates(unique);
    EXPECT_EQ(to_vec(unique), (std::vector<int>{ 4, 2, 7, 1 }));

    IntList tail_dup = { 1, 2, 3, 1 };
    task08_remove_duplicates(tail_dup);
    EXPECT_EQ(to_vec(tail_dup), (std::vector<int>{ 1, 2, 3 }));
}

TEST(ListTasksTest, Task09_ReverseListInOnePass) {
    IntList empty;
    task09_reverse(empty);
    EXPECT_TRUE(empty.empty());

    IntList single = { 1 };
    task09_reverse(single);
    EXPECT_EQ(to_vec(single), (std::vector<int>{ 1 }));

    IntList even = { 1, 2, 3, 4 };
    task09_reverse(even);
    EXPECT_EQ(to_vec(even), (std::vector<int>{ 4, 3, 2, 1 }));

    IntList odd = { 1, 2, 3, 4, 5 };
    task09_reverse(odd);
    EXPECT_EQ(to_vec(odd), (std::vector<int>{ 5, 4, 3, 2, 1 }));
    EXPECT_EQ(odd.front(), 5);
    EXPECT_EQ(odd.back(), 1);
}

TEST(ListTasksTest, Task10_PrintListInReverseOrder) {
    IntList l = { 1, 2, 3, 4 };
    std::ostringstream out;
    task10_print_reverse(l, out);
    EXPECT_EQ(out.str(), "4 3 2 1");

    IntList single = { 7 };
    std::ostringstream out_single;
    task10_print_reverse(single, out_single);
    EXPECT_EQ(out_single.str(), "7");

    IntList empty;
    std::ostringstream out_empty;
    task10_print_reverse(empty, out_empty);
    EXPECT_EQ(out_empty.str(), "");
}

TEST(ListTasksTest, Task11_AddNumberToDigitList) {
    IntList a = digits("123");
    task11_add_number(a, 456);
    EXPECT_EQ(digits_str(a), "579");

    IntList carry = digits("999");
    task11_add_number(carry, 1);
    EXPECT_EQ(digits_str(carry), "1000");

    IntList b = digits("199");
    task11_add_number(b, 1);
    EXPECT_EQ(digits_str(b), "200");

    IntList c = digits("5");
    task11_add_number(c, 5);
    EXPECT_EQ(digits_str(c), "10");

    IntList big = digits("999999999999999999");
    task11_add_number(big, 1);
    EXPECT_EQ(digits_str(big), "1000000000000000000");

    IntList zero = digits("42");
    task11_add_number(zero, 0);
    EXPECT_EQ(digits_str(zero), "42");

    IntList empty;
    task11_add_number(empty, 123);
    EXPECT_EQ(digits_str(empty), "123");

    IntList bad = digits("10");
    EXPECT_THROW(task11_add_number(bad, -1), std::invalid_argument);
}

TEST(ListTasksTest, Task12_MultiplyDigitList) {
    EXPECT_EQ(digits_str(task12_multiply_number(digits("123"), 45)), "5535");
    EXPECT_EQ(digits_str(task12_multiply_number(digits("99"), 9)), "891");
    EXPECT_EQ(digits_str(task12_multiply_number(digits("123456789"), 9)), "1111111101");
    EXPECT_EQ(digits_str(task12_multiply_number(digits("1000"), 1)), "1000");
    EXPECT_EQ(digits_str(task12_multiply_number(digits("0"), 123)), "0");
    EXPECT_EQ(digits_str(task12_multiply_number(digits("123"), 0)), "0");

    // Случайные небольшие числа сравниваем с обычной арифметикой.
    for (int a = 0; a <= 120; a += 17) {
        for (int b = 1; b <= 99; b += 13) {
            IntList num = digits(std::to_string(a));
            IntList product = task12_multiply_number(num, b);
            EXPECT_EQ(digits_str(product), std::to_string(a * b))
                << a << " * " << b;
        }
    }

    IntList bad = digits("12");
    EXPECT_THROW(task12_multiply_number(bad, -3), std::invalid_argument);
}

TEST(ListTasksTest, Task13_MergeSortedLists) {
    IntList a = { 1, 3, 5, 7 };
    IntList b = { 2, 4, 6, 8 };
    task13_merge_sorted(a, b);
    EXPECT_EQ(to_vec(a), (std::vector<int>{ 1, 2, 3, 4, 5, 6, 7, 8 }));
    EXPECT_TRUE(b.empty());

    IntList c = { 1, 2, 2, 5 };
    IntList d = { 2, 2, 3, 6 };
    task13_merge_sorted(c, d);
    EXPECT_EQ(to_vec(c), (std::vector<int>{ 1, 2, 2, 2, 2, 3, 5, 6 }));
    EXPECT_TRUE(d.empty());

    IntList empty;
    IntList only_b = { 1, 4, 9 };
    task13_merge_sorted(empty, only_b);
    EXPECT_EQ(to_vec(empty), (std::vector<int>{ 1, 4, 9 }));
    EXPECT_TRUE(only_b.empty());

    IntList only_a = { 2, 3 };
    IntList empty2;
    task13_merge_sorted(only_a, empty2);
    EXPECT_EQ(to_vec(only_a), (std::vector<int>{ 2, 3 }));

    IntList high = { 10, 20 };
    IntList low = { 1, 2, 3 };
    task13_merge_sorted(high, low);
    EXPECT_EQ(to_vec(high), (std::vector<int>{ 1, 2, 3, 10, 20 }));
    EXPECT_TRUE(low.empty());

    // Сравнение со std::list::merge.
    IntList la = { 1, 4, 4, 8 };
    IntList lb = { 2, 4, 9 };
    std::list<int> ra = { 1, 4, 4, 8 };
    std::list<int> rb = { 2, 4, 9 };
    task13_merge_sorted(la, lb);
    ra.merge(rb);
    EXPECT_EQ(to_vec(la), std::vector<int>(ra.begin(), ra.end()));
}

TEST(ListTasksTest, Task14_SortList) {
    IntList empty;
    task14_sort_list(empty);
    EXPECT_TRUE(empty.empty());

    IntList single = { 5 };
    task14_sort_list(single);
    EXPECT_EQ(to_vec(single), (std::vector<int>{ 5 }));

    IntList l = { 5, 1, 4, 2, 8, 0, 2 };
    task14_sort_list(l);
    EXPECT_EQ(to_vec(l), (std::vector<int>{ 0, 1, 2, 2, 4, 5, 8 }));

    IntList rev = { 9, 8, 7, 6, 5, 4, 3, 2, 1 };
    task14_sort_list(rev);
    EXPECT_EQ(to_vec(rev), (std::vector<int>{ 1, 2, 3, 4, 5, 6, 7, 8, 9 }));

    IntList same = { 3, 3, 3, 3 };
    task14_sort_list(same);
    EXPECT_EQ(to_vec(same), (std::vector<int>{ 3, 3, 3, 3 }));

    std::vector<int> data;
    for (int i = 0; i < 100; ++i) {
        data.push_back((i * 37 + 11) % 101);
    }
    IntList many;
    for (int x : data) {
        many.push_back(x);
    }
    task14_sort_list(many);
    std::sort(data.begin(), data.end());
    EXPECT_EQ(to_vec(many), data);
}

// Вспомогательные функции для задач 15–16.
SNode* build_singly(const std::vector<int>& values) {
    SNode* head = nullptr;
    for (auto it = values.rbegin(); it != values.rend(); ++it) {
        head = new SNode(*it, head);
    }
    return head;
}

SNode* node_at(SNode* head, size_t index) {
    while (index-- > 0 && head != nullptr) {
        head = head->next;
    }
    return head;
}

void destroy_singly(SNode* head) {
    while (head != nullptr) {
        SNode* next = head->next;
        delete head;
        head = next;
    }
}

TEST(ListTasksTest, Task15_DetectCycle) {
    EXPECT_FALSE(task15_has_cycle(nullptr));

    SNode* acyclic = build_singly({ 1, 2, 3 });
    EXPECT_FALSE(task15_has_cycle(acyclic));
    destroy_singly(acyclic);

    SNode* cycle = build_singly({ 1, 2, 3, 4, 5 });
    node_at(cycle, 4)->next = node_at(cycle, 1);
    EXPECT_TRUE(task15_has_cycle(cycle));
    node_at(cycle, 4)->next = nullptr;
    destroy_singly(cycle);

    SNode* all_cycle = build_singly({ 1, 2, 3 });
    node_at(all_cycle, 2)->next = all_cycle;
    EXPECT_TRUE(task15_has_cycle(all_cycle));
    node_at(all_cycle, 2)->next = nullptr;
    destroy_singly(all_cycle);

    SNode* self = new SNode(7);
    self->next = self;
    EXPECT_TRUE(task15_has_cycle(self));
    self->next = nullptr;
    destroy_singly(self);
}

TEST(ListTasksTest, Task16_FindCycleStart) {
    EXPECT_EQ(task16_cycle_start(nullptr), nullptr);

    SNode* acyclic = build_singly({ 1, 2, 3, 4 });
    EXPECT_EQ(task16_cycle_start(acyclic), nullptr);
    destroy_singly(acyclic);

    SNode* l1 = build_singly({ 10, 20, 30, 40, 50 });
    SNode* tail1 = node_at(l1, 4);
    SNode* start1 = node_at(l1, 2);
    tail1->next = start1;
    EXPECT_EQ(task16_cycle_start(l1), start1);
    EXPECT_EQ(task16_cycle_start(l1)->value, 30);
    tail1->next = nullptr;
    destroy_singly(l1);

    SNode* l2 = build_singly({ 1, 2, 3 });
    SNode* tail2 = node_at(l2, 2);
    tail2->next = l2;
    EXPECT_EQ(task16_cycle_start(l2), l2);
    tail2->next = nullptr;
    destroy_singly(l2);

    SNode* single = new SNode(5);
    single->next = single;
    EXPECT_EQ(task16_cycle_start(single), single);
    single->next = nullptr;
    destroy_singly(single);
}

TEST(ListTasksTest, Task17_CopyListWithDataPointers) {
    EXPECT_EQ(task17_copy_structure(nullptr), nullptr);

    DataNode* n0 = new DataNode(10);
    DataNode* n1 = new DataNode(20);
    DataNode* n2 = new DataNode(30);
    DataNode* n3 = new DataNode(40);
    n0->next = n1;
    n1->next = n2;
    n2->next = n3;
    n3->next = nullptr;
    n0->data = n2;
    n1->data = n1;
    n2->data = n0;
    n3->data = nullptr;

    DataNode* copy = task17_copy_structure(n0);
    ASSERT_NE(copy, nullptr);
    ASSERT_NE(copy, n0);

    std::vector<DataNode*> orig_nodes = { n0, n1, n2, n3 };
    std::vector<DataNode*> copy_nodes;

    // Оригинальный список восстановлен.
    DataNode* cur = n0;
    for (size_t i = 0; i < orig_nodes.size(); ++i) {
        ASSERT_EQ(cur, orig_nodes[i]);
        cur = cur->next;
    }
    EXPECT_EQ(cur, nullptr);
    EXPECT_EQ(n0->data, n2);
    EXPECT_EQ(n1->data, n1);
    EXPECT_EQ(n2->data, n0);
    EXPECT_EQ(n3->data, nullptr);

    // Копия содержит те же значения и не пересекается с оригиналом.
    cur = copy;
    for (int expected : { 10, 20, 30, 40 }) {
        ASSERT_NE(cur, nullptr);
        EXPECT_EQ(cur->value, expected);
        copy_nodes.push_back(cur);
        cur = cur->next;
    }
    EXPECT_EQ(cur, nullptr);

    for (DataNode* node : copy_nodes) {
        for (DataNode* orig : orig_nodes) {
            EXPECT_NE(node, orig);
        }
    }

    // Указатели data копии ведут на соответствующие узлы копии.
    EXPECT_EQ(copy_nodes[0]->data, copy_nodes[2]);
    EXPECT_EQ(copy_nodes[1]->data, copy_nodes[1]);
    EXPECT_EQ(copy_nodes[2]->data, copy_nodes[0]);
    EXPECT_EQ(copy_nodes[3]->data, nullptr);

    cur = copy;
    while (cur != nullptr) {
        DataNode* next = cur->next;
        delete cur;
        cur = next;
    }
    cur = n0;
    while (cur != nullptr) {
        DataNode* next = cur->next;
        delete cur;
        cur = next;
    }

    // Один узел, data указывает на себя.
    DataNode* single = new DataNode(99);
    single->data = single;
    DataNode* single_copy = task17_copy_structure(single);
    ASSERT_NE(single_copy, nullptr);
    EXPECT_NE(single_copy, single);
    EXPECT_EQ(single_copy->value, 99);
    EXPECT_EQ(single_copy->data, single_copy);
    EXPECT_EQ(single_copy->next, nullptr);
    EXPECT_EQ(single->data, single);
    EXPECT_EQ(single->next, nullptr);
    delete single_copy;
    delete single;
}

} // namespace
