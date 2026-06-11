#pragma once

class dron{
private:
    double *t;
    double *x;
    double *y;
    double *z;
    int tam;
public:
    dron(int cant);
    ~dron();     
    void cargar_datos(FILE *arc);
    void print(FILE *arc);
    void tiempo_vuelo(FILE *arc);
    void dist_rec(FILE *arc);
    void vel_max(FILE *arc);
    void vel_prom(FILE *arc);
    void coord(FILE *arc);
    double get_t(int pos);
    double get_coordx(int pos);
    double get_coordy(int pos);
    double get_coordz(int pos);
};