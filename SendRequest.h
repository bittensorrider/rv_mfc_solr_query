#pragma once


#include <iostream>
#include <string>

extern "C" {
#include <curl/curl.h>
}

#pragma comment(lib, "Wldap32.lib")

#ifdef _DEBUG
#pragma comment(lib, "libcurl-d.lib")
#else
#pragma comment(lib, "libcurl.lib")
#endif


//.*==================================================================
//.class: SendRequest
//.desc:
//.
class SendRequest
{
public:
	SendRequest();
	~SendRequest();

public:
	bool do_request(std::string url, std::string& strResponse);
	bool do_request_with_json(std::string url, std::string& jsonField, std::string& strResponse);


};

//.Eof

