#include "io/include/io.h"

int main() {
    
    t_log* logger = iniciar_logger("IO.log", "IO.log");
    t_config* config = iniciar_config("io.config");

    char* scheduler_ip = config_get_string_value(config, "SCHEDULER_IP");
    char* scheduler_port = config_get_string_value(config, "SCHEDULER_PORT");
    
    int socket_cliente = crear_conexion(scheduler_ip, scheduler_port);
    log_info(logger, "Conectado a Kernel Scheduler");
    
    return 0;
}