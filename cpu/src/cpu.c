#include "cpu/include/cpu.h"

int main() {
    
    t_log* logger = iniciar_logger("CPU.log", "CPU.log");
    t_config* config = iniciar_config("cpu.config");

    //Conexion con kernel scheduler

    char* kernel_scheduler_ip = config_get_string_value(config, "KERNEL_SCHEDULER_IP");
    char* kernel_scheduler_port = config_get_string_value(config, "KERNEL_SCHEDULER_PORT");
    
    int socket_kernel_scheduler = crear_conexion(kernel_scheduler_ip, kernel_scheduler_port);
    if (handshake_cliente(socket_kernel_scheduler, CPU) == -1) {
        log_error(logger, "No se pudo establecer la conexion con Kernel Scheduler");
        //TODO: abort?
    }
    log_info(logger, "Conectado al Kernel Scheduler");
    
    //Conexion con memory stick
    char* memory_stick_ip = config_get_string_value(config, "MEMORY_STICK_IP");
    char* memory_stick_port = config_get_string_value(config, "MEMORY_STICK_PORT");
    
    int socket_memory_stick = crear_conexion(memory_stick_ip, memory_stick_port);
    if (handshake_cliente(socket_memory_stick, CPU) == -1) {
        log_error(logger, "No se pudo establecer la conexion con Memory Stick");
        //TODO: abort?
    } 
    log_info(logger, "Conectado al Memory Stick");

    //Conexion con kernel memory
    char* kernel_memory_ip = config_get_string_value(config, "KERNEL_MEMORY_IP");
    char* kernel_memory_port = config_get_string_value(config, "KERNEL_MEMORY_PORT");
    
    int socket_kernel_memory = crear_conexion(kernel_memory_ip, kernel_memory_port);
    if (handshake_cliente(socket_kernel_memory, CPU) == -1) {
        log_error(logger, "No se pudo establecer la conexion con Kernel Memory");
        //TODO: abort?
    } 
    log_info(logger, "Conectado al Kernel Memory");

    //TODO finalizar conexiones, loggers, configs
    //terminar_programa(socket_cliente_kernel_scheduler,)
    
    return 0;
} 