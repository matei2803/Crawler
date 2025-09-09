#pragma once
#include <iostream>
#include <fstream>
#include "WebScraper.h"
#include "Crawler.h"

using namespace std;
class WebPage
{
	WebScraper* Scraper;
	Crawler* Crawl;
	string URL, file, content;
	static bool parent;
	vector<string> urls;
public:
	WebPage(string, string);
	~WebPage();
	void startCrawler();
	string getContent();
	string getLinksList();
	vector<string> getUrls();
};
