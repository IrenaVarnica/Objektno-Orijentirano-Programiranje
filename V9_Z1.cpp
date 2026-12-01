#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>

class Enemy {
protected:
	std::string name;
	int health;
public:
	Enemy(const std::string& nejm, int helf) : name(nejm), health(helf) {}
	
	virtual ~Enemy() {
		std::cout << name << " nestaje\n";
	}

	virtual void take_damage(int d) {
		health -= d;
	}

	const std::string& get_name() const {
		return name;
	}

	int get_health() const {
		return health;
	}


};

class Goblin : public Enemy {
public:
	Goblin() : Enemy("Goblin", 20) {}
};

class Bat : public Enemy {
	bool evade = true;
public:
	Bat() : Enemy("Bat", 15) {}
	void take_damage(int d) override {
		if (evade) {
			evade = false;
		}
		else {
			Enemy::take_damage(d);
			evade = true;
		}
	}
};

class Ghost : public Enemy {
public:
	Ghost() : Enemy("Ghost", 30) {}
	void take_damage(int d) override {
		Enemy::take_damage(d / 2);
	}
};

std::unique_ptr<Enemy> spawn(const std::string& name) {
	if (name == "goblin") return std::make_unique<Goblin>();
	if (name == "bat")    return std::make_unique<Bat>();
	if (name == "ghost")  return std::make_unique<Ghost>();
	throw std::invalid_argument("nepoznat neprijatelj: " + name);
}

class Level {
	std::vector<std::unique_ptr<Enemy>> enemy_list;
public:

	Level() {};

	void add(std::unique_ptr<Enemy> e) {
		enemy_list.push_back(std::move(e));
	}

	auto size() const {
		return enemy_list.size();
	}


	void explode(int d) {
		for (auto& e : enemy_list)
			e->take_damage(d);
		remove_dead();
	}

	void remove_dead() {
		for (std::size_t i = 0; i < enemy_list.size(); ) {
			if (enemy_list[i]->get_health() <= 0) {
				enemy_list.erase(enemy_list.begin() + i);
			}
			else {
				++i;
			}
		}
	}

	void print() const {
		for (auto& e : enemy_list)
			std::cout << e->get_name() << " (" << e->get_health() << ")\n";
	}
};

int main() {
	Level level;
	level.add(spawn("goblin"));
	level.add(spawn("bat"));

	auto ghost = spawn("ghost");
	level.add(std::move(ghost));
	level.print();

	std::cout << "--- bomba 12\n";
	level.explode(12);
	level.print();

	std::cout << "--- bomba 12\n";
	level.explode(12);
	level.print();

	try {
		level.add(spawn("dragon"));
	}
	catch (const std::invalid_argument& e) {
		std::cout << e.what() << '\n';
	}

	// Level copy = level;     // ne smije se prevesti

	std::cout << "--- kraj\n";
}

/* Ocekivani ispis:
Goblin (20)
Bat (15)
Ghost (30)
--- bomba 12
Goblin (8)
Bat (15)
Ghost (24)
--- bomba 12
Goblin nestaje
Bat (3)
Ghost (18)
nepoznat neprijatelj: dragon
--- kraj
Bat nestaje
Ghost nestaje
*/

