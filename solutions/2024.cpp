#include <iostream>
#include <cmath>
#include <memory>
#include <functional>
#include <vector>
#include <iomanip>
#include<cassert>
#include <unordered_set>
#include <unordered_map>

// static members belong to class itself, not objects

// Static Variable: one shared copy, define outside class
// Static method: no this, no const, can only access static variables,
// called via ClassName::method();

template<typename T>
class MyNumber {
private:
    T saved_value;
    // STATIC DECLARATIONS NEED TO BE ASSIGNED OUTSIDE THE TEMPLATE CLASS!!
    // Via: template<typename T> unsigned int MyNumber<T>::additions = 0; etc...
    // Static variable: one copy chares across all instances of the given class
    // Example: 100 MyNumber<float> objects, all share the additions counter
    // this->additions and other.additions point to the same thin: there's
    // only one additions for the entire class
    // So I was double counting when I did this->additions + other.additions

    static unsigned int additions;
    static unsigned int subtractions;
    static unsigned int divisions;
    static unsigned int multiplications; 
public:

    MyNumber(T val) {
        saved_value = val;
    }

    MyNumber<T>& operator=(T a) {
        this->saved_value = a;
        return *this;
    }

    MyNumber<T>& operator=(const MyNumber<T> other) {
        this->saved_value = other.saved_value;
        return *this;
    }
    
    MyNumber<T> operator+(const MyNumber<T>& other) const {
        T val = this->saved_value + other.saved_value;
        additions += 1;
        return MyNumber<T>{ val }; 
    }

    MyNumber<T> operator-(const MyNumber<T>& other) const {
        T val = this->saved_value - other.saved_value;
        subtractions += 1;
        return MyNumber<T>{ val }; 
    }

    MyNumber<T> operator*(const MyNumber<T>& other) const {
        T val = this->saved_value * other.saved_value;
        multiplications += 1;
        return MyNumber<T>{ val }; 
    }

    MyNumber<T> operator/(const MyNumber<T>& other) const {
        T val = this->saved_value / other.saved_value;
        divisions += 1;
        return MyNumber<T>{ val }; 
    }
    
    // class is saying it trusts this function, so gives access to private members
    // friend functions are needed when non-member functions need acces to private 
    // members
    // in our case we define them inline inside the class to avoid headaches
    friend std::ostream& operator<<(std::ostream& os, const MyNumber<T>& num) {
        os << num.saved_value;
        return os;
    }

   // static methods can be called without an object, by using class name directly:
   // MyNumber<float>::get_addition_count() give sadditions that have happened across 
   // all MyNumber<float> types which you've defined.
   // no this pointer, no object involved, and no const, since const doesn't allow 
   // this to be edited but there's no this!
   // they can access static members (the ones shared accross all variables),
   // but can't touch saved value, because which value of which MyNumber<T> are you 
   // accessing? Those vary independently 
    
    static unsigned int get_addition_count() {
        return additions;
    }

    static unsigned int get_subtraction_count() {
        return subtractions;
    }

    static unsigned int get_multiplication_count() {
        return multiplications;
    }

    static unsigned int get_division_count() {
        return divisions;
    }
};

// this thing cannot be a member function since std::ostream is not my class
// however it is trying to access a private variable saved_value, so define friend 
// function inside 

template<typename T> unsigned int MyNumber<T>::additions = 0;
template<typename T> unsigned int MyNumber<T>::subtractions = 0;
template<typename T> unsigned int MyNumber<T>::divisions = 0;
template<typename T> unsigned int MyNumber<T>::multiplications = 0;



template<typename T>
class MyMatrix {
private:
    unsigned int rows;
    unsigned int cols; 
    std::vector<MyNumber<T>> vals;
public:
    MyMatrix(unsigned int r, unsigned int c) : rows(r), cols(c) {
        for (unsigned int i = 0; i < r * c; ++i) {
            vals.push_back(MyNumber<T>(T(0))); // my rationale is LHS is a MyNumber<T> type, RHS is a type T variable, so the = is the overloaded version
        }
    }

    MyMatrix(unsigned int r, unsigned int c, std::vector<T> values) : rows(r), cols(c) {
        assert(values.size() == r * c);
        for (unsigned int i = 0; i < r * c; ++i) {
            vals.push_back(MyNumber<T>(values[i])); // my rationale is LHS is a MyNumber<T> type, RHS is a type T variable, so the = is the overloaded version
        }
    }

    const unsigned int get_rows() const {
        return rows;
    }
    const unsigned int get_columns() const {
        return cols;
    }

    MyNumber<T>& operator()(unsigned int i, unsigned int j) {
        return vals[i * cols + j];
    }

    const MyMatrix<T> operator*(const MyMatrix<T>& other) const {
        assert(get_columns() == other.get_rows());

        MyMatrix<T> res{ get_rows(), other.get_columns()};

        for (unsigned int i = 0; i < get_rows(); i++) {
            for (unsigned int j = 0; j < other.get_columns(); j++) {
                for (unsigned int k = 0; k < get_columns(); k++) {
                    res(i, j) = res(i, j) + (*this)(i, k) * other(k, j); 
                }
            }
        }

        return res;

    }

    const MyNumber<T>& operator()(unsigned int i, unsigned int j) const {
        return vals[i * cols + j];
    }

    friend std::ostream& operator<<(std::ostream& os, const MyMatrix<T>& a) {
        for (unsigned int i = 0; i < a.rows; i++) {
            for (unsigned int j = 0; j < a.cols; j++) {
                os << std::setw(8) << a(i, j);
            }
            os << "\n";
        }
        return os;
    }

};

////////////////////////
//
//  Exercise 3
//
////////////////////////

enum class Direction {
    sell = -1,
    buy  =  1
};

class Position {
private:
    Direction direction;
    double price;
    double quantity;
public:
    Position(Direction dir, double p, double q) {
        direction = dir;
        price = p;
        quantity = q;
    }

    Direction get_direction() const {
        return direction;
    }

    double get_price() const {
        return price;
    }

    double get_quantity() const {
        return quantity;
    }
};

class AccountingMethod {
protected:
    std::unordered_map<std::string, std::vector<Position>> open_positions;
    double realized_pnl = 0.0;
public:
    virtual void trade(const std::string& asset_id, Direction direction, double price, double quantity) = 0;
    std::unordered_set<std::string> get_asset_ids() const;
    std::vector<Position> get_open_positions(const std::string& asset_id) const;
    double get_realized_pnl() const {
        return realized_pnl;
    }
};

class FIFOAccountingMethod : public AccountingMethod {
public:
    FIFOAccountingMethod() {

    }
};


////////////////////////
//
//  Exercise 3
//
////////////////////////

class fraction {
private:
    int numerator;
    int denominator;
public:
    fraction() {
        numerator = 0;
        denominator = 1;
    }
    fraction(int a, int b) {
        numerator = a;
        denominator=b;
    }

    fraction& operator+=(const fraction& a) {
        this->numerator = (numerator * a.denominator) + (denominator * a.numerator);
        this->denominator = denominator * a.denominator;
    }

    fraction& operator-=(const fraction& a) {
        this->numerator = (numerator * a.denominator) - (denominator * a.numerator);
        this->denominator = denominator * a.denominator;
    }

    fraction& operator/=(const fraction& a) {
        this->numerator = numerator * a.denominator;
        this->denominator = denominator * a.numerator;
    }

    fraction& operator*=(const fraction& a) {
        this->numerator = numerator * a.numerator;
        this->denominator = denominator * a.denominator;
    }

};




int main() {
    MyNumber<float> a{ 13. };
    MyNumber<float> b{ 5. };
    MyNumber<float> c{ a - b };

    std::cout << "(1)␣Addition␣count␣(float):␣" << MyNumber<float>:: get_addition_count() << std::endl;
    std::cout << "(2)␣Subtraction␣count␣(float):␣" << MyNumber<float>:: get_subtraction_count() << std::endl;
    std::cout << "(3)␣Multiplication␣count␣(float):␣" << MyNumber<float>:: get_multiplication_count () << std :: endl ;
    std::cout << "(4)␣Division␣count␣(float):␣" << MyNumber<float>:: get_division_count () << std :: endl ;

    MyNumber<float> d{ c * MyNumber<float>(7.) };

    std::cout << "(5)␣Addition␣count␣(float):␣" << MyNumber<float>:: get_addition_count() << std::endl;
    std::cout << "(6)␣Subtraction␣count␣(float):␣" << MyNumber<float>:: get_subtraction_count() << std::endl;
    std::cout << "(7)␣Multiplication␣count␣(float):␣" << MyNumber<float>:: get_multiplication_count () << std :: endl ;
    std::cout << "(8)␣Division␣count␣(float):␣" << MyNumber<float>:: get_division_count () << std :: endl ;

    MyNumber<double> e{100.};
    MyNumber<double> f{e - MyNumber<double>(20) - MyNumber<double>(30)};

    std::cout << "(9)␣Subtraction␣count␣(float):␣" << MyNumber<float>::get_subtraction_count() << std::endl;
    std::cout << "(10)␣Subtraction␣count␣(double):␣" << MyNumber<double>::get_subtraction_count() << std::endl;
    std::cout << "(11) f: " << f << std::endl;

    MyMatrix<double>A{ 2, 3, std::vector<double>({1., 2., 3., 4., 5., 6.}) };
    MyMatrix<double>B{ 3, 2, std::vector<double>({10., 11., 20., 21., 30., 31.}) };
    MyMatrix<double>C{A * B} ;


    std::cout << " ( 1 2 ) ␣ C : ␣ " << C << std::endl;
    std::cout << "(13)␣Addition␣count␣(double):␣" << MyNumber<double>:: get_addition_count() << std::endl;
    std::cout << "(14)␣Multiplication␣count␣(double):␣" << MyNumber<double>::get_multiplication_count() << std::endl;
    MyMatrix<double> D{ 2, 3, std :: vector<double>({ 2. , 1. , 4. , 0. , 1. , 1. }) };
    MyMatrix<double> E{ 3, 4, std :: vector<double>({ 6. , 3. , -1., 0. , 1. , 1. , 0., 4., -2., 5., 0., 2. }) };
    MyMatrix<double> F{ D * E };
    std::cout << "(15)␣F:␣" << F << std::endl;
    std::cout << "(16)␣Addition␣count␣(double):␣" << MyNumber<double>::
    get_addition_count() << std::endl;
    std::cout << "(17)␣Multiplication␣count␣(double):␣" << MyNumber<double>::get_multiplication_count() << std::endl;

    MyMatrix<double> G{ 2, 2, std :: vector<double>({ 3. , -8., 2. , -5. }) }; MyMatrix<double> H{ 2, 2, std :: vector<double>({ -5., 8. , -2., 3. }) };
    MyMatrix<double> I{ G * H };
    std::cout << " ( 1 8 ) ␣ I : ␣ " << I << std::endl;
    std :: cout << "(19)␣Addition␣count␣(double):␣" << MyNumber<double>::get_addition_count() << std::endl;
    std :: cout << "(20)␣Multiplication␣count␣(double):␣" << MyNumber<double>::get_multiplication_count() << std::endl;
}




////////////////////////
//
//  Exercise 2
//
////////////////////////

/*

enum class Direction { sell = -1, buy = 1 };

class Position {
public:
    Direction get_direction() const {
        return direction;
    }

    double get_price() const {
        return price;
    }

    double get_quantity() const {
        return quantity;
    }

private:
    Direction direction;
    double price;
    double quantity;

};



class AccountingMethod {
public:
    virtual void trade(const std::string& asset_id, 
        Direction direction, double price, double quantity) = 0;

    std::unordered_map<std::string, > get_asset_ids() const {

    };

    std::vector<Position> get_open_position(const std::string& asset_id) const {
        return open_positions.at(asset_id);
    };
    double get_realized_pnl() const {
        return realized_pnl;
    }
protected:
    std::unordered_map<std::string, std::vector<Position>> open_positions;
    double realized_pnl = 0.0;
};

class FIFOAccountingMethod : AccountingMethod {

};

class LIFOAccountingMethod : AccountingMethod {

};

*/


