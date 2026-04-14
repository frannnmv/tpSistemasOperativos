#include "swap.h"

int main() {
    
    t_log* logger = iniciar_logger("SWAP.log", "SWAP.log");
    t_config* config = iniciar_config("swap.config");

    char* kernel_memory_ip = config_get_string_value(config, "KERNEL_MEMORY_IP");
    char* kernel_memory_port = config_get_string_value(config, "KERNEL_MEMORY_PORT");
    
    int socket_cliente = crear_conexion(kernel_memory_ip, kernel_memory_port);
    log_info(logger, "Conectado al Kernel Memory");
    
    //-ACA VA EL CODIGO-//
    
    terminar_programa(socket_cliente, logger, config);
    return 0;
}