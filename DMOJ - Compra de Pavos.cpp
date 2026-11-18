//============================================================================
// Name        : Plantilla.cpp
// Author      : Vasha
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C++, Ansi-style
//============================================================================
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#define ERROR 1e-15
#define max(a,b) (a>b?a:b)
#define min(a,b) (a>b?b:a)
#define REP(i,begin,end) for(int i=begin;i<(int)end;++i)
#define MAXN 1000001
#define MINN -110000
#define PI 6.789
#define ENTERA 10.00
#define RACIONAL 0.0001
#define DIVISOR 72.00
using namespace std;
double numero;
int main() {
    //freopen("Input.txt","r",stdin);
     
     for (int i = 0; i <=9; i++) {
        for (int j = 0; j <=9 ; j++) {
             numero=(ENTERA*i+PI+RACIONAL*j)/DIVISOR;
            
           }
            printf("%.2lf\n",numero);
         }
   return 0;
}