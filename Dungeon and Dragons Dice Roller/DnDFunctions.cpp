#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

#include "DnDFunctions.h"


void MainMenu()
{
	std::vector<std::string> RollHistory;

	int choice = 0;
	while (choice != 4)
	{
		std::cout << "-----------------------------------------------" << std::endl;
		std::cout << " Welcome To Dungeons and Dragons Dice Roller!" << std::endl;
		std::cout << "-----------------------------------------------" << std::endl;
		std::cout << "1. Roll Dice " << std::endl;
		std::cout << "2. Roll Character Stats" << std::endl;
		std::cout << "3. View Roll History" << std::endl;
		std::cout << "4. Exit" << std::endl;
		std::cin >> choice;

		if (choice == 3)
		{
			VeiwRollHistory(RollHistory);
			std::cout << std::endl;
		}

		if (choice == 2)
		{
			RollCharecterStat();
			std::cout << std::endl;
		}

		if (choice == 1)
		{
			//Variables
			int DiceFaces;
			int NumberofDice;
			int Modifier;
			int RollType;
			system("cls");

			// Prompt Number of Faces 
			while (true)
			{
				std::cout << "- Enter the Amount of Faces for your Dice. (ex... 2,4,6,8,10,12,20) " << std::endl;
				std::cin >> DiceFaces;
				if (std::cin.fail()) //Handles error if they input letter and not numbers
				{
					std::cout << "Please enter a number.\n";
					std::cin.clear();
					std::cin.ignore(1000, '\n');
					system("pause");
					system("cls");
					continue;
				}
				else if (DiceFaces > 1) //Dice cant have sides less than 2
				{
					break;
				}
				else
				{
					std::cout << "Not a valid option" << std::endl;
					system("pause");
					system("cls");
					std::cin.clear();
				}
			}

			// Prompt Number of Dice
			while (true)
			{
				std::cout << "- Enter the Number of the Dice. " << std::endl;
				std::cin >> NumberofDice;
				if (std::cin.fail()) //Handles error if they input letter and not numbers
				{
					std::cout << "Please enter a number.\n";
					std::cin.clear();
					std::cin.ignore(1000, '\n');
					system("pause");
					system("cls");
					continue;
				}
				else if (NumberofDice < 1)
				{
					std::cout << "Not a valid option" << std::endl;
					system("pause");
					system("cls");
					std::cin.clear();
				}
				else
				{
					break;
				}
			}

			// Prompt Modifiers
			while (true)
			{
				std::cout << "- Enter any Roll Modifers (Stat Contribution, such as + 15 from Strenght) " << std::endl;
				std::cin >> Modifier;
				if (std::cin.fail()) //Handles error if they input letter and not numbers
				{
					std::cout << "Please enter a number.\n";
					std::cin.clear();
					std::cin.ignore(1000, '\n');
					system("pause");
					system("cls");
					continue;
				}
				else
				{
					break;
				}
			}

			while (true)
			{
				std::cout << "- Enter Roll Type: 0.None 1. Advantage (Roll Twice take largest), 2.Disadvantage (Roll Twice take smallest),  " << std::endl;
				std::cin >> RollType;
				if (std::cin.fail()) //Handles error if they input letter and not numbers
				{
					std::cout << "Please enter a number.\n";
					std::cin.clear();
					std::cin.ignore(1000, '\n');
					system("pause");
					system("cls");
					continue;
				}
				else if (RollType < 0 or RollType > 2)
				{
					std::cout << "Not a valid option" << std::endl;
					system("pause");
					system("cls");
					std::cin.clear();
				}
				else
				{
					break;
				}
			}

			DiceRoll(DiceFaces, NumberofDice, Modifier, RollType, RollHistory);
		}
	}
	system("cls"); //Clears Screen when Exited
}



void DiceRoll(int DiceFaces, int NumberofDice, int Modifier, int RollType, std::vector<std::string>& RollHistory)
{
	int Total = 0;
	std::cout << std::endl;
	for (int i = 0; i < NumberofDice; i++)
	{
		if (RollType == 1) //Advantage
		{
			int FirstRoll = rand() % DiceFaces + 1;
			int SecondRoll = rand() % DiceFaces + 1;

			std::cout << "Advantage Roll:" << std::endl;
			std::cout << "D" << DiceFaces << " First Roll: " << FirstRoll << std::endl;
			std::cout << "D" << DiceFaces << " Second Roll: " << SecondRoll << std::endl;

			if (FirstRoll > SecondRoll) //If First is larger 
			{
				int DiceTotal = FirstRoll + Modifier;
				Total += DiceTotal;
				std::cout << "D" << DiceFaces << " (Modifier: " << Modifier << ") = " << DiceTotal << std::endl;
			}
			else //If Second is equal or smaller
			{
				int DiceTotal = SecondRoll + Modifier;
				Total += DiceTotal;
				std::cout << "D" << DiceFaces << " (Modifier: " << Modifier << ") = " << DiceTotal << std::endl;
			}
			std::cout << std::endl;
			continue;
		}

		if (RollType == 2) //Disadvantage
		{
			int FirstRoll = rand() % DiceFaces + 1;
			int SecondRoll = rand() % DiceFaces + 1;

			std::cout << "Disadvantage Roll:" << std::endl;
			std::cout << "D" << DiceFaces << " First Roll: " << FirstRoll << std::endl;
			std::cout << "D" << DiceFaces << " Second Roll: " << SecondRoll << std::endl;

			if (FirstRoll < SecondRoll) //If First is smaller or equal 
			{
				int DiceTotal = FirstRoll + Modifier;
				Total += DiceTotal;
				std::cout << "D" << DiceFaces << " (Modifier: " << Modifier << ") = " << DiceTotal << std::endl;
			}
			else //If Second is equal or smaller
			{
				int DiceTotal = SecondRoll + Modifier;
				Total += DiceTotal;
				std::cout << "D" << DiceFaces << " (Modifier: " << Modifier << ") = " << DiceTotal << std::endl;
			}
			std::cout << std::endl;
			continue;
		}

		else //None
		{
			int Roll = rand() % DiceFaces + 1; //Rolls Dice for any number of faces
			if (Modifier != 0)
			{
				int DiceTotal = Roll + Modifier;
				std::cout << "D" << DiceFaces << " Roll: " << Roll << std::endl;
				std::cout << "D" << DiceFaces << " (Modifier: " << Modifier << ") = " << DiceTotal << std::endl;
				Total += DiceTotal;
				std::cout << std::endl;
			}
			else
			{
				std::cout << "D" << DiceFaces << " Roll: " << Roll << std::endl;
				Total += Roll;
			}
		}
	}

	// Add Roll to History
	RollHistory.push_back(std::to_string(NumberofDice) + "D" + std::to_string(DiceFaces) + " (mod " + std::to_string(Modifier) + ") = " + std::to_string(Total));
	// Format: 6D4 (mod 7) = 27
}

void RollCharecterStat()
{
	std::cout << "\n --+- Rolling New Character Stats -+--" << std::endl;

	for (int stat = 1; stat <= 6; stat++)
	{
		if (stat == 1) std::cout << "Strength:   ";
		else if (stat == 2) std::cout << "Dexterity:   ";
		else if (stat == 3) std::cout << "Constitution:   ";
		else if (stat == 4) std::cout << "Intelligence:   ";
		else if (stat == 5) std::cout << "Wisdom:   ";
		else if (stat == 6) std::cout << "Charisma:   ";

		int statSum = 0;
		int lowestRoll = 7;

		std::cout << "[ ";
		for (int d = 0; d < 4; d++)
		{
			int roll = rand() % 6 + 1;
			std::cout << roll << " ";
			statSum += roll;

			if (roll < lowestRoll)
			{
				lowestRoll = roll;
			}
		}
		int finalStat = statSum - lowestRoll;
		std::cout << " ] (Dropped " << lowestRoll << ") -> Total: " << finalStat << std::endl;
	}
}

void VeiwRollHistory(std::vector<std::string> RollHistory)
{
	std::cout << "\n --+- Roll History -+--" << std::endl;
	if (RollHistory.empty())
	{
		std::cout << "No Data" << std::endl;
	}
	else
	{
		for (int i = 0; i < RollHistory.size(); i++)
		{
			std::cout << (i + 1) << ". " << RollHistory[i] << std::endl;
		}
	}
}
