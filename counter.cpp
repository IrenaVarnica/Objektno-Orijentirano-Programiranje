#include "counter.h"
#include "animal.h"   
#include <iostream>

void Counter::add(const Animal& a) {
	std::cout << "dodan: " << a.type() << '\n';
	total += a.legs();
}
