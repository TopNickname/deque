#pragma once
#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <algorithm>
#include <stdexcept>
#include <iterator>
#include <type_traits>
#include <utility>

// Двусвязный список в стиле std::list.
// Узел-заглушка (sentinel) не хранит T, поэтому T не обязан быть
// default-constructible. sentinel.next — первый элемент,
// sentinel.prev — последний.
namespace std_plus {

	template<typename T>
	class List {
	private:
		struct NodeBase {
			NodeBase* prev;
			NodeBase* next;
			NodeBase() : prev(this), next(this) {}
		};

		struct Node : NodeBase {
			T value;
			explicit Node(const T& v) : value(v) {}
			explicit Node(T&& v) : value(std::move(v)) {}
		};

		NodeBase sentinel;
		size_t vsize = 0;

		void unlink(NodeBase* n) {
			n->prev->next = n->next;
			n->next->prev = n->prev;
			delete static_cast<Node*>(n);
		}

	public:
		template<bool IsConst>
		class iterator_base {
			using node_base_pointer = std::conditional_t<IsConst, const NodeBase*, NodeBase*>;
			using node_pointer = std::conditional_t<IsConst, const Node*, Node*>;

			node_base_pointer node;

			friend class List<T>;
			template<bool> friend class iterator_base;

		public:
			using iterator_category = std::bidirectional_iterator_tag;
			using value_type = T;
			using difference_type = std::ptrdiff_t;
			using pointer = std::conditional_t<IsConst, const T*, T*>;
			using reference = std::conditional_t<IsConst, const T&, T&>;

			iterator_base(node_base_pointer n = nullptr) : node(n) {}

			template<bool Other, std::enable_if_t<IsConst || !Other, int> = 0>
			iterator_base(const iterator_base<Other>& x) : node(x.node) {}

			iterator_base& operator++() { node = node->next; return *this; }
			iterator_base operator++(int) { iterator_base tmp = *this; ++(*this); return tmp; }
			iterator_base& operator--() { node = node->prev; return *this; }
			iterator_base operator--(int) { iterator_base tmp = *this; --(*this); return tmp; }

			reference operator*() const { return static_cast<node_pointer>(node)->value; }
			pointer operator->() const { return &static_cast<node_pointer>(node)->value; }

			template<bool Other>
			bool operator==(const iterator_base<Other>& x) const { return node == x.node; }
			template<bool Other>
			bool operator!=(const iterator_base<Other>& x) const { return !(*this == x); }
		};

		using value_type = T;
		using size_type = size_t;
		using difference_type = std::ptrdiff_t;
		using reference = T&;
		using const_reference = const T&;
		using iterator = iterator_base<false>;
		using const_iterator = iterator_base<true>;

		List();
		List(size_t n, const T& el);
		List(size_t n);
		List(const List& v);
		List(List&& v) noexcept;
		List(std::initializer_list<T> list);

		template<size_t N>
		List(const T(&arr)[N]);

		~List();

		List<T>& operator=(List<T> v);
		void swap(List<T>& v) noexcept;

		size_t size() const noexcept { return vsize; }
		bool empty() const noexcept { return vsize == 0; }

		T& front();
		const T& front() const;
		T& back();
		const T& back() const;

		iterator begin() noexcept { return iterator(sentinel.next); }
		iterator end() noexcept { return iterator(&sentinel); }
		const_iterator begin() const noexcept { return const_iterator(sentinel.next); }
		const_iterator end() const noexcept { return const_iterator(&sentinel); }
		const_iterator cbegin() const noexcept { return begin(); }
		const_iterator cend() const noexcept { return end(); }

		void clear();
		void push_back(const T& el);
		void push_back(T&& el);
		void push_front(const T& el);
		void push_front(T&& el);
		void pop_back();
		void pop_front();

		iterator insert(iterator pos, const T& el);
		iterator insert(iterator pos, T&& el);
		iterator insert(iterator pos, size_t n, const T& el);
		iterator erase(iterator pos);
		iterator erase(iterator first, iterator last);
		void resize(size_t n);
		void resize(size_t n, const T& el);

		void reverse();
		void sort();
		size_t unique();
		size_t remove(const T& el);
		void merge(List& other);

		void splice(iterator pos, List& other);
		void splice(iterator pos, List& other, iterator it);
		void splice(iterator pos, List& other, iterator first, iterator last);

		long long find(const T& el) const;
		long long rfind(const T& el) const;
		size_t count(const T& el) const;

		bool operator==(const List<T>& v) const;
		bool operator!=(const List<T>& v) const;
		bool operator<(const List<T>& v) const;
		bool operator>(const List<T>& v) const;
		bool operator<=(const List<T>& v) const;
		bool operator>=(const List<T>& v) const;
	};

#pragma region constructors_and_assignment

	template<typename T>
	inline List<T>::List() = default;

	template<typename T>
	inline List<T>::List(size_t n, const T& el) {
		for (size_t i = 0; i < n; ++i) {
			push_back(el);
		}
	}

	template<typename T>
	inline List<T>::List(size_t n) {
		for (size_t i = 0; i < n; ++i) {
			push_back(T());
		}
	}

	template<typename T>
	inline List<T>::List(std::initializer_list<T> list) {
		for (const T& el : list) {
			push_back(el);
		}
	}

	template<typename T>
	template<size_t N>
	inline List<T>::List(const T(&arr)[N]) {
		for (size_t i = 0; i < N; ++i) {
			push_back(arr[i]);
		}
	}

	template<typename T>
	inline List<T>::List(const List<T>& v) {
		for (const T& el : v) {
			push_back(el);
		}
	}

	template<typename T>
	inline List<T>::List(List<T>&& v) noexcept : vsize(v.vsize) {
		if (v.vsize != 0) {
			sentinel.next = v.sentinel.next;
			sentinel.prev = v.sentinel.prev;
			sentinel.next->prev = &sentinel;
			sentinel.prev->next = &sentinel;
		}
		v.sentinel.next = &v.sentinel;
		v.sentinel.prev = &v.sentinel;
		v.vsize = 0;
	}

	template<typename T>
	inline List<T>& List<T>::operator=(List<T> v) {
		swap(v);
		return *this;
	}

	template<typename T>
	inline void List<T>::swap(List<T>& v) noexcept {
		if (this == &v) {
			return;
		}
		NodeBase* a_first = sentinel.next;
		NodeBase* a_last = sentinel.prev;
		NodeBase* b_first = v.sentinel.next;
		NodeBase* b_last = v.sentinel.prev;

		if (b_first == &v.sentinel) {
			sentinel.next = sentinel.prev = &sentinel;
		}
		else {
			sentinel.next = b_first;
			sentinel.prev = b_last;
			b_first->prev = &sentinel;
			b_last->next = &sentinel;
		}

		if (a_first == &sentinel) {
			v.sentinel.next = v.sentinel.prev = &v.sentinel;
		}
		else {
			v.sentinel.next = a_first;
			v.sentinel.prev = a_last;
			a_first->prev = &v.sentinel;
			a_last->next = &v.sentinel;
		}
		std::swap(vsize, v.vsize);
	}

	template<typename T>
	inline List<T>::~List() {
		clear();
	}

#pragma endregion

#pragma region front-back

	template<typename T>
	inline T& List<T>::front() {
		if (vsize == 0) {
			throw std::out_of_range("List: index out of range");
		}
		return static_cast<Node*>(sentinel.next)->value;
	}

	template<typename T>
	inline const T& List<T>::front() const {
		if (vsize == 0) {
			throw std::out_of_range("List: index out of range");
		}
		return static_cast<const Node*>(sentinel.next)->value;
	}

	template<typename T>
	inline T& List<T>::back() {
		if (vsize == 0) {
			throw std::out_of_range("List: index out of range");
		}
		return static_cast<Node*>(sentinel.prev)->value;
	}

	template<typename T>
	inline const T& List<T>::back() const {
		if (vsize == 0) {
			throw std::out_of_range("List: index out of range");
		}
		return static_cast<const Node*>(sentinel.prev)->value;
	}

#pragma endregion

#pragma region modifiers

	template<typename T>
	inline void List<T>::clear() {
		NodeBase* cur = sentinel.next;
		while (cur != &sentinel) {
			NodeBase* next = cur->next;
			delete static_cast<Node*>(cur);
			cur = next;
		}
		sentinel.next = &sentinel;
		sentinel.prev = &sentinel;
		vsize = 0;
	}

	template<typename T>
	inline void List<T>::push_back(const T& el) {
		Node* n = new Node(el);
		n->prev = sentinel.prev;
		n->next = &sentinel;
		sentinel.prev->next = n;
		sentinel.prev = n;
		++vsize;
	}

	template<typename T>
	inline void List<T>::push_back(T&& el) {
		Node* n = new Node(std::move(el));
		n->prev = sentinel.prev;
		n->next = &sentinel;
		sentinel.prev->next = n;
		sentinel.prev = n;
		++vsize;
	}

	template<typename T>
	inline void List<T>::push_front(const T& el) {
		Node* n = new Node(el);
		n->prev = &sentinel;
		n->next = sentinel.next;
		sentinel.next->prev = n;
		sentinel.next = n;
		++vsize;
	}

	template<typename T>
	inline void List<T>::push_front(T&& el) {
		Node* n = new Node(std::move(el));
		n->prev = &sentinel;
		n->next = sentinel.next;
		sentinel.next->prev = n;
		sentinel.next = n;
		++vsize;
	}

	template<typename T>
	inline void List<T>::pop_back() {
		if (vsize == 0) {
			throw std::out_of_range("List: index out of range");
		}
		unlink(sentinel.prev);
		--vsize;
	}

	template<typename T>
	inline void List<T>::pop_front() {
		if (vsize == 0) {
			throw std::out_of_range("List: index out of range");
		}
		unlink(sentinel.next);
		--vsize;
	}

	template<typename T>
	inline typename List<T>::iterator List<T>::insert(iterator pos, const T& el) {
		Node* n = new Node(el);
		NodeBase* p = pos.node;
		n->prev = p->prev;
		n->next = p;
		p->prev->next = n;
		p->prev = n;
		++vsize;
		return iterator(n);
	}

	template<typename T>
	inline typename List<T>::iterator List<T>::insert(iterator pos, T&& el) {
		Node* n = new Node(std::move(el));
		NodeBase* p = pos.node;
		n->prev = p->prev;
		n->next = p;
		p->prev->next = n;
		p->prev = n;
		++vsize;
		return iterator(n);
	}

	template<typename T>
	inline typename List<T>::iterator List<T>::insert(iterator pos, size_t n, const T& el) {
		if (n == 0) {
			return pos;
		}
		iterator first = insert(pos, el);
		for (size_t i = 1; i < n; ++i) {
			insert(pos, el);
		}
		return first;
	}

	template<typename T>
	inline typename List<T>::iterator List<T>::erase(iterator pos) {
		if (pos.node == nullptr || pos.node == &sentinel) {
			throw std::out_of_range("List: invalid iterator");
		}
		NodeBase* next = pos.node->next;
		unlink(pos.node);
		--vsize;
		return iterator(next);
	}

	template<typename T>
	inline typename List<T>::iterator List<T>::erase(iterator first, iterator last) {
		while (first != last) {
			first = erase(first);
		}
		return last;
	}

	template<typename T>
	inline void List<T>::resize(size_t n) {
		while (vsize > n) {
			pop_back();
		}
		while (vsize < n) {
			push_back(T());
		}
	}

	template<typename T>
	inline void List<T>::resize(size_t n, const T& el) {
		while (vsize > n) {
			pop_back();
		}
		while (vsize < n) {
			push_back(el);
		}
	}

#pragma endregion

#pragma region algorithm

	template<typename T>
	inline void List<T>::reverse() {
		NodeBase* cur = &sentinel;
		do {
			std::swap(cur->prev, cur->next);
			cur = cur->prev;
		} while (cur != &sentinel);
	}

	// Итеративная сортировка слиянием: O(n log n) времени, O(1) памяти.
	template<typename T>
	inline void List<T>::sort() {
		size_t n = vsize;
		if (n < 2) {
			return;
		}
		List<T> source;
		List<T> dest;
		source.splice(source.end(), *this);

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
		splice(end(), source);
	}

	template<typename T>
	inline size_t List<T>::unique() {
		size_t removed = 0;
		NodeBase* cur = sentinel.next;
		while (cur != &sentinel) {
			NodeBase* next = cur->next;
			if (next != &sentinel &&
				static_cast<Node*>(cur)->value == static_cast<Node*>(next)->value) {
				unlink(next);
				--vsize;
				++removed;
			}
			else {
				cur = next;
			}
		}
		return removed;
	}

	template<typename T>
	inline size_t List<T>::remove(const T& el) {
		size_t removed = 0;
		NodeBase* cur = sentinel.next;
		while (cur != &sentinel) {
			NodeBase* next = cur->next;
			if (static_cast<Node*>(cur)->value == el) {
				unlink(cur);
				--vsize;
				++removed;
			}
			cur = next;
		}
		return removed;
	}

	template<typename T>
	inline void List<T>::merge(List& other) {
		if (this == &other) {
			return;
		}
		iterator it = begin();
		while (!other.empty()) {
			while (it != end() && !(other.front() < *it)) {
				++it;
			}
			splice(it, other, other.begin());
		}
	}

	template<typename T>
	inline void List<T>::splice(iterator pos, List& other) {
		if (this == &other || other.empty()) {
			return;
		}
		NodeBase* p = pos.node;
		NodeBase* first = other.sentinel.next;
		NodeBase* last = other.sentinel.prev;

		first->prev = p->prev;
		p->prev->next = first;
		last->next = p;
		p->prev = last;

		vsize += other.vsize;
		other.sentinel.next = &other.sentinel;
		other.sentinel.prev = &other.sentinel;
		other.vsize = 0;
	}

	template<typename T>
	inline void List<T>::splice(iterator pos, List& other, iterator it) {
		if (it.node == nullptr || it.node == &other.sentinel) {
			throw std::out_of_range("List: invalid iterator");
		}
		if (this == &other && pos == it) {
			return;
		}
		NodeBase* n = it.node;
		n->prev->next = n->next;
		n->next->prev = n->prev;

		NodeBase* p = pos.node;
		n->prev = p->prev;
		n->next = p;
		p->prev->next = n;
		p->prev = n;

		if (this != &other) {
			++vsize;
			--other.vsize;
		}
	}

	template<typename T>
	inline void List<T>::splice(iterator pos, List& other, iterator first, iterator last) {
		if (first == last) {
			return;
		}
		if (first.node == nullptr || last.node == nullptr || first.node == &other.sentinel) {
			throw std::out_of_range("List: invalid iterator");
		}
		if (this == &other) {
			for (iterator it = first; it != last; ++it) {
				if (it == pos) {
					return;
				}
			}
		}

		size_t moved = 0;
		for (iterator it = first; it != last; ++it) {
			++moved;
		}

		NodeBase* f = first.node;
		NodeBase* l = last.node;
		NodeBase* after = l->prev;
		NodeBase* before = f->prev;

		before->next = l;
		l->prev = before;

		NodeBase* p = pos.node;
		f->prev = p->prev;
		p->prev->next = f;
		after->next = p;
		p->prev = after;

		if (this != &other) {
			vsize += moved;
			other.vsize -= moved;
		}
	}

	template<typename T>
	inline long long List<T>::find(const T& el) const {
		long long i = 0;
		for (NodeBase* n = sentinel.next; n != &sentinel; n = n->next, ++i) {
			if (static_cast<const Node*>(n)->value == el) {
				return i;
			}
		}
		return -1;
	}

	template<typename T>
	inline long long List<T>::rfind(const T& el) const {
		long long i = static_cast<long long>(vsize) - 1;
		for (NodeBase* n = sentinel.prev; n != &sentinel; n = n->prev, --i) {
			if (static_cast<const Node*>(n)->value == el) {
				return i;
			}
		}
		return -1;
	}

	template<typename T>
	inline size_t List<T>::count(const T& el) const {
		size_t ret = 0;
		for (NodeBase* n = sentinel.next; n != &sentinel; n = n->next) {
			ret += static_cast<size_t>(static_cast<const Node*>(n)->value == el);
		}
		return ret;
	}

#pragma endregion

#pragma region bool

	template<typename T>
	inline bool List<T>::operator==(const List<T>& v) const {
		if (vsize != v.vsize) {
			return false;
		}
		NodeBase* a = sentinel.next;
		NodeBase* b = v.sentinel.next;
		for (size_t i = 0; i < vsize; ++i, a = a->next, b = b->next) {
			if (!(static_cast<Node*>(a)->value == static_cast<Node*>(b)->value)) {
				return false;
			}
		}
		return true;
	}

	template<typename T>
	inline bool List<T>::operator!=(const List<T>& v) const {
		return !(*this == v);
	}

	template<typename T>
	inline bool List<T>::operator<(const List<T>& v) const {
		NodeBase* a = sentinel.next;
		NodeBase* b = v.sentinel.next;
		while (a != &sentinel && b != &v.sentinel) {
			const T& av = static_cast<Node*>(a)->value;
			const T& bv = static_cast<Node*>(b)->value;
			if (av < bv) return true;
			if (bv < av) return false;
			a = a->next;
			b = b->next;
		}
		return a == &sentinel && b != &v.sentinel;
	}

	template<typename T>
	inline bool List<T>::operator>(const List<T>& v) const {
		return v < *this;
	}

	template<typename T>
	inline bool List<T>::operator<=(const List<T>& v) const {
		return !(*this > v);
	}

	template<typename T>
	inline bool List<T>::operator>=(const List<T>& v) const {
		return !(*this < v);
	}

#pragma endregion

#pragma region cout

	template<typename T>
	inline std::ostream& operator<<(std::ostream& os, const List<T>& v) {
		os << "[";
		bool first = true;
		for (auto it = v.begin(); it != v.end(); ++it) {
			if (!first) os << ", ";
			first = false;
			os << *it;
		}
		os << "]";
		return os;
	}

#pragma endregion

}
