#include "Card.h"
#include<iostream>

Card::Card(const std::string& name, int point, bool isAce) :name(name), point(point), isAce(isAce)
{
	std::cout << "Cardクラスのコンストラクタが呼ばれました" << std::endl;
}

Card::~Card()
{
	std::cout << "Cardクラスのデストラクタが呼ばれました" << std::endl;
}

void Card::Display() const
{
	std::cout << name << "(" << point << ")" << std::endl;
}

int Card::GetPoint() const
{
	return point;
}

bool Card::GetIsAce() const
{
	return isAce;
}
