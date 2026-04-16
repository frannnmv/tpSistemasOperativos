#include "kernel_scheduler.h"

int main() {

    int socket_cliente, socket_servidor;

    t_log* logger = iniciar_logger("KERNEL_SCHEDULER.log", "KERNEL_SCHEDULER.log");
    t_config* config = iniciar_config("kernel_scheduler.config");

    char* kernel_memory_ip = config_get_string_value(config, "KERNEL_MEMORY_IP");
    char* kernel_memory_port = config_get_string_value(config, "KERNEL_MEMORY_PORT");
    
    socket_cliente = crear_conexion(kernel_memory_ip, kernel_memory_port);

    log_info(logger, "Conectado al Kernel Memory");

    socket_servidor = iniciar_servidor();
    log_info(logger, "Servidor Levantado: Kernel Scheduler");

    
    //TODO falta implementar el servidor 
       
    int hacer_handshake_cpu = esperar_handshake(socket_cliente);
    if(hacer_handshake_cpu == -1){
        log_error("Error al hacer handshake con la CPU");
        return -1;
    }

    terminar_programa(socket_cliente, logger, config);

    return 0;
}