#include "udp_server.h"
#include "udp.h"




/* Global variables */
static struct udp_pcb* udp_handle = NULL;

/* External variables */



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

	return true;
}
