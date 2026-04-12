#ifndef UTILS_SERVIDOR_H
#define UTILS_SERVIDOR_H

#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>
#include <commons/log.h>
#include <commons/collections/list.h>
#include <string.h>
#include <assert.h>

#define PUERTO "4444"

typedef enum
{
	MENSAJE,
	PAQUETE
}op_code;

extern t_log* logger;

int iniciar_servidor(void);
int esperar_cliente(int socker_servidor);
int recibir_operacion(int socket_cliente);
void* recibir_buffer(int* size, int socket_cliente);
void recibir_mensaje(int socket_cliente);
t_list* recibir_paquete(int socket_cliente);

#endif