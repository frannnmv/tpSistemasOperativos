#include "memory_stick.h"

int main() {

    t_log* logger = iniciar_logger("MEMORY_STICK.log", "MEMORY_STICK.log");
    t_config* config = iniciar_config("memory_stick.config");

    char* kernel_memory_ip = config_get_string_value(config, "KERNEL_MEMORY_IP");
    char* kernel_memory_port = config_get_string_value(config, "KERNEL_MEMORY_PORT");
    
    int socket_kernel_memory = crear_conexion(kernel_memory_ip, kernel_memory_port);
    if (handshake_cliente(socket_kernel_memory, MEMORY_STICK) == -1) {
        log_error(logger, "No se pudo establecer la conexion con Kernel Memory");
        //TODO: abort?
    } 
    log_info(logger, "Conectado a Kernel Memory");

    int socket_servidor = iniciar_servidor();
    log_info(logger, "Servidor Levantado: Memory Stick");

    return 0;
}
