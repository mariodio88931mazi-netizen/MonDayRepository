#include "Card.h"
#include<iostream>

Card::Card(const std::string& name, int point, bool isAce)
    : name(name), point(point), isAce(isAce)
{
    static bool isFirst = true;

    if (isFirst)
    {
        std::cout << "Cardクラスのコンストラクタが呼ばれました" << std::endl;
        isFirst = false;
    }
}

Card::~Card()
{
    static bool isFirst = true;

    if (isFirst)
    {
        std::cout << "Cardクラスのデストラクタが呼ばれました" << std::endl;
        isFirst = false;
    }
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
