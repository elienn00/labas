#include <iostream>
using std::cout;
using std::cin;

    const int MAX = 10;
    int arr[MAX];
    int n;
    const int WIDTH = 20;
    const int HEIGHT = 20;
    char canvas[WIDTH][HEIGHT];
    const int MAX_NUM = 9;
    const int MIN_NUM = -9;

// заполнение пробелами картинки
    void emptyCanvas (char canvas[WIDTH][HEIGHT]){
        for (int i = 0; i < WIDTH; ++i) {
            for (int j = 0; j < HEIGHT; ++j){
                canvas[i][j] = ' ';
            }
        }   
    }
// добавление "-" на границе положительных и отрицательных чисел, заполнение столбцев
    void pictureOnCanvas (char canvas[WIDTH][HEIGHT], int arr[], int n, int WIDTH, int MAX_NUM, int HEIGHT){
        for (int j = 0; j < n; ++j){
            canvas[9][j] = '-';
        }

        for (int j = 0; j < n; ++j){

        if (arr[j] > 0) {
            for (int i = MAX_NUM - arr[j]; i < 9; ++i)
                canvas[i][j] = '*';
        }
        else if (arr[j] < 0) {
            for (int i = 10; i < MAX_NUM + 1 - arr[j]; ++i)
                canvas[i][j] = '*';
        }
// +1 тк в части с отрицательными числами 10 строк, а с положительными 9
    }
    }
// вывод картинки
    void printCanvas (char canvas[WIDTH][HEIGHT], int n, int smaller = -1, int bigger = -1) {
        for (int i = 0; i < HEIGHT; ++i){
            for (int j = 0; j < n; ++j){
                if (j == smaller){
                    cout << "\033[31m" << canvas[i][j] << "\033[0m";
                }
                else if (j == bigger){
                    cout << "\033[32m" << canvas[i][j] << "\033[0m";
                }
                else {
                    cout << canvas[i][j];
                }
            }
            cout << '\n';
        }
    }
// картинка общая и цифры внизу с раскраской, в bigger передается значение j из bubbleSort, в smaller передается j+1,
// -1 по умлочанию чтобы не красилось в цвет
    void drawAllPicture (char canvas[WIDTH][HEIGHT], int n, int arr[], int smaller = -1, int bigger = -1){
        emptyCanvas(canvas);
        pictureOnCanvas(canvas, arr, n, WIDTH, MAX_NUM, HEIGHT);

        system("cls");

        printCanvas(canvas, n, smaller, bigger);
        cout << '\n';
        for (int i = 0; i < n; ++i){
            if (i == smaller) {
                cout << "\033[31m" << arr[i] << ' ' << "\033[0m";
            }
            else if (i == bigger) {
                cout << "\033[32m" << arr[i] << ' ' << "\033[0m";
            }
            else {
                cout << arr[i] << ' ';
            }
        }
    }
// сортировка пузырьком и промежуточные выводы всей картинки
    void bubbleSort (int arr[], int n, char canvas[WIDTH][HEIGHT]){
    for (int i = 0; i < n; ++i) {
        bool is_swap = false;
        for (int j = 0; j < n - i - 1; ++j) {
        if (arr[j] > arr[j+1]) {
            drawAllPicture(canvas, n, arr, j + 1, j);
            std::cin.get();
            int temp = arr[j];
            arr[j] = arr[j+1];
            arr[j+1] = temp;
            is_swap = true;
        }
    }
        if (!is_swap) {
            break;
        }
    }
    }

int main() {
    cout << "Enter the number of elements in the array (n < 10)\n";
    while (true){
    cin >> n;
    if (n >= 0 && n <= MAX)
    break;
    }

    cout << "Enter elements from the array (-9 <= x <= 0)\n";
    for (int i = 0; i < n; ++i){
        while(true) {
        cout << i << " element: \n";
        cin >> arr[i];
        if (arr[i] >= MIN_NUM && arr[i] <= MAX_NUM)
        break;
        }
    }

    std::cin.ignore();

    // исходное
    drawAllPicture(canvas, n, arr);
    std::cin.get();
    // последовательный вывод с изменениями
    bubbleSort(arr, n, canvas);
    // вывод отсортированного массива
    drawAllPicture(canvas, n, arr);

    cout << "\nSorted!\n";
    return 0;
}