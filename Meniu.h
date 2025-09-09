#pragma once
#include <iostream>
#include "StartEngine.h"
using namespace std;

class Meniu
{
private:
	StartEngine* page;
	string link;
public:
	Meniu() {};
	void insertLink();
	string findWord();
	string printContent();
	string printLinks();
	string printAllLinks();
	void continueCrawl();
	void startPage();
};

