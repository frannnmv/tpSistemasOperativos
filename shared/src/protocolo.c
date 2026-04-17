#include "shared/include/protocolo.h"

int handshake_cliente(int socket, t_modulo modulo) {
    return send(socket, &modulo, sizeof(uint32_t),0);
}

t_modulo handshake_servidor(int socket_cliente) {
    uint32_t modulo; 
    if (recv(socket_cliente, &modulo, sizeof(uint32_t), 0) == -1) {
        return MODULO_ERROR;
    };
    return (t_modulo) modulo;
}