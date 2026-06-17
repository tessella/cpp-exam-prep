#include <iostream>
#include <vector>
#include <cmath>
#include <cassert>
#include <iomanip>
#include <memory>
#include <random>
#include <functional>
#include <tuple>


/*

Templates — template<typename T> lets you write a class once that 
works with any type. The type gets "filled in" when you instantiate 
it like Matrix<double>.

Operator overloading — you can redefine what operators mean for your class. 
operator() lets objects be called like functions, and operator<< lets 
them work with std::cout. The key insight is that member operators
act on the object itself (left-hand side), while free functions are 
needed when the left-hand side isn't your class.

Const correctness — you need const and non-const versions of operator() 
because reading from a const reference requires a const method, while 
writing requires a non-const one.

References — T& as a return type lets callers modify the original data, 
const T& lets them read without copying, and const Matrix<T>& as a 
parameter avoids copying the whole matrix into a function.

*/

////////////////////////
//
//  Exercise 1
//
////////////////////////


template<typename T> 
class Matrix {
public:
    unsigned int rows;
    unsigned int columns;
    std::vector<T> matValues;
    // constructor sets rows, columns and fills vector with values, which later
    // can be edited:
    Matrix(unsigned int r, unsigned int c, T fillVal) { 
        rows = r; 
        columns = c;  
        matValues.assign(r * c, fillVal);
    }
    // operator lets you use an object as if you were "calling" it,
    // like a function. Basically allows you to redefine existing C++ stuff to
    // suit your needs.

    // need both const and non const versions of matrix class for when I need 
    // to view and write

    T& operator()(unsigned int i, unsigned int j) { 
        return matValues[i * columns + j]; 
    }

    const T& operator()(unsigned int i, unsigned int j) const { 
        return matValues[i * columns + j]; 
    }
};

// accessing const matrix here requires const operator() overloader above:
template<typename T> 
std::ostream& operator<<(std::ostream& a, const Matrix<T>& b) {
    for (unsigned int i = 0; i < b.rows; i++) {
        for (unsigned int j = 0; j < b.columns; j++) {
            a << std::setw(8) << b(i, j);   
        }
        a << "\n";
    }  
    return a; 
}

template<typename T>
Matrix<T> cholesky_banachiewicz(const Matrix<T>& A) {
    assert(A.columns == A.rows);
    unsigned int n = A.columns;
    Matrix<T> L(n, n, 0);
    for (unsigned int i = 0; i < n; i++) {
        for (unsigned int j = 0; j < i + 1; j++) {
            T sum = 0;
            for (unsigned int k = 0; k < j; k++) {
                sum += L(i, k) * L(j, k);
            }
            if (i == j) {
                L(i, j) = sqrt(A(i, i) - sum);
            } else {
                L(i, j) = (1.0 / L(j, j)) * (A(i, j) - sum);
            }
        }
    }
    return L;
}

////////////////////////
//
//  Exercise 2
//
////////////////////////

// inheritance lets you create new class that is a specialised version of
// existing class:
// Templated version:
template<typename T>
class Base {
  // ....
};

template<typename T>
class Derived : public Base<T> {
// ...
};


// Distribution is an abstract class, cannot create Distribution<T> 
// object directly
template<typename T>
class Distribution {
public:

    // RULE: IF A CLASS HAS VIRTUAL FUNCTIONS, IT NEEDS TO HAVE VIRTUAL
    // DESTRUCTORS
    // Why? std::unique_ptr<Distribution<double>> distribution_ptr = ...;
    // When unique_ptr destroys object, it does so through  Distribution<double>*
    // pointer, which needs to fill in the class's destructor, which won't happen
    // without a virtual destructor

    virtual ~Distribution() = default;

    // = 0 means there is no default implementation, derived classes
    // must provide their on inverse_cdf

    // in derived classes use override to replace inverse_cdf 
    // with class's specific
    virtual T inverse_cdf(T probability) const = 0;
    
};

template<typename T>
T inversion_method(T u, const Distribution<T>& distribution) {
    return distribution.inverse_cdf(u);
}

template<typename T>
class StandardNormalDistribution : public Distribution<T> {
public:
    T inverse_cdf(T probability) const override {
        return sqrt(static_cast<T>(2)) * erf(static_cast<T>(2) * probability - 1);
    }
};

template<typename T>
class StandardExponentialDistribution : public Distribution<T> {
public:
    T inverse_cdf(T probability) const override {
        return -log(static_cast<T>(1) - probability);
    }
};

template<typename T>
class ParetoDistribution : public Distribution<T> {
private:
    T a;
    T b;
public:
    
    ParetoDistribution(T _a, T _b) {
        a = _a;
        b = _b;
    }

    // can also be ParetoDistribution(T _a, T _b) : a(_a), b(_b) {}

    T inverse_cdf(T probability) const override {
        return (b) / (pow((static_cast<T>(1) - probability), static_cast<T>(1)/a));
    }
};

// run later:
// a = std::mt19937 generator(42L);

// std::unique_ptr

////////////////////////
//
//  Exercise 3
//
////////////////////////

int min_dist_index(const size_t vertex_count, int distance[], bool visited[]) {
    int min = INT_MAX;
    int index = 0;
    for (size_t i = 0; i < vertex_count; ++i) {
        if ((visited[i] == false) && (distance[i] < min)) {
            min = distance[i];
            index = i;
        }
    }
    return index;
}

int* djikstra_algorithm(const size_t vertex_count, int** graph, const size_t source) {
    int* distance = new int[vertex_count];
    bool* visited = new bool[vertex_count];
    for (size_t i = 0; i < vertex_count; ++i) {
        visited[i] = false;
    }
    for (size_t i = 0; i < vertex_count; ++i) {
        distance[i] = INT_MAX;
    }
    distance[source] = 0;

    for (size_t i = 0; i < vertex_count; ++i) {
        int index = min_dist_index(vertex_count, distance, visited);
        visited[index] = true;
        for (size_t k = 0; k < vertex_count; ++k) {
            if ((visited[k] == false) && (graph[index][k] != 0) && (distance[index] + graph[index][k] < distance[k])) {
                distance[k] = distance[index] + graph[index][k];
            }
        }
    }
    delete[] visited;
    return distance;
}

////////////////////////
//
//  Exercise 4
//
////////////////////////

double newton_raphson(double x, 
    std::function<double(double)> func, 
    std::function<double(double)> deriv_func, 
    double epsilon) {

    double h = func(x) / deriv_func(x);
    while (std::abs(h) > epsilon) {
        x -= h;
        h = func(x) / deriv_func(x);
    }

    return x;
};

double B_zero_calculator(
    std::function<double(double)> func, 
    std::function<double(double)> func_deriv,
    double given_bond_price,
    double coupon,
    double guess,
    double epsilon) {

    double yield = newton_raphson(guess, func, func_deriv, epsilon) - 1;
    double factor = yield + 1;

    return (given_bond_price + coupon * pow(factor, 2) + coupon * factor + coupon) * (1.0 / (pow(factor, 3)));

}



////////////////////////
//
//  Main
//
////////////////////////

int main() {

    // 1:

    Matrix<double> A(3, 3, 0.0);
    std::cout << A << "\n";
    A(0, 0) = 4.; 
    A(0, 1) = 12.; 
    A(0, 2) = -16.; 
    A(1, 0) = 12.; 
    A(1, 1) = 37.; 
    A(1, 2) = -43.; 
    A(2, 0) = -16.; 
    A(2, 1) = -43.; 
    A(2, 2) = 98.;
    std::cout << A << "\n";

    Matrix<double> L = cholesky_banachiewicz(A);

    std::cout << L << std::endl;

    // 2:

    std::mt19937 generator(42L);
    std::uniform_real_distribution<double> distribution(0., 1.);

    std::cout << "Uniforms:" << std::endl;
    std::vector<double> uniforms;
    for (size_t i = 0; i < 10; ++i) {
        uniforms.push_back(distribution(generator));
        std::cout << uniforms.back() << std::endl;
    }


    std::cout << "Standard normals:" << std::endl;
    std::unique_ptr<Distribution<double>> distribution_ptr = std::make_unique<StandardNormalDistribution<double>>();
    for (auto u: uniforms) {
        std::cout << inversion_method(u, *distribution_ptr) << std::endl;
    }

    std::cout << "Standard exponentials:" << std::endl;
    distribution_ptr = std::make_unique<StandardExponentialDistribution<double>>();
    for (auto u : uniforms) {
        std::cout << inversion_method(u, *distribution_ptr) << std::endl;
    }

    double a = .1;
    double b = .2;
    std::cout << "Pareto(" << a << ", " << b << "):" << std::endl;
    distribution_ptr = std::make_unique<ParetoDistribution<double>>(a, b);
    for (auto u : uniforms) {
        if (u >= b) std::cout << inversion_method(u, *distribution_ptr) << std::endl;
    }

    std::cout << "\n";

    // 4:
    double B5 = 1082.27;
    double B3 = 1099.84;
    double C = 80.0;
    double x;

    // lambda thing:

    std::function<double(double)> func = [=] (double x) {
        return B5 - B3 * pow(x, 2) + C * ( x + 1);
    };

    std::function<double(double)> func_deriv = [=] (double x) {
        return -2 * B3 * x + C;
    };

    double B0 = B_zero_calculator(func, func_deriv, B3, C, 1000.0, 0.0001);
    double yield = newton_raphson(1000, func, func_deriv, 0.0001) - 1;
    std::cout << B0 << "\n";
    std::cout << yield << "\n";

    constexpr size_t vertex_count{ 6 };
    int** graph = new int*[vertex_count];
    for (size_t i = 0; i < vertex_count; ++i) {
        graph[i] = new int [vertex_count];
    }
    
    std::cout << "\n";
    std::cout << "Djikstra section: " << std::endl;

    graph [ 0 ] [ 0 ] = 0;  graph [ 0 ] [ 1 ] = 1; 
    graph [ 0 ] [ 2 ] = 2;  graph [ 0 ] [ 3 ] = 0;  
    graph[ 0 ] [ 4 ] = 0;  graph [ 0 ] [ 5 ] = 0;
    graph [ 1 ] [ 0 ] = 1;  graph [ 1 ] [ 1 ] = 0;  
    graph [ 1 ] [ 2 ] = 0;  graph [ 1 ] [ 3 ] = 5;  
    graph[ 1 ] [ 4 ] = 1;  graph [ 1 ] [ 5 ] = 0;
    graph [ 2 ] [ 0 ] = 2;  graph [ 2 ] [ 1 ] = 0;  
    graph [ 2 ] [ 2 ] = 0;  graph [ 2 ] [ 3 ] = 2;  
    graph[ 2 ] [ 4 ] = 3;  graph [ 2 ] [ 5 ] = 0;
    graph [ 3 ] [ 0 ] = 0;  graph [ 3 ] [ 1 ] = 5;  
    graph [ 3 ] [ 2 ] = 2;  graph [ 3 ] [ 3 ] = 0;  
    graph[ 3 ] [ 4 ] = 2;  graph [ 3 ] [ 5 ] = 2;
    graph [ 4 ] [ 0 ] = 0;  graph [ 4 ] [ 1 ] = 1;
    graph [ 4 ] [ 2 ] = 3;  graph [ 4 ] [ 3 ] = 2;  
    graph[ 4 ] [ 4 ] = 0;  graph [ 4 ] [ 5 ] = 1;
    graph [ 5 ] [ 0 ] = 0;  graph [ 5 ] [ 1 ] = 0;  
    graph [ 5 ] [ 2 ] = 0;  graph [ 5 ] [ 3 ] = 2;  
    graph[ 5 ] [ 4 ] = 1;  graph [ 5 ] [ 5 ] = 0;

    int* distance;
    for (size_t j = 0; j < vertex_count; ++j) {
        distance = djikstra_algorithm(vertex_count, graph, j);
        char vertex = 65 + j;
        std::cout << "Vertex\t\tDistance from vertex " << vertex << std::endl;
        for (size_t k = 0; k < vertex_count; ++k) {
            char str = 65 + k;
            std::cout << str << "\t\t\t" << distance[k] << std::endl;
        }
        delete [] distance;
    }

}
