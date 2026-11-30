#define _USE_MATH_DEFINE
#include <iostream>
#include <cmath>
using std::cout;
using std::cin;
 
int main() {
    double x;
    double sum = 0;
    int n = 1;
    double term;
    double epsilon = 10;
    int k;
 
    cout << "Input x, -1 < x < 0\n";
    cin >> x;
    if (fabs(x) < 1) {
        cout << "\nInput the power of preicision / epsilon (k < 0) = \n";
        cin >> k;
 
        if (k != 0) {
            if (k > 0) {
                cout << "You had to input k < 0, so we will change its sign\n";
                k = -k;
            }
            epsilon = pow(epsilon, k);
            term = x;
            while (fabs(term) >= epsilon) {
                sum += term;
                term = term * x * x * n / (n + 2);
                n += 2;
            }
 
            cout << "Arthx = " << std::atanh(x) << "\tSum = " << sum;
        }
        else {
            cout << "Invalid value of k";
        }
    }
    else {
        cout << "Invalid value of x";
    }
    return 0;
}
