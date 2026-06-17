#include <iostream>
#include<cmath>
#include <functional>
#include <algorithm>
#include <memory>
#include <cassert>

double annuity_present_value(double pmt, double r, double n) {
    r = r / 100;
    double numerator = 1 - ((1) / pow(1 + r, n));
    return pmt * (numerator) / r;
}

double secant_method(double x0, double x1, 
    double epsilon, std::function<double(double)> func) 
{   

}

class BankAccount {
public:
    double overdraft;
    double r;
    double balance;
    BankAccount(double ov, double rate) {
        overdraft = ov;
        r = rate;
    }

    double get_amount() {
        return balance;
    }

    void deposit(double amount) {
        this->balance += amount;
    }

    double withdraw(double withdrawal_amount) {
        assert(withdrawal_amount <= balance + overdraft);
        this->balance -= withdrawal_amount;
        std::cout << "Withdrew " << withdrawal_amount << std::endl;
        return withdrawal_amount;
    }

    void advance_time(double time_increment) {
        assert(time_increment >=0);
        this->balance = balance * exp(r * time_increment);
    }
};







////////////////////////
///
///   Exercise 1
///
////////////////////////

double secant_method(std::function<double(double)> func, double epsilon, double initial_guess_1, double initial_guess_2) {

    double h = func(initial_guess_1) * (initial_guess_1 - initial_guess_2) / (func(initial_guess_1) - func(initial_guess_2));
    while (std::abs(h) > epsilon) {
        initial_guess_2 = initial_guess_1;
        initial_guess_1 -= h;
        h = func(initial_guess_1) * (initial_guess_1 - initial_guess_2) / (func(initial_guess_1) - func(initial_guess_2));
    }
    return initial_guess_1;
}

double present_value_annuity(double PMT, double r, int n) {
    return PMT * (1 - (1 / (pow(1 + r, n))))/ r;
}

////////////////////////
///
///   Exercise 3
///
////////////////////////


class DefInt {
private:
    double a;
    double b;
    std::function<double(double)> f;
public:
    DefInt(double a, double b, std::function<double(double)> f) {
        this->a = a;
        this->b = b;
        this->f = f;
    }

    const double get_a() const {
        return this->a;
    }
    const double get_b() const {
        return this->b;
    }
    const std::function<double(double)> get_f() const {
        return this->f;
    }

};

class Integrator {
public:
    virtual ~Integrator() = default;
    virtual double operator()(DefInt integral, size_t N) const = 0;
};

class MidPointIntegrator : public Integrator {
public:
    double operator()(DefInt integral, size_t N) const override {
        double a = integral.get_a();
        double b = integral.get_b();
        const std::function<double(double)> f = integral.get_f();
        double h = (b - a) / N;
        double total = 0;
        for (size_t i = 0; i < N; ++i) {
            double x_0 = a + i * h;
            double x_1 = a + (i + 1) * h;
            double num = (x_0 + x_1) / 2;
            total += f(num);
        }
        return h*total;
    }
};

class TrapezoidalIntegrator : public Integrator {
public:
    double operator()(DefInt integral, size_t N) const override {
        double a = integral.get_a();
        double b = integral.get_b();
        const std::function<double(double)> f = integral.get_f();
        double h = (b - a) / N;
        double first = f(a);
        double last = f(b);
        double total = first + last;
        for (size_t i = 1; i < N; ++i) {
            total += 2 * f(a +i *h);
        }
        return (h / 2) * total;
    }
};

class SimpsonIntegrator : public Integrator {
public:
    double operator()(DefInt integral, size_t N) const override {
        double a = integral.get_a();
        double b = integral.get_b();
        const std::function<double(double)> f = integral.get_f();
        double h = (b - a) / N;
        double first = f(a);
        double last = f(b);
        double total = first + last;
        for (size_t i = 1; i < N; ++i) {
            if (i % 2 != 0) {
                total += 4 * f(a + i * h);
            } else {
                total += 2 * f(a * i + h);
            }
        }
        return (h / 3)*total;
    }
};

////////////////////////
///
///   Exercise 4
///
////////////////////////

template<typename T>
class complex {
private:
    T real;
    T imaginary;
public:
    complex(T r, T i) {
        real = r;
        imaginary = i;
    }
    complex(T r) {
        real = r;
        imaginary = 0;
    }
    complex() {
        real = 0; 
        imaginary = 0;
    }
    const T get_real() const {
        return this->real;
    }
    const T get_imaginary() const {
        return this->imaginary;
    }
    T get_real() {
        return this->real;
    }
    T get_imaginary() {
        return this->imaginary;
    }
    complex<T> operator*(const complex<T>& other) {
        T a = this->get_real();
        T b = this->get_imaginary();
        T c = other.get_real();
        T d = other.get_imaginary();
        T re = a * c - b * d;
        T im = a * d + c * b;
        return complex(re, im);
    }
    /*

    complex<T>& operator*(const T& x) {
        complex<T> other = complex(x); 
        return *this * other;
    }

    */
    
    
    complex<T> operator+(const complex<T>& other) {
        T a = this->get_real();
        T b = this->get_imaginary();
        T c = other.get_real();
        T d = other.get_imaginary();
        T re = a + c;
        T im = b + d;
        return complex(re, im);
    }
    complex<T> operator-(const complex<T>& v) {
        T a = this->get_real();
        T b = this->get_imaginary();
        T c = v.get_real();
        T d = v.get_imaginary();
        T re = a - c;
        T im = b - d;
        return complex(re, im);
    }

    complex<T> operator-() {
        T re = this->get_real();
        T im = this->get_imaginary();
        return complex(-re, -im);
    }

    complex<T> operator/(const complex<T>& v) {
        T a = this->get_real();
        T b = this->get_imaginary();
        T c = v.get_real();
        T d = v.get_imaginary();
        T norm = c * c + d * d;
        T re = (1 / norm) * (a * c + b * d);
        T im = (1 / norm) * (b * c - a * d);
        return complex(re, im);
    }
    complex<T>& operator-=(const complex<T>& v) {
        T a = this->get_real();
        T b = this->get_imaginary();
        T c = v.get_real();
        T d = v.get_imaginary();
        this->real = a - c;
        this->imaginary = b - d;
        return *this;
    }
    complex<T>& operator+=(const complex<T>& v) {
        T a = this->get_real();
        T b = this->get_imaginary();
        T c = v.get_real();
        T d = v.get_imaginary();
        this->real = a + c;
        this->imaginary = b + d;
        return *this;
    } 
    complex<T>& operator/=(const complex<T>& v) {
        T a = this->get_real();
        T b = this->get_imaginary();
        T c = v.get_real();
        T d = v.get_imaginary();
        T norm = c * c + d * d;
        T re = (1 / norm) * (a * c + b * d);
        T im = (1 / norm) * (b * c - a * d);
        this->real = re;
        this->imaginary = im;
        return *this;
    }
    complex<T>& operator*=(const complex<T>& other) {
        T a = this->get_real();
        T b = this->get_imaginary();
        T c = other.get_real();
        T d = other.get_imaginary();
        T re = a * c - b * d;
        T im = a * d + c * b;
        this->real = re;
        this->imaginary = im;
        return *this;
    }
};

template<typename T>
complex<T> operator*(const T& scalar, const complex<T>& v) {
    complex<T> other = complex(scalar);
    return other * v;
}

template<typename T>
std::ostream& operator<<(std::ostream& os, const complex<T>& v) {
    os << v.get_real() << " + " << v.get_imaginary() << "i" << std::endl;
    return os;
}

template<typename T>
complex<T> my_power(const complex<T>& z, int n) {
    T re = z.get_real();
    T im = z.get_imaginary();
    T r = pow(re * re + im * im, 0.5);
    T theta = atan(im / re);
    T r_n = pow(r, n);
    T new_re = r_n * cos(n * theta);
    T new_im = r_n * sin(n * theta);
    return complex(new_re, new_im); 
}


int main() {
    double P = 5342.19;
    double PMT = 1200;
    double n = 5;
    std::function<double(double)> func = [=] (double r) {
        double thing = PMT *  (1 - (1 / (pow(1 + r, n)))) / r;
        return thing - P;
    };
    double a;
    double rate = secant_method(func, 0.0001, 0.05, 0.06);
    std::cout << rate << std::endl;
    std::cout << "*** Function 1 ***" << std::endl;
    DefInt defint(0., 1., [](double x) {return pow(x, 4); });
    std::unique_ptr<Integrator> integrator = std::make_unique<MidPointIntegrator>();
    std::cout << (*integrator)(defint, 100000) << std::endl;

    double pmt_2 = 50000.;
    double n_2 = 25.;
    double r = 6;
    double ans_2 = annuity_present_value(pmt_2, r, n_2); 
    std::cout << ans_2 << std::endl;
    double ans_3 = annuity_present_value(100000, 5, 10);
    std::cout << ans_3 << std::endl;
    double ans_4 = annuity_present_value(40000, 25, 5);
    std::cout << ans_4 << std::endl;
    double ans_5 = annuity_present_value(90000, 25, 5);
    std::cout << ans_5 << std::endl;

    double x = 4.2 , y = -3.9;
    complex<double> z{ 2., -2. } ,  v{ 0., 2. } , w{ -4., 6. },  res;
    std::cout << z - w << std::endl ;
    res = x * z - v * y;
    res = -res + z * w;
    std::cout << res << std::endl ;
    z += v / w;
    std::cout << z << std::endl ;
    std::cout << my_power(w, 3) << std::endl ;
    std::cout << my_power(v, -2) << std::endl ;

}