#include "lwip/tcp.h"
#include "lwip/ip_addr.h"
#include "lwip/netif.h"
#include "main.h"
#include "usart_printf.h"
#include <string.h>

#define WEB_PORT 80

// HTML page
const char http_index_html[] =
"<html>"
"<head><title>STM32 Web Control</title></head>"
"<body>"
"<h1>STM32 Web Server</h1>"
"<p>LED1: <span id='led1'>OFF</span></p>"
"<p>LED2: <span id='led2'>OFF</span></p>"
"<button onclick=\"location.href='/led1/on'\">LED1 ON</button>"
"<button onclick=\"location.href='/led1/off'\">LED1 OFF</button>"
"<button onclick=\"location.href='/led2/on'\">LED2 ON</button>"
"<button onclick=\"location.href='/led2/off'\">LED2 OFF</button>"
"</body></html>";

// This function is called when data is received from a client
static err_t http_server_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err)
{
    if (p == NULL) // Client closed the connection
    {
        tcp_close(tpcb);
        return ERR_OK;
    }

    char *payload = (char*)p->payload;

    // LED1 control
    if (strstr(payload, "GET /led1/on")) HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_SET);
    else if (strstr(payload, "GET /led1/off")) HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_RESET);

    // LED2 control
    if (strstr(payload, "GET /led2/on")) HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, GPIO_PIN_SET);
    else if (strstr(payload, "GET /led2/off")) HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, GPIO_PIN_RESET);

    // Send HTML page to client
    err_t wr_err = tcp_write(tpcb, http_index_html, sizeof(http_index_html)-1, TCP_WRITE_FLAG_COPY);
    if (wr_err == ERR_OK)
        tcp_output(tpcb);

    tcp_recved(tpcb, p->tot_len); // Inform LWIP that data has been received
    pbuf_free(p);                 // Free the pbuf

    // Close the connection
    tcp_close(tpcb);

    return ERR_OK;
}

// This function is called when a new TCP connection is accepted
static err_t http_server_accept(void *arg, struct tcp_pcb *newpcb, err_t err)
{
    tcp_recv(newpcb, http_server_recv); // Set receive callback
    return ERR_OK;
}

// Initialize the web server
void webserver_init(void)
{
    struct tcp_pcb *pcb = tcp_new();
    if (pcb == NULL)
    {
        printf("Error creating PCB.\r\n");
        return;
    }

    if (tcp_bind(pcb, IP_ADDR_ANY, WEB_PORT) != ERR_OK)
    {
        printf("Error binding PCB.\r\n");
        return;
    }

    pcb = tcp_listen(pcb);
    tcp_accept(pcb, http_server_accept);

    printf("Web server started on port 80\r\n");
}
