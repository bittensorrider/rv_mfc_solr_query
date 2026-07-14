// pch.h: This is a precompiled header file.
// Files listed below are compiled only once, improving build performance for future builds.
// This also affects IntelliSense performance, including code completion and many code browsing features.
// However, files listed here are ALL re-compiled if any one of them is updated between builds.
// Do not add files here that you will be updating frequently as this negates the performance advantage.

#ifndef PCH_H
#define PCH_H

// add headers that you want to pre-compile here
#include "framework.h"

#include <iostream>
#include <string>

extern "C" {
	#include <curl/curl.h>
}

//. for jsonCPP
#include "json/json.h"
#include <iostream>
#include <memory>


#pragma comment(lib, "Wldap32.lib")

#ifdef _DEBUG
	#pragma comment(lib, "libcurl-d.lib")
	#pragma comment(lib, "jsoncpp_static.lib")
#else
	#pragma comment(lib, "libcurl.lib")
	#pragma comment(lib, "jsoncpp_static.lib")
#endif

// #define GD_HTTPS

#ifdef GD_HTTPS
	#define GD_SERVER_ADDR	"https://45.23.20.1:2024"
#else
	#define GD_SERVER_ADDR	"http://45.23.20.1:2024"
#endif


#endif //PCH_H
