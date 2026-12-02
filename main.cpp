// Program za testiranje: zadatak 2
// Zivotinje su u headerima insect.h, spider.h i bird.h, a Counter u counter.h i counter.cpp.
#include <iostream>
#include "spider.h"
#include "insect.h"
#include "bird.h"
#include "counter.h"

int main() {
	Tarantula t;
	Cockroach c;
	Sparrow s;

	Counter counter;
	counter.add(t);
	counter.add(c);
	counter.add(s);
	std::cout << "ukupno nogu: " << counter.total_legs() << '\n';

	// Insect i;            // ne smije se prevesti: Insect je apstraktna
}

/* Ocekivani ispis:
dodan: tarantula
dodan: zohar
dodan: vrabac
ukupno nogu: 16
*/
