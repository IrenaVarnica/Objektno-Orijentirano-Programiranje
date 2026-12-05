// Program za testiranje: zadatak 3
// Strukturu Patient i klasu Clinic napisite iznad funkcije print.
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>


struct Patient {
	std::string name;
	int urgency;
public:

	Patient(std::string name): name(name), urgency(0) {}
	Patient(std::string name, int urge): name(name), urgency(urge){}

	bool operator<(const Patient& other) const { return urgency < other.urgency; }

};

class Clinic { 
	std::queue<Patient> regular;
	std::priority_queue<Patient> priority;
public:
	void arrive(std::string pleb) {
		Patient patient(pleb);
		regular.push(patient);
	}
	void arrive_urgent(std::string vip,int importance) {
		Patient patient(vip, importance);
		priority.push(patient);
	}

	Patient next() {
		if (waiting() == 0) throw std::logic_error("nitko ne ceka");
		if (priority.size() == 0) {
			Patient next_in_line = regular.front();
			regular.pop();
			return next_in_line;
		}
		Patient next_in_line = priority.top();
		priority.pop();
		return next_in_line;

	}

	size_t waiting() {
		return regular.size() + priority.size();
	}               
};

void print(const Patient& p) {
	std::cout << "pregled: " << p.name << " (" << p.urgency << ")\n";
}



int main() {
	Clinic clinic;
	clinic.arrive("Ana");
	clinic.arrive("Marko");
	clinic.arrive_urgent("Ivo", 3);                     // ime, hitnost
	clinic.arrive("Petra");
	clinic.arrive_urgent("Lucija", 5);
	std::cout << "ceka: " << clinic.waiting() << '\n';

	print(clinic.next());
	print(clinic.next());
	clinic.arrive_urgent("Tomislav", 4);
	while (clinic.waiting() > 0)
		print(clinic.next());

	try {
		clinic.next();
	}
	catch (const std::logic_error& e) {
		std::cout << "greska: " << e.what() << '\n';
	}
}

/* Ocekivani ispis:
ceka: 5
pregled: Lucija (5)
pregled: Ivo (3)
pregled: Tomislav (4)
pregled: Ana (0)
pregled: Marko (0)
pregled: Petra (0)
greska: nitko ne ceka
*/
