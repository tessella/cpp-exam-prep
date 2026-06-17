#include <iostream>
#include <functional>
#include<cmath>
#include <algorithm>
#include <cassert>
#include <random>
#include <complex>
#include <iomanip>

//////////////////////
///
///    Exercise 1
///
//////////////////////

class Bond {
private:
    double face_value;
    double coupon;
    size_t time_to_maturity;
public:
    Bond(double par, double C, size_t ttm) {
        time_to_maturity = ttm;
        coupon = C;
        face_value = par;
    }

    double get_ttm() const {
        return time_to_maturity;
    }
    double get_c() const {
        return coupon;
    }
    double get_face_value() const {
        return face_value;
    }

    double get_price(double y) const {
        double par = this->face_value;
        size_t n = this->time_to_maturity;
        double C = this->coupon;
        double b = par / pow(1 + y, n);
        double a = 0;
        for (size_t i = 1; i < n + 1; ++i) {
            a += C / pow(1 + y, i);
        } 
        return a + b;
    }
};

template<typename F>
double secant_method(const F& f, double x_0, double x_1, double epsilon) {
    do {
        double f_0 = f(x_0);
        double f_1 = f(x_1);
        double x = (x_0 * f_1 - x_1 * f_0) / (f_1 - f_0);
        x_0 = x_1;
        x_1 = x;
    } while (fabs(x_1 - x_0) >= epsilon);

    return x_1;
}

//////////////////////
///
///    Exercise 2
///
//////////////////////

class RandomNumberGenerator {
private:
    uint64_t seed;
public:
    RandomNumberGenerator(uint64_t seed_) {
        seed = seed_;
    }

    uint64_t get_seed() const {
        return seed;
    }

    void set_seed(uint64_t seed_) {
        seed = seed_;
    }

    virtual uint64_t get_random_integer() = 0;

    virtual void get_uniform_draws(std::vector<double>& draws) = 0;

    virtual ~RandomNumberGenerator() = default;
};


class LinearCongruentialGenerator : public RandomNumberGenerator {
private:
    size_t modulus;
    size_t multiplier;
    size_t increment;
public:
    LinearCongruentialGenerator(size_t seed) : RandomNumberGenerator(seed) {
        modulus = pow(2, 32);
        multiplier = 1664525;
        increment = 1013904223;
    }

    LinearCongruentialGenerator(size_t modulus_, size_t multiplier_, size_t increment_, size_t seed) : RandomNumberGenerator(seed) {
        assert((modulus_ > 0) && (0 < multiplier_ && multiplier_ < modulus_) && (0 <= increment_ && increment_ < modulus_));
        modulus = modulus_;
        multiplier = multiplier_;
        increment = increment_;
    }

    virtual uint64_t get_random_integer() override {
        auto a = (multiplier * this->get_seed() + increment) % modulus;
        set_seed(a);
        return a;
    }

    virtual void get_uniform_draws(std::vector<double>& nums) override {
        for (size_t i = 0; i < nums.size(); ++i) {
            nums[i] = nums[i] / (1. + (modulus - 1));
        }
    }

};

//////////////////////
///
///    Exercise 3
///
//////////////////////

std::mt19937 gen;

class ProcessGenerator {
public:
    virtual double operator()(double x) = 0;

    virtual ~ProcessGenerator() = default;
};

class RandomWalkGenerator : public ProcessGenerator {
public:
    double F;
    double Q;
    double seed;

    RandomWalkGenerator(double f, double q, double seed_) {
        F = f;
        Q = q;
        seed = seed_;
    }

    virtual double operator()(double x) override {

    }

};

//////////////////////
///
///    Exercise 4
///
//////////////////////

template<typename T>
class QObj {
private:
    std::array<std::array<std::complex<T>, 2>, 2> mat;
public:
    QObj() {
        mat[0][0] = 0;
        mat[0][1] = 0;
        mat[1][0] = 0;
        mat[1][1] = 0;
    }



    QObj(const std::initializer_list<std::initializer_list<std::complex<T>>>& vals) {
        auto row1 = vals.begin();
        auto row2 = row1 + 1;
        auto r00 = row1->begin();
        auto r01 = r00 + 1;
        auto r10 = row2->begin();
        auto r11 = r10 + 1;

        mat[0][0] = *r00;
        mat[0][1] = *r01;
        mat[1][0] = *r10;
        mat[1][1] = *r11;
    }

    std::complex<T> get_00() const {
        return mat[0][0];
    }

    std::complex<T> get_01() const {
        return mat[0][1];
    }

    std::complex<T> get_10() const {
        return mat[1][0];
    }

    std::complex<T> get_11() const {
        return mat[1][1];
    }

    QObj<T> operator+(const QObj<T>& a) const {
        std::complex<T> r00 = this->get_00();
        std::complex<T> r01 = this->get_01();
        std::complex<T> r10 = this->get_10();
        std::complex<T> r11 = this->get_11();

        std::complex<T> a00 = a.get_00();
        std::complex<T> a01 = a.get_01();
        std::complex<T> a10 = a.get_10();
        std::complex<T> a11 = a.get_11();

        return QObj{{{r00 + a00}, {r01 + a01}},{{r10 + a10}, {r11 + a11}}}; 

    }

    QObj<T> operator-(const QObj<T>& a) const {
        std::complex<T> r00 = this->get_00();
        std::complex<T> r01 = this->get_01();
        std::complex<T> r10 = this->get_10();
        std::complex<T> r11 = this->get_11();

        std::complex<T> a00 = a.get_00();
        std::complex<T> a01 = a.get_01();
        std::complex<T> a10 = a.get_10();
        std::complex<T> a11 = a.get_11();

        return QObj{{{r00 - a00}, {r01 - a01}},{{r10 - a10}, {r11 - a11}}}; 

    }

    QObj<T>& operator*=(const std::complex<T>& a) {
        std::complex<T> r00 = this->get_00();
        std::complex<T> r01 = this->get_01();
        std::complex<T> r10 = this->get_10();
        std::complex<T> r11 = this->get_11();

        mat[0][0] = a * r00;
        mat[0][1] = a * r01;
        mat[1][0] = a * r10;
        mat[1][1] = a * r11;

        return *this;
    }

    QObj<T> operator*(const QObj<T>& a) const {

        std::complex<T> r00 = this->get_00();
        std::complex<T> r01 = this->get_01();
        std::complex<T> r10 = this->get_10();
        std::complex<T> r11 = this->get_11();

        std::complex<T> a00 = a.get_00();
        std::complex<T> a01 = a.get_01();
        std::complex<T> a10 = a.get_10();
        std::complex<T> a11 = a.get_11();

        std::complex<T> res00 = r00 * a00 + r01 * a10;
        std::complex<T> res01 = r00 * a01 + r01 * a11;
        std::complex<T> res10 = r10 * a00 + r11 * a10;
        std::complex<T> res11 = r10 * a10 + r11 * a11;

        return QObj{{{res00}, {res01}},{{res10}, {res11}}};
    }



    QObj<T>& operator+=(const QObj<T>& a) {

        std::complex<T> r00 = this->get_00();
        std::complex<T> r01 = this->get_01();
        std::complex<T> r10 = this->get_10();
        std::complex<T> r11 = this->get_11();

        std::complex<T> a00 = a.get_00();
        std::complex<T> a01 = a.get_01();
        std::complex<T> a10 = a.get_10();
        std::complex<T> a11 = a.get_11();

        mat[0][0] = r00 + a00;
        mat[0][1] = r01 + a01;
        mat[1][0] = r10 + a10;
        mat[1][1] = r11 + a11;

        return *this;

    }

    QObj<T>& operator-=(const QObj<T>& a) {

        std::complex<T> r00 = this->get_00();
        std::complex<T> r01 = this->get_01();
        std::complex<T> r10 = this->get_10();
        std::complex<T> r11 = this->get_11();

        std::complex<T> a00 = a.get_00();
        std::complex<T> a01 = a.get_01();
        std::complex<T> a10 = a.get_10();
        std::complex<T> a11 = a.get_11();

        mat[0][0] = r00 - a00;
        mat[0][1] = r01 - a01;
        mat[1][0] = r10 - a10;
        mat[1][1] = r11 - a11;

        return *this;

    }

    QObj<T>& operator*=(const QObj<T>& a) {

        std::complex<T> r00 = this->get_00();
        std::complex<T> r01 = this->get_01();
        std::complex<T> r10 = this->get_10();
        std::complex<T> r11 = this->get_11();

        std::complex<T> a00 = a.get_00();
        std::complex<T> a01 = a.get_01();
        std::complex<T> a10 = a.get_10();
        std::complex<T> a11 = a.get_11();

        mat[0][0] = r00 * a00 + r01 * a10;
        mat[0][1] = r00 * a01 + r01 * a11;
        mat[1][0] = r10 * a00 + r11 * a10;
        mat[1][1] = r10 * a10 + r11 * a11;

        return *this;
    }

    
};

template<typename T>
QObj<T> operator*(const std::complex<T>& b, const QObj<T>& a) {
    std::complex<T> r00 = a.get_00();
    std::complex<T> r01 = a.get_01();
    std::complex<T> r10 = a.get_10();
    std::complex<T> r11 = a.get_11();

    return QObj<T>({{{b * r00}, {b * r01}},{{b * r10}, {b * r11}}});
}

template<typename T>
std::ostream& operator<<(std::ostream& os, const QObj<T> q) {
    std::array<std::array<std::complex<T>, 2>, 2> mat;
    mat[0][0] = q.get_00();
    mat[0][1] = q.get_01();
    mat[1][0] = q.get_10();
    mat[1][1] = q.get_11();
    for (size_t i = 0; i < 2; ++i) {
        os << "[";
        for (size_t j = 0; j < 2; ++j) {
            os << mat[i][j];
        }
        os << "]\n";
    }
    return os;
}

int main() {
    Bond bond1{  1000. ,  100. ,  10  };
    std::cout << bond1.get_price(0.1138) << std::endl ;
    Bond bond2{  100. ,  7. ,  5  };
    std::cout << bond2.get_price(0.05819) << std::endl ;
    std::cout << bond2.get_price(0.08261) << std::endl ;
    Bond bond3{  100. ,  5. ,  10  };
    std::cout << bond3.get_price(0.04372) << std::endl;
    std::cout << bond3.get_price(0.05669) << std::endl; 

    auto f1 = [&bond1 = std::as_const(bond1)](double x) {return bond1.get_price(x) - 1050.;};
    std::cout << secant_method(f1, .1, .9, 1e-7) << std::endl;

    std::unique_ptr<RandomNumberGenerator> rng_ptr = std::make_unique<LinearCongruentialGenerator>(42L);

    std::cout << "1st: " << rng_ptr->get_random_integer() << std::endl;
    std::cout << "2nd: " << rng_ptr->get_random_integer() << std::endl;
    std::cout << "3rd: " << rng_ptr->get_random_integer() << std::endl;

    rng_ptr->set_seed (42L) ;

    std::cout << "4th: " << rng_ptr->get_random_integer() << std::endl;
    std::cout << "5th: " << rng_ptr->get_random_integer() << std::endl;
    std::cout << "6th: " << rng_ptr->get_random_integer() << std::endl;

    std::vector<double> draws(9);
    for (size_t i = 0; i < draws.size(); ++i) {
        draws[i] = rng_ptr->get_random_integer();
    }

    rng_ptr->get_uniform_draws(draws);

    for (const auto& draw : draws) {
        std::cout << draw << std::endl;
    }

    QObj<double> q;
    q = QObj<double>({ {  {1. ,  0.}  } ,  {  0. ,  0.  }  }) ;

    std::cout << q << std::endl;

    QObj<double> sy ({  {  {0. ,  0.} ,  {0. ,-1.}  } ,  {  {0. ,  1.} ,  {0. ,  0.}  }  }) ;
    // The sigma−z  Pauli  operator
    QObj<double> sz ({  {  {1. ,  0.} ,  {0. ,  0.}  } ,  {  {0. ,  0.} ,  {-1. ,  0.}  }  });

    std::cout << sz << std::endl;

    QObj<double> H = std::complex<double>{ 1. } * sz + std::complex<double>{ .1 } * sy;

    std::cout << H << std::endl;

}

