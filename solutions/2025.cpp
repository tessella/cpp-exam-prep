#include <iostream>
#include <cmath>
#include <vector>
#include <iomanip>
#include <cassert>
#include <random>
#include <algorithm>
#include <functional>
//#include <limits>

/////////////////////////
///
///     Exercise 1
///
/////////////////////////

template<typename T>
class Matrix {
public:
    size_t rows;
    size_t cols;
    std::vector<T> values;

    Matrix(size_t r) {
        rows = r;
        cols = r;
        for (size_t i = 0; i < r * r; ++i ) {
            values.push_back(T(0));
        }
    }

    Matrix(size_t r, size_t c) {
        rows = r;
        cols = c;
        for (size_t i = 0; i < r * c; ++i ) {
            values.push_back(T(0));
        }
    }

    Matrix(size_t r, size_t c, std::vector<T> vals) {
        rows = r;
        cols = c;
        for (size_t i = 0; i < r * c; ++i) {
            values.push_back(T(vals[i]));
        }
    }

    T& operator()(size_t i, size_t j) { // pass by reference to be able to edit the original entry
        return values[i * cols + j];
    }

    void print() {
        for (size_t i = 0; i < rows; ++i) {
            for (size_t j = 0; j < cols; ++j) {
                std::cout << std::setw(8) << (*this)(i, j);
            }
            std::cout << "\n";
        }
    }

};

template<typename T>
void lu_decomposition(Matrix<T> A, Matrix<T>& L, Matrix<T>& U) {
    assert(A.cols == A.rows);
    size_t n = A.cols;
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = i; j < n; ++j) {
            U(i, j) = A(i, j);
            for (size_t k = 0; k < i; ++k) {
                U(i, j) -= L(i, k) * U(k, j);
            }
        }
        for (size_t j = i; j < n; ++j) {
            if (i == j) {
                L(i, j) = 1;
            } else {
                L(j, i) = A(j, i);
                for (size_t k = 0; k < i; ++k) {
                    L(j, i) -= L(j, k) * U(k, i);
                }
                L(j, i) /= U(i, i);  
            }
        }
    }
}

/////////////////////////
///
///     Exercise 2
///
/////////////////////////

std::mt19937 gen(42L);
std::normal_distribution distribution;

double monte_carlo_option_price(double S0, double K,
    double r, double sigma, double T, double M) {
    double total = 0;
    for (size_t i = 0; i < M; ++i) {
        double exponent = (r - (sigma * sigma)/2.) * T + sigma * sqrt(T) * distribution(gen);
        double ST = S0 * exp(exponent);
        total += std::max(ST - K, 0.);
    }
    return total * (1/M) * exp(-r * T);
}

/////////////////////////
///
///     Exercise 3
///
/////////////////////////

typedef std::tuple<int, int, int> Edge;



std::vector<int> bellman_ford(int V, std::vector<Edge> edges, int source) {
    std::vector<int> distance(V, INFINITY);
    distance[0] = 0;
    for (int i = 0; i < abs(V)-1; ++i) {
        for (int j = 0; j < edges.size(); ++j) {
            if (distance[std::get<0>(edges[j])] + std::get<2>(edges[j]) < distance[std::get<1>(edges[j])]) {
                distance[std::get<1>(edges[j])] = distance[std::get<0>(edges[j])] + std::get<2>(edges[j]);
            }
        }
    }
    for (int i = 0; i < edges.size(); ++i) {
        if (distance[std::get<0>(edges[i])] + std::get<2>(edges[i]) < distance[std::get<1>(edges[i])]) {
            std::cout << "Negative weight cycle detected" << std::endl;
        }
    }
    return distance;
}

/////////////////////////
///
///     Exercise 4
///
/////////////////////////

double newton_raphson(
    double initial_guess, 
    std::function<double(double)> func, 
    std::function<double(double)> deriv_func,
    double epsilon) {

    double h = func(initial_guess) / deriv_func(initial_guess);
    std::cout << "h: " << h << std::endl;
    std::cout << "func: " << func(initial_guess) << std::endl;
    std::cout << "deriv: " << deriv_func(initial_guess) << std::endl;
    while (std::abs(h) > epsilon) {
        initial_guess -= h;
        h = func(initial_guess)/deriv_func(initial_guess);
    }
    return initial_guess;  
}






int main() {
    Matrix<double> A(3), L(3), U(3);
    A(0,0) = 2; A(0,1) = -1; A(0,2) = -2;
    A(1,0) = -4; A(1,1) = 6; A(1,2) = 3;
    A(2,0) = -4; A(2,1) = -2; A(2,2) = 8; 
    A.print();
    lu_decomposition(A, L, U);
    std::cout << "L matrix:\n";
    L.print();
    std::cout << "U matrix:\n";
    U.print();
    
    double S0 = 100;
    double K = 100; 
    double r = 0.05;
    double sigma = 0.2;
    double T = 1.0;
    double M = 10000;

    std::cout << "Option price 1: " << monte_carlo_option_price(S0, K, r, sigma, T, M) << std::endl;

    int V = 5;

    std::vector<Edge> edges = {
        {0, 1, -1}, {0, 2, 4}, {1, 2, 3},
        {1, 3, 2}, {1, 4, 2}, {3, 2, 5},
        {3, 1, 1}, {4, 3, -3}
    };

    int source = 0;

    std::vector<int> distances = bellman_ford(V, edges, source);

    std::cout << "Vertex distances from " << source << "\n";
    for (int i = 0; i < V; ++i) {
        std::cout << "Vertex" << i << " : " << distances[i] << std::endl;
    }

    double C = 30;
    double F = 1000;
    double n = 20;
    double P = 950;

    std::function<double(double)> func = [=] (double y){
        double term_a = F * (1/ pow(1 + y/2, n));
        double term_b = 0;
        for (int i = 1; i < n + 1; ++i) {
            term_b += C * pow(1 + y/2, -i);
        }
        return (term_a + term_b) - P;
    };

    std::function<double(double)> func_deriv = [=] (double y) {
        double term_b = 0;
        for (int t = 1; t < n + 1; ++t) {
            term_b += C * (-t) * pow(1 + y/2, -t-1) * 0.5;
        }
        double term_a = 0.5 * F * (-n) * pow(1+y/2, -n-1);
        return term_a + term_b;
    };

    double y = newton_raphson(0.02, func, func_deriv, 0.0001);

    std::cout << "\n" << y << std::endl;

    std::cout << func(y) + 950 << std::endl; 



}