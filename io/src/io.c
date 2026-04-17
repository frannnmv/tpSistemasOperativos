#include "io/include/io.h"

int main() {
    
    t_log* logger = iniciar_logger("IO.log", "IO.log");
    t_config* config = iniciar_config("io.config");

    char* kernel_scheduler_ip = config_get_string_value(config, "KERNEL_SCHEDULER_IP");
    char* kernel_scheduler_port = config_get_string_value(config, "KERNEL_SCHEDULER_PORT");
    
    int socket_kernel_scheduler = crear_conexion(kernel_scheduler_ip, kernel_scheduler_port);
    if (handshake_cliente(socket_kernel_scheduler, IO) == -1) {
        log_error(logger, "No se pudo establecer la conexion con Kernel Scheduler");
        //TODO: abort?
    }
    
    log_info(logger, "Conectado a Kernel Scheduler");
    
    //-ACA VA EL CODIGO-//

    terminar_programa(socket_kernel_scheduler, logger, config);
    return 0;
}