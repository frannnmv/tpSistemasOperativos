#include "kernel_memory/include/kernel_memory.h"

int main() {

    t_log* logger = iniciar_logger("KERNEL_MEMORY.log", "KERNEL_MEMORY.log");
    t_config* config = iniciar_config("kernel_memory.config");
    
    int socket_servidor = iniciar_servidor();
    log_info(logger, "Servidor Levantado: Kernel Memory");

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
            case KERNEL_SCHEDULER:
                pthread_t scheduler_thread;
                pthread_create(&scheduler_thread, NULL, &atender_scheduler, (void*) socket_cliente);
                pthread_detach(&scheduler_thread);
                log_info(logger,"Kernel Scheduler conectado - fd: %d", socket_cliente);
                break;
            case MEMORY_STICK:
                pthread_t memory_stick_thread;
                pthread_create(&memory_stick_thread, NULL, &atender_memory_stick, (void*) socket_cliente);
                pthread_detach(&memory_stick_thread);
                log_info(logger,"Memory Stick conectada - fd: %d", socket_cliente);
                break;
            case SWAP:
                pthread_t swap_thread;
                pthread_create(&swap_thread, NULL, &atender_swap, (void*) socket_cliente);
                pthread_detach(&swap_thread);
                log_info(logger,"Swap conectada - fd: %d", socket_cliente);
            default:
                // TODO: MEJORAR ERROR - hacer un exit? 
                log_error(logger, "No se reconocio al cliente!");
                break;
        }
    }
    return 0;
}