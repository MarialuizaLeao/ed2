#ifndef NO_URL_H
#define NO_URL_H

#include <string>
#include <regex>


using namespace std;

class No_url
{
	public:
		No_url(string url);

	private:
		string url;
		int n_barras;
		No_url *proximo_url;
	friend class No_host;
};

#endif