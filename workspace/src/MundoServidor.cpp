// Mundo.cpp: implementation of the CMundo class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoServidor.h"
#include "glut.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <iostream>


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


CMundoServidor::CMundoServidor()
{
	Init();
	  
}

CMundoServidor::~CMundoServidor()
{
      close(fd);
      //close(fd_cliente);
      //unlink("Fifo_Cliente");
      
      socket_comunicacion.Close();
      socket_conexion.Close();
      
}

void CMundoServidor::InitGL()
{
	//Habilitamos las luces, la renderizacion y el color de los materiales
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	
	glMatrixMode(GL_PROJECTION);
	gluPerspective( 40.0, 800/600.0f, 0.1, 150);
}

void print(char *mensaje, int x, int y, float r, float g, float b)
{
	glDisable (GL_LIGHTING);

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT) );

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
	glColor3f(r,g,b);
	glRasterPos3f(x, glutGet(GLUT_WINDOW_HEIGHT)-18-y, 0);
	int len = strlen (mensaje );
	for (int i = 0; i < len; i++) 
		glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, mensaje[i] );
		
	glMatrixMode(GL_TEXTURE);
	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	glEnable( GL_DEPTH_TEST );
}
void CMundoServidor::OnDraw()
{
	//Borrado de la pantalla	
   	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Para definir el punto de vista
	glMatrixMode(GL_MODELVIEW);	
	glLoadIdentity();
	
	gluLookAt(0.0, 0, 17,  // posicion del ojo
		0.0, 0.0, 0.0,      // hacia que punto mira  (0,0,0) 
		0.0, 1.0, 0.0);      // definimos hacia arriba (eje Y)    

	/////////////////
	///////////
	//		AQUI EMPIEZA MI DIBUJO
	char cad[100];
	sprintf(cad,"Jugador1: %d",puntos1);
	print(cad,10,0,1,1,1);
	sprintf(cad,"Jugador2: %d",puntos2);
	print(cad,650,0,1,1,1);
	int i;
	for(i=0;i<paredes.size();i++)
		paredes[i].Dibuja();

	fondo_izq.Dibuja();
	fondo_dcho.Dibuja();
	jugador1.Dibuja();
	jugador2.Dibuja();
	esfera.Dibuja();

	/////////////////
	///////////
	//		AQUI TERMINA MI DIBUJO
	////////////////////////////

	//Al final, cambiar el buffer
	glutSwapBuffers();
}

void CMundoServidor::OnTimer(int value)
{	
	jugador1.Mueve(0.025f);
	jugador2.Mueve(0.025f);
	esfera.Mueve(0.040f);
	int i;
	for(i=0;i<paredes.size();i++)
	{
		paredes[i].Rebota(esfera);
		paredes[i].Rebota(jugador1);
		paredes[i].Rebota(jugador2);
	}

	jugador1.Rebota(esfera);
	jugador2.Rebota(esfera);
	
	if(fondo_izq.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=2+2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=2+2*rand()/(float)RAND_MAX;
		puntos2++;
		
		char mensaje[100];
		sprintf(mensaje,"Marca el de la derecha 1 punto. Marcador %d - %d",puntos1,puntos2);
		
		    write(fd,mensaje,strlen(mensaje));
		  if (puntos2>=3 || puntos1>=3)
		  {
		      exit(0);
		      }
		  
		
	}

	if(fondo_dcho.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=-2-2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=-2-2*rand()/(float)RAND_MAX;
		puntos1++;
		
		char mensaje[100];
		sprintf(mensaje,"Marca el de la izquierda 1 punto. Marcador %d - %d",puntos1,puntos2);
		  write(fd,mensaje,strlen(mensaje));
		  
		  if (puntos2>=3 || puntos1>=3)
		      {
		      exit(0);
		      }
	      	  
          }
            
        char cad[200];
      sprintf(cad,"%f %f %f %f %f %f %f %f %f %f %d %d", esfera.centro.x,esfera.centro.y,         jugador1.x1,jugador1.y1,jugador1.x2,jugador1.y2,jugador2.x1,jugador2.y1,jugador2.x2,jugador2.y2, puntos1, puntos2);
      //write(fd_cliente,&cad,sizeof(cad)); esto en practica 4 con fifos
      socket_comunicacion.Send(cad,sizeof(cad));
            
}

void CMundoServidor::OnKeyboardDown(unsigned char key, int x, int y)
{
	switch(key)
	{
//	case 'a':jugador1.velocidad.x=-1;break;
//	case 'd':jugador1.velocidad.x=1;break;
	case 's':jugador1.velocidad.y=-4;break;
	case 'w':jugador1.velocidad.y=4;break;
	case 'i':jugador2.velocidad.y=-4;break;
	case 'o':jugador2.velocidad.y=4;break;

	}
}

void CMundoServidor::Init()
{
	Plano p;
//pared inferior
	p.x1=-7;p.y1=-5;
	p.x2=7;p.y2=-5;
	paredes.push_back(p);

//superior
	p.x1=-7;p.y1=5;
	p.x2=7;p.y2=5;
	paredes.push_back(p);

	fondo_izq.r=0;
	fondo_izq.x1=-7;fondo_izq.y1=-5;
	fondo_izq.x2=-7;fondo_izq.y2=5;

	fondo_dcho.r=0;
	fondo_dcho.x1=7;fondo_dcho.y1=-5;
	fondo_dcho.x2=7;fondo_dcho.y2=5;

	//a la izq
	jugador1.g=0;
	jugador1.x1=-6;jugador1.y1=-1;
	jugador1.x2=-6;jugador1.y2=1;

	//a la dcha
	jugador2.g=0;
	jugador2.x1=6;jugador2.y1=-1;
	jugador2.x2=6;jugador2.y2=1;
	
	fd=open("FIFO",O_WRONLY);
	 if (fd < 0)
	  {
	    perror("No se ha podido abrir la FIFO");
	    exit(1);
	  }  
	  
	  //unlink("Fifo_Cliente");
	  //* crear el FIFO */
            //if (mkfifo("Fifo_Cliente",0666)<0) {
              //perror("No puede crearse el FIFO");
                //exit(1);
            //}
	      
	  //fd_cliente=open("Fifo_Cliente",O_WRONLY);
	     // if (fd < 0)
	      //{
	        //perror("No se ha podido abrir la FIFO");
	        //exit(1);
	      //}  
	      
	   //Creacion fifo con cliente de teclas pulsadas
	       
	       //unlink("Fifo_Comandos");
            	//mkfifo("Fifo_Comandos",0777);
                //fd_comandos=open("Fifo_Comandos",O_RDONLY);
    
	   char ip[]= "10.0.2.15";        
	   if(socket_conexion.InitServer(ip,3000)<0)  //InitServer hace el int socket,bind y el listen
	   {
	        perror("Error al iniciar el servidor\n");
	        exit(1);   
	  }      
	           
	  // Esperar a que se conecte el cliente
          socket_comunicacion = socket_conexion.Accept();    //Servidor bloqueado hasta que se conecte el cliente y devuelve el otro socket conexion para comunicarse con el
          
          //Recibir nombre del cliente
	  char nombre[100];
	  socket_comunicacion.Receive(nombre, sizeof(nombre));
	  printf("Cliente conectado: %s\n", nombre);
	  
	  
	 //Hilo para recibir las teclas          
	 pthread_create(&id_hilo,NULL,hilo_comandos,this);   
	  
}

void*CMundoServidor::hilo_comandos(void* d)
{
    CMundoServidor* p=
       (CMundoServidor*)d;

    p->RecibeComandosJugador();

    return NULL;
}

void CMundoServidor::RecibeComandosJugador()
{
     
    
 while (1) {
            //usleep(10); no hace falta pq en el Receive ya se queda esperando datos
            char cad[100];
            //read(fd_comandos, cad, sizeof(cad));
            char key;
            //sscanf(cad,"%c",&key);
            if (socket_comunicacion.Receive(&key,1)<=0)
              break;
            
                  if(key=='s')jugador1.velocidad.y=-4;
                  if(key=='w')jugador1.velocidad.y=4;
                  if(key=='i')jugador2.velocidad.y=-4;
                  if(key=='o')jugador2.velocidad.y=4;
      }

  //close(fd_comandos);

}

