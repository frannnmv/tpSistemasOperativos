#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include <string.h>
#include <commons/log.h>
#include <stdint.h>

typedef enum {
	MENSAJE,
	PAQUETE
}op_code;

typedef struct {
	uint32_t size; // tamanio del payload
    uint32_t offset; //desplazamiento dentro del payload
	void* stream; // payload
} t_buffer;

typedef struct {
	op_code codigo_operacion;
	t_buffer* buffer;
} t_paquete;

typedef enum { //lo usariamos en la parte de Memo en el handshake para que el Kernel sepa a que proceso se esta conectando
    MEMORIA = 1,
    CPU     = 2,
    KERNEL  = 3
} t_proceso;

//handshake(socket_servidor, KERNEL) EJEM

void enviar_mensaje(char* mensaje, int socket_cliente);


/*HANDSHAKE*/
int32_t hacer_handshake(int fd_conexion, int32_t codigo);


/* PAQUETES */

int crear_conexion(char* ip, char* puerto);
void liberar_conexion(int socket_cliente);
t_paquete* crear_paquete(void);
void agregar_a_paquete(t_paquete* paquete, void* valor, int tamanio);
void enviar_paquete(t_paquete* paquete, int socket_cliente);
void eliminar_paquete(t_paquete* paquete);
void* serializar_paquete(t_paquete* paquete, int bytes);
void crear_buffer(t_paquete* paquete);
int hacer_handshake(int socket_servidor, int32_t codigo);


#endif