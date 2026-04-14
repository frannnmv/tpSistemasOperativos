#include "configuraciones.h"

t_log* iniciar_logger(char* file_name, char* logger_name) {
	
	t_log* log =  log_create(file_name,logger_name,true,LOG_LEVEL_INFO);

	if(log == NULL) {
		//TODO: mejorar mensaje de error
		printf("El logger %s no pudo ser creado!", file_name);
		abort();
	}

	return log;
}

void leer_consola(t_log* logger)
{
	char* leido;

	leido = readline("> ");

	while (strcmp(leido, "") != 0) {
		log_info(logger, "%s", leido);
		free(leido);
		leido = readline("> ");
	}

	free(leido); 
}


t_config* iniciar_config(char* path) {
	
	t_config* config = config_create(path);

	if(config == NULL) {
		//TODO: mejorar mensaje de error
		printf("El archivo de configuracion no pudo ser creado!\n");
		printf("Ruta ingresada: %s\n", path);
		abort();
	}

	return config;
}

void terminar_programa(int conexion, t_log* logger, t_config* config) {
	close(conexion);
	log_destroy(logger);
	config_destroy(config);
}