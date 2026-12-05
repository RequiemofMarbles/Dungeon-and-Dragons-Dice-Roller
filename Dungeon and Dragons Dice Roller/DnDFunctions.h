#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

void MainMenu();
void DiceRoll(int DiceFaces, int NumberofDice, int Modifier, int RollType, std::vector<std::string>& RollHistory);
//Note Modifier is Stat Gain to Rolls, While Type is for advantage, disadvantage, etc.
void RollCharecterStat();
void VeiwRollHistory(std::vector<std::string> RollHistory);
