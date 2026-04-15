#include "utils.h"

int iniciar_servidor(void) {

    int err;

	struct addrinfo hints;
    struct addrinfo* server_info;
    struct addrinfo *p;

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE; //va por que es de escucha

	err = getaddrinfo(NULL, PUERTO, &hints, &server_info);
    if(err < 0) {
        fprintf(stderr, "Fallo getaddrinfo: %s\n", gai_strerror(err));
        freeaddrinfo(server_info);
        abort();        
    }

    int socket_servidor = socket(server_info->ai_family,
                                 server_info->ai_socktype,
                                 server_info->ai_protocol);

    if(socket_servidor == -1) {
        fprintf(stderr, "No se pudo crear el socket: %s\n", strerror(errno));
        freeaddrinfo(server_info);
        abort();
    }

    //TODO para que va esta linea?
	//err = setsockopt(socket_servidor, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));
    err = bind(socket_servidor, server_info->ai_addr, server_info->ai_addrlen);
    err = listen(socket_servidor, SOMAXCONN);

    freeaddrinfo(server_info);
	log_trace(logger, "Listo para escuchar a mi cliente");

	return socket_servidor;
}

int esperar_cliente(int socket_servidor)
{
    int socket_conexion = accept(socket_servidor, NULL, NULL);
    if(socket_conexion == -1) {
        fprintf(stderr, "No se pudo establecer la conexion: %s\n", strerror(errno));
        abort();
    }

	log_info(logger, "Se conecto un cliente!");
	return socket_conexion;
}

int recibir_operacion(int socket_cliente)
{
	int cod_op;
	if(recv(socket_cliente, &cod_op, sizeof(int), MSG_WAITALL) > 0)
		return cod_op;
	else
	{
		close(socket_cliente);
		return -1;
	}
}

void* recibir_buffer(int* size, int socket_cliente)
{
	void* buffer;

	recv(socket_cliente, size, sizeof(int), MSG_WAITALL);
	buffer = malloc(*size);
	recv(socket_cliente, buffer, *size, MSG_WAITALL);

	return buffer;
}

void recibir_mensaje(int socket_cliente)
{
	int size;
	char* buffer = recibir_buffer(&size, socket_cliente);
	log_info(logger, "Me llego el mensaje %s", buffer);
	free(buffer);
}

t_list* recibir_paquete(int socket_cliente)
{
	int size;
	int desplazamiento = 0;
	void* buffer;
	t_list* valores = list_create();
	int tamanio;

	buffer = recibir_buffer(&size, socket_cliente);
	while(desplazamiento < size)
	{
		memcpy(&tamanio, buffer + desplazamiento, sizeof(int));
		desplazamiento+=sizeof(int);
		char* valor = malloc(tamanio);
		memcpy(valor, buffer+desplazamiento, tamanio);
		desplazamiento+=tamanio;
		list_add(valores, valor);
	}
	free(buffer);
	return valores;
}

int esperar_handshake (int socket_cliente){
	int32_t handShake;
	int32_t resultadoOk = 0;
	int32_t resultError = -1;
	size_t bytes;

	bytes = recv(socket_cliente, &handShake, sizeof(int32_t), MSG_WAITALL);
	
	if(bytes <= 0){ //si es 0, el cliente se desconecto. Si es negativo, 
					// hubo un error en la recepcion
		log_error(logger, "Error al recibir el handshake");
		return -1;
	}

	if(handShake == 1){
		log_info(logger, "Handshake recibido correctamente");
		bytes = send(socket_cliente, &resultadoOk, sizeof(int32_t), 0);
	}
	else{
		log_error(logger, "Handshake recibido con error");
		bytes = send(socket_cliente, &resultError, sizeof(int32_t), 0);
	}

	if(bytes != sizeof(int32_t)){
		log_error(logger, "Error al enviar el resultado del handshake");
		return -1;
	}

	return handShake;
}