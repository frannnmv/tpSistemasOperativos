#include "utils.h"

void* serializar_paquete(t_paquete* paquete, int bytes) {
	void* magic = malloc(bytes);
	int desplazamiento = 0;

	memcpy(magic + desplazamiento, &(paquete->codigo_operacion), sizeof(int));
	desplazamiento+= sizeof(int);
	memcpy(magic + desplazamiento, &(paquete->buffer->size), sizeof(int));
	desplazamiento+= sizeof(int);
	memcpy(magic + desplazamiento, paquete->buffer->stream, paquete->buffer->size);
	desplazamiento += paquete->buffer->size;

	return magic;
}

int crear_conexion(char* ip, char* puerto) {

    int err;
	struct addrinfo hints;
	struct addrinfo* server_info;

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	//hints.ai_flags = AI_PASSIVE; Esta linea no va ya que solo va cuando es servidor

	err = getaddrinfo(ip, puerto, &hints, &server_info);
    if(err < 0) {
        fprintf(stderr, "Fallo getaddrinfo: %s\n", gai_strerror(err));
        freeaddrinfo(server_info);
        abort();        
    }

	int socket_cliente = socket(server_info->ai_family,
                                server_info->ai_socktype,
                                server_info->ai_protocol);

    if(socket_cliente == -1) {
        fprintf(stderr, "No se pudo crear el socket: %s\n", strerror(errno));
        freeaddrinfo(server_info);
        abort();
    }

    err = connect(socket_cliente, server_info->ai_addr, server_info->ai_addrlen);
    if(err == -1) {
        fprintf(stderr, "Fallo la conexion del cliente: %s\n", strerror(errno));
        freeaddrinfo(server_info);
        abort();
    }

	freeaddrinfo(server_info);
	return socket_cliente;
}

t_paquete* crear_paquete(void) {

	t_paquete* paquete = malloc(sizeof(t_paquete));
	if(paquete == NULL) {
        //TODO: mejorar msj de error
        printf("No se pudo crear el paquete!");
    }
    paquete->codigo_operacion = PAQUETE;
	crear_buffer(paquete);
	return paquete;
}

void crear_buffer(t_paquete* paquete) {
    
    t_buffer* buffer = malloc(sizeof(t_buffer));
    
    if(buffer == NULL) {
        //TODO: mejorar mensaje de error
        printf("No se pudo crear el buffer!");
    }
	paquete->buffer = buffer;
	paquete->buffer->size = 0;
    paquete->buffer->offset = 0;
	paquete->buffer->stream = NULL;
}

void enviar_mensaje(char* mensaje, int socket_cliente) {

	t_paquete* paquete = malloc(sizeof(t_paquete));

	paquete->codigo_operacion = MENSAJE;
	paquete->buffer = malloc(sizeof(t_buffer));
	paquete->buffer->size = strlen(mensaje) + 1;
	paquete->buffer->stream = malloc(paquete->buffer->size);
	memcpy(paquete->buffer->stream, mensaje, paquete->buffer->size);

	int bytes = paquete->buffer->size + 2*sizeof(int);

	void* a_enviar = serializar_paquete(paquete, bytes);

	send(socket_cliente, a_enviar, bytes, 0);

	free(a_enviar);
	eliminar_paquete(paquete);
}

void agregar_a_paquete(t_paquete* paquete, void* valor, int tamanio)
{
	paquete->buffer->stream = realloc(paquete->buffer->stream, paquete->buffer->size + tamanio + sizeof(int));

	memcpy(paquete->buffer->stream + paquete->buffer->size, &tamanio, sizeof(int));
	memcpy(paquete->buffer->stream + paquete->buffer->size + sizeof(int), valor, tamanio);

	paquete->buffer->size += tamanio + sizeof(int);
}

void enviar_paquete(t_paquete* paquete, int socket_cliente)
{
	int bytes = paquete->buffer->size + 2*sizeof(int);
	void* a_enviar = serializar_paquete(paquete, bytes);

	send(socket_cliente, a_enviar, bytes, 0);

	free(a_enviar);
}

void eliminar_paquete(t_paquete* paquete)
{
	free(paquete->buffer->stream);
	free(paquete->buffer);
	free(paquete);
}

void liberar_conexion(int socket_cliente)
{
	close(socket_cliente);
}

/*HANDSHAKE*/
int hacer_handshake(int socket_servidor, int32_t codigo) { //codigo debe ser 1 para OK
    int32_t result;
	size_t bytes;

    bytes = send(socket_servidor, &codigo, sizeof(int32_t), 0);

	if(bytes != sizeof(int32_t)) {
		log_error(logger, "Error al enviar el resultado del handshake");
		return -1;
	}

    bytes = recv(socket_servidor, &result, sizeof(int32_t), MSG_WAITALL);

	if(bytes <= 0){ //si es 0, el servidor se desconecto. Si es negativo, hubo un error en la recepcion
		log_error(logger, "Error al recibir el handshake");
		return -1;
	}
	
    return result; // 0 = OK, -1 = ERROR
}
