#pragma once
#include "animal.h"

class Insect : public Animal {
public:
	int legs() const override { return 6; }
};

class Cockroach : public Insect {
public:
	std::string type() const override { return "zohar"; }
};
