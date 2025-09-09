#pragma once
#include <iostream>
using namespace std;
class Exceptii
{
private:
	int id;
	string msg;
public:
	Exceptii(int, string);
	string getMsg();
};
