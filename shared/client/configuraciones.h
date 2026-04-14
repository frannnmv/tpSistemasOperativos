#ifndef CONFIGURACIONES_H
#define CONFIGURACIONES_H

#include<stdio.h>
#include<stdlib.h>
#include<commons/log.h>
#include<commons/string.h>
#include<commons/config.h>
#include<readline/readline.h>
#include "utils.h"

t_log* iniciar_logger(char* file_name, char* logger_name);
t_config* iniciar_config(char* path);
void terminar_programa(int conexion, t_log* logger, t_config* config);
void leer_consola(t_log* logger);
void paquete(int);

#endif