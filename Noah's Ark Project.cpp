// Assignment #8 Noah's Ark - CIS 142 - Lukengu Tshiteya 


#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <limits>
#include <list>
#include <memory>
#include <cstdlib>


using namespace std;

// Base class with common attributes 

class Animal {
public:

	string species;
	string sex;
	string category;
	int reproductionCycle = 0;
	int age = 0;
	int health = 100;


	// Construtor receives and assigns attributes 

	Animal(string w, string x, string y) {
		species = w;
		sex = x;
		category = y;

	}

	
	virtual ~Animal() {
	}

	virtual void assignReproductionCycle() = 0;

	// Displays animal info to a tablestyle, viewer friendly verison 

	void displayInfo() {
		cout << left
			<< setw(13) << species
			<< setw(13) << category
			<< setw(13) << sex
			<< setw(13) << age
			<< setw(13) << health
			<< setw(13) << reproductionCycle
			<< setw(8) << (isInHeat() ? "Yes" : "No") << endl;
	}

	void increaseAge() {
		++age;

	}

	// Modifies health of animals 

	void changeHealth() {

		if (health > 0) {

			int amount = rand() % 4 + 1;

			if (rand() % 2 == 0) {

				health += amount;

			}

			else {

				health -= amount;

			}

			if (health > 100) {

				health = 100;
			}

			if (health < 1) {

				health = 0;


				cout << "\nA " << species << " has died" << endl;
			}



		}
	}

	// Determines if animal can reproduce 

	bool isInHeat() {

		if (sex == "Female" && health > 0 && age > 0 && reproductionCycle > 0 && age % reproductionCycle == 0) {
			return true;
		}
		else {
			return false;
		}
	} 
}; 

// Derived Mammal/bird/fish class inherits traits and assigns reproduction  cycle 

class Mammal :
	public Animal {

public:
	Mammal(string w, string x)
		:Animal(w, x, "Mammal") {

		assignReproductionCycle();
	}
	void assignReproductionCycle() override {

		reproductionCycle = 12;
	}
};
 

class Bird :
	public Animal {
public:

	Bird(string w, string x)
		: Animal(w, x, "Bird") {

		assignReproductionCycle();

	}

	void assignReproductionCycle() override {

		reproductionCycle = 9;
	}
}; 


class Fish : public Animal {
public:
	Fish(string w, string x)
		: Animal(w, x, "Fish") {

		assignReproductionCycle();

}

void assignReproductionCycle() override {

	reproductionCycle = 6;

}

};

// Creates animal based on type/category 

shared_ptr<Animal> createAnimal(
	string species,
	string sex,
	string category

) {

	if (category == "Mammal") {

		return make_shared<Mammal>(species, sex);

	}
	else if (category == "Bird") {

		return make_shared<Bird>(species, sex);
	}
	else if (category == "Fish") {

		return make_shared<Fish>(species, sex);

	}

	return nullptr;

}

// Class that manages the animal inventory, stats, and conditions with store pointers  

class Ark {
public:
	list<shared_ptr<Animal>> animalInventory;

	int elapsedMonths = 0;
	int totalNewborns = 0;
	int deadanimals = 0;
	int matingpartners = 0;
	const int maxPopulation = 50;
	const int maxMonths = 36;
	bool victory = false;
	bool defeat = false;



	// Populates ark with 12 animals (6 male/6 female)

	void createInventory() {

		animalInventory.push_back(
			make_shared<Mammal>("Cat", "Male"));

		animalInventory.push_back(
			make_shared<Mammal>("Cat", "Female"));

		animalInventory.push_back(
			make_shared<Mammal>("Dog", "Male"));

		animalInventory.push_back(
			make_shared<Mammal>("Dog", "Female"));

		animalInventory.push_back(
			make_shared<Bird>("Eagle", "Male"));

		animalInventory.push_back(
			make_shared<Bird>("Eagle", "Female"));

		animalInventory.push_back(
			make_shared<Bird>("Parakeet", "Male"));


		animalInventory.push_back(
			make_shared<Bird>("Parakeet", "Female"));


		animalInventory.push_back(
			make_shared<Fish>("Goldfish", "Male"));


		animalInventory.push_back(
			make_shared<Fish>("Goldfish", "Female"));


		animalInventory.push_back(
			make_shared<Fish>("Shark", "Male"));

		animalInventory.push_back(
			make_shared<Fish>("Shark", "Female"));
	}

	// Displays formatted column headers 

	void displayHeader() {

		cout << left
			<< setw(13) << "Species"
			<< setw(13) << "Category"
			<< setw(13) << "Sex"
			<< setw(13) << "Age"
			<< setw(13) << "Health"
			<< setw(13) << "Cycle"
			<< setw(13) << "Heat" << endl;

		cout << string(74, '-') << endl;

	}

	// Displays info for every animals

	void displayInventory() {

		displayHeader();

		for (auto animal : animalInventory) {

			animal->displayInfo();
		}

	}

	// Displays, calculates and tracks total stats 

	void displayStats() {

		int maleAnimals = 0;
		int femaleAnimals = 0;
		int eligibletoReproduce = 0;
		int livingAnimals = animalInventory.size();

		for (auto animal : animalInventory) {

			if (animal->sex == "Male") {
				++maleAnimals;
			}
		

		else {
			++femaleAnimals;
}

if (animal->isInHeat()) {
	++eligibletoReproduce;
}

	}


	cout << "\n--   Noah's Ark Stats   --" << endl;


	cout << "\nMonths Elapsed: " << elapsedMonths;
	cout << "\nMale Animals: " << maleAnimals;
	cout << "\nFemale Animals: " << femaleAnimals;
	cout << "\nLiving Animals: " << livingAnimals;
	cout << "\nDead Animals: " << deadanimals;
	cout << "\nFemales in Heat: " << eligibletoReproduce;
	cout << "\nMating Matches: " << matingpartners;
	cout << "\nTotal Newborn Animals: " << totalNewborns;
	cout << "\n Ark Capacity: " << livingAnimals << '/' << maxPopulation;

	cout << endl;

} 

// Performs monthly updates on animal age and changes health 

void updateAnimals() {

	for (auto animal : animalInventory) {

		animal->increaseAge();

		animal->changeHealth();

		}
}

// Removing animals when health reachs 0 from inventory and tracks deaths 

void removeDeadAnimals() {

	for (auto i = animalInventory.begin();
		i != animalInventory.end();) {

		if ((*i)->health < 1) {

			i = animalInventory.erase(i);

			++deadanimals;
		}
		else {
			++i;
		}
	}
}

// Checks inventory to see if species exists 

bool speciesExists(string speciesName) {

	for (auto animal : animalInventory) {

		if (animal->species == speciesName && animal->health > 0) {
			return true;
		}

	}

	return false;

}

// Check if any species has gone extinct

bool checkExtinction() {

	if (!speciesExists("Cat")) {

		cout << "\nCats have gone extinct";

		return true;

	}



	else if (!speciesExists("Dog")) {

		cout << "\nDogs have gone extinct";

		return true;

	}
	else if (!speciesExists("Eagle")) {

		cout << "\nEagles have gone extinct";

		return true;

	}

	else if (!speciesExists("Parakeet")) {

		cout << "\nParakeets have gone extinct";

		return true;

	}

	else if (!speciesExists("Goldfish")) {

		cout << "\nGoldfish have gone extinct";

		return true;

	}

	else if (!speciesExists("Shark")) {

		cout << "\nSharks have gone extinct";

		return true;

	}

	return false;

}

// Creates temporary linked list to store newborn animals  & find compatible mating partners 

void reproduceAnimals() {

	list<shared_ptr<Animal>> newbornAnimals;

	for (auto animal : animalInventory) {

		if (animal->isInHeat()) {

			for (auto partner : animalInventory) { 

		if (animal->species == partner->species &&
			partner->sex == "Male" &&
			partner->health > 0) {


		// Checks population capcity

			string newbornSex;

			if (animalInventory.size() +
				newbornAnimals.size() < maxPopulation) {

				cout << "\nReproduction allowed " << endl;
				++matingpartners;

				// Randomly assign newborn sex

				if (rand() % 2 == 0) {

					newbornSex = "Female";
				}

				else {

					newbornSex = "Male";
				}

				// Create newborn object 

				auto newbornObj = createAnimal(
					animal->species,
					newbornSex,
					animal->category
				);

				// Add newborn to temporary list 

				newbornAnimals.push_back(newbornObj);

				cout << "\nA " << newbornSex
					<< " " << animal->species << " has been born" << endl;

			}

			else {

				cout <<
					"\n Noah's Ark has reached its maximum population capcity at 50 animals" << endl;

			}

			break;
		}

	}

} 
} 


// Add newborn animals to main inventory and updates birth stats 

for (auto newborn : newbornAnimals) {

	animalInventory.push_back(newborn);

} 


totalNewborns += newbornAnimals.size(); 

}


// Monthly Randomly occuring events and natural distasters with penalties to every animal impacted

void randomEvent() {

	int event = rand() % 100 + 1;

	if (event <= 2) {

		cout << "\nThe ark was struck by lightning" << endl;

		for (auto animal : animalInventory) {

			animal->health -= 10;

			if (animal->health < 0) {

				animal->health = 0;

			}

		}
	}

	else if (event <= 7) {

		cout << "\nA tornado has struck the ark!" << endl;

		for (auto animal : animalInventory) {

			animal->health -= 10;

			if (animal->health < 0) {

				animal->health = 0;

			}

		}
	}
 

	else if (event <= 15) {

		cout << "\nA hurricane has struck the ark!" << endl;

		for (auto animal : animalInventory) {

			animal->health -= 10;

			if (animal->health < 0) {

				animal->health = 0;

			}

		}
	}

	else if (event <= 25) {

		cout << "\nA disease is spreading amongst the animals!" << endl;

		for (auto animal : animalInventory) {

			if (rand() % 3 == 0) {
				animal->health -= 15;

				if (animal->health < 0) {

					animal->health = 0;

				}
			}
		}
	}

	else if (event <= 50) {

		cout << "\n The animals have experienced favorable conditions" << endl;

		for (auto animal : animalInventory) {

			if (animal->health > 0) {

				animal->health += 5;

				if (animal->health > 100) {
					animal->health = 100;

				}
			}
		}
	}
	else {
		cout << "\nNo unusual events occured this month" << endl;
	}
}

// Advances simulation by one month and conductions all animal operations 

void passMonth() {

	++elapsedMonths;

	cout << "\nMonth" << elapsedMonths << endl;

	// Increase age and alter health

	updateAnimals();

	// Genreate random event

	randomEvent();

	// Remove dead animals

	removeDeadAnimals();

	// Check if any species went extinct

	if (checkExtinction()) {
		defeat = true;
		return;
	}

	// Allow animals to reproduce 

	reproduceAnimals();

	// Check if gameplayer has survived 36 months

	if (elapsedMonths >= maxMonths) {

		victory = true;

	}

}

// Opens save file for writing and stores simulation data

void saveGame() {

	ofstream saveFile("arksave.txt");

		if (!saveFile.is_open()) {

			cout << "\nUnable to save game";

			return;

		}

	// Save stats

	saveFile << elapsedMonths << endl;
	saveFile << deadanimals << endl;
	saveFile << totalNewborns << endl;
	saveFile << matingpartners << endl;
	saveFile << victory << endl;
	saveFile << defeat << endl;

	saveFile << animalInventory.size() << endl;

	// Save animal characteristics 

	for (auto animal : animalInventory) {

		saveFile << animal->species << " "
			<< animal->sex << " "
			<< animal->category << " "
			<< animal->age << " "
			<< animal->health << endl;

	}

	saveFile.close();

	if (saveFile.fail()) {

		cout << "\n An error occurred while trying to save the game";

	}

	else {
		cout << "\nGame saved" << endl;
	}
} 

// Load simulation status 

void loadGame() {

	ifstream loadFile("arksave.txt");

	if (!loadFile.is_open()) {

		cout << "\nNo saved game found";

			return;

	}


	// Temporary variables for saved stats

	int savedMonths;
	int savedDeaths;
	int savedBirths;
	int savedMatches;
	int numberOfAnimals;
	bool savedVictory;
	bool savedDefeat;

	// Reads saved statistics and kills process if info can't be extracted

	if (!(loadFile >> savedMonths
		>> savedDeaths
		>> savedBirths
		>> savedMatches
		>> savedVictory
		>> savedDefeat
		>> numberOfAnimals)) {

			cout << "\nUnable to read saved game";

			return;

			}

			// Validates saved stats 


			if (numberOfAnimals < 0 ||
				numberOfAnimals > maxPopulation ||
				savedMonths < 0 ||
				savedMonths > maxMonths ||
				savedDeaths < 0 ||
				savedBirths < 0 ||
				savedMatches < 0) {

				cout << "\nInvalid saved game";

				return;

			}

			// Creates temporary inventory for loaded animals 

			list<shared_ptr<Animal>> loadedAnimals;

			for (int i = 0; i < numberOfAnimals; i++) {

				string species;
				string sex;
				string category;
				int age;
				int health;

				// Reads and validates animal info 

				if (!(loadFile >> species >> sex >> category >> age >> health)) {

					cout << "\nUnable to read saved animal";

					return;
				}

				if (age < 0 || health < 1 || health > 100 ||
					(sex != "Male" && sex != "Female")) {

					cout << "\n Invalid saved animal";

					return;

				}

				// Reconstructs animal with saved characteristics 

				auto loadedAnimal = createAnimal(
					species,
					sex,
					category
				);

				if (loadedAnimal == nullptr) {

					cout << "\nInvalid animal category";

					return;

				}

				loadedAnimal->age = age;
				loadedAnimal->health = health;

				loadedAnimals.push_back(loadedAnimal);


			}

			// Replace current inventory with saved inventory

			animalInventory = loadedAnimals;

			elapsedMonths = savedMonths;
			deadanimals = savedDeaths;
			totalNewborns = savedBirths;
			matingpartners = savedMatches;

			victory = savedVictory;
			defeat = savedDefeat;

			// Closes input and file and confirms if game was loaded

			loadFile.close();

			cout << "\nGame loaded" << endl;

} 

}; 

// Seeds random number generator 

int main()
{
	srand(static_cast<unsigned int>(time(nullptr)));

	int userResponse;

	// Create Ark object

	Ark myArk;

	// Displays interactive menu 

	myArk.createInventory();

	cout << "\nWelcome to Noah's Ark. The world is in dire straights and the remaining animal species are under you care" << endl;


	cout << "\nYour mission is to survive 36 months without any species going extinct. Are you up to the task?" << endl;


	cout << "\nMax Ark Capacity: " << myArk.maxPopulation << endl;

	cout << "\nBeginning Inventory:\n" << endl;

	myArk.displayInventory();

	do {

		cout << "\nYou've been on the ark for " << myArk.elapsedMonths << " months\n";

		cout << "\n1. Let another month pass";
		cout << "\n2. Check animal inventory";
		cout << "\n3. Save game";
		cout << "\n4. Load game";
		cout << "\n5. Quit\n";

		cout << "\nEnter your selection:";

		// Validate user input 

		if (!(cin >> userResponse)) {

			if (cin.eof()) {

				break;

			}

			cin.clear();

			cin.ignore(
				numeric_limits<streamsize>::max(), '\n'
			);

			cout << "\nPlease entera valid integer";

			continue;
		}

		// Processes user selection, displays error if invalid 

		if (userResponse == 1) {

			myArk.passMonth();

		}

		else if (userResponse == 2) {

			cout << "\nChecking animal inventory\n";

			myArk.displayInventory();

			myArk.displayStats();

		}

		else if (userResponse == 3) {

			myArk.saveGame();

		}

		else if (userResponse == 4) {

			myArk.loadGame();

		}

		else if (userResponse == 5) {
			break;

		}
		else {
			cout << "\nEnter a valid selection";
		}

	} while (!myArk.victory && !myArk.defeat);

	// Display final inventory and stats

	cout << "\nFinal Inventory:\n" << endl;

	myArk.displayInventory();

	myArk.displayStats();

	// Display final game inventory and stats 

	if (myArk.victory) {

		cout << "\nCongrats. After 36 painstaking months, you've completed Noah's Ark";

	}
	else if (myArk.defeat) {

		cout << "\nGame Over. A species went extinct. Better luck next time";

	}

	else {

		cout << "\nYou've ended the simulation" << endl;

	}
	cout << endl;

	return 0;
} 