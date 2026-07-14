#include "pch.h"
#include "SendRequest.h"



// Function to handle data received from the server
static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
	((std::string*)userp)->append((char*)contents, size * nmemb);
	return size * nmemb;
}



//.*==================================================================
//.func: SendRequest
//.desc: const and dest...
//.
SendRequest::SendRequest()
{

}

SendRequest::~SendRequest()
{

}

//.*==================================================================
//.func: do_request
//.desc: 
//.
bool SendRequest::do_request(std::string url, std::string& strResponse)
{
	CURL* curl;
    CURLcode res;
    bool bRet = false;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    // Initialize cURL
    curl = curl_easy_init();
    if (curl) {
        // Set the URL
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

#ifdef GD_HTTPS
        // Ignore SSL certificate verification for self-signed certificates
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
#endif
        
        // Set the callback function to handle data received from the server
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

        // Pass the strResponse string to the callback function
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &strResponse);

        // Perform the request, res will get the return code
        res = curl_easy_perform(curl);

        // Check for errors
        if (res != CURLE_OK) {
            std::string strErr = curl_easy_strerror(res);
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }
        else {
            // Print the response data
            // std::cout << strResponse << std::endl;
            bRet = true;
        }

        // Cleanup cURL
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

	return bRet;
}

//.*==================================================================
//.func: do_request
//.desc: 
//.
bool SendRequest::do_request_with_json(std::string url, std::string& jsonField, std::string& strResponse)
{
    CURL* curl;
    CURLcode res;
    bool bRet = false;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_POST, 1L);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonField.c_str());

        struct curl_slist* headers = NULL;
        headers = curl_slist_append(headers, "Content-Type: application/json");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

#ifdef GD_HTTPS
        // Ignore SSL certificate verification for self-signed certificates
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
#endif

        // Set up callback function to capture response
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &strResponse);

        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            std::cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << std::endl;
        }
        else {
            bRet = true;
        }

        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return bRet;
}

//.EOF
