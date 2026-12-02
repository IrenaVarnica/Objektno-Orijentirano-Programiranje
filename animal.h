#pragma once
#include <string>

class Animal {
public:
	virtual ~Animal() = default;
	virtual int legs() const = 0;
	virtual std::string type() const = 0;
};
