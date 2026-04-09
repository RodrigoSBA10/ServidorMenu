#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdbool.h>

#define PORT 8888

float suma(float uno, float dos){
	return uno + dos;
}

float resta(float uno, float dos){
	return uno - dos;
}

float multi(float uno, float dos){
	return uno * dos;
}

float divi(float dividendo, float divisor){
	return dividendo / divisor;
}

float mod(float uno, float dos){
	int  cociente = uno / dos;
	return uno - (cociente * dos);
}

char* menu(int opc, float op1, float op2){
	static char resultado[40];
	switch(opc){
		case 1:
			sprintf(resultado, " el resultado de %.2f + %.2f es %.2f", op1, op2, suma(op1,op2));
		break;
		case 2:
			sprintf(resultado, " el resultado de %.2f - %.2f es %.2f", op1, op2, resta(op1, op2));
		break; 
		case 3:
			sprintf(resultado, " el resultado de %.2f x %.2f es %.2f", op1, op2, multi(op1, op2));
		break;
		case 4:
			if(op2 == 0){
				sprintf(resultado, " %.2f / %.2f no esta definida ", op1, op2);
			}else{
				sprintf(resultado, " el resultado de %.2f / %.2f es %.2f", op1, op2, divi(op1, op2));
			}
		break;
		case 5:
			if(op2 == 0){
				sprintf(resultado, "  %.2f mod %.2f no esta definida ",op1, op2);
			}else{
				sprintf(resultado, " tu modulo de %2.f mod %.2f es %.2f", op1, op2, mod(op1, op2));
			}
		break;
		default:
			strcpy(resultado, " debes ingresar una opcion valida");
		break;
	}
	return resultado;

}

int main(){
	int sockfd, newsockfd;
	struct sockaddr_in server_addr, client_addr;
	socklen_t client_len;
	int opc;
    bool continuar;
	float nums[2];
	char mensaje[100], resultado[40], nombre[50], menumsg[] = {"Elige tu operacion a realizar\n1)Suma\n2)Resta\n3)Multiplicacion\n4)Division\n5)Modulo\n"};
	char msgOperacion[]={"Ingresa tus dos numeros"}, msgNombre[] = {"Ingresa tu nombre"}, msgContinuar[]={"Deseas continuar?\n1)Si\n2)No"};
	// Creacion del socket
	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if(sockfd < 0){
		perror("Error al crear el socket");
		exit(EXIT_FAILURE);
	}
	
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = inet_addr("10.0.4.114");
	server_addr.sin_port = htons(PORT);
	
	if(bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0){
		perror("Error en bind");
		exit(EXIT_FAILURE);
	}
	
	if(listen(sockfd , 5) < 0){
		perror("Error en listen");
		exit(EXIT_FAILURE);
	}
	
	printf("\nEsperando conexiones.......\n");
	while(1){
		client_len= sizeof(client_addr);
		newsockfd= accept(sockfd,(struct sockaddr *)&client_addr, &client_len);
		if(newsockfd < 0){
			perror("Error en el acept");
			continue;
		}
		printf("Conexion desde %s y el puerto es %d\n", 
			inet_ntoa(client_addr.sin_addr),
			ntohs(client_addr.sin_port));
        // Enviar el mensaje para recibir el nombre
        if(send(newsockfd, msgNombre, sizeof(msgNombre), 0) < 0){
			perror("Error al enviar el mensaje");
			continue;
		}
        // Recibir el nombre
		if(recv(newsockfd, nombre, sizeof(nombre), 0) < 0){
			perror("Error al recibir el nombre");
			close(newsockfd);
			continue;
		}
        do{
            // Enviar menu
		    if(send(newsockfd, menumsg, sizeof(menumsg) , 0) < 0){
			    perror("Error al enviar menu");
		    }
            // Recibir opcion del menu
		    if(recv(newsockfd, &opc, sizeof(opc), 0) < 0){
			    perror("Error al recibir la opcion del menu");
			    close(newsockfd);
			    continue;
		    }
            // Solicitar Numeros
		    if(send(newsockfd, msgOperacion, sizeof(msgOperacion), 0) < 0){
			    perror("Error al enviar mensaje");
		    }
            // Recibir numeros
		    if(recv(newsockfd, nums, sizeof(nums), 0) < 0){
			    perror("Error al recibir los numeros");
			    close(newsockfd);
			    continue;
		    }
            // Calcular oprecaion
		    strcpy(resultado, menu(opc,nums[0],nums[1]));
		    sprintf(mensaje, "%s ,%s",nombre,  resultado);
            // Enviar Resultado
		    if(send(newsockfd, mensaje, sizeof(mensaje), 0) < 0){
			    perror("Error al enviar el mensaje");
		    }
            // Enviar msg de continuar
		    if(send(newsockfd, msgContinuar, sizeof(msgContinuar), 0) < 0){
			    perror("Error al enviar el mensaje de continuar");
		    }
            // Recibir opcion de continuar
		    if(recv(newsockfd, &opc, sizeof(opc), 0) < 0){
			    perror("Error al recibir la opcion de continuar");
			    close(newsockfd);
			    continue;
		    }
            continuar = opc == 2 ? 0 : opc;
            // Enviar validacion de continuacion            
            if(send(newsockfd, &continuar, sizeof(continuar), 0) < 0){
			    perror("Error al enviar el mensaje");
		    }
        }while(continuar);
		close(newsockfd);
	}
	close(sockfd);
	return 0;
}
