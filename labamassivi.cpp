#include <iostream>
using std::cout;
using std::cin;

int main() {
    int n;

    cout << "How many numbers?\n";
    cin >> n;
    int numbers[n];

    for (int i = 0; i < n; ++i) {
    cout << "Input a number\n";
    cin >> numbers[i];
    }

    int min = numbers[0];
    for (int i = 0; i < n; ++i) {
        if (min > numbers[i]){
            min = numbers[i];
        }
    }
    int sum = 0;
    for (int i = 0; i < n; ++i){
        sum += numbers[i];
    }

    cout << "minimum value is " << min << '\n';
    cout << "the sum of numbers is " << sum;
return 0;
}