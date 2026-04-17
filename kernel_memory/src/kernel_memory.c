#include "kernel_memory/include/kernel_memory.h"

int main() {

    t_log* logger = iniciar_logger("KERNEL_MEMORY.log", "KERNEL_MEMORY.log");
    t_config* config = iniciar_config("kernel_memory.config");
    
    int socket_servidor = iniciar_servidor();
    log_info(logger, "Servidor Levantado: Kernel Memory");

    while(1) {
        int socket_cliente = esperar_cliente(socket_servidor);
        
        pthread_t scheduler_thread;
        pthread_create(&scheduler_thread, NULL, &atender_scheduler, NULL);
        pthread_detach(&scheduler_thread);
        //TODO: Ver como distingir otros clientes.
        log_info(logger,"Kernel Scheduler Conectado - fd: %d", socket_cliente);
    }
    
    return 0;
}
