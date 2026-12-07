// 11.07.2026 Vladyslav Volochii Noah's Ark game assignment CIS 142.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <fstream>
using namespace std;



//  1) Animal class 
class Animal {
protected:
	string species;
	string gender; //male or female
	int age;
	int hungerlevel; //if 0 deah, 5 healhy, 10 can overfeed
	int monthsSinceBirth;  // track when animal can have baby
	bool alive;

public:
	Animal(string sp, string g, int a = 0) {
		species = sp;
		gender = g;
		age = a;
		hungerlevel = 10;  //start game when healthy
		monthsSinceBirth = 0;
		alive = true;
	}

	virtual ~Animal() {}// all animals have a virtual destructor to ensure proper cleanup of derived classes
	string getSpecies() { return species; }
	string getGender() { return gender; }
	int getAge() { return age; }
	int getHungerLevel() { return hungerlevel; }
	int getMonthsSinceBirth() { return monthsSinceBirth; }
	bool isAlive() { return alive; }
	void setMonthsSinceBirth(int months) { monthsSinceBirth = months; }
	void setHungerLevel(int level) { hungerlevel = level; }
	void setAlive(bool status) { alive = status; }



	// animal ages by 1 month , and hunger level increases by 1
	virtual void ageOneMonth() {
		if (!alive) return; // if animal is dead, do nothing)
		age++;
		hungerlevel--;// hunger decreae 
		monthsSinceBirth++;// increase months since birth
		if (hungerlevel <= 0) {
			alive = false; // animal dies if hunger level is 0 or less
			cout << "The.." << species << " " << gender << " has died of hunger." << endl;
		}
	}


	void feed(int amount) {
		if (!alive) return; // if animal is dead, do nothing
		hungerlevel += amount;
		if (hungerlevel >= 11) {
			alive = false; // animal dies if hunger level is 11 or more
			cout << "The.. " << species << " " << gender << " has died of overfeeding." << endl;
		}
		else {
			cout << "The.. " << species << " " << gender << " has been fed. Hunger level is now: " << hungerlevel << endl;
		}
	}

	virtual bool canGiveBirth() = 0; //birth if animal 12 or 9 or 6 months old and female
	virtual Animal* giveBirth() = 0;
	void resetBirthTimer() {
		monthsSinceBirth = 0;
	}



	string toString() {
		return "I am  " + species + " " + gender + ", " + to_string(age) + " months old, hunger level: " + to_string(hungerlevel);
	}


};


//animal subclasses
//mammals
class Mammal : public Animal {
private:
	static const int gestationPeriod = 12; // months for breeding
public:
	Mammal(string sp, string g, int a = 0) : Animal(sp, g, a) {}
	void ageOneMonth() override {
		if (!isAlive()) return; // if animal is dead, do nothing
		age++;
		hungerlevel -= 3; // hunger decreases by 3 for mammals
		monthsSinceBirth++;// increase months since birth
		if (hungerlevel <= 0) {
			alive = false; // animal dies if hunger level is 0 or less
			cout << "The.." << species << " " << gender << " has died of hunger." << endl;
		}
	}
	bool canGiveBirth() override {
		return getGender() == "female" && getMonthsSinceBirth() >= gestationPeriod;
	}
	Animal* giveBirth() override {
		resetBirthTimer();
		string BabyGender = (rand() % 2 == 0) ? "male" : "female";
		return new Mammal(getSpecies(), BabyGender, 0);
	}

};


//birds subclass
class Bird : public Animal {
private:
	static const int gestationPeriod = 9; // months for breeding
public:
	Bird(string sp, string g, int a = 0) : Animal(sp, g, a) {}
	void ageOneMonth() override {
		if (!isAlive()) return; // if animal is dead, do nothing
		age++;
		hungerlevel -= 2; // hunger decreases by 2 for birds
		monthsSinceBirth++;// increase months since birth
		if (hungerlevel <= 0) {
			alive = false; // animal dies if hunger level is 0 or less
			cout << "The.." << species << " " << gender << " has died of hunger." << endl;
		}
	}
	bool canGiveBirth() override {
		return getGender() == "female" && getMonthsSinceBirth() >= gestationPeriod;
	}
	Animal* giveBirth() override {
		resetBirthTimer();
		string BabyGender = (rand() % 2 == 0) ? "male" : "female";
		return new Bird(getSpecies(), BabyGender, 0);
	}

};



//fish subclass
class Fish : public Animal {//for fish hunger level decreases by 1 each month
private:
	static const int gestationPeriod = 6; // months for breeding
public:
	Fish(string sp, string g, int a = 0) : Animal(sp, g, a) {}
	bool canGiveBirth() override {
		return getGender() == "female" && getMonthsSinceBirth() >= gestationPeriod;
	}
	Animal* giveBirth() override {
		resetBirthTimer();
		string BabyGender = (rand() % 2 == 0) ? "male" : "female";
		return new Fish(getSpecies(), BabyGender, 0);
	}

};




//2) Ark class manage
class NoahsArkGame {
private:
	vector<Animal*> animals;
	int monthsPassed;
	int maxAnimals; //max animals on game

public:
	NoahsArkGame(int Animals) {
		monthsPassed = 0;
		maxAnimals = Animals;
		Animalsforstart();
	}
	~NoahsArkGame() {
		for (auto a : animals) delete a;
	}


	//game start with 12 animals
	void Animalsforstart() {//all animals that added at start of the game
		animals.push_back(new Mammal("cat", "male",1));                                
		animals.push_back(new Mammal("cat", "female",1));
		animals.push_back(new Mammal("dog", "male",1));
		animals.push_back(new Mammal("dog", "female",1));
		animals.push_back(new Bird("eagle", "male", 1));
		animals.push_back(new Bird("eagle", "female", 1));
		animals.push_back(new Bird("parakeet", "male", 1));
		animals.push_back(new Bird("parakeet", "female", 1));
		animals.push_back(new Fish("goldfish", "male", 1));
		animals.push_back(new Fish("goldfish", "female", 1));
		animals.push_back(new Fish("shark", "male", 1));
		animals.push_back(new Fish("shark", "female", 1));

	}

	bool extinctionoffAnimals() {
		string species[6] = { "cat", "dog", "goldfish", "shark", "eagle", "parakeet" }; // if one of any spiceis is dead game over
		for (string sp : species) {
			int count = 0;
			for (auto a : animals) {
				if (a->isAlive() && a->getSpecies() == sp) {
					count++;
				}
			}

			if (count == 0) {
				cout << "All " << sp << " is extinct. Game Over!" << endl;
				return true;
			}
			return false;

		}
	}
	bool wincondition() {// conditions to win after 36 successful months 
		if (monthsPassed >= 36) {
			for (auto a : animals) {
				if (!a->isAlive()) {//check if animal is dead
					return false;
				}
			}
			cout << "Congratulations! You have successfully managed Noah's Ark for 5 years!" << endl;
			return true;
		}
		return false;
	}


	void passoneMonth() {//pass one month and age all animals
		monthsPassed++;
		vector <Animal*> newbabies;
		for (auto a : animals) {
			if (a->isAlive()) {
				a->ageOneMonth();
				if (a->canGiveBirth()) {
					if (animals.size() + newbabies.size() < maxAnimals) {
						newbabies.push_back(a->giveBirth());
					}
					else {
						cout << "Cannot give birth" << a->getSpecies() << ": maximum animal limit reached." << endl;
					}
				}
			}
		}

		for (auto baby : newbabies) {
			animals.push_back(baby);
		}
		cout << "Month " << monthsPassed << ": " << newbabies.size() << " new babies born." << endl;
	}

	void inventorycheck() {//inventory rules
		cout << "Inventory check after " << monthsPassed << " months:" << endl;
		int index = 1;
		for (auto a : animals) {
			if (a->isAlive()) {
				cout << "Animal " << index << ". " << a->toString() << endl;
				index++;
			}
		}
		cout << "Total animals: " << index - 1 << "/" << maxAnimals << " max." << endl;
	}

	void feedanimal() {// function to feed animal 
		inventorycheck();
		cout << "Enter the animal number you want to feed or you can feed them all by pressing 0: ";
		int choice;
		cin >> choice;

		int activeIndex = 0;
		for (size_t i = 0; i < animals.size(); i++) {
			if (animals[i]->isAlive()) {
				activeIndex++;
				if (activeIndex == choice) {
					cout << "Enter food amount (1-5) ";
					int foodAmount;
					cin >> foodAmount;
					animals[i]->feed(foodAmount);
					return;
				}
			}
		}
		cout << "Invalid animal number.";

		if (choice == 0) {// function to feed all animals
			cout << "Enter food amount (1-5) for all animals: ";
			int foodAmount;
			cin >> foodAmount;
			for (auto a : animals) {
				if (a->isAlive()) {
					a->feed(foodAmount);
				}
			}
		}
	}


	void savegame() {//save game option
		ofstream savefile("noahs_ark_save.txt");
		if (!savefile) {
			cout << "Error opening save file." << endl;
			return;
		}
		savefile << monthsPassed << endl;
		savefile << animals.size() << endl;
		for (auto a : animals) {
			savefile << a->getSpecies() << " " << a->getGender() << " " << a->getAge() << " " << a->getHungerLevel() << " " << a->getMonthsSinceBirth() << " " << a->isAlive() << endl;
		}
		savefile.close();
		cout << "Game saved" << endl;
	}
	bool loadgame() {//load game option
		ifstream loadfile("noahs_ark_save.txt");
		if (!loadfile) {
			cout << "Error opening save file." << endl;
			return false;
		}
		int savedmonts = 0; // variable to store the number of months passed
		int savedAnimals = 0;
		if (!(loadfile >> savedmonts >> savedAnimals)) {
			cout << "Error opening save file." << endl;
			return false;
		}
		vector<Animal*> loadedAnimals;
		for (int i = 0; i < savedAnimals; i++) {
			string sp, g;
			int a, monthsSinceBirth, hungerlevel, alive;
			if (!(loadfile >> sp >> g >> a >> hungerlevel >> monthsSinceBirth >> alive)) {
				cout << "Error reading save file." << endl;
				for (auto item : loadedAnimals) delete item; // clean up
				return false;
			}
			Animal* animalPtr = nullptr;  //save animals
			if (sp == "cat" || sp == "dog") {
				animalPtr = new Mammal(sp, g, a);
			}
			else if (sp == "eagle" || sp == "parakeet") {
				animalPtr = new Bird(sp, g, a);
			}
			else if (sp == "goldfish" || sp == "shark") {
				animalPtr = new Fish(sp, g, a);
			}
			animalPtr->setMonthsSinceBirth(monthsSinceBirth);
			animalPtr->setHungerLevel(hungerlevel);
			animalPtr->setAlive(alive);
			loadedAnimals.push_back(animalPtr);
		}
		for (auto a : animals) { delete a; } // clean up old animals
		animals = loadedAnimals;
		monthsPassed = savedmonts;
		cout << "Game loaded successfully." << endl;
		return true;
	}
		











	void rules() {//game rules
		cout << "Game Rules:" << endl;
		cout << "1. You start with 12 animals (6 species, 2 of each gender)." << endl;
		cout << "2. Each animal has a hunger level that decreases each month. Mammals lose 3, birds lose 2, and fish lose 1." << endl;
		cout << "3. Feeding animals reduces their hunger level. But you can also overfeed them if their hunger level reaches 11." << endl;
		cout << "4. Animals can give birth. Mammals give birth each 12 months, birds each 9 months and fish each 6 months." << endl;
		cout << "5. If all animals of a species die, the game is over." << endl;
		cout << "6. The game is won if all animals are alive after 36 months." << endl;
		cout << "7. You can also save your game" << endl;
		cout << "8. Have a great game" << endl;
	}



	void Menu() {// menu for the game
			int choice = 0;
			while (true) {
				if (extinctionoffAnimals())
				break;
				if (wincondition())//the game is won if all animals are alive after 36 months
					break;

				cout << "Noah's Ark Game Menu:" << endl;
				cout << "1. Pass one month" << endl;
				cout << "2. Game rules" << endl;
				cout << "3. Feed an animal" << endl;
				cout << "4. Inventory check" << endl;
				cout << "5. Save game" << endl;
				cout << "6. Load game" << endl;
				cout << "7. Exit game" << endl;
				cin >> choice;

				if (choice == 1) {
					passoneMonth();
				}
				else if (choice == 2) {
					rules();
				}
				else if (choice == 3) {
					feedanimal();
				}
				else if (choice == 4) {
					inventorycheck();
				}
				else if (choice == 5) {
					savegame();
				}
				else if (choice == 6) {
					loadgame();
				}
				else if (choice == 7) {
					cout << "Exiting game." << endl;
					break;
				}
				else {
					cout << "Invalid choice. Please try again." << endl;
				}
			}
		}

};
int main() {
	srand(time(0));
	cout << "Welcome to Noah's Ark Game!" << endl;
	NoahsArkGame game(50); // set max animals to 50
	game.Menu();

	return 0;

}


//extra features added:
//1. Added a save game feature amd load game feature
//2. Added a game rules option in the menu
//3. Added a feed all animals option
//4. mammals , birds and fish have different hunger levels(1 month = 3, 2, 1 hunger level decrease respectively)
//5. Added a maximum animal limit to prevent overpopulation
//6. Added a check for extinction of species to end the game if all animals of a species die
//7. Inventory check now shows the total number of animals and the maximum limit and their hunger levels

