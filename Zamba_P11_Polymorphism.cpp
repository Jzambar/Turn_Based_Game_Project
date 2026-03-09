// Name: Jacob Zambardino
// Date: Nov. 13, 2025
// Program Description:
/* This program is a game where you control two characters, a Mage and a Warrior
*  to fight agaisnt Hogger, a famous Gnoll chieftan. The warrior and mage have a
*  special attack that requires a resource (Rage/Mana). They also have different stats
*  and can either perform an attack, or a heal. Once both warrior and mage die or Hogger
*  is defeated (health=0) the game is over.
*/

#include<iostream>
#include<string>
#include<ctime>
#include<cstdlib>
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

using namespace std;

class GameCharacter { // Base class for all characters
public:
	// Pure virtual functions
	virtual int attack() = 0;
	virtual int attack(string s) = 0;
	virtual int heal() = 0;
	virtual int getHealth() = 0;
	virtual int getPotions() = 0;
	virtual void damageTake(int dmg) = 0;
	virtual void damageHeal(int dmg) = 0;

	// Virtual functions with defaults
	virtual string getName()
	{
		return "Character";
	}
	virtual int getArmor()
	{
		return 0; 
	}
	virtual int getRage() 
	{ 
		return 0; 
	} 
	virtual int getMana() 
	{
		return 0; 
	}
	virtual void manaRegen()
	{
		return; 
	}
	virtual bool monsterHeal()
	{
		return false; 
	}
	virtual int enrage()
	{
		return 0; 
	}
private:
};


class ScreenStyle { // Basic screen functions
public:
	void setColor(int color)
		//  --------------   setColor(FG | BG) ---------------------------
	{	// Sets the console foreground(text): FG and background colors: BG
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
	}

	void clearScreen()
	{
		cout << "\033[2J\033[1;1H"; // ANSI Escape codes
	}
};


class Warrior : public GameCharacter { // Warrior Class
public:
	Warrior()
	{
		name = "Warrior";
		maxHeal = rand() % (35 - 30 + 1) + 30; // Max and Min heal are determined for all potions
		minHeal = rand() % (15 - 10 + 1) + 10;
		health = 100;
		rage = rNum = critNum = 0;
		potions = rand() % (3 - 1 + 1) + 1;
		maxDmg = rand() % (12 - 8 + 1) + 8; // Warrior does less damage than Mage.
		minDmg = rand() % (5 - 1 + 1) + 1;
		armor = rand() % (8 - 4 + 1) + 4; // Warrior armor adds damage reduction.
	}

	void rageCheck()
	{
		if (rage > 100) // Rage check, capped at 100
		{
			rage = 100;
		}
	}

	int attack() // Regular attack
	{
		rNum = rand() % (maxDmg - minDmg + 1) + minDmg;
		critNum = rand() % (15 - 1 + 1) + 1; // 6.67 % chance to Crit or Miss

		if (critNum == 15) // Crit
		{
			cout << "\n\t!! Critical Hit !!" << endl;
			rage += 10;
			rageCheck();
			return rNum * 2;
		}
		else if (critNum == 1) // Miss
		{
			cout << "\n\t!! Attack Missed !!" << endl;
			return 0;
		}
		else 
		{
			rage += 5;
			rageCheck();
			return rNum;
		}
	}

	int attack(string s) // Special Attack
	{
		rage -= 10; // Rage cost for Heroic Strike
		return attack() + 8;
	}

	int heal()
	{
		potions--;
		rNum = rand() % (maxHeal - minHeal + 1) + minHeal;
		critNum = rand() % (15 - 1 + 1) + 1;
		if (critNum == 15)  // 6.67 % chance to Crit
		{
			cout << "\n\t!! Critical Heal !!" << endl;
			return (rNum * 2);
		}
		else // Cannot miss a potion heal, if not crit returns regular heal.
		{
			return rNum;
		}
	}

	void damageHeal(int dmg) // Healing function
	{
		health += dmg;
		if (health > 100)
		{
			health = 100;
		}
	}

	void damageTake(int dmg) // Damage function
	{
		health -= dmg;
		if (health < 0)
		{
			health = 0;
			cout << "\n\tYour Warrior has fallen..." << endl;
		}
	}

	// Get functions
	string getName()
	{
		return name;
	}

	int getHealth()
	{
		return health;
	}

	int getRage()
	{
		return rage;
	} 

	int getArmor()
	{
		return armor;
	}

	int getPotions()
	{
		return potions;
	}
private:
	int rNum, critNum, health, potions, maxDmg, minDmg, armor, maxHeal, minHeal, rage;
	string name;
};


class Mage : public GameCharacter { // Mage Class
public:
	Mage()
	{
		name = "Mage";
		maxHeal = rand() % (35 - 30 + 1) + 30;
		minHeal = rand() % (15 - 10 + 1) + 10;
		health = mana = 100;				  // Mage has mana for ability
		potions = rand() % (3 - 1 + 1) + 1;
		maxDmg = rand() % (20 - 18 + 1) + 18; // Mage does more damage than the warrior
		minDmg = rand() % (10 - 5 + 1) + 5;   // has 0 armor.
		armor = 0;
	}

	void manaRegen() // Occurs each turn in Play class, display()
	{
		mana += rand() % (8 - 3 + 1) + 3; // 3 - 8 mana regen.
		if (mana > 100)
		{
			mana = 100;
		}
	}

	int attack() // Regular attack
	{
		rNum = rand() % (maxDmg - minDmg + 1) + minDmg;
		critNum = rand() % (15 - 1 + 1) + 1; // 6.67 % chance to Crit or Miss
		if (critNum == 15) // Crit
		{
			cout << "\n\t!! Critical Hit !!" << endl;
			return rNum * 2;
		}
		else if (critNum == 1) // Miss
		{
			cout << "\n\t!! Attack Missed !!" << endl;
			return 0;
		}
		else 
		{
			return rNum;
		}
	}

	int attack(string s) // Special attack
	{
		mana -= 45; // mana cost for Fireball
		rNum = rand() % (40 - 10 + 1) + 10; // Fireball can hit 10 - 40 dmg 
		critNum = rand() % (15 - 1 + 1) + 1; // 6.67 % chance to Crit or Miss
		if (critNum == 15) // Crit
		{
			cout << "\n\t!! Critical Hit !!" << endl;
			return rNum + 15;
		}
		else if (critNum == 1) // Miss
		{
			cout << "\n\t!! Fireball Missed !!" << endl;
			return 0;
		}
		else 
		{
			return rNum;
		}
	}

	int heal()
	{
		potions--;
		rNum = rand() % (maxHeal - minHeal + 1) + minHeal;
		critNum = rand() % (15 - 1 + 1) + 1;
		if (critNum == 15)  // 6.67 % chance to Crit
		{
			cout << "\n\t!! Critical Heal !!" << endl;
			return (rNum * 2);
		}
		else // Cannot miss a potion heal, if not crit returns regular heal.
		{
			return rNum;
		}
	}

	void damageHeal(int dmg)
	{
		health += dmg;
		if (health > 100)
		{
			health = 100;
		}
	}

	void damageTake(int dmg)
	{
		health -= dmg;
		if (health <= 0)
		{
			health = 0;
			cout << "\n\tYour Mage has fallen..." << endl;
		}
	}

	// Get functions
	string getName()
	{
		return name;
	}

	int getHealth()
	{
		return health;
	}

	int getMana()
	{
		return mana;
	}

	int getArmor()
	{
		return armor;
	}

	int getPotions()
	{
		return potions;
	}
private:
	int rNum = 0, critNum = 0;
	int health, potions, maxDmg, minDmg, armor, maxHeal, minHeal, mana;
	string name;
};


class Hogger : public GameCharacter {
public:
	Hogger()
	{
		maxHeal = rand() % (35 - 30 + 1) + 30; // Max and Min heal are determined for all potions
		minHeal = rand() % (15 - 10 + 1) + 10;
		health = 100;
		potions = rand() % (8 - 4 + 1) + 4;
		maxDmg = rand() % (50 - 40 + 1) + 40;
		minDmg = rand() % (30 - 20 + 1) + 20;
		rNum = critNum = 0;
	}

	bool monsterHeal() // Determines whether or not Hogger heals
	{
		rNum = rand() % (5 - 1 + 1) + 1;
		if (rNum >= 3 && potions > 0)
		{
			return true;
		}
		else
			return false;
	}

	int heal()
	{
		potions--;
		rNum = rand() % (maxHeal - minHeal + 1) + minHeal;
		critNum = rand() % (15 - 1 + 1) + 1;
		if (critNum == 15)  // 6.67 % chance to Crit
		{
			cout << "\n\t!! Critical Heal !!" << endl;
			return (rNum * 2);
		}
		else // Cannot miss a heal, if no crit, returns regular heal.
		{
			return rNum;
		}
	}

	int enrage() // Performs an enrage attack or regular attack
	{
		if ((rand() % (123 - 0 + 1) + 0) >= 87) // %29.84 Chance
		{
			cout << "\n\n\tHogger is enraged from the battle!";
			return attack("enraged");
		}
		else
		{
			return attack();
		}
	}

	int attack() // Regular Attack
	{
		rNum = rand() % (maxDmg - minDmg + 1) + minDmg;
		critNum = rand() % (15 - 1 + 1) + 1; // 6.67 % chance to Crit or Miss
		if (critNum == 15) // Crit
		{
			cout << "\n\t!! Critical Hit !!" << endl;
			return rNum * 2;
		}
		else if (critNum == 1) // Miss
		{
			cout << "\n\t!! Attack Missed !!" << endl;
			return 0;
		}
		else // Regular hit
		{
			return rNum;
		}
		
	}

	int attack(string special) // Enraged
	{
		return attack() + 10;
	}

	void damageHeal(int dmg) // Healing function
	{
		health += dmg;
		if (health > 100)
		{
			health = 100;
		}
	}

	void damageTake(int dmg) // Damage function
	{
		health -= dmg;
		if (health <= 0)
		{
			health = 0;
		}
	}

	// Get functions
	int getHealth()
	{
		return health;
	}

	int getPotions()
	{
		return potions;
	}
private:
	int rNum, critNum, health, potions, maxDmg, minDmg, maxHeal, minHeal;
	
};


class ErrorCheck : public ScreenStyle { // Error checking class for user input
public:
	ErrorCheck()
	{
		choice = ' ';
		inputErr = false;
		input = {};
	}

	char userInput(GameCharacter* characters, int a)
	{
		choice = ' ';
		do {
			cout << "\n Enter Selection: ";
			cin >> input;
			if (input.length() != 1)
			{
				inputErr = true;
				cin.clear();
				cin.ignore(100, '\n');
			}
			else
			{
				choice = input[0];
			}

			switch (choice)
			{
			// Attacking 
			case 'a':
			case 'A':
				inputErr = false;
				return choice;
			// Healing
			case 'h':
			case 'H':
				if (characters->getPotions() == 0)
				{
					inputErr = true;
					errorMsg("noHeals");
					break;
				}
				inputErr = false;
				return choice;
			// Special Attacks
			case 's':
			case 'S':
				if (a == 0 && characters->getRage() < 10) // Rage check
				{
					inputErr = true;
					errorMsg("noRage");
					break;
				}
				else if (a == 1 && characters->getMana() < 45) // Mana check
				{
					inputErr = true;
					errorMsg("noMana");
					break;
				}
				inputErr = false;
				return choice;
			// Default option if user doesn't input a correct choice.
			default:
				errorMsg("invalid");
				inputErr = true;
				break;
			}
		} while (inputErr == true);
	}

	void errorMsg(string msg) // Various error messages
	{
		if (msg == "noHeals")
		{
			cout << "\n\tOut of potions!" << endl;
			cout << "\tMake another choice..." << endl;
		}
		else if (msg == "noRage")
		{
			cout << "\n\tNot enough rage!" << endl;
			cout << "\tHogger laughs at your lack of intelligence." << endl;
		}
		else if (msg == "noMana")
		{
			cout << "\n\tNot enough mana!" << endl;
			cout << "\tHogger cackles ar your lack of spirit." << endl;
		}
		else
		{
			cout << "\n\tInvalid input." << endl;
			cout << "\tHogger can smell your fear..." << endl;
		}
	}

private:
	bool inputErr;
	char choice;
	string input;
};


class Play : public ScreenStyle { // Main Play class
public:
	Play()
	{	// Dynamic chracters Array - Defined in private 
		characters[0] = new Warrior; // Warrior
		characters[1] = new Mage;    // Mage
		characters[2] = new Hogger;  // Hogger
		ec = new ErrorCheck; // ErrorCheck object for input validation
		rounds = 1; // Round counter
		option = {}; // User option input
		burnCheck = false; // Burn damage check for Fireball
		hP = aP = target = burn = 0; // Various helper variables
		// hP = heal points, aP = attack points
	}

	~Play() // Destructor, getting rid of dynamic memory
	{
		delete[] characters;
		delete ec;
	}

	int getBurnDmg() // <---- Helper functions below for use in display() ----V
	{
		return rand() % (8 - 5 + 1) + 5;
	}

	void output(string type) // Various output messages
	{
		if (type == "warrior")
		{
			cout << "\n\tHogger swings his Cold Iron Pick-Axe!" << endl;
			cout << "\tHe attacks the warrior for " << (aP) << " damage." << endl;
			cout << "\tThe Warrior's armor deflects " << characters[0]->getArmor() << " damage!" << endl;
		}
		else if (type == "mage")
		{
			cout << "\n\tHogger swings his Cold Iron Pick-Axe!" << endl;
			cout << "\tHe attacks the mage for " << aP << " damage." << endl;
		}
		else if (type == "attack")
		{
			cout << "\n\tYou attack Hogger!" << endl;
			cout << "\tYou hit the hideous creature for " << aP << " damage" << endl;
		}
		else if (type == "heroic")
		{
			cout << "\n\tYou perform a Heroic Strike!" << endl;
			cout << "\tYou hit Hogger for " << aP << " damage" << endl;
		}
		else if (type == "fireball")
		{
			cout << "\n\tYou cast a Fireball dealing " << aP << " damage." << endl;
		}
		else if (type == "heals")
		{
			cout << "\n\tYou heal for " << hP << " points" << endl;
			cout << "\t...You are so dead." << endl;
		}
		else if (type == "both")
		{
			cout << "\n\tHogger goes into a frenzy!" << endl;
			cout << "\tHe attacks the whole party for " << aP << " damage." << endl;
			cout << "\tThe Warrior's armor deflects " << characters[0]->getArmor() << " damage!" << endl;
		}
		else if (type == "title")
		{
			cout << "___________________________________________________________________" << endl << endl;
			cout << " You control a Warrior and a Mage" << endl;
			cout << " --------------------------------------------------------" << endl;
			cout << " Your adversary: Hogger, an elite Gnoll with a heart of gold." << endl;
		}
		else // default is main Status Board
		{
			cout << "___________________________________________________________________" << endl << endl;
			cout << "\t\t\tRound " << rounds << endl << endl;
			cout << " |Warrior's Health: " << characters[0]->getHealth() << "\t |Mage's Health: "
				<< characters[1]->getHealth() << "\t|Hogger's Health: " << characters[2]->getHealth() << endl;
			cout << " |Rage: " << characters[0]->getRage() << "/100" << "\t\t |Mana: " << characters[1]->getMana() << endl;
			cout << " |Warrior Potions: " << characters[0]->getPotions() << "\t |Mage Potions:" << characters[1]->getPotions()
				<< "\t|Hogger's Potions: " << characters[2]->getPotions() << endl << endl;
			cout << "(a): Attack" << endl;
			cout << "(h): Healing Potion" << endl;
			cout << "(s): Special Attack" << endl;
			cout << "(Warrior = Heroic Strike) -- (Mage = Fireball)" << endl;
			cout << "___________________________________________________________________" << endl;
		}
	}

	void multi_attack() // Hogger's multi-attack function
	{
		if (target >= 87 && characters[0]->getHealth() > 0 && characters[1]->getHealth() > 0) 
		{	// Hogger attacks BOTH targets
			output("both");
			for (int a = 0; a < 2; a++)
			{
				characters[a]->damageTake((aP - characters[a]->getArmor()));
			}
		}
		else if (target >= 41 && characters[0]->getHealth() > 0) // Hogger attacks Warrior
		{
			output("warrior");
			characters[0]->damageTake((aP - characters[0]->getArmor()));
		}
		else if (target >= 0 && characters[1]->getHealth() > 0) // Hogger attacks Mage
		{
			output("mage");
			characters[1]->damageTake(aP);
		}
		else // Only hits the remaining player.
		{
			if (characters[0]->getHealth() > 0 && aP)
			{
				output("warrior");
				characters[0]->damageTake((aP - characters[0]->getArmor()));
			}
			else
			{
				if (aP != 0)
				{
					output("mage");
					characters[1]->damageTake(aP);
				}
			}
		}
	}

	void hoggerTurn() // Hogger's turn function
	{
		if (characters[2]->getHealth() > 0) // Hogger is alive
		{
			cout << "\n\tIt is now Hogger's turn!" << endl;
		}

		if (burnCheck == true) // Burn check for persistent burn damage.
		{
			aP = getBurnDmg();
			characters[2]->damageTake(aP);
			cout << "\n\tHogger is still on fire and takes " << aP << " burn damage." << endl;
			if (characters[2]->getHealth() <= 0) // Hogger defeated by burn damage
			{
				cout << "\n\tHogger burnt to death" << endl;
				cout << "\tWhat a way to go..." << endl;
				exit(1);
			}
			burn--;
		}

		aP = 0; // Resets attack power for Hogger's turn.
		target = (rand() % (123 - 0 + 1) + 0); // Generates a number (0-123) for target of attack.

		if (characters[2]->getHealth() <= 50 && characters[2]->monsterHeal() == true)
		{	// Hogger may heal if below 50 health
			hP = characters[2]->heal();
			characters[2]->damageHeal(hP);
			cout << "\n\tHogger drinks a potion and heals for " << hP << "!" << endl;
		}
		else if (characters[2]->getHealth() <= 30) // Hogger health < 30
		{
			aP = characters[2]->enrage(); // returns an enrage attack or regular attack
		}
		else
		{
			aP = characters[2]->attack(); // Regular attack
		}

		if (aP != 0) // If Hogger's attack doesn't miss
		{
			multi_attack(); // Hits both or either Mage, Warrior
		}
	}

	void display() // ---------- Main game loop ----------
	{	
		// Main title: doesn't loop
		output("title");
		while ((characters[0]->getHealth() > 0 || characters[1]->getHealth() > 0) && characters[2]->getHealth() > 0)
		{
			output("Status Board"); // Main status board with round info
			// Player turns
			for (int a = 0; a < 2; a++)
			{
				if (characters[a]->getHealth() <= 0)
				{
					continue;
				}

				if (a == 0)
				{
					cout << "\n\tWarrior's Turn!" << endl;
				}
				else
					cout << "\n\tMage's Turn!" << endl;

				option = ec->userInput(characters[a], a); // Get user input with error checking.
				// the second parameter 'a' indicates which character is playing (0=Warrior, 1=Mage)

				// Player Action
				if (option == 'a' || option == 'A')
				{ // Attack action
					aP = characters[a]->attack();
					characters[2]->damageTake(aP);
					clearScreen();
					output("Status Board");
					if (aP != 0)
					{
						output("attack");
					}
				}
				else if (option == 'h' || option == 'H')
				{ // Healing action
					hP = characters[a]->heal();
					characters[a]->damageHeal(hP);
					clearScreen();
					output("Status Board");
					output("heals");
				}
				else if (option == 's' || option == 'S')
				{ // Special Attack action
					aP = characters[a]->attack("special");
					if(a ==0)
						output("heroic");
					else
						output("fireball");
					characters[2]->damageTake(aP);
					// Fireball
					if (a == 1 && aP != 0) 
					{
						clearScreen();
						output("Status Board");
						output("fireball");
						burn += 3;
					}
					else // Heroic Strike
					{
						if(aP != 0)
						{
							clearScreen();
							output("Status Board");
							output("heroic");
						}
					}
				}
				if(characters[2]->getHealth() <= 0) // Hogger defeated
				{
					cout << "\n\tYou brutishly slay Hogger" << endl;
					cout << "\tWhat kind of monster are you..." << endl;
					exit(1);
				}
			}
			// Monster turn
			hoggerTurn();

			// End of Round checks
			if (burn > 0) 
			{
				burnCheck = true;
			}
			else
			{
				burnCheck = false;
			}
			
			if (characters[0]->getHealth() <= 0 && characters[1]->getHealth() <= 0) // Both dead
			{
				cout << "\n\tHogger has defeated your party and cackles offensively." << endl;
				exit(1);
			}
			else
			{
				characters[1]->manaRegen(); // Mage mana regen at end of round
				rounds++;
			}
		}
	}
private:
	bool burnCheck;
	char option;
	int rounds, hP, aP, target, burn;
	GameCharacter* characters[3];
	ErrorCheck* ec;
};


int main()
{
	srand(static_cast<unsigned int>(time(0))); // Random Seed generator
	Play start;
	ScreenStyle style;
	//PlaySound(TEXT("Battle.wav"), NULL, SND_FILENAME | SND_LOOP | SND_ASYNC); // Background Music
	style.setColor(14 | 0); // Background Color
	start.display(); // Game Start
}