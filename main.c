#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
200 - OK (успешный запрос)
201 - Created (ресурс успешно создан)
400 - Bad Request (некорректный запрос клиента)
401 - Unauthorized (требуется авторизация)
403 - Forbidden (доступ запрещен)
404 - Not Found (страница не найдена)
500 - Internal Server Error (внутренняя ошибка сервера)
501 - Not Implemented (сервер не поддерживает метод)
502 - Bad Gateway (ошибка шлюза/прокси)
503 - Service Unavailable (сервис временно недоступен)
*/

int main() {
    srand(time(NULL));

    int codes[] = {200, 201, 400, 401, 403, 404, 500, 501, 502, 503};
    char *methods[] = {"GET", "POST", "PUT", "PATCH", "DELETE"};
    char *urls[] = {"/", "/index.html", "/api/users", "/login", "/images/logo.png", "/cart", "/about"};
    char *agents[] = {
        "Mozilla/5.0 (X11; Linux x86_64)",
        "Google Chrome/120.0",
        "Opera/105.0",
        "Safari/17.0",
        "Internet Explorer/11.0",
        "Microsoft Edge/120.0",
        "Crawler and bot",
        "Library and net tool"
    };

    time_t now = time(NULL);
    char filename[32];
    char date_str[64];

    
    for (int day = 4; day >= 0; day--) {
        sprintf(filename, "nginx_%d.log", day + 1);
        FILE *f = fopen(filename, "w");
        if (!f) {
            printf("Ошибка создания файла %s\n", filename);
            return 1;
        }

        
        time_t day_start = now - day * 86400;
        struct tm *tm_info = localtime(&day_start);
        tm_info->tm_hour = 0;
        tm_info->tm_min = 0;
        tm_info->tm_sec = 0;
        day_start = mktime(tm_info);

        
        int records = rand() % 901 + 100;
        int step = 86400 / records;

        for (int i = 0; i < records; i++) {
            time_t rec_time = day_start + i * step + (rand() % step);
            struct tm *t = localtime(&rec_time);
            strftime(date_str, sizeof(date_str), "%d/%b/%Y:%H:%M:%S +0000", t);

            int ip1 = rand() % 223 + 1;
            int ip2 = rand() % 256;
            int ip3 = rand() % 256;
            int ip4 = rand() % 256;

            char *method = methods[rand() % 5];
            char *url = urls[rand() % 7];
            int code = codes[rand() % 10];
            int bytes = rand() % 5000 + 100;
            char *agent = agents[rand() % 8];

            
            fprintf(f, "%d.%d.%d.%d - - [%s] \"%s %s HTTP/1.1\" %d %d \"-\" \"%s\"\n",
                    ip1, ip2, ip3, ip4, date_str, method, url, code, bytes, agent);
        }

        fclose(f);
    }

    return 0;
}
