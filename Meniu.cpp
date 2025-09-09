#include "Meniu.h"

void Meniu::insertLink()
{
	cout << "Introdu linkul: ";
	cin >> link;
	cout << endl;
	page = new StartEngine(link);
	page->start();
}

string Meniu::findWord()
{
	return page->findKeyword();
}

string Meniu::printContent()
{
	return page->getContent();
}

string Meniu::printLinks()
{
	return page->getLinks();
}

string Meniu::printAllLinks()
{
	int i = 0;
	string text;
	vector<string> allurl = page->getAllUrls();
	for (auto it = allurl.begin(); it != allurl.end(); it++)
	{
		i++;
		text += "\n" + to_string(i) + ". Link: " + *it;
	}
	return text;
}

void Meniu::continueCrawl()
{
	string depth = page->getdepth();
	for (int j = 1; j < stoi(depth); j++)
	{
			page->again();
	}
}

void Meniu::startPage()
{
	system("start url.html");
}