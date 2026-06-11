#include <iostream>
#include "dron.h"
#include <cmath>

dron::dron(int cant){
    tam = cant;
    t = new double[tam];
    x = new double[tam];
    y = new double[tam];
    z = new double[tam];
    std::cout << cant << " registros" << std::endl;
}

dron::~dron(){
    delete[]t;
    delete[]x;
    delete[]y;
    delete[]z;
    std::cout << "destructor" << std::endl;
}

void dron::cargar_datos(FILE *arc){
    for(int i=0 ; i<tam ; i++){
        fread(&t[i],sizeof(double),1,arc);
        fread(&x[i],sizeof(double),1,arc);
        fread(&y[i],sizeof(double),1,arc);
        fread(&z[i],sizeof(double),1,arc);
    }
}

void dron::print(FILE *arc){
    for(int i=0 ; i<tam ; i++){
        fprintf(arc,"registro %d\n",i+1);
        fprintf(arc,"tiempo: %.3lfseg\n",t[i]);
        fprintf(arc,"coord. x: %.3lfm\n",x[i]);
        fprintf(arc,"coord. y: %.3lfm\n",y[i]);
        fprintf(arc,"coord. z: %.3lfm\n",z[i]);
        fprintf(arc,"-------------------------------\n");
    }
}

void dron::tiempo_vuelo(FILE *arc){
    double t_vuelo = 0;
    for(int i=1 ; i<tam ; i++){
        if(z[i] > -15.0){
            t_vuelo = t_vuelo + (t[i] - t[i-1]); 
        }
    }
    fprintf(arc,"Tiempo de Vuelo: %.3lfseg\n",t_vuelo);
}

void dron::dist_rec(FILE *arc){
    double eje_x;
    double eje_y;
    double eje_z;
    double dis = 0;
    for(int i=1 ; i<tam ; i++){
        eje_x = x[i] - x[i-1];
        eje_y = y[i] - y[i-1];
        eje_z = z[i] - z[i-1];
        dis = dis + (sqrt((eje_x * eje_x) + (eje_y * eje_y) + (eje_z * eje_z)));
    }
    fprintf(arc,"Distancia Total Recorrida: %.3lfm\n",dis);
}

void dron::vel_max(FILE *arc){
    double eje_x , eje_y , eje_z;
    double dis , vel;
    double vel_max = 0;
    int ins;
    for(int i=1 ; i<tam ; i++){
        eje_x = x[i] - x[i-1];
        eje_y = y[i] - y[i-1];
        eje_z = z[i] - z[i-1];
        dis = sqrt((eje_x * eje_x) + (eje_y * eje_y) + (eje_z * eje_z));
        vel = dis / (t[i] - t[i-1]);
        if(vel > vel_max){
            vel_max = vel;
            ins = i;
        }
    }
    fprintf(arc,"Velocidad Maxima: %.3lfm/s (registro %d)\n",vel_max,ins);
}

void dron::vel_prom(FILE *arc){
    double eje_x , eje_y , eje_z;
    double dis , vel;
    double suma = 0;
    for(int i=1 ; i<tam ; i++){
        eje_x = x[i] - x[i-1];
        eje_y = y[i] - y[i-1];
        eje_z = z[i] - z[i-1];
        dis = sqrt((eje_x * eje_x) + (eje_y * eje_y) + (eje_z * eje_z));
        vel = dis / (t[i] - t[i-1]);
        suma = suma + vel;
    }
    double prom = suma / tam;
    fprintf(arc,"Velocidad Promedio: %.3lfm/s\n",prom);    
}

double dron::get_t(int pos){
    double time = t[pos];
    return time;
}

double dron::get_coordx(int pos){
    double coordx = x[pos];
    return coordx;
}

double dron::get_coordy(int pos){
    double coordy = y[pos];
    return coordy;
}

double dron::get_coordz(int pos){
    double coordz = z[pos];
    return coordz;
}