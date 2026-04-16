#include "kernel_memory.h"

int main() {

    t_log* logger = iniciar_logger("KERNEL_MEMORY.log", "KERNEL_MEMORY.log");
    t_config* config = iniciar_config("kernel_memory.config");
    
    int socket_servidor = iniciar_servidor();

    
    log_info(logger, "Servidor Levantado: Kernel Memory");

    while(1) {
        int socket_cliente = esperar_cliente(socket_servidor);

        if(hacer_handshake(socket_cliente) == 0) {
            log_info(logger, "Handshake OK - fd: %d", socket_cliente);
            continue;
        }

        log_warning(logger, "Handshake ERROR - fd: %d", socket_cliente);
        close(socket_cliente);
    }
    

    
    return 0;
}
