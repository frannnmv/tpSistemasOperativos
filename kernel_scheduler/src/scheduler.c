#include "kernel_scheduler/include/scheduler.h"

int main() {

    int socket_cliente, socket_servidor;

    t_log* logger = iniciar_logger("KERNEL_SCHEDULER.log", "KERNEL_SCHEDULER.log");
    t_config* config = iniciar_config("kernel_scheduler.config");

    char* memory_ip = config_get_string_value(config, "MEMORY_IP");
    char* memory_port = config_get_string_value(config, "MEMORY_PORT");
    
    socket_cliente = crear_conexion(memory_ip, memory_port);
    log_info(logger, "Conectado a Kernel Memory");

    socket_servidor = iniciar_servidor();
    log_info(logger, "Servidor Levantado: Kernel Scheduler");
    
    return 0;
}