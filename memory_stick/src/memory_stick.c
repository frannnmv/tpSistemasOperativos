#include "memory_stick/include/memory_stick.h"

int main() {

    t_log* logger = iniciar_logger("MEMORY_STICK.log", "MEMORY_STICK.log");
    t_config* config = iniciar_config("memory_stick.config");

    char* memory_ip = config_get_string_value(config, "KERNEL_MEMORY_IP");
    char* memory_port = config_get_string_value(config, "KERNEL_MEMORY_PORT");
    
    int socket_cliente = crear_conexion(memory_ip, memory_port);
    log_info(logger, "Conectado a Kernel Memory");

    int socket_servidor = iniciar_servidor();
    log_info(logger, "Servidor Levantado: Memory Stick");
    
    return 0;
}
