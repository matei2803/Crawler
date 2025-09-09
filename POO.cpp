#include <iostream>
#include "Meniu.h"

using namespace std;

int main()
{
	Meniu* meniu = new Meniu();
	try
	{
		meniu->insertLink();
		cout << meniu->findWord();
		cout << meniu->printContent();
		cout << "\n\nLinks:\n";
		cout << meniu->printLinks();
		meniu->continueCrawl();
		cout << "\n\n\nToate linkurile: \n";
		cout << meniu->printAllLinks();
		meniu->startPage();
	}
	catch (Exceptii& e)
	{
		cout << "\n" << e.getMsg() << "\n";
	}
}
