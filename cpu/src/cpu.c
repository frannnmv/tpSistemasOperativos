#include "cpu.h"

int main() {
    
    t_log* logger = iniciar_logger("CPU.log", "CPU.log");
    t_config* config = iniciar_config("cpu.config");

    //Conexion con kernel scheduler
    char* kernel_scheduler_ip = config_get_string_value(config, "KERNEL_SCHEDULER_IP");
    char* kernel_scheduler_port = config_get_string_value(config, "KERNEL_SCHEDULER_PORT");
    
    int socket_cliente_kernel_scheduler = crear_conexion(kernel_scheduler_ip, kernel_scheduler_port);
    int hacer_handshake_kernel_scheduler = hacer_handshake(socket_cliente_kernel_scheduler, 1);
    if(hacer_handshake_kernel_scheduler == -1) {
        log_error(logger, "Error al hacer handshake con el Kernel Scheduler");
        return -1;
    }
    log_info(logger, "Conectado al Kernel Scheduler");
    
    //Conexion con memory stick
    char* memory_stick_ip = config_get_string_value(config, "MEMORY_STICK_IP");
    char* memory_stick_port = config_get_string_value(config, "MEMORY_STICK_PORT");
    
    int socket_cliente_memory_stick = crear_conexion(memory_stick_ip, memory_stick_port);
    int hacer_handshake_memory_stick = hacer_handshake(socket_cliente_memory_stick, 1);
    if(hacer_handshake_memory_stick == -1) {
        log_error(logger, "Error al hacer handshake con el Memory Stick");
        return -1;
    }
    log_info(logger, "Conectado al Memory Stick");

    //Conexion con kernel memory
    char* kernel_memory_ip = config_get_string_value(config, "KERNEL_MEMORY_IP");
    char* kernel_memory_port = config_get_string_value(config, "KERNEL_MEMORY_PORT");
    
    int socket_cliente_kernel_memory = crear_conexion(kernel_memory_ip, kernel_memory_port);
    int hacer_handshake_kernel_memory = hacer_handshake(socket_cliente_kernel_memory, 1);
    if(hacer_handshake_kernel_memory == -1){
        log_error(logger, "Error al hacer el handshake con el Kernel Memory");
        return -1;
    }

    log_info(logger, "Conectado al Kernel Memory");
    
    //TODO finalizar conexiones, loggers, configs
    //terminar_programa(socket_cliente_kernel_scheduler,)

    return 0;
}