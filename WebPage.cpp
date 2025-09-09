#include "WebPage.h"

bool WebPage::parent = 0;

WebPage::WebPage(string URL, string file):URL(URL),file(file)
{	
	Crawl = new Crawler(URL, file);
	Scraper = new WebScraper(file);
}

WebPage::~WebPage()
{
}

void WebPage::startCrawler()
{
	if(parent == 0)
	{
		Scraper->textParser();
		content = Scraper->getText();
	}
	Crawl->crawl();
	Scraper->scrape();
	urls = Scraper->getLinks();
	parent = 1;
}

string WebPage::getLinksList()
{
	string list;
	vector<string> links;
	links = Scraper->getLinks();
	int i = 0;
	for (auto it = links.begin(); it != links.end(); it++)
	{
		i++;
		list += to_string(i) + ". Link: " + *it + "\n";
	}
	return list;
}

string WebPage::getContent()
{
	return content;
}

vector<string> WebPage::getUrls()
{
	return urls;
}
