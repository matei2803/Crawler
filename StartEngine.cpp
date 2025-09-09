#include "StartEngine.h"

vector<string> StartEngine::allUrl;

StartEngine::StartEngine(string URL):URL(URL)
{
	this->createFile();
	Page = new WebPage(URL, file);
	Page->startCrawler();
	content = Page->getContent();
	urls = Page->getUrls();
	allUrl.insert(allUrl.end(), urls.begin(), urls.end());
}

StartEngine::StartEngine(string URL, bool visited): URL(URL)
{
	file = "repeat.txt";
	Page = new WebPage(URL, file);
	Page->startCrawler();
	urls = Page->getUrls();
	allUrl.insert(allUrl.end(), urls.begin(), urls.end());
}

StartEngine::~StartEngine()
{
}

void StartEngine::again()
{
	for (auto it = urls.begin(); it != urls.end(); it++)
	{
		StartEngine* page = new StartEngine(*it, 1);
	}
}

string StartEngine::findKeyword()
{
	if (keyword.size() == 0)
		return "";
	cout << "\"" << keyword << "\" se gaseste in continut:\n";
	string paragrafe = content;
	if (content.find("Paragrafele: ") != string::npos)
	{
		size_t start = content.find("Paragrafele: ") + 13;
		size_t end = content.find("Etichete");
		string paragrafe = content.substr(start, end - start);
		
		size_t pos = paragrafe.find(keyword);
		while (pos != std::string::npos)
		{
			paragrafe.replace(pos, keyword.length(), "\033[47m\033[34m" + keyword + "\033[0m");
			pos = paragrafe.find(keyword, pos + keyword.length() + 9);
		}
		return paragrafe;
	}
}

string StartEngine::getLinks()
{
	string text;
	int i = 0;
	for (auto it = urls.begin(); it != urls.end(); it++)
	{
		i++;
		text +="\n" + to_string(i) + ". Link: " + *it;
	}

	return text;
}

void StartEngine::start()
{
	cout << "Care va fi adancimea?\n";
	cin >> depth;
	cout << "Cauti un cuvant cheie?(y/n)\n";
	string ans;
	cin >> ans;
	if (ans == "y")
	{
		cout << "Care este cuvantul pe care vrei sa l cauti?\n";
		cin >> keyword;
	}
}

void StartEngine::createFile()
{
	regex pattern("https://(\\w+\\.\\w+)", regex_constants::icase);
	smatch matches;
	if (regex_search(URL, matches, pattern)) 
	{
		string domain = matches[1].str();
		if(domain.find("www.") != std::string::npos)
			domain = domain.substr(4);
		else
		{
			size_t pos_last = domain.find_last_of(".");
			if (pos_last != string::npos)
				domain = domain.substr(0, pos_last);
		}
		file = domain + ".html";
	}
}

string StartEngine::getContent()
{
	return content;
}

string StartEngine::getdepth()
{
	return depth;
}

vector<string> StartEngine::getUrls()
{
	return urls;
}

vector<string> StartEngine::getAllUrls()
{
	return allUrl;
}

