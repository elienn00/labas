#include <iostream>
#include <iomanip>
#include <random>
#include <cstdlib>
#include <string>
#include <cctype>

using namespace std;

const int SIZE = 10;

// направления: 0 - вверх, 1 - вниз, 2 - влево, 3 - вправо
const int ROW_OFFSETS[4] = {-1, 1, 0, 0};
const int COL_OFFSETS[4] = {0, 0, -1, 1};

mt19937 gen(random_device{}());   // вихрь Мерсенна

// случайное число от from до to
int randomInt(int from, int to) {
    uniform_int_distribution<int> dist(from, to);
    return dist(gen);
}

// Символы в клетках поля:
// ' ' - пусто / неизвестно    '#' - мой корабль (только в моём поле)
// '+' - ранен                 'X' - потоплен
// '-' - мимо (или клетка рядом с потопленным кораблём, там точно пусто)

char myField[SIZE][SIZE];      // моё поле: корабли видны
char enemyField[SIZE][SIZE];   // поле соперника: только то, что мы про него узнали

// сколько кораблей соперника ещё не потоплено: remaining[длина]
// кораблей длины 1 - четыре, длины 2 - три, длины 3 - два, длины 4 - один
int remaining[5] = {0, 4, 3, 2, 1};
int enemyShipsLeft = 10;

bool inField(int r, int c) {
    return r >= 0 && r < SIZE && c >= 0 && c < SIZE;
}

void clearField(char field[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            field[i][j] = ' ';
}

// формат A1..J10 (столбец A-J, строка 1-10)
string formatCoord(int r, int c) {
    char colChar = static_cast<char>('A' + c);
    return string(1, colChar) + to_string(r + 1);
}

bool parseCoord(const string& text, int& r, int& c) {
    if (text.size() < 2 || text.size() > 3) return false;

    char colChar = static_cast<char>(toupper(static_cast<unsigned char>(text[0])));
    if (colChar < 'A' || colChar > 'J') return false;
    c = colChar - 'A';

    for (size_t i = 1; i < text.size(); i++) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) return false;
    }

    int rowNum = stoi(text.substr(1));
    if (rowNum < 1 || rowNum > SIZE) return false;
    r = rowNum - 1;
    return true;
}

// рисование

void drawAll(const char* message) {
    system("cls");
    cout << "          ME                        OPPONENT\n";

    // буквы столбцов A..J
    cout << "   ";
    for (int j = 0; j < SIZE; j++) cout << ' ' << static_cast<char>('A' + j) << ' ';
    cout << "     ";
    for (int j = 0; j < SIZE; j++) cout << ' ' << static_cast<char>('A' + j) << ' ';
    cout << '\n';

    // строки: слева моё поле, справа поле соперника
    for (int i = 0; i < SIZE; i++) {
        cout << setw(2) << i + 1 << ' ';
        for (int j = 0; j < SIZE; j++) cout << ' ' << myField[i][j] << ' ';
        cout << "  " << setw(2) << i + 1 << ' ';
        for (int j = 0; j < SIZE; j++) cout << ' ' << enemyField[i][j] << ' ';
        cout << '\n';
    }
    cout << '\n' << message << '\n';
}

// расстановка кораблей

bool canPlace(int r, int c, int dir, int len) {
    for (int k = 0; k < len; k++) {
        int rr = r + ROW_OFFSETS[dir] * k;
        int cc = c + COL_OFFSETS[dir] * k;

        if (!inField(rr, cc)) return false;

        // вокруг клетки (3x3) не должно быть других кораблей
        for (int i = rr - 1; i <= rr + 1; i++)
            for (int j = cc - 1; j <= cc + 1; j++)
                if (inField(i, j) && myField[i][j] == '#') return false;
    }
    return true;
}

void placeShip(int r, int c, int dir, int len) {
    for (int k = 0; k < len; k++) {
        int rr = r + ROW_OFFSETS[dir] * k;
        int cc = c + COL_OFFSETS[dir] * k;
        myField[rr][cc] = '#';
    }
}

void placeMyShips() {
    int ships[10] = {4, 3, 3, 2, 2, 2, 1, 1, 1, 1};
    clearField(myField);
    for (int s = 0; s < 10; s++) {
        while (true) {
            int r = randomInt(0, SIZE - 1);
            int c = randomInt(0, SIZE - 1);
            int dir = randomInt(0, 3);
            if (canPlace(r, c, dir, ships[s])) {
                placeShip(r, c, dir, ships[s]);
                break;
            }
        }
    }
}

// попадания, потопление

bool isSunk(int r, int c) {
    for (int d = 0; d < 4; d++) {
        int rr = r + ROW_OFFSETS[d];
        int cc = c + COL_OFFSETS[d];
        while (inField(rr, cc) && (myField[rr][cc] == '#' || myField[rr][cc] == '+')) {
            if (myField[rr][cc] == '#') return false;
            rr += ROW_OFFSETS[d];
            cc += COL_OFFSETS[d];
        }
    }
    return true;
}

int sinkShip(char field[SIZE][SIZE], int r, int c) {
    int length = 1;
    field[r][c] = 'X';
    for (int d = 0; d < 4; d++) {
        int rr = r + ROW_OFFSETS[d];
        int cc = c + COL_OFFSETS[d];
        while (inField(rr, cc) && field[rr][cc] == '+') {
            field[rr][cc] = 'X';
            length++;
            rr += ROW_OFFSETS[d];
            cc += COL_OFFSETS[d];
        }
    }
    return length;
}

void markAroundSunk(char field[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (field[i][j] == 'X')
                for (int a = i - 1; a <= i + 1; a++)
                    for (int b = j - 1; b <= j + 1; b++)
                        if (inField(a, b) && field[a][b] == ' ') field[a][b] = '-';
}

// выстрел соперника по моему полю: 0 - мимо, 1 - ранил, 2 - убил
int shootMe(int r, int c) {
    if (myField[r][c] == '#') {
        myField[r][c] = '+';
        if (isSunk(r, c)) {
            sinkShip(myField, r, c);
            markAroundSunk(myField);
            return 2;
        }
        return 1;
    }
    myField[r][c] = '-';
    return 0;
}

bool iHaveShips() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (myField[i][j] == '#') return true;
    return false;
}

// выстрел компа: выбор клетки

void chooseShot(int& shotR, int& shotC) {
    int score[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            score[i][j] = 0;

    bool hunting = true;   // true - ищем корабли, false - добиваем раненый
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (enemyField[i][j] == '+') hunting = false;

    for (int len = 1; len <= 4; len++) {
        if (remaining[len] == 0) continue;

        for (int r = 0; r < SIZE; r++) {
            for (int c = 0; c < SIZE; c++) {
                for (int dir = 1; dir <= 3; dir += 2) {
                    if (len == 1 && dir == 3) continue;

                    bool fits = true;
                    int hits = 0;
                    for (int k = 0; k < len; k++) {
                        int rr = r + ROW_OFFSETS[dir] * k;
                        int cc = c + COL_OFFSETS[dir] * k;

                        if (!inField(rr, cc)) { fits = false; break; }
                        if (enemyField[rr][cc] == '+') hits++;
                        else if (enemyField[rr][cc] != ' ') { fits = false; break; }
                    }
                    if (!fits) continue;

                    int weight = remaining[len];
                    if (!hunting) {
                        if (hits == 0) continue;
                        weight = weight * hits * hits;
                    }

                    for (int k = 0; k < len; k++) {
                        int rr = r + ROW_OFFSETS[dir] * k;
                        int cc = c + COL_OFFSETS[dir] * k;
                        if (enemyField[rr][cc] == ' ') score[rr][cc] += weight;
                    }
                }
            }
        }
    }

    int best = -1;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (enemyField[i][j] == ' ' && score[i][j] > best) best = score[i][j];

    int candR[SIZE * SIZE];
    int candC[SIZE * SIZE];
    int n = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (enemyField[i][j] == ' ' && score[i][j] == best) {
                candR[n] = i;
                candC[n] = j;
                n++;
            }
        }
    }
    int k = randomInt(0, n - 1);
    shotR = candR[k];
    shotC = candC[k];
}

// записать ответ соперника на мой выстрел: 0 - мимо, 1 - ранил, 2 - убил
void applyAnswer(int r, int c, int answer) {
    if (answer == 0) {
        enemyField[r][c] = '-';
        return;
    }
    enemyField[r][c] = '+';
    if (answer == 2) {
        int len = sinkShip(enemyField, r, c);
        markAroundSunk(enemyField);
        if (len <= 4 && remaining[len] > 0) remaining[len]--;
        enemyShipsLeft--;
    }
}

// ходы

bool myTurn() {
    while (true) {
        int r, c;
        chooseShot(r, c);

        drawAll("");
        cout << "My shot: ** " << formatCoord(r, c) << " **\n";

        int answer;
        while (true) {
            cout << "Opponent's answer (0 - miss, 1 - hit, 2 - sunk): ";
            cin >> answer;
            if (cin.fail() || answer < 0 || answer > 2) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Enter 0, 1 or 2.\n";
            } else {
                cin.ignore(1000, '\n');
                break;
            }
        }

        applyAnswer(r, c, answer);

        if (enemyShipsLeft == 0) {
            drawAll("");
            return true;
        }
        if (answer == 0) return false;
    }
}

bool opponentTurn() {
    const char* message = "Opponent's turn. Enter his shot (e.g. C4).";
    while (true) {
        drawAll(message);
        cout << "Opponent's shot (A1-J10): ";
        string coord;
        cin >> coord;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            message = "Input error. Try again (e.g. C4).";
            continue;
        }
        cin.ignore(1000, '\n');

        int r, c;
        if (!parseCoord(coord, r, c)) {
            message = "Bad coordinate! Use A1..J10 (e.g. C4).";
            continue;
        }

        if (myField[r][c] != ' ' && myField[r][c] != '#') {
            message = "He already shot there.";
            continue;
        }

        int result = shootMe(r, c);
        if (!iHaveShips()) {
            drawAll("");
            cout << "Answer: SUNK (2) - that was my last ship.\n";
            return true;
        }
        if (result == 0) {
            drawAll("");
            cout << "Answer: MISS (0).\nPress enter...\n";
            cin.get();
            return false;
        }
        if (result == 1) message = "Answer: HIT (1). He shoots again.";
        else             message = "Answer: SUNK (2). He shoots again.";
    }
}

int main() {
    placeMyShips();
    clearField(enemyField);

    int first = 0;
    while (first != 1 && first != 2) {
        drawAll("");
        cout << "Who shoots first? 1 - me (computer), 2 - opponent: ";
        cin >> first;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            first = 0;
        }
    }
    cin.ignore(1000, '\n');

    bool myMove = (first == 1);
    bool iWon = false;
    while (true) {
        if (myMove) {
            if (myTurn()) { iWon = true; break; }
        } else {
            if (opponentTurn()) { iWon = false; break; }
        }
        myMove = !myMove;
    }

    if (iWon) cout << "\nI win!\n";
    else      cout << "\nOpponent wins.\n";
    return 0;
}