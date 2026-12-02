#pragma once
#include "animal.h"

class Spider : public Animal {
public:
	int legs() const override { return 8; }
};

class Tarantula : public Spider {
public:
	std::string type() const override { return "tarantula"; }
};
