#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdbool.h>


int main(int argc, char ** argv) {
	int sockfd;
	struct sockaddr_in server_addr;
    	float numeros[2];
        bool continuar;    	
        char nombre[50], resultado[100], menu[150], mensaje[30];
    	int opc;
    	if (argc <3){
          	perror("Faltan argumentos");
          	exit(EXIT_FAILURE);
    	}

    	// Crear socket
    	sockfd = socket(AF_INET, SOCK_STREAM, 0);
    	if (sockfd < 0) {
        	perror("Error al crear el socket");
        	exit(EXIT_FAILURE);
    	}

   	    // Configurar dirección del servidor
    	server_addr.sin_family = AF_INET;
    	server_addr.sin_port = htons(atoi(argv[2]));
	    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
	    // Conectar
    	if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        	perror("Error al conectar");
        	close(sockfd);
        	exit(EXIT_FAILURE);
    	}
        printf("Conectado al servidor %s\n", inet_ntoa(server_addr.sin_addr));        
        // Recibir el mensaje para ingresar el nombre        
        if(recv(sockfd, mensaje, sizeof(mensaje), 0) < 0){
		    perror("Error al recibir mensaje");
		    close(sockfd);
		    exit(EXIT_FAILURE);
	    }
	    fflush(stdout);
	    printf("%s\n", mensaje);
	    scanf("%s", nombre);
        // Enviar el nombre
	    if(send(sockfd, nombre, sizeof(nombre), 0) < 0){
		    perror("Error al enviar el nombre");
		    close(sockfd);
		    exit(EXIT_FAILURE);
	    }
        do{
           // Recibir el menu
    	   if (recv(sockfd, menu, sizeof(menu), 0) < 0) {
        	    perror("Error al recibir el menu");
        	    close(sockfd);
        	    exit(EXIT_FAILURE);
    	    }
            fflush(stdout);
            printf("%s", menu);
    	    scanf("%d", &opc);
            // Enviar opcion del menu
    	    if (send(sockfd, &opc, sizeof(opc), 0) < 0) {
        	    perror("Error al enviar la opcion");
        	    close(sockfd);
        	    exit(EXIT_FAILURE);
    	    }
            // Mensaje de numeros
        	if(recv(sockfd, mensaje, sizeof(mensaje), 0) < 0){
		        perror("Error al recibir el mensaje");
		        close(sockfd);
		        exit(EXIT_FAILURE);
	        }
            fflush(stdout);
	        printf("%s\n", mensaje);
	        scanf("%f %f", &numeros[0], &numeros[1]);
            // Enviar numeros	        
            if(send(sockfd, numeros, sizeof(numeros), 0) < 0){
		        perror("Error al enviar los numeros");
		        close(sockfd);
		        exit(EXIT_FAILURE);
	        }
	        // Recibir resultado
    	    if (recv(sockfd, resultado, sizeof(resultado), 0) < 0) {
        	    perror("Error al recibir");
        	    close(sockfd);
        	    exit(EXIT_FAILURE);
    	    }
    	    printf(" %s\n", resultado);
            // Mensaje de continuar
        	if(recv(sockfd, mensaje, sizeof(mensaje), 0) < 0){
		        perror("Error al recibir el mensaje");
		        close(sockfd);
		        exit(EXIT_FAILURE);
	        }
	        printf("%s\n", mensaje);
            scanf("%d", &opc);
            // Enviar si continuar o no	        
            if(send(sockfd, &opc, sizeof(opc), 0) < 0){
		        perror("Error al enviar los numeros");
		        close(sockfd);
		        exit(EXIT_FAILURE);
	        }
            // Recibir validacion de continuar
        	if(recv(sockfd, &continuar, sizeof(continuar), 0) < 0){
		        perror("Error al recibir el mensaje");
		        close(sockfd);
		        exit(EXIT_FAILURE);
	        }
        }while(continuar);

    	// Cerrar conexión
    	close(sockfd);
	return 0;
}




