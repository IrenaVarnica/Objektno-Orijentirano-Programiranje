#pragma once

class Animal; 

class Counter {
	int total = 0;
public:
	void add(const Animal& a);
	int total_legs() const { return total; }
};
