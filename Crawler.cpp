#include "Crawler.h"
#include "Exceptii.h"

int Crawler::seen = 0;

size_t Crawler::my_write(void* buffer, size_t size, size_t nmemb, void* param)
{
	string& text = *static_cast<string*>(param);
	size_t totalsize = size * nmemb;
	text.append(static_cast<char*>(buffer), totalsize);
	return totalsize; //dimensiunea totala a datelor
}

Crawler::Crawler(string URL, string file):URL(URL), file(file)
{
}

Crawler::~Crawler()
{
}

void Crawler::crawl()
{
	ofstream outf(file);
	string result;
	CURL* curl;
	CURLcode res;
	curl_global_init(CURL_GLOBAL_DEFAULT);	//utilizarea unui proxy
	curl = curl_easy_init();	//sesiune de transfer, creaza obiectul curl si returneaza un pointer
	if (curl) {		//cerere http get
		curl_easy_setopt(curl, CURLOPT_URL, URL.c_str());	//url ul destinatie
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, my_write);	//my_write proceseaza datele de la server si returneaza nr total de bytes //functie callback
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &result);
		//curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);			//sunt afisate informatiile detaliate
		res = curl_easy_perform(curl);	//se incepe transferul cu res verificare daca a functionat
		curl_easy_cleanup(curl);	//eliberarea resurselor din curl
		if (CURLE_OK != res) {	//posibila eroare
			throw Exceptii(404, "eroare la conectare");
		}
	}
	curl_global_cleanup();//toate resursele au fost eliberate

	outf << result;
	outf.close();
	if (seen == 0)
	{
		ofstream outfile("url.html");
		seen++;
		outfile << result;
		outfile.close();
	}
}
