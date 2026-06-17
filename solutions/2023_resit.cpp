#include <iostream>
#include <vector>
#include <functional>
#include <random>
#include <cmath>
#include <algorithm>
#include <cassert>

////////////////////////
//
//  Exercise 1
//
////////////////////////
std::mt19937 generator;
std::normal_distribution<double> distribution;

// call dsitrbution(generator)

template<typename Price, typename Size>
class TopOfBook {

public:
    Price bid;
    Price ask;
    Size bid_size;
    Size ask_size;
    TopOfBook(Price _bid, Price _ask, Size _bid_size, Size _ask_size) {
        bid = _bid;
        ask = _ask;
        bid_size = _bid_size;
        ask_size = _ask_size;
    }

    void set_bid(Price a) {
        this->bid = static_cast<Price>(a);
    }
    void set_ask(Price a) {
        this->ask = static_cast<Price>(a);
    }
    void set_bid_size(Size a) {
        this->bid_size = static_cast<Size>(a);
    }
    void set_ask_size(Size a) {
        this->ask_size = static_cast<Size>(a);
    }

    Price get_bid() {
        return this->bid;
    }

    Price get_ask() {
        return this->ask;
    }

    Size get_ask_size() {
        return this->ask_size;
    }

    Size get_bid_size() {
        return this->bid_size;
    }

    Price compute_mid() {
        Price mid = (this->bid + this->ask) / (static_cast<Price>(2.0));
        return mid;
    }

    Price compute_imbalance() {
        Price imbalance = static_cast<Price>(this->bid_size) / static_cast<Price>(this->bid_size + this->ask_size);
        return imbalance;
    }

    Price compute_microprice() {
        Price const imbalance = this->compute_imbalance();
        Price const ask = this->ask;
        Price const bid = this->bid;
        return imbalance * ask + (static_cast<Price>(1.0) - imbalance) * bid;
    } 

};

template<typename Price, typename Size> 
bool operator==(TopOfBook<Price, Size> a, TopOfBook<Price, Size> b) {
    Price ask_a = a.ask;
    Price bid_a = a.bid;
    Size ask_size_a = a.ask_size;
    Size bid_size_a = a.bid_size;

    Price ask_b = b.ask;
    Price bid_b = b.bid;
    Size ask_size_b = b.ask_size;
    Size bid_size_b = b.bid_size;

    if ((ask_a == ask_b) && (bid_a == bid_b) && 
        (ask_size_a == ask_size_b) && (bid_size_a == bid_size_b)) {
        return true;
    } else {
        return false;
    }

}

////////////////////////
//
//  Exercise 2
//
////////////////////////

double static const pi = 3.141592;
double static const two_pi = 2 * pi;

template<typename T>
std::pair<T, T> box_muller_transform(T u1, T u2) {
    assert(u1> std::numeric_limits<T>::epsilon());
    auto mag = sqrt(-2 * log(u1));
    auto z0 = mag * cos(two_pi * u2);
    auto z1 = mag * sin(two_pi * u2);
    return std::make_pair(z0, z1);
}

////////////////////////
//
//  Exercise 3
//
////////////////////////

double simulate_lognormal_random_variable(double S, double r, 
    double sigma, double time) {
    double exponent =(r - pow(sigma, 2)/2) * time + sigma * sqrt(time) * distribution(generator);
    return S * exp(exponent);   
}

double option_price_european_call_simulated(double S, double K, double r, 
    double sigma, double time, size_t sim_count) {
    double count = 0;
    size_t i = 0;
    while (i < sim_count) {
        double x = simulate_lognormal_random_variable(S, r, sigma, time);
        double y = std::max(x - K, 0.0);
        count += y;
        ++i;
    }
    return exp(-r * time) * (1.0 / sim_count) * count;
}

//template<typename Price, typename Size>
//Price compute_microprice(const TopOfBook<Price, Size>& other) {
//    return 
//}

int main() {

    TopOfBook<double, int> ibm{ 145.5, 146.5, 10, 20 };
    std::cout << "IBM bid: " << ibm.get_bid() << std::endl;
    std::cout << "IBM ask: " << ibm.get_ask() << std::endl;
    std::cout << "IBM mid: " << ibm.compute_mid() << std :: endl ;
    std::cout << "IBM imbalance: " << ibm.compute_imbalance() << std::endl; 
    std::cout << "IBM microprice: " << ibm.compute_microprice() << std::endl;

    TopOfBook<double, int> googl{ 134., 134.5, 20, 30 };
    std::cout << "GOOGL bid: " << googl.get_bid() << std::endl;
    std::cout << "GOOGL ask: " << googl.get_ask() << std::endl;
    std::cout << "GOOGL mid: " << googl.compute_mid() << std::endl;
    std::cout << "GOOGL imbalance: " << googl.compute_imbalance() << std::endl;
    std::cout << "GOOGL microprice: " << googl.compute_microprice() << std::endl;

    std::cout << "IBM equals GOOGL? (1) " << (ibm == googl) << std::endl; 
    ibm.set_bid(googl.get_bid());
    ibm.set_ask ( googl.get_ask());
    std::cout << "IBM equals GOOGL? (2) " << (ibm == googl) << std::endl; 
    ibm.set_bid_size(googl.get_bid_size());
    ibm.set_ask_size ( googl.get_ask_size () ) ;
    std::cout << "IBM equals GOOGL? (3) " << (ibm == googl) << std::endl;

    std::pair<double, double> result{ box_muller_transform<double>(.57, .54) }; 
    std::cout << "(1)␣" << result.first << ",␣" << result.second << std::endl; 
    result = box_muller_transform<double>(.11, .90);
    std::cout << "(2)␣" << result.first << ",␣" << result.second << std::endl; 
    result = box_muller_transform<double>(.32, .89);
    std::cout << "(3)␣" << result.first << ",␣" << result.second << std::endl; 
    result = box_muller_transform<float >(.32, .89) ;
    std::cout << "(4)␣" << result.first << ",␣" << result.second << std::endl;


    generator.seed(42);
    double K{ 105. };
    double r{ .05 };
    double sigma{ .1 };
    double time{ .25 };
    double S{ 100. };
    double lognormal_random_variable{ simulate_lognormal_random_variable(S, r, sigma, time) };
    std :: cout << "Lognormal␣random␣variable␣(1) :␣" << lognormal_random_variable << std::endl; 
    S = 105.;
    lognormal_random_variable = simulate_lognormal_random_variable(S, r , sigma , time);
    std :: cout << "Lognormal␣random␣variable␣(2) :␣" << lognormal_random_variable << std::endl;
    S = 110.;
    lognormal_random_variable = simulate_lognormal_random_variable(S, r , sigma ,
    time ) ;
    std :: cout << "Lognormal␣random␣variable␣(3) :␣" << lognormal_random_variable
    << std::endl; S = 115.;
    lognormal_random_variable = simulate_lognormal_random_variable(S, r , sigma , time ) ;
    std :: cout << "Lognormal␣random␣variable␣(4) :␣" << lognormal_random_variable << std::endl;
    S = 120.;
    lognormal_random_variable = simulate_lognormal_random_variable(S, r , sigma ,
    time ) ;
    std :: cout << "Lognormal␣random␣variable␣(5) :␣" << lognormal_random_variable
    << std::endl;
    S = 100.;
    double option_price{ option_price_european_call_simulated(S, K, r , sigma ,
    time , 100000) };
    std :: cout << "Option␣price␣(1) :␣" << option_price << std :: endl ;
    S = 105.;
    option_price = option_price_european_call_simulated(S, K, r , sigma , time ,
    100000) ;
    std :: cout << "Option␣price␣(2) :␣" << option_price << std :: endl ;
    S = 110.;
    option_price = option_price_european_call_simulated(S, K, r , sigma , time ,
    100000) ;
    std :: cout << "Option␣price␣(3) :␣" << option_price << std :: endl ;
    S = 115.;
    option_price = option_price_european_call_simulated(S, K, r , sigma , time ,
    100000) ;
    std :: cout << "Option␣price␣(4) :␣" << option_price << std :: endl ;
    S = 120.;
    option_price = option_price_european_call_simulated(S, K, r , sigma , time ,
    100000) ;
    std :: cout << "Option␣price␣(5) :␣" << option_price << std :: endl ;


}