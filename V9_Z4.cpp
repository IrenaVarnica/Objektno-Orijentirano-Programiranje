// Zadatak 4: u programu je sest gresaka.
// Tri javlja kompajler, a tri se vide tek kad se program pokrene.
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class Enemy {
protected:
	std::string name;
public:
	Enemy(const std::string& n) : name(n) {}
	//destruktor nije bio virtualan, pa se brisanjem kroz
	// unique_ptr<Enemy> pozivao samo ~Enemy
	virtual ~Enemy() {}
	virtual void update() = 0;
	const std::string& get_name() const { return name; }
};

class Goblin : public Enemy {
public:
	Goblin() : Enemy("Goblin") {}
	~Goblin() { std::cout << "~Goblin\n"; }
	void update() override { std::cout << "Goblin trci\n"; }
};

class Bat : public Enemy {
public:
	Bat() : Enemy("Bat") {}
	~Bat() { std::cout << "~Bat\n"; }
	void fly() { std::cout << "Bat leti\n"; }
	// Bat nije implementirao cisto virtualnu update(),
	// pa je ostao apstraktan
	void update() override { fly(); }
};

std::unique_ptr<Enemy> spawn(const std::string& type) {
	if (type == "goblin") return std::make_unique<Goblin>();
	if (type == "bat") return std::make_unique<Bat>();
	throw std::invalid_argument("nepoznat neprijatelj: " + type);
}

int main() {
	// inicijalizacijska lista { ... } kopira elemente,
	// a unique_ptr se ne moze kopirati.
	std::vector<std::unique_ptr<Enemy>> enemies;
	enemies.push_back(spawn("goblin"));
	enemies.push_back(spawn("bat"));

	auto boss = spawn("goblin");
	// unique_ptr se ne moze kopirati (vlasnik je samo jedan).
	Enemy* target = boss.get();
	//ispis je bio nakon std::move(boss), kad je boss vec nullptr
	std::cout << "boss: " << boss->get_name() << '\n';
	enemies.push_back(std::move(boss));

	for (const auto& e : enemies)
		e->update();
	std::cout << "meta: " << target->get_name() << '\n';

	try {
		enemies.push_back(spawn("dragon"));
	}
	//catch za std::exception bio je prvi, a on hvata i std::invalid_argument
	catch (const std::invalid_argument& e) {
		std::cout << "nepoznat tip: " << e.what() << '\n';
	}
	catch (const std::exception&) {
		std::cout << "nesto nije u redu\n";
	}
}

/* Ocekivani ispis nakon ispravljanja:
boss: Goblin
Goblin trci
Bat leti
Goblin trci
meta: Goblin
nepoznat tip: nepoznat neprijatelj: dragon
~Goblin
~Bat
~Goblin
*/
