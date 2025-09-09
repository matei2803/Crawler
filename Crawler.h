#pragma once
#define CURL_STATICLIB
#include <iostream>
#include <curl.h>
#include <fstream>
#include <vector>

using namespace std;

class Crawler
{
private:
	string URL, file;
	static int seen;
	static size_t my_write(void*, size_t, size_t, void*);
public:
	Crawler(string, string);
	~Crawler();
	void crawl();
};
