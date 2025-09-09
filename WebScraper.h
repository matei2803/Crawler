#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <regex>
#include "Exceptii.h"

using namespace std;

class WebScraper
{
private:
	vector<string> urls;
	string file, text;
	bool is_https_link(const string);
public:
	WebScraper(string);
	~WebScraper();
	void scrape();
	void textParser();
	string getText();
	vector<string> getLinks();
};
