#include "iman.h"

struct MemoryStruct {
    char *memory;
    size_t size;
};

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *data) {
    size_t realsize = size * nmemb;
    struct MemoryStruct *mem = (struct MemoryStruct *)data;

    mem->memory = realloc(mem->memory, mem->size + realsize + 1);
    if (mem->memory == NULL) {
        printf("not enough memory (realloc returned NULL)\n");
        return 0;
    }

    memcpy(&(mem->memory[mem->size]), ptr, realsize);
    mem->size += realsize;
    mem->memory[mem->size] = 0;

    return realsize;
}

void strip_html_tags(const char *html) {
    int in_tag = 0;
    while (*html) {
        if (*html == '<') in_tag = 1;
        else if (*html == '>') in_tag = 0;
        else if (!in_tag) putchar(*html);
        html++;
    }
}

void iman(char *argv[]) {
    if (argv[1] == 0) {
        printf("Usage: iman <command>\n");
        return;
    }

    char url[512];
    sprintf(url, "http://man.he.net/?topic=%s&section=all", argv[1]);

    CURL *curl;
    CURLcode res;
    struct MemoryStruct chunk;

    chunk.memory = malloc(1); 
    chunk.size = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);

        res = curl_easy_perform(curl);
        if(res != CURLE_OK) fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        else strip_html_tags(chunk.memory);

        curl_easy_cleanup(curl);
        free(chunk.memory);
    }

    curl_global_cleanup();
}