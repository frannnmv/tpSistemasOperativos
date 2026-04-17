#include "kernel_scheduler/include/scheduler.h"

int main() {

    int socket_kernel_memory, socket_servidor;

    t_log* logger = iniciar_logger("KERNEL_SCHEDULER.log", "KERNEL_SCHEDULER.log");
    t_config* config = iniciar_config("kernel_scheduler.config");

    char* kernel_memory_ip = config_get_string_value(config, "KERNEL_MEMORY_IP");
    char* kernel_memory_port = config_get_string_value(config, "KERNEL_MEMORY_PORT");

    socket_kernel_memory = crear_conexion(kernel_memory_ip, kernel_memory_port);
    
    if (handshake_cliente(socket_kernel_memory, KERNEL_SCHEDULER) == -1) {
        log_error(logger, "No se pudo establecer la conexion con Kernel Memory");
        //TODO: abort?
    }
    log_info(logger, "Conectado a Kernel Memory");

    socket_servidor = iniciar_servidor();
    log_info(logger, "Servidor Levantado: Kernel Scheduler");

    while(1) {
        int socket_cliente = esperar_cliente(socket_servidor);
        t_modulo modulo = handshake_servidor(socket_cliente);

        switch(modulo) {
            case CPU:
                pthread_t cpu_thread;
                pthread_create(&cpu_thread, NULL, &atender_cpu, (void*) socket_cliente);
                pthread_detach(&cpu_thread);
                log_info(logger,"CPU conectada - fd: %d", socket_cliente);
                break;
            case IO:
                pthread_t io_thread;
                pthread_create(&io_thread, NULL, &atender_io, (void*) socket_cliente);
                pthread_detach(&io_thread);
                log_info(logger,"I/O conectado - fd: %d", socket_cliente);
                break;
           default:
                // TODO: MEJORAR ERROR - hacer un exit? 
                log_error(logger, "No se reconocio al cliente!");
                break;
        }
    }

    return 0;
}