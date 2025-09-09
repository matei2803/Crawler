#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include <regex>
#include "WebPage.h"
using namespace std;

class StartEngine
{
private:
	WebPage* Page;
	static vector<string> allUrl;
	string URL, depth, keyword, file, content;
	vector<string> urls;
	void createFile();
public:
	StartEngine(string);
	StartEngine(string, bool);
	~StartEngine();
	void again();
	void start();
	string findKeyword();
	string getContent();
	string getLinks();
	string getdepth();
	vector<string> getUrls();
	vector<string> getAllUrls();
};
