#include "memory_stick.h"

int main() {

    t_log* logger = iniciar_logger("MEMORY_STICK.log", "MEMORY_STICK.log");
    t_config* config = iniciar_config("memory_stick.config");

    char* kernel_memory_ip = config_get_string_value(config, "KERNEL_MEMORY_IP");
    char* kernel_memory_port = config_get_string_value(config, "KERNEL_MEMORY_PORT");
    
    int socket_cliente = crear_conexion(kernel_memory_ip, kernel_memory_port);

    log_info(logger, "Conectado a Kernel Memory");

    int socket_servidor = iniciar_servidor();
    log_info(logger, "Servidor Levantado: Memory Stick");

    // Servidor para CPUs ------------------------------------------------ MODIFICAR ----------------------
    char* puerto = config_get_string_value(config, "PORT");
    int socket_servidor = iniciar_servidor(puerto);
    log_info(logger, "Servidor Levantado: Memory Stick");

    int socket_cpu = esperar_cliente(socket_servidor);
    if(esperar_handshake(socket_cpu) != CPU) {
        log_error(logger, "Handshake fallido con CPU");
        return -1;
    }
    log_info(logger, "## CPU Conectada");

    return 0;
}

    
    
    return 0;
}
