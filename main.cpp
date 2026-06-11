#include <iostream>
#include "dron.h"
#include  <cmath>

int main(){
    FILE *f = fopen("trajectory_1.dat","rb");
    FILE *f2 = fopen("trajectory_2.dat","rb");
    FILE *f3 = fopen("trajectory_3.dat","rb");
    FILE *fout = fopen("informacion.txt","wb");
    if(f==NULL || f2==NULL || f3==NULL || fout==NULL){
        std::cout << "error al abrir el archivo" << std::endl;
        return -1;
    }
    fseek(f,0,SEEK_END);
    fseek(f2,0,SEEK_END);
    fseek(f3,0,SEEK_END);

    int c1 = ftell(f)/sizeof(double)/4;
    int c2 = ftell(f2)/sizeof(double)/4;
    int c3 = ftell(f3)/sizeof(double)/4;

    fseek(f,0,SEEK_SET);
    fseek(f2,0,SEEK_SET);
    fseek(f3,0,SEEK_SET);

    dron d1(c1);
    dron d2(c2);
    dron d3(c3);

    d1.cargar_datos(f);
    d2.cargar_datos(f2);
    d3.cargar_datos(f3);

    fprintf(fout,"Dron 1:\n");
    d1.tiempo_vuelo(fout);
    d1.dist_rec(fout);
    d1.vel_max(fout);
    d1.vel_prom(fout);
    fprintf(fout,"-------------------------------------\n");
    fprintf(fout,"Dron 2:\n");
    d2.tiempo_vuelo(fout);
    d2.dist_rec(fout);
    d2.vel_max(fout);
    d2.vel_prom(fout);
    fprintf(fout,"-------------------------------------\n");
    fprintf(fout,"Dron 3:\n");
    d3.tiempo_vuelo(fout);
    d3.dist_rec(fout);
    d3.vel_max(fout);
    d3.vel_prom(fout);
    fprintf(fout,"-------------------------------------\n");

    int reg;
    double dis_min, disx , disy , disz, dis;
    for(int i=0 ; i<c1 ; i++){
        disx = d1.get_coordx(i) - d2.get_coordx(i);
        disy = d1.get_coordy(i) - d2.get_coordy(i);
        disz = d1.get_coordz(i) - d2.get_coordz(i);
        dis = sqrt(pow(disx,2) + pow(disy,2) + pow(disz,2));
        if(i=0){
            dis_min = dis; 
            reg = i;
        }
        if(dis < dis_min){
            dis_min = dis;
            reg = i;
        }
    }
    fprintf(fout,"distancia minima entre drones 1 y 2: %.3lfm (registro %d)\n",dis_min,reg);
    fprintf(fout,"-------------------------------------\n");

    for(int i=0 ; i<c1 ; i++){
        disx = d1.get_coordx(i) - d3.get_coordx(i);
        disy = d1.get_coordy(i) - d3.get_coordy(i);
        disz = d1.get_coordz(i) - d3.get_coordz(i);
        dis = sqrt(pow(disx,2) + pow(disy,2) + pow(disz,2));
        if(i=0){
            dis_min = dis; 
            reg = i;
        }
        if(dis < dis_min){
            dis_min = dis;
            reg = i;
        }
    }
    fprintf(fout,"distancia minima entre drones 1 y 3: %.3lfm (registro %d)\n",dis_min,reg);
    fprintf(fout,"-------------------------------------\n");

    for(int i=0 ; i<c2 ; i++){
        disx = d3.get_coordx(i) - d2.get_coordx(i);
        disy = d3.get_coordy(i) - d2.get_coordy(i);
        disz = d3.get_coordz(i) - d2.get_coordz(i);
        dis = sqrt(pow(disx,2) + pow(disy,2) + pow(disz,2));
        if(i=0){
            dis_min = dis; 
            reg = i;
        }
        if(dis < dis_min){
            dis_min = dis;
            reg = i;
        }
    }
    fprintf(fout,"distancia minima entre drones 2 y 3: %.3lfm (registro %d)\n",dis_min,reg);
    fprintf(fout,"-------------------------------------\n");

    fclose(f);
    fclose(f2);
    fclose(f3);
    fclose(fout);

    return 0;
}