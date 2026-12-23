#include "udp_server.h"
#include "udp.h"




/* Global variables */
static struct udp_pcb* udp_handle = NULL;

/* Private functions prototype */
static void UDP_Server_ReceiveCallback(void *arg, struct udp_pcb *pcb, struct pbuf *p,
																				const ip_addr_t *addr, u16_t port);



bool UDP_Server_Init(void)
{

	/* Check if the server is already initialized */
		if(udp_handle != NULL)
			return true;
		
	/* Create new UDP PCB */
	udp_handle = udp_new();
	
	if(udp_handle == NULL)
		return false;
	
	/* Bind the UDP PCB handle */
	if(udp_bind(udp_handle, IP_ANY_TYPE, UDP_SERVER_PORT) != ERR_OK)
	{
		udp_remove(udp_handle);
		udp_handle = NULL;
		return false;
	}
	
	/* Register the receive callback */
	udp_recv( udp_handle, UDP_Server_ReceiveCallback, NULL);

	return true;
}


static void UDP_Server_ReceiveCallback(void *arg, struct udp_pcb *pcb, struct pbuf *p,
																				const ip_addr_t *addr, u16_t port)		
{
	
	/* Input invalidation */
	if(p == NULL)
		return;
	
	/* Echo back the recieved message */
	if ((pcb != NULL) && (addr != NULL) && (port != 0U))
	{
		ip_addr_t client_ip_addr = *addr;
		udp_sendto( pcb, p, &client_ip_addr, port);
	}

	/* Rlease the received buffer */
	pbuf_free(p);
	return;
}
