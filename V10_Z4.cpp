#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>
#include <numeric>
#include <stdexcept>


template <typename T>
class Points {
	std::vector<int> point_list;
public:
	Points() {};

	void fetch_points() {
		std::ifstream in("bodovi.txt");
		std::istream_iterator<int> it(in);
		std::istream_iterator<int> eof;
		while (it != eof) {
			point_list.push_back(*it);
			++it;
		}
	}

	void print() {
		std::ostream_iterator<int> cout_it(std::cout, " ");
		std::copy(point_list.begin(), point_list.end(), cout_it);
	}

	bool all_of() {
		return std::all_of(point_list.begin(), point_list.end(),
			[](int s) { return s >= 0 && s <= 100; });
	}

	double average() {
		double sum = std::accumulate(point_list.begin(), point_list.end(), 0.0);
		double how_many = point_list.size();
		return sum / how_many;
	}

	void passes() {
		auto n = std::count_if(point_list.begin(), point_list.end(),
			[](int a) { return a > 50; });
		std::cout << n << " ih je proslo." << "\n";
	}

	int biggest() {
		if (point_list.empty()) {
			throw std::logic_error("nema brojeva");
		}
		return *std::max_element(point_list.begin(), point_list.end());
	}

	void write_passed() {
		std::ofstream out("prolaz.txt");
		std::ostream_iterator<int> out_it(out, " ");
		std::copy_if(point_list.begin(), point_list.end(), out_it,
			[](int a) { return a > 50; });
	}
};

int main() {
	Points<int> p;
	p.fetch_points();

	if (p.all_of() == false) {
		std::cout << "Ne valjaju svi brojevi u txt-u\n";
	};

	std::cout << "Pronadeni brojevi: " << "\n"; 
	p.print();
	std::cout << "\n";

	std::cout << "Prosjek: " << p.average() << "\n";
	p.passes();
	std::cout << "Najvise bodova: " << p.biggest() << "\n";

	p.write_passed();
};

