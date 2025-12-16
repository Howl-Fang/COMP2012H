#include <iostream>
#include "search_engine.h"
#include "hidden.h"

int compare_double(double a, double b) {
	if (a < b) {
		return -1;
	} else if (a > b) {
		return 1;
	} else {
		return 0;
	}
}

int compare_int(int a, int b) {
	if (a < b) {
		return -1;
	} else if (a > b) {
		return 1;
	} else {
		return 0;
	}
}

void test_list(int test_case) {
	if (test_case == 1) {
		std::cout << "Testing List<int> constructor / destructor\n";
		List<int> l;
	} else if (test_case == 2) {
		std::cout << "Testing List<std::string> constructor / destructor\n";
		List<std::string> l;
	} else if (test_case == 3) {
		std::cout << "Testing List<int>::add / List<int>::contains\n";
		List<int> l;
		l.add(2);
		l.add(4);
		std::cout << "The list " << (l.contains(2) ? "contains" : "does not contain") << " 2.\n";
	} else if (test_case == 4) {
		std::cout << "Testing List<std::string>::add / List<std::string>::contains\n";
		List<std::string> l;
		l.add("haha");
		l.add("COMP 2012H");
		std::cout << "The list " << (l.contains("COMP 2012") ? "contains" : "does not contain") << " COMP 2012.\n";
	} else if (test_case == 5) {
		std::cout << "Tesing List<int>::index_of\n";
		List<int> l;
		l.add(2);
		l.add(3);
		l.add(4);
		std::cout << "The index of -1 is : " << l.index_of(-1) << "\n";
	} else if (test_case == 6) {
		std::cout << "Tesing List<std::string>::index_of\n";
		List<std::string> l;
		l.add("COMP 1021");
		l.add("COMP 1023");
		l.add("COMP 2011");
		std::cout << "The index of COMP 1023 is : " << l.index_of("COMP 1023") << "\n";
	} else if (test_case == 7) {
		std::cout << "Testing List<int>::remove\n";
		List<int> l;
		l.add(2);
		l.add(3);
		l.add(4);
		try {
			l.remove(1);
			std::cout << "After removing index 1, 3 " << (l.contains(3) ? "is" : "is not") << " in the list.\n";
		} catch(const std::out_of_range& ex) {
			std::cout << "Removing index 1 threw an exception.\n";
		}
	} else if (test_case == 8) {
		std::cout << "Testing List<std::string>::remove\n";
		List<std::string> l;
		l.add("COMP 1021");
		l.add("COMP 1023");
		l.add("COMP 2011");
		try {
			l.remove(1);
			std::cout << "After removing index 4, ??? " << (l.contains("???") ? "is" : "is not") << " in the list.\n";
		} catch(const std::out_of_range& ex) {
			std::cout << "Removing index 4 threw an exception.\n";
		}
	} else if (test_case == 9) {
		std::cout << "Testing List<int>::remove_first\n";
		List<int> l;
		l.add(2);
		l.add(3);
		l.add(4);
		l.remove_first(4);
		std::cout << "After removing the first occurrence of 4, the index of 4 is " << l.index_of(4) << ".\n";
	} else if (test_case == 10) {
		std::cout << "Testing List<std::string>::remove_first\n";
		List<std::string> l;
		l.add("COMP 1021");
		l.add("COMP 1021");
		l.add("COMP 1023");
		l.remove_first("COMP 1021");
		std::cout << "After removing the first occurrence of COMP 1021, the index of COMP 1021 is " << l.index_of("COMP 1021") << ".\n";
	} else if (test_case == 11) {
		std::cout << "Testing List<int>::size\n";
		List<int> l;
		l.add(1);
		l.add(2);
		l.add(3);
		l.add(4);
		std::cout << "The size of the list is: " << l.size() << "\n";
	} else if (test_case == 12) {
		std::cout << "Testing List<std::string>::limit\n";
		List<std::string> l;
		l.add("COMP 1021");
		l.add("COMP 1023");
		l = l.limit(200000);
		std::cout << "After limiting the size to 200,000, the size of the list is: " << l.size() << ".\n";
	} else if (test_case == 13) {
		std::cout << "Testing List<std::string>>::limit\n";
		List<std::string> l;
		l.add("COMP 1023");
		l.add("COMP 2012");
		l.add("COMP 2012H");
		l = l.limit(1);
		std::cout << "After limiting the size to 1, the size of the list is: " << l.size() << ".\n";
	} else if (test_case == 14) {
		std::cout << "Testing List<int>::operator[] / List<int>::operator[] const\n";
		List<int> l;
		l.add(2);
		l.add(3);
		l.add(4);
		l.add(5);
		const List<int>& ref = l;
		std::cout << "The element at index 3 is " << ref[3] << ".\n";
	} else if (test_case == 15) {
		std::cout << "Testing List<std::string>::operator[] / List<std::string>::operator[] const\n";
		List<std::string> l;
		l.add("COMP 2012");
		l.add("COMP 3021");
		std::cout << "The element at index 1 is " << l[1] << ".\n";
	} else if (test_case == 16) {
		std::cout << "Testing List<std::string>::operator[] / List<std::string>::operator[] const\n";
		List<std::string> l;
		l.add("COMP 3021");
		l.add("COMP 3111H");
		l[0] = "COMP 3721";
		std::cout << "After setting, the element at index 0 is " << l[0] << ".\n";
	} else if (test_case == 17) {
		std::cout << "Testing List<int>::operator==\n";
		List<int> l;
		l.add(1);
		l.add(2);
		l.add(3);
		List<int> l2;
		l2.add(1);
		l2.add(2);
		l2.add(3);
		std::cout << "The lists are " << (l == l2 ? "equal" : "not equal") << ".\n";
	} else if (test_case == 18) {
		std::cout << "Testing List<int>::operator==\n";
		List<int> l; 
		l.add(1);
		l.add(2);
		l.add(3);
		List<int> l2;
		l2.add(1);
		l2.add(2);
		std::cout << "The lists are " << (l == l2 ? "equal" : "not equal") << ".\n";
	} else if (test_case == 19) {
		std::cout << "Testing List<int>::map\n";
		List<int> l;
		l.add(3);
		l.add(6);
		l.add(7);
		l.add(9);
		List<int> result = l.map<int>([](int i){ return i % 3; });
		std::cout << "The original list is: ";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i] << " ";
		}
		std::cout << "\n";
		std::cout << "The new list is: ";
		for (int i = 0; i < result.size(); i++) {
			std::cout << result[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 20) {
		std::cout << "Testing List<std::string>::map\n";
		List<std::string> l;
		l.add("3");
		l.add("6");
		l.add("7");
		l.add("9");
		List<std::string> result = l.map<std::string>([](std::string s){ return s + s; });
		std::cout << "The original list is: ";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i] << " ";
		}
		std::cout << "\n";
		std::cout << "The new list is: ";
		for (int i = 0; i < result.size(); i++) {
			std::cout << result[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 21) {
		std::cout << "Testing List<int>::filter\n";
		List<int> l;
		l.add(1);
		l.add(2);
		l.add(3);
		l.add(4);
		l.add(5);
		List<int> result = l.filter([](int i){ return i % 2 == 1; });
		std::cout << "The original list is: ";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i] << " ";
		}
		std::cout << "\n";
		std::cout << "The new list is: ";
		for (int i = 0; i < result.size(); i++) {
			std::cout << result[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 22) {
		std::cout << "Testing List<std::string>::filter\n";
		List<std::string> l;
		l.add("Ha");
		l.add("Haha");
		l.add("Hahaha");
		List<std::string> result = l.filter([](std::string s){ return s.size() <= 4; });
		std::cout << "The original list is: ";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i] << " ";
		}
		std::cout << "\n";
		std::cout << "The new list is: ";
		for (int i = 0; i < result.size(); i++) {
			std::cout << result[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 23) {
		std::cout << "Testing List<std::string>::filter\n";
		List<std::string> l;
		l.add("Academia");
		l.add("Botania");
		l.add("Aristocract");
		List<std::string> result = l.filter([](std::string s){ return s[0] == 'A'; });
		std::cout << "The original list is: ";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i] << " ";
		}
		std::cout << "\n";
		std::cout << "The new list is: ";
		for (int i = 0; i < result.size(); i++) {
			std::cout << result[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 24) {
		std::cout << "Testing List<int>::reduce\n";
		List<int> l;
		l.add(1);
		l.add(2);
		l.add(3);
		l.add(4);
		l.add(5);
		std::cout << "The sum of the list is " << l.reduce<int>(0, [](int l, int r) { return l + r; }) << "\n";
	} else if (test_case == 25) {
		std::cout << "Testing List<std::string>::reduce\n";
		List<std::string> l;
		l.add("1");
		l.add("2");
		l.add("3");
		l.add("4");
		l.add("5");
		std::cout << "The sum of the list is " << l.reduce<std::string>("", [](std::string l, std::string r){ return l + r; }) << "\n";
	} else if (test_case == 26) {
		std::cout << "Testing List<std::string>::flatMap\n";
		List<std::string> l;
		l.add("Map");
		l.add("Reduce");
		l.add("Filter");
		List<std::string> result = l.flat_map<std::string>([](std::string s){
			List<std::string> ret;
			for (unsigned int i = 0; i < s.size(); i++) {
				ret.add(std::string(1, s[i]));
			}
			return ret;
		});
		std::cout << "The original list is: ";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i] << " ";
		}
		std::cout << "\n";
		std::cout << "The new list is: ";
		for (int i = 0; i < result.size(); i++) {
			std::cout << result[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 27) {
		std::cout << "Testing List<int>::sort\n";
		List<int> l;
		l.add(3);
		l.add(-1);
		l.add(5);
		l.add(2);
		std::cout << "The original list is: ";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i] << " ";
		}
		std::cout << "\n";
		l.sort([](int l, int r){ return l < r ? -1 : (l > r ? 1 : 0); });
		std::cout << "The new list (in ascending order) is: ";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 28) {
		std::cout << "Testing List<int>::sort\n";
		List<int> l;
		l.add(3);
		l.add(-1);
		l.add(5);
		l.add(2);
		std::cout << "The original list is: ";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i] << " ";
		}
		std::cout << "\n";
		l.sort([](int l, int r){ return l < r ? 1 : (l > r ? -1 : 0); });
		std::cout << "The new list (in descending order) is: ";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 29) {
		std::cout << "Testing List<std::string>::List(const List&)\n";
		List<std::string> l;
		l.add("COMP 3111H");
		l.add("COMP 3511");
		l.add("COMP 3711H");
		List<std::string> l2(l);
		std::cout << "The original list is: ";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i] << " ";
		}
		std::cout << "\n";
		std::cout << "The new list is: ";
		for (int i = 0; i < l2.size(); i++) {
			std::cout << l[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 30) {
		std::cout << "Testing List<std::string>::operator=\n";
		List<std::string> l;
		l.add("COMP 3111H");
		l.add("COMP 3511");
		l.add("COMP 3711H");
		List<std::string> l2;
		l2 = l;
		std::cout << "The original list is: ";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i] << " ";
		}
		std::cout << "\n";
		std::cout << "The new list is: ";
		for (int i = 0; i < l2.size(); i++) {
			std::cout << l[i] << " ";
		}
		std::cout << "\n";
	} else {
		std::cout << "Invalid test case!\n";
	}
}

void test_map(int test_case) {
	if (test_case == 31) {
		std::cout << "Testing Map<int, int> constructor / destructor\n";
		Map<int, int> m;
	} else if (test_case == 32) {
		std::cout << "Testing Map<std::string, int> constructor / destructor\n";
		Map<std::string, int> m;
	} else if (test_case == 33) {
		std::cout << "Testing Map<std::string, int>::Map(const List&)\n";
		List<std::pair<std::string, int>> pairs;
		pairs.add(std::pair<std::string, int>("COMP 1023", 3));
		pairs.add(std::pair<std::string, int>("COMP 2011", 4));
		pairs.add(std::pair<std::string, int>("COMP 2012H", 5));
		pairs.add(std::pair<std::string, int>("COMP 4981", 6));
		Map<std::string, int> m(pairs);
	} else if (test_case == 34) {
		std::cout << "Testing Map<int, int>::Map(const Map&)\n";
		List<std::pair<int, int>> pairs;
		pairs.add(std::pair<int, int>(1, 3));
		pairs.add(std::pair<int, int>(2, 4));
		pairs.add(std::pair<int, int>(3, 5));
		pairs.add(std::pair<int, int>(4, 6));
		Map<int, int> m(pairs);
		Map<int, int> m2(m);
	} else if (test_case == 35) {
		std::cout << "Tesing Map<std::string, int>::operator=\n";
		List<std::pair<std::string, int>> pairs;
		pairs.add(std::pair<std::string, int>("COMP 1023", 3));
		pairs.add(std::pair<std::string, int>("COMP 2011", 4));
		pairs.add(std::pair<std::string, int>("COMP 2012H", 5));
		pairs.add(std::pair<std::string, int>("COMP 4981", 6));
		Map<std::string, int> m(pairs);
		Map<std::string, int> m2;
		m2 = m;
	} else if (test_case == 36) {
		std::cout << "Testing Map<std::string, int>::has_key\n";
		List<std::pair<std::string, int>> pairs;
		pairs.add(std::pair<std::string, int>("COMP 1023", 3));
		pairs.add(std::pair<std::string, int>("COMP 2011", 4));
		pairs.add(std::pair<std::string, int>("COMP 2012H", 5));
		pairs.add(std::pair<std::string, int>("COMP 4981", 6));
		Map<std::string, int> m(pairs);
		std::cout << "The key COMP 4981 " << (m.has_key("COMP 4981") ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 37) {
		std::cout << "Testing Map<int, int>::has_key\n";
		List<std::pair<int, int>> pairs;
		pairs.add(std::pair<int, int>(1, 3));
		pairs.add(std::pair<int, int>(2, 4));
		pairs.add(std::pair<int, int>(3, 5));
		pairs.add(std::pair<int, int>(4, 6));
		Map<int, int> m(pairs);
		std::cout << "The key 6" << (m.has_key(6) ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 38) {
		std::cout << "Testing Map<std::string, int>::has_value\n";
		List<std::pair<std::string, int>> pairs;
		pairs.add(std::pair<std::string, int>("COMP 1023", 3));
		pairs.add(std::pair<std::string, int>("COMP 2011", 4));
		pairs.add(std::pair<std::string, int>("COMP 2012H", 5));
		pairs.add(std::pair<std::string, int>("COMP 4981", 6));
		Map<std::string, int> m(pairs);
		std::cout << "The value 7 " << (m.has_value(7) ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 39) {
		std::cout << "Testing Map<int, int>::has_value\n";
		List<std::pair<int, int>> pairs;
		pairs.add(std::pair<int, int>(1, 3));
		pairs.add(std::pair<int, int>(2, 4));
		pairs.add(std::pair<int, int>(3, 5));
		pairs.add(std::pair<int, int>(4, 6));
		Map<int, int> m(pairs);
		std::cout << "The value 6 " << (m.has_value(6) ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 40) {
		std::cout << "Testing Map<int, int>::size\n";
		List<std::pair<int, int>> pairs;
		pairs.add(std::pair<int, int>(1, 3));
		pairs.add(std::pair<int, int>(2, 4));
		pairs.add(std::pair<int, int>(3, 5));
		Map<int, int> m(pairs);
		std::cout << "The size of the map is: " << m.size() << ".\n";
	} else if (test_case == 41) {
		std::cout << "Testing Map<int, int>::get\n";
		List<std::pair<int, int>> pairs;
		pairs.add(std::pair<int, int>(1, 3));
		pairs.add(std::pair<int, int>(2, 4));
		pairs.add(std::pair<int, int>(3, 5));
		Map<int, int> m(pairs);
		try {
			int val = m.get(3);
			std::cout << "The value associated with 3 in the map is " << val << ".\n";
		} catch(const std::out_of_range& ref) {
			std::cout << "The key does not exist in this map!\n";
		}
	} else if (test_case == 42) {
		std::cout << "Testing Map<std::string, int>::get\n";
		List<std::pair<std::string, int>> pairs;
		pairs.add(std::pair<std::string, int>("COMP 1023", 3));
		pairs.add(std::pair<std::string, int>("COMP 2011", 4));
		pairs.add(std::pair<std::string, int>("COMP 2012H", 5));
		pairs.add(std::pair<std::string, int>("COMP 4981", 6));
		Map<std::string, int> m(pairs);
		try {
			int val = m.get("COMP 4901");
			std::cout << "The value associated with COMP 4901 in the map is " << val << ".\n";
		} catch(const std::out_of_range& ref) {
			std::cout << "The key does not exist in this map!\n";
		}
	} else if (test_case == 43) {
		std::cout << "Testing Map<int, int>::put\n";
		List<std::pair<int, int>> pairs;
		pairs.add(std::pair<int, int>(1, 3));
		pairs.add(std::pair<int, int>(2, 4));
		pairs.add(std::pair<int, int>(3, 5));
		Map<int, int> m(pairs);
		m.put(4, 6);
		int val = m.get(4);
		std::cout << "The value associated with 4 in the map is " << val << ".\n";
	} else if (test_case == 44) {
		std::cout << "Testing Map<std::string, int>::get\n";
		List<std::pair<std::string, int>> pairs;
		pairs.add(std::pair<std::string, int>("COMP 1023", 3));
		pairs.add(std::pair<std::string, int>("COMP 2011", 4));
		pairs.add(std::pair<std::string, int>("COMP 2012H", 5));
		pairs.add(std::pair<std::string, int>("COMP 4981", 6));
		Map<std::string, int> m(pairs);
		m.put("COMP 1023", 0);
		int val = m.get("COMP 1023");
		std::cout << "The value associated with COMP 1023 in the map is " << val << ".\n";
	} else if (test_case == 45) {
		std::cout << "Testing Map<std::string, int>::delete_key\n";
		List<std::pair<std::string, int>> pairs;
		pairs.add(std::pair<std::string, int>("COMP 1023", 3));
		pairs.add(std::pair<std::string, int>("COMP 2011", 4));
		pairs.add(std::pair<std::string, int>("COMP 2012H", 5));
		pairs.add(std::pair<std::string, int>("COMP 4981", 6));
		Map<std::string, int> m(pairs);
		m.delete_key("COMP 1023");
		std::cout << "The key COMP 1023 " << (m.has_key("COMP 1023") ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 46) {
		std::cout << "Testing Map<std::string, int>::delete_key\n";
		List<std::pair<std::string, int>> pairs;
		pairs.add(std::pair<std::string, int>("COMP 1023", 3));
		pairs.add(std::pair<std::string, int>("COMP 2011", 4));
		pairs.add(std::pair<std::string, int>("COMP 2012H", 5));
		pairs.add(std::pair<std::string, int>("COMP 4981", 6));
		Map<std::string, int> m(pairs);
		m.delete_key("COMP 1942");
		std::cout << "The key COMP 1942 " << (m.has_key("COMP 1942") ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 47) {
		std::cout << "Testing Map<int, int>::as_pairs\n";
		List<std::pair<int, int>> pairs;
		pairs.add(std::pair<int, int>(1, 3));
		pairs.add(std::pair<int, int>(2, 4));
		pairs.add(std::pair<int, int>(3, 5));
		Map<int, int> m(pairs);
		pairs = m.as_pairs();
		std::cout << "The pairs in the map are as follows:\n";
		for (int i = 0; i < pairs.size(); i++) {
			std::cout << pairs[i].first << ", " << pairs[i].second << "\n";
		}
	} else if (test_case == 48) {
		std::cout << "Testing Map<int, int>::merge\n";
		List<std::pair<int, int>> pairs, pairs_two;
		pairs.add(std::pair<int, int>(1, 3));
		pairs.add(std::pair<int, int>(2, 4));
		pairs.add(std::pair<int, int>(3, 5));
		pairs_two.add(std::pair<int, int>(4, 6));
		pairs_two.add(std::pair<int, int>(5, 7));
		pairs_two.add(std::pair<int, int>(6, 8));
		Map<int, int> m(pairs);
		Map<int, int> m2(pairs_two);
		Map<int, int> m3 = m.merge(m2, [](int a, int b){ return a + b; });
		pairs = m3.as_pairs().sort([](std::pair<int, int> a, std::pair<int, int> b) { return compare_int(a.first, b.first); });
		std::cout << "The pairs in the map are as follows:\n";
		for (int i = 0; i < pairs.size(); i++) {
			std::cout << pairs[i].first << ", " << pairs[i].second << "\n";
		}
	} else if (test_case == 49) {
		std::cout << "Testing Map<std::string, int>::merge\n";
		List<std::pair<std::string, int>> pairs, pairs_two;
		pairs.add(std::pair<std::string, int>("COMP 1023", 3));
		pairs.add(std::pair<std::string, int>("COMP 2011", 4));
		pairs.add(std::pair<std::string, int>("COMP 2012H", 5));
		pairs.add(std::pair<std::string, int>("COMP 4981", 6));
		pairs_two.add(std::pair<std::string, int>("COMP 2012", 4));
		pairs_two.add(std::pair<std::string, int>("COMP 3021", 3));
		pairs_two.add(std::pair<std::string, int>("COMP 3031", 3));
		Map<std::string, int> m(pairs);
		Map<std::string, int> m2(pairs_two);
		Map<std::string, int> m3 = m.merge(m2, [](int a, int _){ return a; });
		pairs = m3.as_pairs().sort([](std::pair<std::string, int> a, std::pair<std::string, int> b) { return a.first.compare(b.first); });

		std::cout << "The pairs in the map are as follows:\n";
		for (int i = 0; i < pairs.size(); i++) {
			std::cout << pairs[i].first << ", " << pairs[i].second << "\n";
		}
	} else if (test_case == 50) {
		std::cout << "Testing Map<int, int>::operator==\n";
		List<std::pair<int, int>> pairs, pairs_two;
		pairs.add(std::pair<int, int>(1, 3));
		pairs.add(std::pair<int, int>(2, 4));
		pairs.add(std::pair<int, int>(3, 5));
		pairs_two.add(std::pair<int, int>(3, 5));
		pairs_two.add(std::pair<int, int>(2, 4));
		pairs_two.add(std::pair<int, int>(1, 3));
		Map<int, int> m(pairs);
		Map<int, int> m2(pairs_two);
		std::cout << "The two maps " << (m == m2 ? "are" : "are not") << " equal.\n";
	} else if (test_case == 51) {
		std::cout << "Test Map<std::string, int>::operator==\n";
		List<std::pair<std::string, int>> pairs, pairs_two;
		pairs.add(std::pair<std::string, int>("COMP 1023", 3));
		pairs.add(std::pair<std::string, int>("COMP 2011", 4));
		pairs.add(std::pair<std::string, int>("COMP 2012H", 5));
		pairs.add(std::pair<std::string, int>("COMP 4981", 6));
		pairs_two.add(std::pair<std::string, int>("COMP 2012", 4));
		pairs_two.add(std::pair<std::string, int>("COMP 3021", 3));
		pairs_two.add(std::pair<std::string, int>("COMP 3031", 3));
		Map<std::string, int> m(pairs);
		Map<std::string, int> m2(pairs_two);
		std::cout << "The two maps " << (m == m2 ? "are" : "are not") << " equal.\n";
	} else {
		std::cout << "Invalid test case!\n";
	}
}

void test_docs_and_vectors(int test_case) {
	if (test_case == 52) {
		std::cout << "Testing SearchVector::SearchVector\n";
		Map<std::string, int> m;
		m.put("COMP", 1);
		m.put("Science", 3);
		m.put("Computer", 2);
		SearchVector vec(m);
	} else if (test_case == 53) {
		std::cout << "Testing SearchVector::cosine_similarity\n";
		Map<std::string, int> m, m2;
		m.put("COMP", 2);
		m.put("Science", 4);
		m.put("Computer", 2);
		m2.put("COMP", 4);
		m2.put("Science", 3);
		m2.put("Computer", 1);
		SearchVector vec(m), vec2(m2);
		std::cout << "The cosine similaririty of the two vectors is " << vec.cosine_similarity(vec2) << ".\n";
	} else if (test_case == 54) {
		std::cout << "Testing SearchVector::cosine_similarity\n";
		Map<std::string, int> m, m2;
		m.put("COMP", 2);
		m.put("Science", 4);
		m2.put("COMP", 4);
		m2.put("Science", 3);
		m2.put("Computer", 1);
		SearchVector vec(m), vec2(m2);
		std::cout << "The cosine similaririty of the two vectors is " << vec.cosine_similarity(vec2) << ".\n";
	} else if (test_case == 55) {
		std::cout << "Testing SearchVector::operator*\n";
		Map<std::string, int> m, m2;
		m.put("COMP", 2);
		m.put("Science", 4);
		m.put("Computer", 2);
		m2.put("COMP", 4);
		m2.put("Science", 3);
		m2.put("Computer", 1);
		SearchVector vec(m), vec2(m2);
		vec = vec * 2;
		std::cout << "The cosine similaririty of the two vectors is " << vec.cosine_similarity(vec2) << ".\n";
	} else if (test_case == 56) {
		std::cout << "Testing SearchVector::operator*\n";
		Map<std::string, int> m, m2;
		m.put("COMP", 2);
		m.put("Science", 4);
		m.put("Computer", 2);
		m2.put("COMP", 4);
		m2.put("Science", 3);
		m2.put("Computer", 1);
		SearchVector vec(m), vec2(m2);
		vec2 = vec2 * 30;
		std::cout << "The cosine similaririty of the two vectors is " << vec.cosine_similarity(vec2) << ".\n";
	} else if (test_case == 57) {
		std::cout << "Testing Document::Document\n";
		Map<std::string, int> title, body;
		title.put("HKUST", 1);
		title.put("CSE", 1);
		body.put("HKUST", 3);
		body.put("CSE", 5);
		body.put("Computer", 6);
		body.put("Science", 3);
		Document doc(0, "HKUST CSE", title, body);
	} else if (test_case == 58) {
		std::cout << "Testing Document::operator<<\n";
		Map<std::string, int> title, body;
		title.put("HKUST", 1);
		title.put("CSE", 1);
		body.put("HKUST", 3);
		body.put("CSE", 5);
		body.put("Computer", 6);
		body.put("Science", 3);
		Document doc(0, "HKUST CSE", title, body);
		std::cout << "The printed document is:\n";
		std::cout << doc << "\n";
	} else if (test_case == 59) {
		std::cout << "Testing Document::to_title_vector(const List&)\n";
		Map<std::string, int> title, body;
		title.put("HKUST", 1);
		title.put("CSE", 1);
		body.put("HKUST", 3);
		body.put("CSE", 5);
		body.put("Computer", 6);
		body.put("Science", 3);
		Document doc(0, "HKUST CSE", title, body);
		List<std::string> stopwords;
		SearchVector vec = doc.to_title_vector(stopwords);
		List<std::pair<std::string, int>> l = vec.get_weights().as_pairs();
		std::cout << "The pairs in the search vector are as follows:\n";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i].first << ", " << l[i].second << "\n";
		}
	} else if (test_case == 60) {
		std::cout << "Testing Document::to_title_vector(const List&)\n";
		Map<std::string, int> title, body;
		title.put("HKUST", 1);
		title.put("CSE", 1);
		body.put("HKUST", 3);
		body.put("CSE", 5);
		body.put("Computer", 6);
		body.put("Science", 3);
		Document doc(0, "HKUST CSE", title, body);
		List<std::string> stopwords;
		stopwords.add("CSE");
		SearchVector vec = doc.to_title_vector(stopwords);
		List<std::pair<std::string, int>> l = vec.get_weights().as_pairs();
		std::cout << "The pairs in the search vector are as follows:\n";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i].first << ", " << l[i].second << "\n";
		}
	} else if (test_case == 61) {
		std::cout << "Testing Document::to_body_vector(const List&)\n";
		Map<std::string, int> title, body;
		title.put("HKUST", 1);
		title.put("CSE", 1);
		body.put("HKUST", 3);
		body.put("CSE", 5);
		body.put("Computer", 6);
		body.put("Science", 3);
		Document doc(0, "HKUST CSE", title, body);
		List<std::string> stopwords;
		SearchVector vec = doc.to_body_vector(stopwords);
		List<std::pair<std::string, int>> l = vec.get_weights().as_pairs();
		std::cout << "The pairs in the search vector are as follows:\n";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i].first << ", " << l[i].second << "\n";
		}
	} else if (test_case == 62) {
		std::cout << "Testing Document::to_body_vector(const List&)\n";
		Map<std::string, int> title, body;
		title.put("HKUST", 1);
		title.put("CSE", 1);
		body.put("HKUST", 3);
		body.put("CSE", 5);
		body.put("Computer", 6);
		body.put("Science", 3);
		Document doc(0, "HKUST CSE", title, body);
		List<std::string> stopwords;
		stopwords.add("CSE");
		SearchVector vec = doc.to_body_vector(stopwords);
		List<std::pair<std::string, int>> l = vec.get_weights().as_pairs();
		std::cout << "The pairs in the search vector are as follows:\n";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i].first << ", " << l[i].second << "\n";
		}
	} else if (test_case == 63) {
		std::cout << "Testing Document::operator==\n";
		Map<std::string, int> title, body;
		title.put("HKUST", 1);
		title.put("CSE", 1);
		body.put("HKUST", 3);
		body.put("CSE", 5);
		body.put("Computer", 6);
		body.put("Science", 3);
		Document doc(0, "HKUST CSE", title, body), doc2(0, "HKUST CSE", title, body);
		std::cout << "The two documents " << (doc == doc2 ? "are" : "are not") << " equal.\n";
	} else if (test_case == 64) {
		std::cout << "Testing Document::operator==\n";
		Map<std::string, int> title, body;
		title.put("HKUST", 1);
		title.put("CSE", 1);
		body.put("HKUST", 3);
		body.put("CSE", 5);
		body.put("Computer", 6);
		body.put("Science", 3);
		Document doc(0, "HKUST CSE", title, body), doc2(1, "HKUST CSE", title, body);
		std::cout << "The two documents " << (doc == doc2 ? "are" : "are not") << " equal.\n";
	} else {
		std::cout << "Invalid test case!\n";
	}
}

void test_search_engine(int test_case) {
	if (test_case == 65) {
		std::cout << "Testing SearchEngine::~SearchEngine\n";
		SearchEngine se("test/given/scenario/1/", -1);
	} else if (test_case == 66) {
		std::cout << "Testing SearchEngine::query(List&)\n";
		SearchEngine se("test/given/scenario/1/", -1);
		List<std::string> query;
		query.add("constructors");
		Map<Document*, double> result = se.query(query);
		List<std::pair<Document*, double>> pairs = result.as_pairs()
			.sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
					return -compare_double(a.second, b.second); 
			});
		std::cout << "The result of searching for \"Constructors\" is:\n";
		for (int i = 0; i < result.size(); i++) {
			std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
		}
	} else if (test_case == 67) {
		std::cout << "Testing SearchEngine::query(List&)\n";
		SearchEngine se("test/given/scenario/2/", -1);
		List<std::string> query;
		query.add("games");
		Map<Document*, double> result = se.query(query);
		List<std::pair<Document*, double>> pairs = result.as_pairs()
			.sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
					return -compare_double(a.second, b.second); 
			});
		std::cout << "The result of searching for \"games\" is:\n";
		for (int i = 0; i < result.size(); i++) {
			std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
		}

	} else if (test_case == 68) {
		std::cout << "Testing SearchEngine::query(Map&)\n";
		SearchEngine se("test/given/scenario/1/", -1);
		Map<std::string, int> query;
		query.put("destructors", 2);
		Map<Document*, double> result = se.query(query);
		List<std::pair<Document*, double>> pairs = result.as_pairs()
			.sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
					return -compare_double(a.second, b.second); 
			});
		std::cout << "The result of searching for \"Destructor\" is:\n";
		for (int i = 0; i < result.size(); i++) {
			std::cout << pairs[i].second << "\t" << *(pairs[i].first) << "\n";
		}
	} else if (test_case == 69) {
		std::cout << "Testing SearchEngine::query(Map&)\n";
		SearchEngine se("test/given/scenario/2/", -1);
		Map<std::string, int> query;
		query.put("music", 2);
		Map<Document*, double> result = se.query(query);
		List<std::pair<Document*, double>> pairs = result.as_pairs()
			.sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
					return -compare_double(a.second, b.second); 
			});
		std::cout << "The result of searching for \"music\" is:\n";
		for (int i = 0; i < result.size(); i++) {
			std::cout << pairs[i].second << "\t" << *(pairs[i].first) << "\n";
		}
	} else if (test_case == 70) {
		std::cout << "Testing SearchEngine::query(Map&)\n";
		SearchEngine se("test/given/scenario/2/", -1);
		Map<std::string, int> query;
		query.put("music", 2);
		query.put("tempo", 1);
		Map<Document*, double> result = se.query(query);
		List<std::pair<Document*, double>> pairs = result.as_pairs()
			.sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
					return -compare_double(a.second, b.second); 
			});
		std::cout << "The result of searching for \"music tempo\" is:\n";
		for (int i = 0; i < result.size(); i++) {
			std::cout << pairs[i].second << "\t" << *(pairs[i].first) << "\n";
		}
	} else if (test_case == 71) {
		std::cout << "Testing SearchEngine::suggest_similar\n";
		SearchEngine se("test/given/scenario/1/", -1);
		Document* doc = se.get_docs()[0];
		Map<Document*, double> results = se.suggest_similar(doc);
		List<std::pair<Document*, double>> pairs = results.as_pairs()
			.sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
					return -compare_double(a.second, b.second); 
			});
		std::cout << "The result of searching for similar documents as " + doc->get_title() << " is:\n";
		for (int i = 0; i < results.size(); i++) {
			std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
		}
	} else if (test_case == 72) {
		std::cout << "Testing SearchEngine::suggest_similar\n";
		SearchEngine se("test/given/scenario/1/", -1);
		Document* doc = se.get_docs()[1];
		Map<Document*, double> results = se.suggest_similar(doc);
		List<std::pair<Document*, double>> pairs = results.as_pairs()
			.sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
					return -compare_double(a.second, b.second); 
			});
		std::cout << "The result of searching for similar documents as " + doc->get_title() << " is:\n";
		for (int i = 0; i < results.size(); i++) {
			std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
		}
	} else {
		std::cout << "Invalid test case!\n";
	}
}

void handle_search(SearchEngine& se, int selection) {
	if (selection == 1) {
		std::cout << "The documents found are: \n";
		List<Document*> docs = se.get_docs();
		for (int i = 0; i < docs.size(); i++) {
			std::cout << *docs[i] << "\n";
		}
	} else if (selection == 2) {
		std::cout << "The currently installed stopwords are: \n";
		List<std::string> stopwords = se.get_stopwords();
		for (int i = 0; i < stopwords.size(); i++) {
			std::cout << stopwords[i] << "\n";
		}
	} else if (selection == 3) {
		int num_stopwords;
		std::string stopword;
		List<std::string> stopwords;

		std::cout << "Enter the number of stopwords: ";
		std::cin >> num_stopwords;
		for (int i = 0; i < num_stopwords; i++) {
			std::cout << "Enter a stopword: ";
			std::cin >> stopword;
			stopwords.add(stopword);
		}
		se.set_stopwords(stopwords);
	} else if (selection == 4) {
		int terms = 0;
		List<std::string> l;
		std::string term;

		std::cout << "Enter the number of search terms: ";
		std::cin >> terms;
		for (int i = 0; i < terms; i++) {
			std::cout << "Enter a term: ";
			std::cin >> term;
			l.add(term);
		}
		std::string joined = l.reduce<std::string>("", [](std::string a, std::string b){ return a + " " + b; });
		std::cout << "The search terms are " << joined << ".\n";
		Map<Document*, double> result = se.query(l);
		List<std::pair<Document*, double>> pairs = result.as_pairs()
			.sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
					return -compare_double(a.second, b.second); 
			});
		std::cout << "The search results are:\n";
		for (int i = 0; i < result.size(); i++) {
			std::cout << pairs[i].second << "\t" << *(pairs[i].first) << "\n";
		}
	} else if (selection == 5) {
		int terms, weight;
		std::string term;
		Map<std::string, int> weights;

		std::cout << "Enter the number of search terms: ";
		std::cin >> terms;
		for (int i = 0; i < terms; i++) {
			std::cout << "Enter a term, followed by an integer weight (i.e. COMP 2): ";
			std::cin >> term;
			std::cin >> weight;
			weights.put(term, weight);
		}
		std::string joined = weights.as_pairs()
			.map<std::string>([](std::pair<std::string, int> a){ return a.first; })
			.reduce<std::string>("", [](std::string a, std::string b){ return a + " " + b; });
		std::cout << "The search terms are " << joined << ".\n";
		Map<Document*, double> result = se.query(weights);
		List<std::pair<Document*, double>> pairs = result.as_pairs()
			.sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
					return -compare_double(a.second, b.second); 
			});
		std::cout << "The search results are:\n";
		for (int i = 0; i < result.size(); i++) {
			std::cout << pairs[i].second << "\t" << *(pairs[i].first) << "\n";
		}
	} else if (selection == 6) {
		int idx;
		std::cout << "Enter the document index to suggest similar documents for:\n";
		std::cin >> idx;
		List<Document*> docs = se.get_docs();
		if (docs.size() <= idx) {
			std::cout << "Index out of range!";
			return;
		}
		Document* to_suggest = docs[idx];
		Map<Document*, double> results = se.suggest_similar(to_suggest);
		List<std::pair<Document*, double>> pairs = results.as_pairs()
			.sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
					return -compare_double(a.second, b.second); 
			});
		std::cout << "Searching for " << *to_suggest << ".\n";
		std::cout << "The result of the search is:\n";
		for (int i = 0; i < results.size(); i++) {
			std::cout << pairs[i].second << "\t" << *(pairs[i].first) << "\n";
		}
	} else if (selection != 0) {
		std::cout << "Invalid selection! Please try again.\n";
	}
}

void run_search_engine() {
	std::string path;
	int limit;

	std::cout << "Please enter the path to the files to search: ";
	std::cin >> path;
	std::cout << "Please enter a search limit (-1 for no limit): ";
	std::cin >> limit;
	
	SearchEngine se(path, limit);
	int select = 0;
	do {
		std::cout << "0 - Exit\n";
		std::cout << "1 - List Documents\n";
		std::cout << "2 - List Stopwords\n";
		std::cout << "3 - Change Stopwords\n";
		std::cout << "4 - Search Without Weights\n";
		std::cout << "5 - Search With Weights\n";
		std::cout << "6 - Suggest Similar Documents\n";
		std::cout << ">> ";
		std::cin >> select;
		handle_search(se, select);
		std::cout << "\n";
	} while(select != 0);
}

int main() {
	std::cout << "Please enter 0 for using the search engine frontend.\n"
		      << "Enter a positive integer to run the corresponding test case.\n";
	int i;
	std::cin >> i;
	if (i == 0) {
		run_search_engine();
	} else if (i >= 1 && i < 31) {
		test_list(i);
	} else if (i >= 31 && i < 52) {
		test_map(i);
	} else if (i >= 52 && i < 65){
		test_docs_and_vectors(i);
	} else if (i >= 65 && i < 73) {
		test_search_engine(i);
	} else if (i >= 73 && i < 120) {
		test_list_hidden(i);
	} else if (i >= 120 && i < 154) {
		test_map_hidden(i);
	} else if (i >= 154 && i < 167) {
		test_document_hidden(i);
	} else if (i >= 167 && i < 181) {
		test_search_engine_hidden(i);
	} else {
		std::cout << "Error: No such test case!\n";
	}
	return 0;
}
