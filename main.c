#include "patient.h"
#ifdef _WIN32
  #include <winsock2.h>
  #pragma comment(lib, "ws2_32.lib")
#else
  #include <unistd.h>
  #include <arpa/inet.h>
#endif

static Patient* active_consult = NULL;
static int auto_id = 101;

// Helper to extract query parameters (e.g., ?name=Aarav&age=24)
void get_param(const char* query, const char* key, char* out) {
    out[0] = '\0';
    char search[64];
    snprintf(search, sizeof(search), "%s=", key);
    char* pos = strstr(query, search);
    if (!pos) return;
    pos += strlen(search);
    int i = 0;
    while (pos[i] && pos[i] != '&' && pos[i] != ' ' && i < 120) {
        out[i] = (pos[i] == '+') ? ' ' : pos[i];
        i++;
    }
    out[i] = '\0';
}

void handle_request(int client_sock, const char* req) {
    char response[8192];
    char body[4096] = "{}";

    if (strncmp(req, "GET /api/register", 17) == 0) {
        char name[64], age_s[16], sym[128], sev_s[16];
        get_param(req, "name", name);
        get_param(req, "age", age_s);
        get_param(req, "symptoms", sym);
        get_param(req, "severity", sev_s);
        Patient* p = register_patient(auto_id++, name, atoi(age_s), sym, atoi(sev_s));
        snprintf(body, sizeof(body), "{\"status\":\"registered\",\"id\":%d}", p->id);
    }
    else if (strncmp(req, "GET /api/state", 14) == 0) {
        char q_json[1500], e_json[1500], h_json[1500], cur_json[512];
        get_normal_queue_json(q_json);
        get_emergency_heap_json(e_json);
        get_history_json(h_json);
        if (active_consult) {
            snprintf(cur_json, sizeof(cur_json), "{\"id\":%d,\"name\":\"%s\",\"symptoms\":\"%s\",\"severity\":%d}",
                     active_consult->id, active_consult->name, active_consult->symptoms, active_consult->severity);
        } else {
            strcpy(cur_json, "null");
        }
        snprintf(body, sizeof(body), "{\"emergency\":%s,\"normal\":%s,\"current\":%s,\"history\":%s}",
                 e_json, q_json, cur_json, h_json);
    }
    else if (strncmp(req, "GET /api/next", 13) == 0) {
        if (!active_consult) active_consult = call_next_patient();
        strcpy(body, "{\"status\":\"called\"}");
    }
    else if (strncmp(req, "GET /api/complete", 17) == 0) {
        char diag[128];
        get_param(req, "diagnosis", diag);
        if (active_consult) {
            complete_consultation(active_consult, diag);
            active_consult = NULL;
        }
        strcpy(body, "{\"status\":\"completed\"}");
    }
    else if (strncmp(req, "GET /api/search", 15) == 0) {
        char id_s[16];
        get_param(req, "id", id_s);
        Patient* p = hash_search(atoi(id_s));
        if (p) {
            snprintf(body, sizeof(body), "{\"found\":true,\"id\":%d,\"name\":\"%s\",\"age\":%d,\"symptoms\":\"%s\",\"diagnosis\":\"%s\"}",
                     p->id, p->name, p->age, p->symptoms, p->diagnosis);
        } else {
            strcpy(body, "{\"found\":false}");
        }

    }
    else {
        FILE* f = fopen("index.html", "rb");
        if (f) {
            char html[16384] = {0};
            size_t len = fread(html, 1, sizeof(html) - 1, f);
            fclose(f);
            snprintf(response, sizeof(response),
                     "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %zu\r\n\r\n", len);
            send(client_sock, response, strlen(response), 0);
            send(client_sock, html, len, 0);
            return;
        }
    }

    snprintf(response, sizeof(response),
             "HTTP/1.1 200 OK\r\n"
             "Content-Type: application/json\r\n"
             "Access-Control-Allow-Origin: *\r\n"
             "Content-Length: %zu\r\n\r\n%s",
             strlen(body), body);

    send(client_sock, response, strlen(response), 0);
}

int main() {
#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#endif
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 10);
    printf("Clinic C-Backend running on http://localhost:8080\n");

    while (1) {
        int client = accept(server_fd, NULL, NULL);
        char buffer[2048] = {0};
        recv(client, buffer, sizeof(buffer) - 1, 0);
        handle_request(client, buffer);
#ifdef _WIN32
        closesocket(client);
#else
        close(client);
#endif
    }
    return 0;
}