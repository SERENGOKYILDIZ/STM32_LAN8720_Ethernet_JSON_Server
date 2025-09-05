#include "lwip/tcp.h"
#include "main.h"

#define TCP_SERVER_PORT    5000

static struct tcp_pcb *tcp_server_pcb;

extern char jsonBuffer[128];

/* Called when new connection arrives */
static err_t tcp_server_accept(void *arg, struct tcp_pcb *newpcb, err_t err);

/* Called when data arrives */
static err_t tcp_server_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err);

/* When connection closes */
static void tcp_server_error(void *arg, err_t err);

/* When sending is completed */
static err_t tcp_server_sent(void *arg, struct tcp_pcb *tpcb, u16_t len);


/* Start TCP Server */
void tcp_server_init(void) {
    tcp_server_pcb = tcp_new();
    if (tcp_server_pcb != NULL) {
        err_t err;

        err = tcp_bind(tcp_server_pcb, IP_ADDR_ANY, TCP_SERVER_PORT);
        if (err == ERR_OK) {
            tcp_server_pcb = tcp_listen(tcp_server_pcb);
            tcp_accept(tcp_server_pcb, tcp_server_accept);
        }
    }
}

/* New connection accepted */
static err_t tcp_server_accept(void *arg, struct tcp_pcb *newpcb, err_t err) {
    tcp_recv(newpcb, tcp_server_recv);
    tcp_err(newpcb, tcp_server_error);
    tcp_sent(newpcb, tcp_server_sent);
    return ERR_OK;
}

/* Runs when data arrives */
static err_t tcp_server_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err) {
    if (p != NULL)
    {
        // Get incoming data as string
        char buffer[128];
        memset(buffer, 0, sizeof(buffer));
        memcpy(buffer, p->payload, p->len);

        // Check "/DATA" request
        if (strncmp(buffer, "/DATA", 5) == 0)
        {
            prepare_json();
            tcp_write(tpcb, jsonBuffer, strlen(jsonBuffer), TCP_WRITE_FLAG_COPY);
            tcp_output(tpcb);
        }
        else
        {
            // We don't respond or we can send error message
            // tcp_write(tpcb, "INVALID_CMD", 11, TCP_WRITE_FLAG_COPY);
        }

        pbuf_free(p);
    }
    return ERR_OK;
}

static void tcp_server_error(void *arg, err_t err) {
    LWIP_UNUSED_ARG(err);
}

static err_t tcp_server_sent(void *arg, struct tcp_pcb *tpcb, u16_t len) {
    return ERR_OK;
}
