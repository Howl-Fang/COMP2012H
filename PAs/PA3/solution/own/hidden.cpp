#include "hidden.h"

class Course {
	private:
		std::string name;
		std::string code;
	public:
		Course(const std::string& name, const std::string& code) : name(name), code(code) {}
		Course() : name("Errors in Computer Science"), code("COMP0000") {}
		Course(const Course& other) {
			name = other.name;
			code = other.code;
		}
		const std::string& get_name() { return name; }
		const std::string& get_code() { return code; }
		Course& operator=(const Course& other) {
			name = other.name;
			code = other.code;
			return *this;
		}
		bool operator==(const Course& other) const {
			return name == other.name && code == other.code;
		}
		bool operator!=(const Course& other) const {
			return !(*this == other);
		}
};

/**
 * This makes sure that student code compiles if they used != when implementing operator==.
 */
template <typename T>
bool operator!=(const List<T>& l, const List<T>& r) {
	return !(l == r);
}

/**
 * As above, but for Map objects.
 */
template <typename K, typename V>
bool operator!=(const Map<K, V>& l, const Map<K, V>& r) {
	return !(l == r);
}

/**
 * Utility function for creating lists from some variables.
 */
template <typename T>
List<T> list_of(const std::initializer_list<T>& copy) {
	List<T> t;
	for (const T& e : copy) {
		t.add(e);
	}
	return t;
}

int sort_pointer(int* a, int* b) {
	if ((*a) > (*b)) { 
		return -1;
	} else if ((*a) == (*b)) { 
		return 0;
	} else {
		return 1;
	}
}

int sort_course(Course left, Course right) {
	if (left.get_code() < right.get_code()) {
		return -1;
	} else if (left.get_code() == right.get_code()) {
		return 0;
	} else {
		return 1;
	}
}

/**
 * This is kind of a hack for working around List<T> not being comparable.
 * We do have to ensure that two lists are eventually != each other for sorts to be consistent for 
 * all possible Map implementations.
 */
template <typename T>
bool operator<(List<T> l, List<T> r) {
	if (l.size() == r.size()) {
		for (int i = 0; i < l.size(); i++) {
			if (l[i] != r[i]) {
				return l[i] < r[i];
			}
		}
		return false;
	} else {
		return l.size() < r.size();
	}
}

template <typename T, typename U>
int sort_pairs(std::pair<T, U> l, std::pair<T, U> r) {
	return l.first < r.first ? -1 : (l.first == r.first ? 0 : 1);
}

template <typename T, typename U>
int sort_pairs_right(std::pair<T, U> l, std::pair<T, U> r) {
	return l.second < r.second ? -1 : (l.second == r.second ? 0 : 1);
}


void test_list_hidden(int test_case) {
	if (test_case == 73) {
		std::cout << "Testing List<int*> constructor / destructor\n";
		List<int*> l;
	} else if (test_case == 74) {
		std::cout << "Testing List<List<int>> constructor / destructor\n";
		List<List<int>> l;
	} else if (test_case == 75) {
		std::cout << "Testing List<Course> constructor / destructor\n";
		List<Course> l;
	} else if (test_case == 76) {
		std::cout << "Testing List<int*>::add / List<int*>::contains\n";
		List<int*> l;
		int a = 3;
		int b = 4;
		l.add(&a);
		l.add(&b);
		std::cout << "The list " << (l.contains(&b) ? "contains" : "does not contain") << " the pointer to variable b.\n";
	} else if (test_case == 77) {
		std::cout << "Testing List<int*>::add / List<int*>::contains\n";
		List<int*> l;
		int a = 1;
		int b = 2;
		int c = 2;
		l.add(&a);
		l.add(&b);
		l.add(&c);
		std::cout << "The list " << (l.contains(&b) ? "contains" : "does not contain") << " the pointer to variable b.\n";
	} else if (test_case == 78) {
		std::cout << "Testing List<List<int>>::add / List<List<int>>::contains\n";
		List<List<int>> l;
		List<int> l_one;
		List<int> l_two;
		l_one.add(1);
		l_two.add(2);
		std::cout << "The list " << (l.contains(l_two) ? "contains" : "does not contain") << " the 2nd list.\n";
	} else if (test_case == 79) {
		std::cout << "Testing List<List<int>>::add / List<List<int>>::contains\n";
		List<List<int>> l;
		List<int> l_one;
		List<int> l_two;
		List<int> l_three;
		l_one.add(1);
		l_one.add(2);
		l_two.add(1);
		l_two.add(2);
		l_two.add(3);
		l_three.add(3);
		l.add(l_one);
		l.add(l_two);
		l.add(l_three);
		std::cout << "The list " << (l.contains(l_one) ? "contains" : "does not contain") << " the 1st list.\n";
	} else if (test_case == 80) {
		std::cout << "Testing List<Course>::add / List<Course>::contains\n";
		Course comp1021("Introduction to Computer Science", "COMP1021");
		Course comp1023("Introduction to Python Programming", "COMP1023");
		Course comp2011("Programming in C++", "COMP2011");
		List<Course> l;
		l.add(comp1021);
		l.add(comp1023);
		std::cout << "The list " << (l.contains(comp2011) ? "contains" : "does not contains") << " COMP 2011.\n";
	} else if (test_case == 81) {
		std::cout << "Testing List<Course>::add / List<Course>::contains\n";
		Course comp2012("Object-Oriented Programming and Data Structures", "COMP2012");
		Course comp2012h("Honors Object-Oriented Programming and Data Structures", "COMP2012H");
		Course comp2211("Exploring Artificial Intelligence", "COMP2211");
		List<Course> l;
		l.add(comp2012);
		l.add(comp2012h);
		l.add(comp2211);
		std::cout << "The list " << (l.contains(comp2012h) ? "contains" : "does not contains") << "COMP 2012H.\n";
	} else if (test_case == 82) {
		std::cout << "Testing List<List<int>>::index_of\n";
		List<int> first_l;
		List<int> second_l;
		List<int> third_l;
		first_l.add(1);
		first_l.add(2);
		second_l.add(3);
		second_l.add(4);
		third_l.add(5);
		third_l.add(6);
		List<List<int>> l;
		l.add(first_l);
		l.add(second_l);
		l.add(third_l);
		std::cout << "Then index of the 2nd list is: " << l.index_of(second_l) << ".\n";
		std::cout << "The index of the 3rd list is: " << l.index_of(third_l) << ".\n";
	} else if (test_case == 83) {
		std::cout << "Testing List<Course>::index_of\n";
		Course comp2611("Computer Organization", "COMP2611");
		Course comp2633("Competitive Programming in Cybersecurity I", "COMP2633");
		Course comp2711("Discrete Math Tools for Computer Science", "COMP2711");
		List<Course> l;
		l.add(comp2611);
		l.add(comp2633);
		l.add(comp2711);
		std::cout << "The index of COMP 2611 is: " << l.index_of(comp2611) << ".\n";
	} else if (test_case == 84) {
		std::cout << "Testing List<Course>::index_of\n";
		Course comp3021("Java Programming", "COMP3021");
		Course comp3111("Software Engineering", "COMP3111");
		List<Course> l;
		std::cout << "The index of COMP 3021 before inserting is: " << l.index_of(comp3021) << ".\n";
		l.add(comp3021);
		std::cout << "The index of COMP 3111 after inserting is: " << l.index_of(comp3111) << ".\n";
	} else if (test_case == 85) {
		std::cout << "Testing List<int*>::remove\n";
		int a = 2;
		int b = 3;
		int c = 4;
		List<int*> l;
		l.add(&a);
		l.add(&b);
		l.add(&c);
		l.remove(1);
		std::cout << "After removal, the element &b " << (l.contains(&b) ? "exists" : "does not exist") << " in the list.\n";
	} else if (test_case == 86) {
		std::cout << "Testing List<List<int>>::remove\n";
		List<int> first_l;
		List<int> second_l;
		first_l.add(1);
		first_l.add(2);
		second_l.add(3);
		second_l.add(4);
		List<List<int>> l;
		l.add(first_l);
		l.add(second_l);
		l.remove(0);
		std::cout << "After removal, the 1st list " << (l.contains(first_l) ? "exists" : "does not exist") << " in the list.\n";
	} else if (test_case == 87) {
		std::cout << "Testing List<Course>::remove\n";
		Course comp3211("Fundamentals of Artificial Intelligence", "COMP3211");
		Course comp3311("Database Management Systems", "COMP3311");
		List<Course> l;
		l.add(comp3211);
		l.add(comp3311);
		try {
			l.remove(3);
		} catch(std::out_of_range& ref) {
			std::cout << "Removing out of range!\n";
		}
		std::cout << "After removing the 4th element, COMP 3311 " << (l.contains(comp3311) ? "exist" : "does not exist") << " in the list.\n";
	} else if (test_case == 88) {
		int a = 2;
		int b = 3;
		List<int*> l;
		l.add(&a);
		l.add(&b);
		l.add(&a);
		l.add(&a);
		l.remove_first(&a);
		std::cout << "The index of &a after removing the first occurrence is: " << l.index_of(&a) << ".\n";
	} else if (test_case == 89) {
		std::cout << "Testing List<List<int>>::remove_first\n";
		List<int> first_l;
		List<int> second_l;
		List<int> third_l;
		first_l.add(3);
		second_l.add(4);
		second_l.add(5);
		third_l.add(6);
		third_l.add(7);
		third_l.add(8);
		List<List<int>> l;
		l.add(first_l);
		l.add(third_l);
		l.remove_first(second_l);
		std::cout << "The index of the 1st and 2nd lists are " << l.index_of(first_l) << " and " << l.index_of(second_l) << " respectively.\n";
	} else if (test_case == 90) {
		std::cout << "Testing List<Course>::remove_first\n";
		Course comp3511("Operating Systems", "COMP3511");
		Course comp3631("Cryptography", "COMP3631");
		Course comp3632("Principles of Cybersecurity", "COMP3632");
		List<Course> l;
		l.add(comp3511);
		l.add(comp3631);
		l.add(comp3632);
		l.remove_first(comp3511);
		std::cout << "The index of COMP 3511 is: " << l.index_of(comp3511) << ".\n";
	} else if (test_case == 91) {
		std::cout << "Testing List<List<int>>::size\n";
		List<int> first_l;
		List<int> second_l;
		first_l.add(1);
		first_l.add(1);
		second_l.add(2);
		second_l.add(3);
		second_l.add(5);
		List<List<int>> l;
		l.add(first_l);
		l.add(second_l);
		std::cout << "The size of the lists of lists is: " << l.size() << ".\n";
	} else if (test_case == 92) {
		std::cout << "Testing List<Course>::size\n";
		List<Course> l;
		std::cout << "The size of the course list is: " << l.size() << ".\n";
	} else if (test_case == 93) {
		std::cout << "Testing List<int*>::limit\n";
		int a = 2;
		int b = 3;
		int c = 5;
		int d = 9;
		List<int*> l;
		l.add(&a);
		l.add(&b);
		l.add(&c);
		l.add(&d);
		l.limit(2359);
		std::cout << "The size of the list after limiting the length to 2359 is: " << l.size() << ".\n";
	} else if (test_case == 94) {
		std::cout << "Testing List<List<int>>::limit\n";
		List<int> first_l;
		List<int> second_l;
		List<int> third_l;
		List<int> fourth_l;
		first_l.add(3);
		second_l.add(2);
		third_l.add(1);
		fourth_l.add(0);
		List<List<int>> l;
		l.add(first_l);
		l.add(second_l);
		l.add(third_l);
		l.add(fourth_l);
		l.limit(2);
		std::cout << "The size of the list of lists after limiting the length to 2 is: " << l.size() << ".\n";
	} else if (test_case == 95) {
		std::cout << "Testing List<Course>::limit\n";
		Course comp3711("Design and Analysis of Algorithms", "COMP3711");
		Course comp3721("Theory of Computation", "COMP3721");
		List<Course> l;
		l.add(comp3711);
		l.add(comp3721);
		l.limit(0);
		std::cout << "The size of the list after limiting the length of 0 is: " << l.size() << ".\n";
	} else if (test_case == 96) {
		std::cout << "Testing List<List<int>>::operator[]\n";
		List<int> first_l;
		List<int> second_l;
		first_l.add(4);
		first_l.add(9);
		second_l.add(8);
		second_l.add(1);
		List<List<int>> l;
		l.add(first_l);
		l.add(second_l);
		const List<List<int>>& const_ref = l;
		std::cout << "The first element of the second list is: " << const_ref[1][0] << ".\n";
	} else if (test_case == 97) {
		std::cout << "Testing List<List<int>>::operator[]\n";
		List<int> first_l;
		List<int> second_l;
		first_l.add(4);
		first_l.add(9);
		second_l.add(8);
		second_l.add(1);
		List<List<int>> l;
		l.add(first_l);
		l.add(second_l);
		const List<List<int>>& const_ref = l;
		std::cout << "The first element of the second list before modification is: " << const_ref[1][0] << ".\n";
		List<int> elem = const_ref[1];
		elem[0] = 0;
		std::cout << "The first element of the second list after modification is: " << const_ref[1][0] << ".\n";
	} else if (test_case == 98) {
		std::cout << "Testing List<Course>::operator[]\n";
		Course comp4021("Internet Computing", "COMP4021");
		Course comp4121("Modern Compiler Construction", "COMP4121");
		List<Course> l;
		l.add(comp4021);
		l[0] = comp4121;
		std::cout << "After modification, the name of the first element in the list is " << l[0].get_name() << ".\n";
	} else if (test_case == 99) {
		std::cout << "Testing Listint*>::operator==\n";
		int a = -1;
		int b = -2;
		int c = -3;
		List<int*> l, l2;
		l.add(&a);
		l.add(&b);
		l.add(&c);
		l2.add(&a);
		l2.add(&b);
		l2.add(&b);
		std::cout << "Both lists are " << (l == l2 ? "equal" : "not equal") << ".\n";
	} else if (test_case == 100) {
		std::cout << "Testing List<List<int>>::operator==\n";
		List<int> first_l;
		List<int> second_l;
		List<int> third_l;
		first_l.add(1010);
		first_l.add(1020);
		second_l.add(1030);
		third_l.add(1100);
		third_l.add(1200);
		third_l.add(2100);
		List<List<int>> l, l2;
		l.add(first_l);
		l.add(first_l);
		l.add(second_l);
		l.add(third_l);
		l2.add(first_l);
		l2.add(first_l);
		l2.add(second_l);
		l2.add(third_l);
		std::cout << "Both lists are " << (l == l2 ? "equal" : "not equal") << ".\n";
	} else if (test_case == 101) {
		std::cout << "Testing List<Course>::operator==\n";
		Course comp4111("Software Engineering in Practice", "COMP4111");
		Course comp4211("Machine Learning", "COMP4211");
		Course comp4211_2("Machine Learning", "COMP4211");
		List<Course> l, l2;
		l.add(comp4111);
		l.add(comp4211);
		l2.add(comp4111);
		l2.add(comp4211_2);
		std::cout << "Both lists are " << (l == l2 ? "equal" : "not equal") << ".\n";
	} else if (test_case == 102) {
		std::cout << "Testing List<int*>::map\n";
		int a = 4;
		int b = 9;
		int c = 0;
		int d = 0;
		List<int*> ptr_l;
		ptr_l.add(&a);
		ptr_l.add(&b);
		ptr_l.add(&c);
		ptr_l.add(&d);
		List<int> mapped = ptr_l.map<int>([](int* a){ return *a; });
		std::cout << "The elements after mapping are:\n";
		for (int i = 0; i < mapped.size(); i++) {
			std::cout << mapped[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 103) {
		std::cout << "Testing List<List<int>>::map\n";
		List<int> first_l;
		List<int> second_l;
		first_l.add(20);
		first_l.add(12);
		second_l.add(20);
		second_l.add(11);
		second_l.add(26);
		second_l.add(33);
		List<List<int>> l;
		l.add(first_l);
		l.add(second_l);
		List<List<double>> mapped = l.map<List<double>>([](List<int> x) { return x.map<double>([](int i) { return i * 3.14; });});
		std::cout << "The elements in each list after mapping are:\n";
		for (int i = 0; i < l.size(); i++) {
			List<int> to_print = l[i];
			std::cout << "The elements of list " << i + 1 << " are:\n";
			for (int j = 0; j < to_print.size(); j++) {
				std::cout << to_print[j] << " ";
			}
			std::cout << "\n";
		}
	} else if (test_case == 104) {
		std::cout << "Testing List<List<int>>::map\n";
		List<int> first_l;
		List<int> second_l;
		first_l.add(3);
		first_l.add(0);
		first_l.add(6);
		first_l.add(2);
		second_l.add(4);
		second_l.add(7);
		second_l.add(0);
		second_l.add(0);
		List<List<int>> l;
		l.add(first_l);
		l.add(second_l);
		List<int> mapped = l.map<int>([](List<int> x) {
			int max = 0;
			for (int i = 0; i < x.size(); i++) {
				if (x[i] > max) {
					max = x[i];
				}
			}
			return max;
		});
		std::cout << "The elements in the list after mapping are:\n";
		for (int i = 0; i < mapped.size(); i++) {
			std::cout << mapped[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 105) {
		std::cout << "Testing List<Course>::map\n";
		Course comp4222("Machine Learning with Structured Data", "COMP4222");
		Course comp4311("Principles of Database Design", "COMP4311");
		Course elec1010("Electronic and Information Technology", "ELEC1010");
		Course elec1100("Introduction to Electro-Robot Design", "ELEC1100");
		List<Course> l;
		l.add(comp4222);
		l.add(comp4311);
		l.add(elec1010);
		l.add(elec1100);
		List<std::string> mapped = l.map<std::string>([](Course c) { return c.get_code(); });
		std::cout << "The elements in the list after mapping are:\n";
		for (int i = 0; i < mapped.size(); i++) {
			std::cout << mapped[i] << " ";
		}
	} else if (test_case == 106) {
		std::cout << "Testing List<int*>::filter\n";
		int a = 31;
		int b = 16;
		int c = 48;
		int d = 91;
		List<int*> l;
		l.add(&a);
		l.add(&b);
		l.add(&c);
		l.add(&d);
		List<int*> filtered = l.filter([](int* a) { return (*a) % 2 == 1; });
		std::cout << "The dereferenced elements after filtering are:\n";
		for (int i = 0; i < filtered.size(); i++) {
			std::cout << *(filtered[i]) << " ";
		}
		std::cout << "\n";
	} else if (test_case == 107) {
		std::cout << "Testing List<List<int>>::filter\n";
		List<int> first_l, second_l, third_l;
		first_l.add('S');
		first_l.add('N');
		first_l.add('A');
		first_l.add('P');
		second_l.add('S');
		second_l.add('N');
		third_l.add('A');
		third_l.add('P');
		List<List<int>> l;
		l.add(first_l);
		l.add(second_l);
		l.add(third_l);
		List<List<int>> filtered = l.filter([](List<int> x) { return x.size() < 4; });
		std::cout << "The elements in each list after filtering are:\n";
		for (int i = 0; i < l.size(); i++) {
			List<int> to_print = l[i];
			std::cout << "The elements of list " << i + 1 << " are:\n";
			for (int j = 0; j < to_print.size(); j++) {
				std::cout << to_print[j] << " ";
			}
			std::cout << "\n";
		}
	} else if (test_case == 108) {
		std::cout << "Testing List<Course>::filter\n";
		Course comp4222("Machine Learning with Structured Data", "COMP4222");
		Course comp4311("Principles of Database Design", "COMP4311");
		Course elec1010("Electronic and Information Technology", "ELEC1010");
		Course elec1100("Introduction to Electro-Robot Design", "ELEC1100");
		List<Course> l;
		l.add(comp4222);
		l.add(comp4311);
		l.add(elec1010);
		l.add(elec1100);
		List<Course> filtered = l.filter([](Course c) { return c.get_code().substr(0, 4) == "COMP"; });
		std::cout << "The elements in the list after filtering are:\n";
		for (int i = 0; i < filtered.size(); i++) {
			std::cout << filtered[i].get_code() << "(" << filtered[i].get_name() << ") ";
		}
		std::cout << "\n";
	} else if (test_case == 109) {
		std::cout << "Testing List<int*>::reduce\n";
		int a = 1;
		int b = 1;
		int c = 3;
		int d = 5;
		List<int*> l;
		l.add(&a);
		l.add(&b);
		l.add(&c);
		l.add(&d);
		std::cout << "The result of the reduction is: " << l.reduce<int>(0, [](int l, int* r) { return l + (*r); });
	} else if (test_case == 110) {
		std::cout << "Testing List<List<int>>::reduce\n";
		List<int> first_l, second_l;
		second_l.add(1);
		second_l.add(3);
		second_l.add(5);
		List<List<int>> l;
		l.add(first_l);
		l.add(second_l);
		List<int> initial;
		List<int> result = l.reduce<List<int>>(initial, [](List<int> left, List<int> right) { 
			for (int i = 0; i < right.size(); i++) {
				left.add(right[i]);
			}		 
			return left; 
		});
		std::cout << "The elements in the list after reducing are:\n";
		for (int i = 0; i < result.size(); i++) {
			std::cout << result[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 111) {
		std::cout << "Testing List<Course>::reduce\n";
		Course comp4321("Search Engines for Web and Enterprise Data", "COMP4321");
		Course comp4411("Computer Graphics", "COMP4411");
		Course comp4421("Image Processing", "COMP4421");
		List<Course> l;
		l.add(comp4321);
		l.add(comp4411);
		l.add(comp4421);
		std::cout << "The value after reduction is: " << l.reduce<int>(0, [](int i, Course c) { return i + 1; });
	} else if (test_case == 112) {
		std::cout << "Testing List<List<int>>::flat_map\n";
		List<int> first_l, second_l, third_l;
		first_l.add(1);
		first_l.add(2);
		first_l.add(3);
		second_l.add(4);
		second_l.add(5);
		third_l.add(6);
		third_l.add(7);
		third_l.add(8);
		third_l.add(9);
		List<List<int>> l;
		l.add(first_l);
		l.add(second_l);
		l.add(third_l);
		List<int> flat_mapped = l.flat_map<int>([](List<int> l) { return l; });
		std::cout << "The value after flat-mapping is:\n";
		for (int i = 0; i < flat_mapped.size(); i++) {
			std::cout << flat_mapped[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 113) {
		std::cout << "Testing List<List<Course>>::flat_map\n";
		Course huma1010("Introduction to Language", "HUMA1010");
		Course huma1100("Music of the World", "HUMA1100");
		Course huma1102("Enjoyment of Classical Music", "HUMA1102");
		Course comp4431("Multimedia Computing", "COMP4431");
		Course comp4441("Music Video Creation", "COMP4441");
		List<Course> first_l, second_l;
		first_l.add(huma1010);
		first_l.add(huma1100);
		first_l.add(huma1102);
		second_l.add(comp4431);
		second_l.add(comp4441);
		List<List<Course>> l;
		l.add(first_l);
		l.add(second_l);
		List<std::string> flat_mapped = l.flat_map<std::string>([](List<Course> l) { return l.map<std::string>([](Course c) { return c.get_name(); });});
		std::cout << "The value after flat-mapping is:\n";
		for (int i = 0; i < flat_mapped.size(); i++) {
			std::cout << flat_mapped[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 114) {
		std::cout << "Testing List<int*>::sort\n";
		int a = -1;
		int b = 1;
		int c = -3;
		int d = 5;
		List<int*> l;
		l.add(&a);
		l.add(&b);
		l.add(&c);
		l.add(&d);
		List<int*> sorted = l.sort(sort_pointer);
		std::cout << "The values pointed to by the pointers (sorted by descending order) are:\n";
		for (int i = 0; i < sorted.size(); i++) {
			std::cout << *sorted[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 115) {
		std::cout << "Testing List<Course>::sort\n";
		Course huma2103("Introduction to Music Composition", "HUMA2103");
		Course huma2104("Music Theory I: Introduction to Tonal Music", "HUMA2104");
		Course huma2107("Introduction to Electronic Music Composition", "HUMA2107");
		Course comp4451("Game Programming", "COMP4451");
		Course comp4461("Human-Computer Interaction", "COMP4461");
		List<Course> l;
		l.add(huma2103);
		l.add(comp4461);
		l.add(huma2107);
		l.add(comp4451);
		l.add(huma2103);
		List<Course> sorted = l.sort(sort_course);
		std::cout << "The elements in the list after sorting are:\n";
		for (int i = 0; i < sorted.size(); i++) {
			std::cout << sorted[i].get_code() << "(" << sorted[i].get_name() << ") ";
		}
		std::cout << "\n";
	} else if (test_case == 116) {
		std::cout << "Testing List<int*>::List<int*>(const List<int*>&)\n";
		List<int*> l;
		List<int*> l2(l);
		std::cout << "After copying, the second list has a size of: " << l2.size() << ".\n";
	} else if (test_case == 117) {
		std::cout << "Testing List<List<int>>::List<List<int>>(const List<List<int>>&)\n";
		List<int> first_l, second_l;
		first_l.add(-1);
		first_l.add(1);
		second_l.add(3511);
		second_l.add(3711);
		List<List<int>> l;
		l.add(first_l);
		l.add(second_l);
		List<List<int>> l2(l);
		std::cout << "The elements in each list after copying are:\n";
		for (int i = 0; i < l.size(); i++) {
			List<int> to_print = l[i];
			std::cout << "The elements of list " << i + 1 << " are:\n";
			for (int j = 0; j < to_print.size(); j++) {
				std::cout << to_print[j] << " ";
			}
			std::cout << "\n";
		}
	} else if (test_case == 118) {
		std::cout << "Testing List<List<int>>::operator=\n";
		List<int> first_l, second_l;
		first_l.add(1718);
		first_l.add(2526);
		second_l.add(2728);
		second_l.add(3132);
		List<List<int>> l;
		l.add(first_l);
		l.add(second_l);
		l = l;
		std::cout << "The elements in each list after self-assigning are:\n";
		for (int i = 0; i < l.size(); i++) {
			List<int> to_print = l[i];
			std::cout << "The elements of list " << i + 1 << " are:\n";
			for (int j = 0; j < to_print.size(); j++) {
				std::cout << to_print[j] << " ";
			}
			std::cout << "\n";
		}
	} else if (test_case == 119) {
		std::cout << "Testing List<Course>::operator=\n";
		Course comp4471("Deep Learning in Computer Vision", "COMP4471");
		Course comp4511("System Programming in Linux", "COMP4511");
		Course comp4521("Mobile Application Development", "COMP4521");
		List<Course> l, l2;
		l.add(comp4471);
		l2.add(comp4511);
		l2.add(comp4521);
		l = l2;
		std::cout << "The  elements in the list after assignment are:\n";
		for (int i = 0; i < l.size(); i++) {
			std::cout << l[i].get_code() << "(" << l[i].get_name() << ") ";
		}
		std::cout << "\n";
	} else {
		std::cout << "Impossible: Test case for lists out of range?\n";
	}
}

void test_map_hidden(int test_case) {
	if (test_case == 120) {
		std::cout << "Testing Map<std::string, List<int>> constructor / destructor\n";
		Map<std::string, List<int>> m;
	} else if (test_case == 121) {
		std::cout << "Testing Map<int, Map<std::string, int>> constructor / destructor\n";
		Map<int, Map<std::string, int>> m;
	} else if (test_case == 122) {
		std::cout << "Testing Map<List<std::string>, List<int>>::Map<List<std::string>, List<int>>(const List<std::pair<List<std::string>, List<int>>>&)\n";
		List<std::string> key_one = list_of<std::string>({"Compulsory Part", "Extended Module 1", "Extended Module 2"});
		List<std::string> key_two = list_of<std::string>({"Database", "Web Application Development", "Algorithms and Program Development"});
		List<int> val_one = list_of<int>({3, 5, 5});
		List<int> val_two = list_of<int>({2, 0, 3});
		List<std::pair<List<std::string>, List<int>>> l = list_of<>({std::pair<List<std::string>, List<int>>(key_one, val_one), std::pair<List<std::string>, List<int>>(key_two, val_two)});
		Map<List<std::string>, List<int>> m(l);
		std::cout << "The values of the map are:\n";
		List<std::pair<List<std::string>, List<int>>> ps = m.as_pairs().sort(sort_pairs);
		for (int i = 0; i < ps.size(); i++) {
			std::pair<List<std::string>, List<int>> p = ps[i];
			for (int j = 0; j < p.first.size(); j++) {
				std::cout << p.first[j] << " ";
			}
			std::cout << ", ";
			for (int j = 0; j < p.second.size(); j++) {
				std::cout << p.second[j] << " ";
			}
			std::cout << "\n";
		}
	} else if (test_case == 123) {
		std::cout << "Testing Map<int, Map<std::string, int>>::Map<int, Map<std::string, int>>(const List<std::pair<int, Map<std::string, int>>>&)\n";
		List<std::pair<int, Map<std::string, int>>> l;
		Map<int, Map<std::string, int>> m(l);
		std::cout << "The values of the map are:\n";
		List<std::pair<int, Map<std::string, int>>> ps = m.as_pairs().sort(sort_pairs);
		for (int i = 0; i < ps.size(); i++) {
			std::pair<int, Map<std::string, int>> p = ps[i];
			std::cout << p.first;
			std::cout << ", ";
			Map<std::string, int> inner_m = p.second;
			List<std::pair<std::string, int>> inner_l = inner_m.as_pairs().sort(sort_pairs);
			for (int j = 0; j < inner_l.size(); j++) {
				std::cout << inner_l[j].first << ", " << inner_l[j].second << "\n";
			}
			std::cout << "\n";
		}
	} else if (test_case == 124) {
		std::cout << "Testing Map<List<std::string>, List<int>>::Map<List<std::string>, List<int>>(const Map<List<std::string>, List<int>>&)\n";
		List<std::pair<List<std::string>, List<int>>> l = list_of<>({
			std::pair<List<std::string>, List<int>>(list_of<std::string>({"Design and Implementation", "Testing and Evaluation"}), list_of<int>({25, 15})),
			std::pair<List<std::string>, List<int>>(list_of<std::string>({"Introduction", "Literature Review"}), list_of<>({100, 250}))
		});
		Map<List<std::string>, List<int>> m(l);
		Map<List<std::string>, List<int>> m2(m);
		std::cout << "The values of the map are:\n";
		List<std::pair<List<std::string>, List<int>>> ps = m2.as_pairs().sort(sort_pairs);
		for (int i = 0; i < ps.size(); i++) {
			std::pair<List<std::string>, List<int>> p = ps[i];
			for (int j = 0; j < p.first.size(); j++) {
				std::cout << p.first[j] << " ";
			}
			std::cout << ", ";
			for (int j = 0; j < p.second.size(); j++) {
				std::cout << p.second[j] << " ";
			}
			std::cout << "\n";
		}
	} else if (test_case == 125) {
		std::cout << "Testing Map<int, Map<std::string, int>>::Map<int, Map<std::string, int>>(const Map<int, Map<std::string>>&)\n";
		Map<std::string, int> y1_m(list_of<>({
				std::pair<std::string, int>("MATH1013", 3),
				std::pair<std::string, int>("HMAW1905B", 1)
		}));
		Map<std::string, int> y2_m(list_of<>({
			std::pair<std::string, int>("COMP2012H", 5),
			std::pair<std::string, int>("COMP2711", 4)
		}));
		Map<int, Map<std::string, int>> m(list_of<>({
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m)
		}));
		Map<int, Map<std::string, int>> m2(m);
		std::cout << "The values of the map are:\n";
		List<std::pair<int, Map<std::string, int>>> ps = m2.as_pairs().sort(sort_pairs);
		for (int i = 0; i < ps.size(); i++) {
			std::pair<int, Map<std::string, int>> p = ps[i];
			std::cout << p.first;
			std::cout << ", ";
			Map<std::string, int> inner_m = p.second;
			List<std::pair<std::string, int>> inner_l = inner_m.as_pairs().sort(sort_pairs);
			for (int j = 0; j < inner_l.size(); j++) {
				std::cout << inner_l[j].first << ", " << inner_l[j].second << "\n";
			}
			std::cout << "\n";
		}
	} else if (test_case == 126) {
		std::cout << "Testing Map<int, Map<std::string, int>>::operator=\n";
		Map<std::string, int> y1_m(list_of<>({
				std::pair<std::string, int>("MATH1013", 3),
				std::pair<std::string, int>("HMAW1905B", 1)
		}));
		Map<std::string, int> y2_m(list_of<>({
			std::pair<std::string, int>("COMP2012H", 5),
			std::pair<std::string, int>("COMP2711", 4)
		}));
		Map<std::string, int> y3_m(list_of<>({
			std::pair<std::string, int>("COMP3111H", 4),
			std::pair<std::string, int>("COMP3511", 3)
		}));
		Map<int, Map<std::string, int>> m(list_of<>({
			std::pair<int, Map<std::string, int>>(3, y3_m)
		}));
		Map<int, Map<std::string, int>> m2(list_of<>({
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m)
		}));
		m2 = m;
		std::cout << "The values of the map are:\n";
		List<std::pair<int, Map<std::string, int>>> ps = m2.as_pairs().sort(sort_pairs);
		for (int i = 0; i < ps.size(); i++) {
			std::pair<int, Map<std::string, int>> p = ps[i];
			std::cout << p.first;
			std::cout << ", (";
			Map<std::string, int> inner_m = p.second;
			List<std::pair<std::string, int>> inner_l = inner_m.as_pairs().sort(sort_pairs);
			for (int j = 0; j < inner_l.size(); j++) {
				std::cout << inner_l[j].first << ", " << inner_l[j].second << "; ";
			}
			std::cout << ")\n";
		}
	} else if (test_case == 127) {
		std::cout << "Testing Map<int, Map<std::string, int>>::has_key\n";
		Map<std::string, int> y1_m(list_of<>({
				std::pair<std::string, int>("MATH1013", 3),
				std::pair<std::string, int>("HMAW1905B", 1)
		}));
		Map<std::string, int> y2_m(list_of<>({
			std::pair<std::string, int>("COMP2012H", 5),
			std::pair<std::string, int>("COMP2711", 4)
		}));
		Map<int, Map<std::string, int>> m(list_of<>({
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m)
		}));
		std::cout << "The key 2 " << (m.has_key(2) ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 128) {
		std::cout << "Testing Map<int, Map<std::string, int>>::has_key\n";
		Map<std::string, int> y1_m(list_of<>({
				std::pair<std::string, int>("MATH1013", 3),
				std::pair<std::string, int>("HMAW1905B", 1)
		}));
		Map<std::string, int> y2_m(list_of<>({
			std::pair<std::string, int>("COMP2012H", 5),
			std::pair<std::string, int>("COMP2711", 4)
		}));
		Map<int, Map<std::string, int>> m(list_of<>({
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m)
		}));
		std::cout << "The key 42 " << (m.has_key(42) ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 129) {
		std::cout << "Testing Map<List<int>, List<std::string>>::has_key\n";
		Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		List<int> l = list_of<int>({0x6DAB1EEB});
		std::cout << "The key {0x6DAB1EEB} " << (m.has_key(l) ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 130) {
		std::cout << "Testing Map<List<int>, List<std::string>>::has_key\n";
		Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		List<int> l = list_of<int>({0x85EC, 0x48D00B});
		std::cout << "The key {0x85EC, 0x48D00B} " << (m.has_key(l) ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 131) {
		std::cout << "Testing Map<int, Map<std::string, int>>::has_value\n";
		Map<std::string, int> y1_m(list_of<>({
				std::pair<std::string, int>("MATH1013", 3),
				std::pair<std::string, int>("HMAW1905B", 1)
		}));
		Map<std::string, int> y2_m(list_of<>({
			std::pair<std::string, int>("COMP2012H", 5),
			std::pair<std::string, int>("COMP2711", 4)
		}));
		Map<int, Map<std::string, int>> m(list_of<>({
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m)
		}));
		Map<std::string, int> y2_m_copy(y2_m);
		std::cout << "The value {COMP2012H: 5, COMP2711: 4} " << (m.has_value(y2_m) ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 132) {
		std::cout << "Testing Map<int, Map<std::string, int>>::has_value\n";
		Map<std::string, int> y1_m(list_of<>({
				std::pair<std::string, int>("MATH1013", 3),
				std::pair<std::string, int>("HMAW1905B", 1)
		}));
		Map<std::string, int> y2_m(list_of<>({
			std::pair<std::string, int>("COMP2012H", 5),
			std::pair<std::string, int>("COMP2711", 4)
		}));
		Map<std::string, int> y2_non_h_m(list_of<>({
			std::pair<std::string, int>("COMP2011", 4),
			std::pair<std::string, int>("COMP2012", 4)
		}));
		Map<int, Map<std::string, int>> m(list_of<>({
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m)
		}));
		std::cout << "The value {COMP2011: 4, COMP2012: 4} " << (m.has_value(y2_non_h_m) ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 133) {
		std::cout << "Testing Map<List<int>, List<std::string>>::has_value\n";
		Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		List<std::string> v = list_of<std::string>({"hex", "SNAP"});
		std::cout << "The value {hex, SNAP} " << (m.has_value(v) ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 134) {
		std::cout << "Testing Map<List<int>, List<std::string>>::has_value\n";
		Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		List<std::string> v = list_of<std::string>({"base65"});
		std::cout << "The value {base65} " << (m.has_value(v) ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 135) {
		std::cout << "Testing Map<List<int>, List<std::string>>::size\n";
		Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		std::cout << "The size of the map is: " << m.size() << ".\n";
	} else if (test_case == 136) {
		std::cout << "Testing Map<int, Map<std::string, int>>::size\n";
		Map<std::string, int> y1_m(list_of<>({
				std::pair<std::string, int>("MATH1013", 3),
				std::pair<std::string, int>("HMAW1905B", 1)
		}));
		Map<std::string, int> y2_m(list_of<>({
			std::pair<std::string, int>("COMP2012H", 5),
			std::pair<std::string, int>("COMP2711", 4)
		}));
		Map<std::string, int> y3_m(list_of<>({
			std::pair<std::string, int>("COMP3111H", 4),
			std::pair<std::string, int>("COMP3511", 3)
		}));
		Map<int, Map<std::string, int>> m(list_of<>({
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m),
			std::pair<int, Map<std::string, int>>(3, y3_m)
		}));
		std::cout << "The size of the map is: " << m.size() << ".\n";
	} else if (test_case == 137) {
		std::cout << "Testing Map<int, Map<std::string, int>>::get\n";
		Map<std::string, int> y1_m(list_of<>({
				std::pair<std::string, int>("MATH1013", 3),
				std::pair<std::string, int>("HMAW1905B", 1)
		}));
		Map<std::string, int> y2_m(list_of<>({
			std::pair<std::string, int>("COMP2012H", 5),
			std::pair<std::string, int>("COMP2711", 4)
		}));
		Map<std::string, int> y3_m(list_of<>({
			std::pair<std::string, int>("COMP3111H", 4),
			std::pair<std::string, int>("COMP3511", 3)
		}));
		Map<int, Map<std::string, int>> m(list_of<>({
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m),
			std::pair<int, Map<std::string, int>>(3, y3_m)
		}));
		try {
			Map<std::string, int> strs = m.get(2);
			List<std::pair<std::string, int>> pairs = strs.as_pairs().sort(sort_pairs);
			std::cout << "The values associated with the key 2 are:\n";
			for (int i = 0; i < pairs.size(); i++) {
				std::cout << pairs[i].first << ", " << pairs[i].second << "\n";
			}
		} catch(std::out_of_range& ref) {
			std::cout << "Failed to get value for key 2.\n";
		}
	} else if (test_case == 138) {
		std::cout << "Testing Map<int, Map<std::string, int>>::get\n";
		Map<std::string, int> y1_m(list_of<>({
				std::pair<std::string, int>("MATH1013", 3),
				std::pair<std::string, int>("HMAW1905B", 1)
		}));
		Map<std::string, int> y2_m(list_of<>({
			std::pair<std::string, int>("COMP2012H", 5),
			std::pair<std::string, int>("COMP2711", 4)
		}));
		Map<std::string, int> y3_m(list_of<>({
			std::pair<std::string, int>("COMP3111H", 4),
			std::pair<std::string, int>("COMP3511", 3)
		}));
		Map<int, Map<std::string, int>> m(list_of<>({
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m),
			std::pair<int, Map<std::string, int>>(3, y3_m)
		}));
		try {
			m.get(2) = y3_m;
			Map<std::string, int> strs = m.get(2);
			List<std::pair<std::string, int>> pairs = strs.as_pairs().sort(sort_pairs);
			std::cout << "The values associated with the key 2 are:\n";
			for (int i = 0; i < pairs.size(); i++) {
				std::cout << pairs[i].first << ", " << pairs[i].second << "\n";
			}
		} catch(std::out_of_range& ref) {
			std::cout << "Failed to get value for key 2.\n";
		}
	} else if (test_case == 139) {
		std::cout << "Testing Map<List<int>, List<std::string>>::get\n";
		Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		try {
			List<std::string> strs = m.get(list_of<>({0x6DAB1EEB}));
			std::cout << "The values associated with the key {0x6DAB1EEB} are:\n";
			for (int i = 0; i < strs.size(); i++) {
				std::cout << strs[i] << " ";
			}
			std::cout << "\n";
		} catch(std::out_of_range& ref) {
			std::cout << "Failed to get value for key {0x6DAB1EEB}.\n";
		}
	} else if (test_case == 140) {
		std::cout << "Testing Map<List<int>, List<std::string>>::get\n";
		const Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		try {
			List<std::string> strs = m.get(list_of<>({0x85EC, 0x48D00F}));
			std::cout << "The values associated with the key {0x85EC, 0x48D00F} are:\n";
			for (int i = 0; i < strs.size(); i++) {
				std::cout << strs[i] << " ";
			}
			std::cout << "\n";
		} catch(std::out_of_range& ref) {
			std::cout << "Failed to get value for key {0x85EC, 0x48D00F}.\n";
		}
	} else if (test_case == 141) {
		std::cout << "Testing Map<List<int>, List<std::string>>::put\n";
		Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		m.put(list_of<>({0x05EAE0, 0x5629DE}), list_of<std::string>({"Berg", "Vine"}));
		std::cout << "The values associated with the key {0x05AE0, 0x5629DE} are:\n";
		List<std::string> strs = m.get(list_of<>({0x05EAE0, 0x5629DE}));
		for (int i = 0; i < strs.size(); i++) {
			std::cout << strs[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 142) {
		std::cout << "Testing Map<List<int>, List<std::string>>::put\n";
		Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		m.put(list_of<>({0x6DAB1EEB}), list_of<std::string>({"unbased64"}));
		std::cout << "The values associated with the key {0x6DAB1EEB} are:\n";
		List<std::string> strs = m.get(list_of<>({0x6DAB1EEB}));
		for (int i = 0; i < strs.size(); i++) {
			std::cout << strs[i] << " ";
		}
		std::cout << "\n";
	} else if (test_case == 143) {
		std::cout << "Testing Map<int, Map<std::string, int>>::put\n";
		Map<std::string, int> y1_m(list_of<>({
				std::pair<std::string, int>("MATH1013", 3),
				std::pair<std::string, int>("HMAW1905B", 1)
		}));
		Map<std::string, int> y2_m(list_of<>({
			std::pair<std::string, int>("COMP2012H", 5),
			std::pair<std::string, int>("COMP2711", 4)
		}));
		Map<std::string, int> y3_m(list_of<>({
			std::pair<std::string, int>("COMP3111H", 4),
			std::pair<std::string, int>("COMP3511", 3)
		}));
		Map<int, Map<std::string, int>> m(list_of<>({
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m)
		}));
		m.put(3, y3_m);
		Map<std::string, int> strs = m.get(3);
		List<std::pair<std::string, int>> pairs = strs.as_pairs().sort(sort_pairs);
		std::cout << "The values associated with the key 3 are:\n";
		for (int i = 0; i < pairs.size(); i++) {
			std::cout << pairs[i].first << ", " << pairs[i].second << "\n";
		}
	} else if (test_case == 144) {
		std::cout << "Testing Map<List<int>, List<std::string>>::delete_key\n";
		Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		m.delete_key(list_of<int>({0x6DAB1EEB}));
		std::cout << "After deleting the key {0x6DAB1EEB}, the key " << (m.has_key(list_of<>({0x6DAB1EEB})) ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 145) {
		std::cout << "Testing Map<int, Map<std::string, int>>::delete_key\n";
		Map<std::string, int> y1_m(list_of<>({
				std::pair<std::string, int>("MATH1013", 3),
				std::pair<std::string, int>("HMAW1905B", 1)
		}));
		Map<std::string, int> y2_m(list_of<>({
			std::pair<std::string, int>("COMP2012H", 5),
			std::pair<std::string, int>("COMP2711", 4)
		}));
		Map<std::string, int> y3_m(list_of<>({
			std::pair<std::string, int>("COMP3111H", 4),
			std::pair<std::string, int>("COMP3511", 3)
		}));
		Map<int, Map<std::string, int>> m(list_of<>({
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m),
			std::pair<int, Map<std::string, int>>(3, y3_m)
		}));
		m.delete_key(0);
		std::cout << "After deleting the key 0, the key " << (m.has_key(0) ? "exists" : "does not exist") << " in the map.\n";
	} else if (test_case == 146) {
		std::cout << "Testing Map<List<int>, List<std::string>>::as_pairs\n";
		Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		List<std::pair<List<int>, List<std::string>>> ps = m.as_pairs().sort(sort_pairs);
		for (int i = 0; i < ps.size(); i++) {
			std::pair<List<int>, List<std::string>> p = ps[i];
			for (int j = 0; j < p.first.size(); j++) {
				std::cout << p.first[j] << " ";
			}
			std::cout << ", ";
			for (int j = 0; j < p.second.size(); j++) {
				std::cout << p.second[j] << " ";
			}
			std::cout << "\n";
		}
	} else if (test_case == 147) {
		std::cout << "Testing Map<int, Map<std::string, int>>::as_pairs\n";
		Map<std::string, int> y1_m(list_of<>({
				std::pair<std::string, int>("MATH1013", 3),
				std::pair<std::string, int>("HMAW1905B", 1)
		}));
		Map<std::string, int> y2_m(list_of<>({
			std::pair<std::string, int>("COMP2012H", 5),
			std::pair<std::string, int>("COMP2711", 4)
		}));
		Map<std::string, int> y3_m(list_of<>({
			std::pair<std::string, int>("COMP3111H", 4),
			std::pair<std::string, int>("COMP3511", 3)
		}));
		Map<int, Map<std::string, int>> m(list_of<>({
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m),
			std::pair<int, Map<std::string, int>>(3, y3_m)
		}));
		std::cout << "The values of the map are:\n";
		List<std::pair<int, Map<std::string, int>>> ps = m.as_pairs().sort(sort_pairs);
		for (int i = 0; i < ps.size(); i++) {
			std::pair<int, Map<std::string, int>> p = ps[i];
			std::cout << p.first;
			std::cout << ", (";
			Map<std::string, int> inner_m = p.second;
			List<std::pair<std::string, int>> inner_l = inner_m.as_pairs().sort(sort_pairs);
			for (int j = 0; j < inner_l.size(); j++) {
				std::cout << inner_l[j].first << ", " << inner_l[j].second << "; ";
			}
			std::cout << ")\n";
		}
	} else if (test_case == 148) {
		std::cout << "Testing Map<List<int>, List<std::string>>::merge\n";
		Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		Map<List<int>, List<std::string>> m2(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<>({0x05EAE0, 0x5629DE}), list_of<std::string>({"Berg", "Vine"}))	
		}));
		Map<List<int>, List<std::string>> merged = m.merge(m2, [](List<std::string> l, List<std::string> r){ throw std::out_of_range("Should not have key conflict"); return l; });
		std::cout << "The values of the map are:\n";
		List<std::pair<List<int>, List<std::string>>> ps = merged.as_pairs().sort(sort_pairs);
		for (int i = 0; i < ps.size(); i++) {
			std::pair<List<int>, List<std::string>> p = ps[i];
			for (int j = 0; j < p.first.size(); j++) {
				std::cout << p.first[j] << " ";
			}
			std::cout << ", ";
			for (int j = 0; j < p.second.size(); j++) {
				std::cout << p.second[j] << " ";
			}
			std::cout << "\n";
		}
	} else if (test_case == 149) {
		std::cout << "Testing Map<List<int>, List<std::string>>::merge\n";
		Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		Map<List<int>, List<std::string>> m2(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<>({0x05EAE0, 0x5629DE}), list_of<std::string>({"Berg", "Vine"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		Map<List<int>, List<std::string>> merged = m.merge(m2, [](List<std::string> l, List<std::string> r){
			for (int i = 0; i < r.size(); i++) {
				l.add(r[i]);
			}	
			return l; 
		});
		std::cout << "The values of the map are:\n";
		List<std::pair<List<int>, List<std::string>>> ps = merged.as_pairs().sort(sort_pairs);
		for (int i = 0; i < ps.size(); i++) {
			std::pair<List<int>, List<std::string>> p = ps[i];
			for (int j = 0; j < p.first.size(); j++) {
				std::cout << p.first[j] << " ";
			}
			std::cout << ", ";
			for (int j = 0; j < p.second.size(); j++) {
				std::cout << p.second[j] << " ";
			}
			std::cout << "\n";
		}
	} else if (test_case == 150) {
		std::cout << "Testing Map<List<int>, List<std::string>>::merge\n";
		Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		Map<List<int>, List<std::string>> m2(m);
		Map<List<int>, List<std::string>> merged = m.merge(m2, [](List<std::string> l, List<std::string> r){
			for (int i = 0; i < r.size(); i++) {
				l.add(r[i]);
			}	
			return l; 
		});
		std::cout << "The values of the map are:\n";
		List<std::pair<List<int>, List<std::string>>> ps = merged.as_pairs().sort(sort_pairs);
		for (int i = 0; i < ps.size(); i++) {
			std::pair<List<int>, List<std::string>> p = ps[i];
			for (int j = 0; j < p.first.size(); j++) {
				std::cout << p.first[j] << " ";
			}
			std::cout << ", ";
			for (int j = 0; j < p.second.size(); j++) {
				std::cout << p.second[j] << " ";
			}
			std::cout << "\n";
		}
	} else if (test_case == 151) {
		std::cout << "Testing Map<int, Map<std::string, int>>::merge\n";
		Map<std::string, int> y1_m(list_of<>({
				std::pair<std::string, int>("MATH1013", 3),
				std::pair<std::string, int>("HMAW1905B", 1)
		}));
		Map<std::string, int> y2_m(list_of<>({
			std::pair<std::string, int>("COMP2012H", 5),
			std::pair<std::string, int>("COMP2711", 4)
		}));
		Map<std::string, int> y3_m(list_of<>({
			std::pair<std::string, int>("COMP3111H", 4),
			std::pair<std::string, int>("COMP3511", 3)
		}));
		Map<int, Map<std::string, int>> m(list_of<>({
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m),
			std::pair<int, Map<std::string, int>>(3, y3_m)
		}));
		Map<int, Map<std::string, int>> m2(m);
		Map<int, Map<std::string, int>> merged = m.merge(m2, [](Map<std::string, int> l, Map<std::string, int> r) {
			return l.merge(r, [](int l, int r) { return l + r; });
		});
		std::cout << "The values of the map are:\n";
		List<std::pair<int, Map<std::string, int>>> ps = m.as_pairs().sort(sort_pairs);
		for (int i = 0; i < ps.size(); i++) {
			std::pair<int, Map<std::string, int>> p = ps[i];
			std::cout << p.first;
			std::cout << ", (";
			Map<std::string, int> inner_m = p.second;
			List<std::pair<std::string, int>> inner_l = inner_m.as_pairs().sort(sort_pairs);
			for (int j = 0; j < inner_l.size(); j++) {
				std::cout << inner_l[j].first << ", " << inner_l[j].second << "; ";
			}
			std::cout << ")\n";
		}
	} else if (test_case == 152) {
		std::cout << "Testing Map<List<int>, List<std::string>>::operator==\n";
		Map<List<int>, List<std::string>> m(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x85EC, 0x48D00F}), list_of<std::string>({"hex", "SNAP"})),
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"}))
		}));
		Map<List<int>, List<std::string>> m2(list_of<>({
			std::pair<List<int>, List<std::string>>(list_of<int>({0x6DAB1EEB}), list_of<std::string>({"base64"})),
			std::pair<List<int>, List<std::string>>(list_of<>({0x05EAE0, 0x5629DE}), list_of<std::string>({"Burg", "Fine"})),
		}));
		std::cout << "The two maps are " << (m == m2 ? "equal" : "not equal") << ".\n";
	} else if (test_case == 153) {
		std::cout << "Testing Map<int, Map<std::string, int>>::operator==\n";
		Map<std::string, int> y1_m(list_of<>({
				std::pair<std::string, int>("MATH1013", 3),
				std::pair<std::string, int>("HMAW1905B", 1)
		}));
		Map<std::string, int> y2_m(list_of<>({
			std::pair<std::string, int>("COMP2012H", 5),
			std::pair<std::string, int>("COMP2711", 4)
		}));
		Map<std::string, int> y3_m(list_of<>({
			std::pair<std::string, int>("COMP3111H", 4),
			std::pair<std::string, int>("COMP3511", 3)
		}));
		Map<int, Map<std::string, int>> m(list_of<>({
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m),
			std::pair<int, Map<std::string, int>>(3, y3_m)
		}));
		Map<int, Map<std::string, int>> m2(list_of<>({
			std::pair<int, Map<std::string, int>>(3, y3_m),
			std::pair<int, Map<std::string, int>>(1, y1_m),
			std::pair<int, Map<std::string, int>>(2, y2_m)
		}));
		std::cout << "The two maps are " << (m == m2 ? "equal" : "not equal") << ".\n";
	} else {
		std::cout << "Impossible: No such test case for Map?\n";
	}
} 

void test_document_hidden(int test_case) {
	if (test_case == 154) {
		std::cout << "Testing SearchVector::SearchVector\n";
		Map<std::string, int> weights(list_of<>({
			std::pair<std::string, int>("search", 2),
			std::pair<std::string, int>("vector", 5)
		}));
		SearchVector vec(weights);
		const Map<std::string, int>& ref = vec.get_weights();
		List<std::pair<std::string, int>> pairs = ref.as_pairs().sort(sort_pairs);
		std::cout << "The weights of the search vector are:\n";
		for (int i = 0; i < pairs.size(); i++) {
			std::cout << pairs[i].first << ", " << pairs[i].second << "\n";
		}
	} else if (test_case == 155) {
		std::cout << "Testing SearchVector::cosine_similarity\n";
		Map<std::string, int> weights(list_of<>({
			std::pair<std::string, int>("search", 2),
			std::pair<std::string, int>("vector", 5)
		}));
		Map<std::string, int> weights_two(list_of<>({
			std::pair<std::string, int>("search", 5),
			std::pair<std::string, int>("vector", 2)
		}));
		SearchVector vec(weights);
		SearchVector vec2(weights_two);
		std::cout << "The cosine similarity of the two vectors are " << vec.cosine_similarity(vec2) << ".\n";
	} else if (test_case == 156) {
		std::cout << "Testing SearchVector::cosine_similarity\n";
		Map<std::string, int> weights_one(list_of<>({
			std::pair<std::string, int>("search", 2),
			std::pair<std::string, int>("vector", 5)
		}));
		Map<std::string, int> weights_two(list_of<>({
			std::pair<std::string, int>("search", 3),
			std::pair<std::string, int>("engine", 6),
			std::pair<std::string, int>("enterprise", 8),
			std::pair<std::string, int>("data", 1)
		}));
		SearchVector vec_one(weights_one);
		SearchVector vec_two(weights_two);
		std::cout << "The cosine similarity of the two vectors are " << vec_one.cosine_similarity(vec_two) << ".\n";
	} else if (test_case == 157) {
		std::cout << "Testing SearchVector::cosine_similarity\n";
		Map<std::string, int> weights_one(list_of<>({
			std::pair<std::string, int>("search", 2),
			std::pair<std::string, int>("vector", 5)
		}));
		Map<std::string, int> weights_two(list_of<>({
			std::pair<std::string, int>("engine", 6),
			std::pair<std::string, int>("enterprise", 8),
			std::pair<std::string, int>("data", 1)
		}));
		SearchVector vec_one(weights_one);
		SearchVector vec_two(weights_two);
		std::cout << "The cosine similarity of the two vectors are " << vec_one.cosine_similarity(vec_two) << ".\n";
	} else if (test_case == 158) {
		std::cout << "Testing SearchVector::operator*\n";
		Map<std::string, int> weights_one(list_of<>({
			std::pair<std::string, int>("search", 2),
			std::pair<std::string, int>("vector", 5)
		}));
		SearchVector vec(weights_one);
		vec = vec * 2;
		const Map<std::string, int>& ref = vec.get_weights();
		List<std::pair<std::string, int>> pairs = ref.as_pairs().sort(sort_pairs);
		std::cout << "The weights of the search vector are:\n";
		for (int i = 0; i < pairs.size(); i++) {
			std::cout << pairs[i].first << ", " << pairs[i].second << "\n";
		}
	} else if (test_case == 159) {
		std::cout << "Testing SearchVector::operator*\n";
		Map<std::string, int> weights_one(list_of<>({
			std::pair<std::string, int>("search", 2),
			std::pair<std::string, int>("vector", 5)
		}));
		SearchVector vec(weights_one);
		vec = vec * -2;
		const Map<std::string, int>& ref = vec.get_weights();
		List<std::pair<std::string, int>> pairs = ref.as_pairs().sort(sort_pairs);
		std::cout << "The weights of the search vector are:\n";
		for (int i = 0; i < pairs.size(); i++) {
			std::cout << pairs[i].first << ", " << pairs[i].second << "\n";
		}
	} else if (test_case == 160) {
		std::cout << "Testing Document::Document\n";
		Map<std::string, int> title_freq(list_of<>({
			std::pair<std::string, int>("Testing", 1),
			std::pair<std::string, int>("Document", 1),
			std::pair<std::string, int>("Constructor", 1)
		}));
		Map<std::string, int> body_freq(list_of<>({
			std::pair<std::string, int>("Test", 2)
		}));
		Document doc(0, "Testing Document Constructor", title_freq, body_freq);
	} else if (test_case == 161) {
		std::cout << "Testing Document::operator<<\n";
		Map<std::string, int> title_freq(list_of<>({
			std::pair<std::string, int>("Testing", 1),
			std::pair<std::string, int>("Document", 1),
			std::pair<std::string, int>("Constructor", 1)
		}));
		Map<std::string, int> body_freq(list_of<>({
			std::pair<std::string, int>("Test", 2)
		}));
		Document doc(0, "Testing Document Constructor", title_freq, body_freq);
		std::cout << doc << "\n";
	} else if (test_case == 162) {
		std::cout << "Testing Document::to_title_vector\n";
		Map<std::string, int> title_freq(list_of<>({
			std::pair<std::string, int>("Testing", 1),
			std::pair<std::string, int>("Document", 1),
			std::pair<std::string, int>("Constructor", 1)
		}));
		Map<std::string, int> body_freq(list_of<>({
			std::pair<std::string, int>("Test", 2),
			std::pair<std::string, int>("Testing", 3),
			std::pair<std::string, int>("Tested", 5)
		}));
		Document doc(0, "Testing Document Constructor", title_freq, body_freq);
		SearchVector vec = doc.to_title_vector(list_of<std::string>({}));
		const Map<std::string, int>& ref = vec.get_weights();
		List<std::pair<std::string, int>> pairs = ref.as_pairs().sort(sort_pairs);
		std::cout << "The weights of the search vector are:\n";
		for (int i = 0; i < pairs.size(); i++) {
			std::cout << pairs[i].first << ", " << pairs[i].second << "\n";
		}
	} else if (test_case == 163) {
		std::cout << "Testing Document::to_title_vector\n";
		Map<std::string, int> title_freq(list_of<>({
			std::pair<std::string, int>("Testing", 1),
			std::pair<std::string, int>("Document", 1),
			std::pair<std::string, int>("Constructor", 1)
		}));
		Map<std::string, int> body_freq(list_of<>({
			std::pair<std::string, int>("Test", 2),
			std::pair<std::string, int>("Testing", 3),
			std::pair<std::string, int>("Tested", 5)
		}));
		Document doc(0, "Testing Document Constructor", title_freq, body_freq);
		SearchVector vec = doc.to_title_vector(list_of<std::string>({"Document", "Constructed"}));
		const Map<std::string, int>& ref = vec.get_weights();
		List<std::pair<std::string, int>> pairs = ref.as_pairs().sort(sort_pairs);
		std::cout << "The weights of the search vector are:\n";
		for (int i = 0; i < pairs.size(); i++) {
			std::cout << pairs[i].first << ", " << pairs[i].second << "\n";
		}
	} else if (test_case == 164) {
		std::cout << "Testing Document::to_body_vector\n";
		Map<std::string, int> title_freq(list_of<>({
			std::pair<std::string, int>("Testing", 1),
			std::pair<std::string, int>("Document", 1),
			std::pair<std::string, int>("Constructor", 1)
		}));
		Map<std::string, int> body_freq(list_of<>({
			std::pair<std::string, int>("Test", 2),
			std::pair<std::string, int>("Testing", 3),
			std::pair<std::string, int>("Tested", 5)
		}));
		Document doc(0, "Testing Document Constructor", title_freq, body_freq);
		SearchVector vec = doc.to_body_vector(list_of<std::string>({}));
		const Map<std::string, int>& ref = vec.get_weights();
		List<std::pair<std::string, int>> pairs = ref.as_pairs().sort(sort_pairs);
		std::cout << "The weights of the search vector are:\n";
		for (int i = 0; i < pairs.size(); i++) {
			std::cout << pairs[i].first << ", " << pairs[i].second << "\n";
		}
	} else if (test_case == 165) {
		std::cout << "Testing Document::to_body_vector\n";
		Map<std::string, int> title_freq(list_of<>({
			std::pair<std::string, int>("Testing", 1),
			std::pair<std::string, int>("Document", 1),
			std::pair<std::string, int>("Constructor", 1)
		}));
		Map<std::string, int> body_freq(list_of<>({
			std::pair<std::string, int>("Test", 2),
			std::pair<std::string, int>("Testing", 3),
			std::pair<std::string, int>("Tested", 5)
		}));
		Document doc(0, "Testing Document Constructor", title_freq, body_freq);
		SearchVector vec = doc.to_body_vector(list_of<std::string>({"Test", "Testing", "Tested"}));
		const Map<std::string, int>& ref = vec.get_weights();
		List<std::pair<std::string, int>> pairs = ref.as_pairs().sort(sort_pairs);
		std::cout << "The weights of the search vector are:\n";
		for (int i = 0; i < pairs.size(); i++) {
			std::cout << pairs[i].first << ", " << pairs[i].second << "\n";
		}
	} else if (test_case == 166) {
		Map<std::string, int> title_freq(list_of<>({
			std::pair<std::string, int>("Testing", 1),
			std::pair<std::string, int>("Document", 1),
			std::pair<std::string, int>("Constructor", 1)
		}));
		Map<std::string, int> body_freq(list_of<>({
			std::pair<std::string, int>("Test", 2),
			std::pair<std::string, int>("Testing", 3),
			std::pair<std::string, int>("Tested", 5)
		}));
		Document doc(0, "Testing Document Constructor", title_freq, body_freq);
		Document doc_two(1, "Testing Document Destructor", title_freq, body_freq);
		std::cout << "The two documents are " << (doc == doc_two ? "equal" : "not equal") << ".\n";
	} else {
		std::cout << "Impossible: No such test case for Document?\n";
	}
}

void test_search_engine_hidden(int test_case) {
	if (test_case == 167) {
		std::cout << "Testing SearchEngine::~SearchEngine\n";
		SearchEngine se("test/hidden/scenario/3/", 2);
	} else if (test_case == 168) {
		std::cout << "Testing SearchEngine::~SearchEngine\n";
		SearchEngine se("test/hidden/scenario/4/", -1);
	} else if (test_case == 169) {
		std::cout << "Testing SearchEngine::query(List&)\n";
		SearchEngine se("test/hidden/scenario/3/", 2);
		// std::cout << se.get_docs().size() << std::endl;
		Map<Document*, double> result = se.query(list_of<std::string>({"designing", "labs"}));
		List<std::pair<Document*, double>> pairs = result.as_pairs()
            .sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
                    return -sort_pairs_right(a, b); 
            });
        std::cout << "The result of searching for \"Designing Labs\" is:\n";
        for (int i = 0; i < result.size(); i++) {
            std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
        }
	} else if (test_case == 170) {
		std::cout << "Testing SearchEngine::query(List&)\n";
		SearchEngine se("test/hidden/scenario/3/", 5);
		se.set_stopwords(list_of<std::string>({"to", "from", "at"}));
		Map<Document*, double> result = se.query(list_of<std::string>({"designing", "exams"}));
		List<std::pair<Document*, double>> pairs = result.as_pairs()
            .sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
                    return -sort_pairs_right(a, b); 
            });
        std::cout << "The result of searching for \"Designing Exams\" is:\n";
        for (int i = 0; i < result.size(); i++) {
            std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
        }
	} else if (test_case == 171) {
		std::cout << "Testing SearchEngine::query(List&)\n";
		SearchEngine se("test/hidden/scenario/4/", 2);
		Map<Document*, double> result = se.query(list_of<std::string>({"helpful", "tools"}));
		List<std::pair<Document*, double>> pairs = result.as_pairs()
            .sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
                    return -sort_pairs_right(a, b); 
            });
        std::cout << "The result of searching for \"Helpful Tools\" is:\n";
        for (int i = 0; i < result.size(); i++) {
            std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
        }
	} else if (test_case == 172) {
		std::cout << "Testing SearchEngine::query(List&)\n";
		SearchEngine se("test/hidden/scenario/4/", -1);
		se.set_stopwords(list_of<std::string>({"is", "am", "are"}));
		Map<Document*, double> result = se.query(list_of<std::string>({"computer", "science"}));
		List<std::pair<Document*, double>> pairs = result.as_pairs()
            .sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
                    return -sort_pairs_right(a, b); 
            });
        std::cout << "The result of searching for \"Helpful Tools\" is:\n";
        for (int i = 0; i < result.size(); i++) {
            std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
        }
	} else if (test_case == 173) {
		std::cout << "Testing SearchEngine::query(Map&)\n";
		SearchEngine se("test/hidden/scenario/3/", 2);
		Map<std::string, int> query(list_of<>({
			std::pair<std::string, int>("documentation", 3)
		}));
		Map<Document*, double> result = se.query(query);
		List<std::pair<Document*, double>> pairs = result.as_pairs()
            .sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
                    return -sort_pairs(a, b); 
            });
        std::cout << "The result of searching for \"Documentation\" is:\n";
        for (int i = 0; i < result.size(); i++) {
            std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
        }
	} else if (test_case == 174) {
		std::cout << "Testing SearchEngine::query(Map&)\n";
		SearchEngine se("test/hidden/scenario/3/", 2);
		Map<std::string, int> query(list_of<>({
			std::pair<std::string, int>("a", 3),
			std::pair<std::string, int>("to", 1),
			std::pair<std::string, int>("at", 6),
			std::pair<std::string, int>("since", 10),
			std::pair<std::string, int>("in", 1)
		}));
		Map<Document*, double> result = se.query(query);
		List<std::pair<Document*, double>> pairs = result.as_pairs()
            .sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
                    return -sort_pairs_right(a, b); 
            });
        std::cout << "The result of searching for \"A To At Since In\" is:\n";
        for (int i = 0; i < result.size(); i++) {
            std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
        }
	} else if (test_case == 175) {
		std::cout << "Testing SearchEngine::query(Map&)\n";
		SearchEngine se("test/hidden/scenario/4/", 1);
		Map<std::string, int> query(list_of<>({
			std::pair<std::string, int>("Silksong", 1000)
		}));
		Map<Document*, double> result = se.query(query);
		List<std::pair<Document*, double>> pairs = result.as_pairs()
            .sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
                    return -sort_pairs_right(a, b); 
            });
        std::cout << "The result of searching for \"Silksong\" is:\n";
        for (int i = 0; i < result.size(); i++) {
            std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
        }
	} else if (test_case == 176) {
		std::cout << "Testing SearchEngine::query(Map&)\n";
		SearchEngine se("test/hidden/scenario/4/", 5);
		Map<std::string, int> query(list_of<>({
			std::pair<std::string, int>("lag", 2),
			std::pair<std::string, int>("q&a", 3),
			std::pair<std::string, int>("student", 4)
		}));
		Map<Document*, double> result = se.query(query);
		List<std::pair<Document*, double>> pairs = result.as_pairs()
            .sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
                    return -sort_pairs_right(a, b); 
            });
        std::cout << "The result of searching for \"Lag Q&A Student\" is:\n";
        for (int i = 0; i < result.size(); i++) {
            std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
        }
	} else if (test_case == 177) {
		std::cout << "Testing SearchEngine::suggest_similar\n";
		SearchEngine se("test/hidden/scenario/3/", 2);
		Document* doc = se.get_docs()[1];
        Map<Document*, double> results = se.suggest_similar(doc);
        List<std::pair<Document*, double>> pairs = results.as_pairs()
            .sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
                    return -sort_pairs_right(a, b); 
            });
        std::cout << "The result of searching for similar documents as " + doc->get_title() << " is:\n";
        for (int i = 0; i < results.size(); i++) {
            std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
        }
	} else if (test_case == 178) {
		std::cout << "Testing SearchEngine::suggest_similar\n";
		SearchEngine se("test/hidden/scenario/3/", 3);
		Document* doc = se.get_docs()[0];
        Map<Document*, double> results = se.suggest_similar(doc);
        List<std::pair<Document*, double>> pairs = results.as_pairs()
            .sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
                    return -sort_pairs_right(a, b); 
            });
        std::cout << "The result of searching for similar documents as " + doc->get_title() << " is:\n";
        for (int i = 0; i < results.size(); i++) {
            std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
        }
	} else if (test_case == 179) {
		std::cout << "Testing SearchEngine::suggest_similar\n";
		SearchEngine se("test/hidden/scenario/4/", -1);
		Document* doc = se.get_docs()[3];
        Map<Document*, double> results = se.suggest_similar(doc);
        List<std::pair<Document*, double>> pairs = results.as_pairs()
            .sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
                    return -sort_pairs_right(a, b); 
            });
        std::cout << "The result of searching for similar documents as " + doc->get_title() << " is:\n";
        for (int i = 0; i < results.size(); i++) {
            std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
        }
	} else if (test_case == 180) {
		std::cout << "Testing SearchEngine::suggest_similar\n";
		SearchEngine se("test/hidden/scenario/4/", 3);
		se.set_stopwords(list_of<std::string>({"computer", "science"}));
		Document* doc = se.get_docs()[1];
		// std::cout << "aa" << std::endl;
		Map<Document*, double> results = se.suggest_similar(doc);
		List<std::pair<Document*, double>> pairs = results.as_pairs();
		pairs.sort([](std::pair<Document*, double> a, std::pair<Document*, double> b){ 
			return -sort_pairs_right(a, b); 
		});
		std::cout << "The result of searching for similar documents as " + doc->get_title() << " is:\n";
        for (int i = 0; i < results.size(); i++) {
            std::cout << pairs[i].second << " " << *(pairs[i].first) << "\n";
        }
	} else {
		std::cout << "Impossible: No such test case for SearchEngine?\n";
	}
}
