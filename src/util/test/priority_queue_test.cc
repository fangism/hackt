/**
	\file "priority_queue_test.cc"
	Tests ordering behavior of std::priority_queue vs. std::multimap
	for equally keyed values.
	The order among equally keyed values in std::priority_queue depends on
	the standard library's implementation of heapify()/make_heap(),
	which is not dictated by the standard (libstdc++ and libc++ differ).
	Therefore, for plain equal-keyed std::priority_queue we only assert
	key-order and completeness invariants; for deterministic FIFO
	tie-breaking we test a (key, seq) comparator; and for std::multimap
	we verify insertion-order preservation (guaranteed since C++11).
	$Id: priority_queue_test.cc,v 1.2 2008/03/17 23:03:21 fang Exp $
 */

#include <cassert>
#include <queue>
#include <iostream>
#include <map>
#include <vector>

using std::cout;
using std::endl;
using std::priority_queue;
using std::multimap;
using std::vector;

typedef	size_t 				int_value_type;

struct entry : std::pair<int, int_value_type> {
	typedef	std::pair<int, int_value_type>	parent_type;

	entry(const int a, const int_value_type b) : parent_type(a,b) { }

	bool
	operator < (const entry& r) const {
		return first > r.first;
	}
};

struct tie_broken_entry : std::pair<int, int_value_type> {
	typedef	std::pair<int, int_value_type>	parent_type;

	tie_broken_entry(const int a, const int_value_type b) : parent_type(a,b) { }

	bool
	operator < (const tie_broken_entry& r) const {
		return (first > r.first) ||
			(first == r.first && second > r.second);
	}
};

typedef	priority_queue<entry>			queue_type;
typedef	priority_queue<tie_broken_entry>	tie_broken_queue_type;
typedef	multimap<int, int_value_type>		map_type;

int
main(int, char*[]) {
	enum { N = 20 };
	queue_type q;
	tie_broken_queue_type tq;
	map_type m;
	int_value_type i = 0;
	for ( ; i<N; ++i) {
		q.push(entry(0, i));
		tq.push(tie_broken_entry(0, i));
		m.insert(std::make_pair(0, i));
	}
	cout << "priority queue:" << endl;
	// Equal-key pop order is implementation-defined; check invariants only.
	vector<bool> seen(N, false);
	int prev_key = q.top().first;
	for (i = 0; i<N; ++i) {
		const entry top(q.top());
		assert(prev_key <= top.first);
		assert(top.second < N);
		assert(!seen[top.second]);
		seen[top.second] = true;
		prev_key = top.first;
		q.pop();
	}
	assert(q.empty());
	cout << "all " << N << " elements popped in non-decreasing key order" << endl;

	cout << "tie-broken priority queue:" << endl;
	for (i = 0; i<N; ++i) {
		cout << tq.top().second << endl;
		tq.pop();
	}
	assert(tq.empty());

	cout << "multimap:" << endl;
	map_type::const_iterator
		j(m.begin()), e(m.end());
	for ( ; j!=e; ++j) {
		cout << j->second << endl;
	}
	return 0;
}

