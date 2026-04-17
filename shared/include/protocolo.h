#ifndef PROTOCOLO_H
#define PROTOCOLO_H

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/socket.h>

typedef enum {
    CPU,
    KERNEL_SCHEDULER,
    KERNEL_MEMORY,
    MEMORY_STICK,
    IO,
    SWAP,
    MODULO_ERROR
} t_modulo;

typedef enum {
	CONEXION,
	MENSAJE,
	PAQUETE
}op_code;


handshake_cliente(int socket, t_modulo modulo);
handshake_servidor(int socket);
#endif