#include "swap/include/swap.h"

int main() {
    
    t_log* logger = iniciar_logger("SWAP.log", "SWAP.log");
    t_config* config = iniciar_config("swap.config");

    char* kernel_memory_ip = config_get_string_value(config, "KERNEL_MEMORY_IP");
    char* kernel_memory_port = config_get_string_value(config, "KERNEL_MEMORY_PORT");
    
    int socket_kernel_memory = crear_conexion(kernel_memory_ip, kernel_memory_port);

    if (handshake_cliente(socket_kernel_memory, SWAP) == -1) {
        log_error(logger, "No se pudo establecer la conexion con Kernel Memory");
        //TODO: abort?
    }
    
    log_info(logger, "Conectado al Kernel Memory");
    
    terminar_programa(socket_kernel_memory, logger, config);
    return 0;
}