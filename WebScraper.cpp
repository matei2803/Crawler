#include "WebScraper.h"

WebScraper::WebScraper(string file):file(file)
{
}

WebScraper::~WebScraper()
{
}

bool WebScraper::is_https_link(const string link)
{
    string https = "https";
    size_t pos = link.find(https);
    return pos != string::npos;
}

void WebScraper::scrape()
{
	ifstream fil(file);
	regex link_regex("<a\\s+[^>]*href=\"([^\"]*)\"", regex_constants::icase);   //case insensitive
	string line;
	while (getline(fil, line))
	{
		smatch match;
		if (regex_search(line, match, link_regex))      //cautarea sablonului specific
		{
            if(is_https_link(match[1]))
			    urls.push_back(match[1].str());
			string sablon = "href";
			size_t pozitie = line.find(sablon);
		}
	}
    sort(urls.begin(), urls.end());                 //sa nu se repete linkuri
    auto last = std::unique(urls.begin(), urls.end());
    urls.erase(last, urls.end());
}

void WebScraper::textParser()
{
    ifstream fil(file);
    string line, title, paragraphs;
    vector<string> img_tags;

    bool found_title = false;                

    while (getline(fil, line))
    {
        if (!found_title && line.find("<title>") != string::npos)   // Caută titlul paginii
        {
            size_t start = line.find("<title>") + 7;
            size_t end = line.find("</title>");
            title = line.substr(start, end - start);
            found_title = true;
        }

        if (line.find("<p>") != std::string::npos)      // Caută toate paragrafele
        {
            paragraphs += "\n";
            size_t start = line.find("<p>") + 3;
            size_t end = line.find("</p>");
            string result = line.substr(start, end - start);
            while (result.find("<a href") != std::string::npos)
            {
                size_t start = line.find("<a");
                size_t end = line.find("\">") + 2;
                if (start > line.size() || end > line.size())
                    throw Exceptii(303, "eroare la continut");
                string link = line.substr(start, end - start);
                size_t pozitie = line.find(link);
                result.replace(pozitie - 3, link.length(), "");
                line.replace(pozitie, link.length(), "");

                string sablon = "</a>";
                size_t pozitie2 = result.find(sablon);
                if (pozitie2 != string::npos)
                {
                    line.replace(pozitie2, sablon.length(), "");
                    result.replace(pozitie2, sablon.length(), "");
                }

            }
            regex pattern("<[^>]*>");
            result = regex_replace(result, pattern, "");

            paragraphs += result;
        }

        size_t img_start = line.find("<img");       // Caută toate etichetele "img"

        while (img_start != string::npos) 
        {
            size_t src_start = line.find("src=", img_start);
            if (src_start != string::npos) {
                size_t src_end = line.find("\"", src_start + 5);
                if (src_end != string::npos) {
                    string src = line.substr(src_start + 5, src_end - src_start - 5);
                    img_tags.push_back(src);
                }
            }
            img_start = line.find("<img", img_start + 1);
        }
    }

    text = "Titlu: " + title + "\nParagrafele: " + paragraphs + "\nEtichete <img>: ";
    int i = 0;
    for (const auto& img : img_tags)
    {
        i++;
        text += "\n" + to_string(i) + ". Image: " + img;
    }
}

string WebScraper::getText()
{
    return text;
}

vector<string> WebScraper::getLinks()
{
    return urls;
}