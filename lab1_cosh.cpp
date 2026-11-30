#define _USE_MATH_DEFINES
#include <iostream>
#include <cmath>
using std::cout;
using std::cin;
 
int main() {
    double epsilon = 10;
    double term;
    double sum = 0;
    double x;
    int n;
    int k;
 
    cout << "Input x = ";
    cin >> x;
 
    cout << "\nInput the power of preicision / epsilon (k < 0) = \n";
    cin >> k;
 
    if (k != 0) {
        if (k > 0) {
            cout << "You had to input k < 0, so we will change its sign\n";
            k = -k;
        }
        term = 1;
        n = 0;
        epsilon = pow(epsilon, k);
        while (fabs(term) >= epsilon) {
            sum += term;
            term = (term * x * x) / ((n + 1) * (n + 2));
            n = n + 2;
        }
        cout << "cosh(x)= " << cosh(x) << "\tS= " << sum;
    }
    else {
        cout << "Invalid value of epsilon\n";
    }
    return 0;
}
