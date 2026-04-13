#include "cpu/include/cpu.h"

int main() {
    
    t_log* logger = iniciar_logger("CPU.log", "CPU.log");
    t_config* config = iniciar_config("cpu.config");

    //Conexion con kernel scheduler

    char* scheduler_ip = config_get_string_value(config, "SCHEDULER_IP");
    char* scheduler_port = config_get_string_value(config, "SCHEDULER_PORT");
    
    int socket_cliente = crear_conexion(scheduler_ip, scheduler_port);
    log_info(logger, "Conectado a Kernel Scheduler");
    
    //Conexion con memory stick
    char* scheduler_ip = config_get_string_value(config, "MEMORY_STICK_IP");
    char* scheduler_port = config_get_string_value(config, "MEMORY_STICK_PORT");
    
    int socket_cliente = crear_conexion(scheduler_ip, scheduler_port);
    log_info(logger, "Conectado a Kernel Scheduler");

    //Conexion con kernel memory
    char* scheduler_ip = config_get_string_value(config, "KERNEL_MEMORY_IP");
    char* scheduler_port = config_get_string_value(config, "KERNEL_MEMORY_PORT");
    
    int socket_cliente = crear_conexion(scheduler_ip, scheduler_port);
    log_info(logger, "Conectado a Kernel Scheduler");

    return 0;
}