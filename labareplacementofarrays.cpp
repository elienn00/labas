#include <iostream>
using std::cout;
using std::cin;

const int MAX = 50;
int first_arr[MAX];
int second_arr[MAX];

void enterElementsInTheArray (int num_of_el, int array[], const char* name){
    for(int i = 0; i < num_of_el; ++i) {
        cout << "Enter the elements in the " << name << " array\n";
        cin >> array[i];
    }
}

void enterNumberOfElements (int& num_of_el, const char* name){
        while (true) {
    cout << "Enter the number of elements in the " << name << " array.\n";   
    cin >> num_of_el;
    if (num_of_el <= MAX && num_of_el > 0)
    break;    
    }
}

int main() {
    int first_num = 0;
    int second_num = 0;
    int* bigger_array;
    int* smaller_array;
    int bigger_num, smaller_num;

    enterNumberOfElements(first_num, "first");
    enterElementsInTheArray(first_num, first_arr, "first");
    enterNumberOfElements(second_num, "second");
    enterElementsInTheArray(second_num,second_arr, "second");

if (first_num >= second_num) {
    bigger_array = first_arr;   bigger_num = first_num;
    smaller_array = second_arr; smaller_num = second_num;
} else {
    bigger_array = second_arr;  bigger_num = second_num;
    smaller_array = first_arr;  smaller_num = first_num;
}

    int occurrence = 0;
    int k = 0;
    int replacement_arr[MAX];
    bool marked[MAX] = {false};


for (int j = 0; j < bigger_num; ++j){
    if (bigger_num - j < smaller_num - k) {
    for (int i = j - k; i < j; ++i)
        marked[i] = false;
    break;
};
    if (bigger_array[j] == smaller_array[k]){
        ++k;
        marked[j] = true;
    }
    else if (bigger_array[j] != smaller_array[k]) {
        for (int i = j - k; i < j; ++i)
            marked[i] = false;
        j = j - k;
        k = 0;
    }
    if (k == smaller_num){
        ++occurrence;
        k = 0;
    }

}

cout << "occurrences: " << occurrence << '\n';

if (occurrence != 0) {
    enterElementsInTheArray(smaller_num, replacement_arr, "replacement");

    int k = 0;
    for(int i = 0; i < bigger_num; ++i){
        if (marked[i] == true){
            bigger_array[i] = replacement_arr[k];
            ++k;
        }
        if (k == smaller_num){
            k = 0;
        }
    }
    cout << "Replaced elements in the biggest array: \n";
    for (int i = 0; i < bigger_num; ++i){
        cout << bigger_array[i] << ' ';
    }
}

return 0;
}