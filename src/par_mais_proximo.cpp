#include "par_mais_proximo.hpp"
#include "mergesort.hpp"

#include <cmath>

using namespace std;

//referencia : https://www.geeksforgeeks.org/cpp/closest-pair-of-points-in-cpp/
// Retorna o menor entre dois valores double.
double menorDouble(double a, double b) {
    return (a < b) ? a : b;
}

// Calcula a distancia euclidiana entre dois pontos no plano.
double dist(const Point& p1, const Point& p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

// Calcula a menor distancia testando todos os pares de pontos em forca bruta.
double bruteForce(const vector<Point>& P, int n) {
    if (n < 2) {
        return 1e18;
    }

    double minVal = 1e18;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            double d = dist(P[i], P[j]);
            if (d < minVal) {
                minVal = d;
            }
        }
    }
    return minVal;
}

// Ordena a faixa central por y com mergesort e busca pares com distancia menor que d.
double stripClosest(vector<Point>& strip, int size, double d) {
    double minVal = d;
    if (size < 2) {
        return minVal;
    }

    mergeSort(strip, 0, size - 1, [](const Point& a, const Point& b) {
        return a.y < b.y;
    });

    for (int i = 0; i < size; ++i) {
        for (int j = i + 1; j < size && (strip[j].y - strip[i].y) < minVal; ++j) {
            double dAtual = dist(strip[i], strip[j]);
            if (dAtual < minVal) {
                minVal = dAtual;
            }
        }
    }

    return minVal;
}

// Resolve recursivamente o par mais proximo dividindo P (ordenado por x) e checando a faixa.
double closestUtil(const vector<Point>& P, int n) {
    if (n <= 3) {
        return bruteForce(P, n);
    }

    int mid = n / 2;
    Point midPoint = P[mid];

    vector<Point> esq(P.begin(), P.begin() + mid);
    vector<Point> dir(P.begin() + mid, P.end());

    double dl = closestUtil(esq, mid);
    double dr = closestUtil(dir, n - mid);
    double d = menorDouble(dl, dr);

    vector<Point> strip;
    for (int i = 0; i < n; ++i) {
        if (abs(P[i].x - midPoint.x) < d) {
            strip.push_back(P[i]);
        }
    }

    return menorDouble(d, stripClosest(strip, static_cast<int>(strip.size()), d));
}

// Ordena os pontos por x usando mergesort e inicia a busca recursiva do par mais proximo.
double closest(const vector<Point>& P, int n) {
    if (n < 2) {
        return 1e18;
    }

    vector<Point> px(P.begin(), P.begin() + n);
    mergeSort(px, 0, n - 1, [](const Point& a, const Point& b) {
        return a.x < b.x;
    });

    return closestUtil(px, n);
}