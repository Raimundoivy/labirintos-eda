#ifndef PAR_MAIS_PROXIMO_HPP
#define PAR_MAIS_PROXIMO_HPP

#include <vector>

using namespace std;

struct Point {
    double x;
    double y;
};

// Distancia euclidiana entre dois pontos. Complexidade: Theta(1).
double dist(const Point& p1, const Point& p2);

// Menor distancia por forca bruta. Complexidade: Theta(n^2).
double bruteForce(const vector<Point>& P, int n);

// Menor distancia na faixa central ordenada por y via mergesort. Complexidade: O(k log k).
double stripClosest(vector<Point>& strip, int size, double d);

// Recursao sobre P ordenado por x. Complexidade: O(n log^2 n).
double closestUtil(const vector<Point>& P, int n);

// Ordena por x com mergesort e resolve o par mais proximo. Complexidade: O(n log^2 n).
double closest(const vector<Point>& P, int n);

#endif