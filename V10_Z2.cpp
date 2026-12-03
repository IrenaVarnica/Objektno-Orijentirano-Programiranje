
#include <iostream>
#include <stdexcept>
#include <string>

template <typename T>
class MinMax {
private:
	T min_value;
	T max_value;
	bool has_value;

public:
	MinMax() : has_value(false) {}

	void add(const T& x);
	T min() const;
	T max() const;
};

template <typename T>
void MinMax<T>::add(const T& x) {
	if (!has_value) {
		min_value = max_value = x;
		has_value = true;
	}
	else {
		if (x < min_value)
			min_value = x;

		if (max_value < x)
			max_value = x;
	}
}

template <typename T>
T MinMax<T>::min() const {
	if (!has_value)
		throw std::logic_error("nema vrijednosti");

	return min_value;
}

template <typename T>
T MinMax<T>::max() const {
	if (!has_value)
		throw std::logic_error("nema vrijednosti");

	return max_value;
}

struct Song {
	std::string title;
	std::string artist;
	int seconds;
};


bool operator<(const Song& a, const Song& b) {
	return a.seconds < b.seconds;
}


std::ostream& operator<<(std::ostream& out, const Song& s) {
	out << s.title << " ("
		<< s.seconds / 60 << ":";

	if (s.seconds % 60 < 10)
		out << "0";

	out << s.seconds % 60 << ")";

	return out;
}

int main() {
	// Raspon temperatura
	MinMax<int> temp_range;

	for (int t : {4, -2, 7, 0, 3})
		temp_range.add(t);

	std::cout << temp_range.min() << ' '
		<< temp_range.max() << '\n';

	// Raspon cijena
	MinMax<double> price_range;

	price_range.add(2.5);

	std::cout << price_range.min() << ' '
		<< price_range.max() << '\n';

	price_range.add(1.99);
	price_range.add(3.2);

	std::cout << price_range.min() << ' '
		<< price_range.max() << '\n';

	// Najkraća i najduža pjesma
	MinMax<Song> song_range;

	song_range.add({ "Darkness", "RATM", 221 });
	song_range.add({ "B.Y.O.B.", "SOAD", 255 });
	song_range.add({ "Kalopsia", "QOTSA", 278 });
	song_range.add({ "Fight Like a Brave", "RHCP", 233 });

	std::cout << "najkraca: " << song_range.min() << '\n';
	std::cout << "najduza: " << song_range.max() << '\n';

	// Prazan objekt
	MinMax<char> empty;

	try {
		std::cout << empty.min() << '\n';
	}
	catch (const std::logic_error& e) {
		std::cout << "greska: " << e.what() << '\n';
	}

	return 0;
}
