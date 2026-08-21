#include <iostream>
#include <windows.h> // Для работы с консолью Windows (цвета, обработка ввода)
#include <vector> // Для использования контейнера vector
#include <string> // Для работы со строками
#include <algorithm> // Для алгоритмов (например, shuffle)
#include <random> // Для генерации случайных чисел
#include <cstdlib> // Для функций rand() и srand()
#include <ctime> // Для работы со временем (time())
#include <stdexcept> // Для обработки исключений
#include <limits> // Для работы с пределами типов данных
#include <cctype> // Для работы с символами (toupper)

using namespace std;

// Константы для цветов консоли
const int WHITE = 15;
const int RED = 12;

class Sudoku {
private:
    vector<vector<int>> board;
    vector<vector<bool>> fixedCells;
    vector<vector<int>> solution;

    bool isTryPosition(int row, int col, int num) const {
        // Проверяем строку и столбец
        for (int i = 0; i < 9; ++i) {
            if (board[row][i] == num || board[i][col] == num) {
                return false;
            }
        }

        // Проверяем квадрат 3x3
        int boxRow = row - row % 3;
        int boxCol = col - col % 3;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[boxRow + i][boxCol + j] == num) {
                    return false;
                }
            }
        }

        return true;
    }

    bool solveBoard() {
        for (int row = 0; row < 9; ++row) {
            for (int col = 0; col < 9; ++col) {
                if (board[row][col] == 0) {
                    for (int num = 1; num <= 9; ++num) {
                        if (isTryPosition(row, col, num)) {
                            board[row][col] = num;
                            if (solveBoard()) {
                                return true;
                            }
                            board[row][col] = 0;
                        }
                    }
                    return false;
                }
            }
        }
        return true;
    }

    void generateSolution() {
        //Создание доски 9х9 заполненную нулями
        board = vector<vector<int>>(9, vector<int>(9, 0));

        // Инициализируем генератор случайных чисел с текущим временем
        random_device rd;
        mt19937 gen(rd());

        // Заполняем диагональные квадраты 3x3 (они независимы)
        for (int box = 0; box < 9; box += 3) {
            vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9};
            shuffle(nums.begin(), nums.end(), gen);

            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    board[box + i][box + j] = nums[i * 3 + j];
                }
            }
        }

        // Решаем доску
        solveBoard();
        solution = board;
    }

    void removeNumbers(int difficulty) {
        random_device rd;
        mt19937 gen(rd());

        // Удаляем числа в зависимости от сложности
        for (int i = 0; i < difficulty; ++i) {
            int row = gen() % 9;
            int col = gen() % 9;
            if (board[row][col] != 0) {
                board[row][col] = 0;
            } else {
                --i; // Повторяем попытку
            }
        }

        // Запоминаем, какие клетки фиксированные (неизменяемые)
        fixedCells = vector<vector<bool>>(9, vector<bool>(9, false));
        for (int row = 0; row < 9; ++row) {
            for (int col = 0; col < 9; ++col) {
                if (board[row][col] != 0) {
                    fixedCells[row][col] = true;
                }
            }
        }
    }

public:
    Sudoku() {
        // Инициализация генератора случайных чисел текущим временем
        srand(static_cast<unsigned int>(time(nullptr)));
        generate(35 + (rand() % 20)); // Случайная сложность от 30 до 59
    }

    void generate(int difficulty = 40) {
        generateSolution();
        removeNumbers(difficulty);
    }

    bool isSolved() const {
        for (int row = 0; row < 9; ++row) {
            for (int col = 0; col < 9; ++col) {
                if (board[row][col] == 0 || board[row][col] != solution[row][col]) {
                    return false;
                }
            }
        }
        return true;
    }

    void print() const {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

        cout << "   A B C   D E F   G H I\n";
        for (int row = 0; row < 9; ++row) {
            cout << row + 1 << " |";
            for (int col = 0; col < 9; ++col) {
                if (board[row][col] == 0) {
                    SetConsoleTextAttribute(hConsole, WHITE);
                    cout << ". ";
                } else {
                    SetConsoleTextAttribute(hConsole, fixedCells[row][col] ? RED : WHITE);
                    cout << board[row][col] << " ";
                }
                if (col == 2 || col == 5) {
                    SetConsoleTextAttribute(hConsole, WHITE);
                    cout << "| ";
                }
            }
            SetConsoleTextAttribute(hConsole, WHITE);
            cout << "\n";
            if (row == 2 || row == 5) {
                cout << "  -------+-------+------\n";
            }
        }
        SetConsoleTextAttribute(hConsole, WHITE);
    }

    bool placeNumber(int row, int col, int num) {
        if (row < 0 || row >= 9 || col < 0 || col >= 9) {
            cout << "Ошибка: неверные координаты клетки.\n";
            return false;
        }
        if (fixedCells[row][col]) {
            cout << "Ошибка: нельзя изменить фиксированную клетку.\n";
            return false;
        }
        if (num < 1 || num > 9) {
            cout << "Ошибка: число должно быть от 1 до 9.\n";
            return false;
        }

        if (!isTryPosition(row, col, num)) {
            cout << "Ошибка: число " << num << " уже есть в строке, столбце или квадрате 3x3.\n";
            return false;
        }

        board[row][col] = num;
        return true;
    }

    void clearCell(int row, int col) {
        if (row < 0 || row >= 9 || col < 0 || col >= 9) {
            cout << "Ошибка: неверные координаты клетки.\n";
            return;
        }
        if (!fixedCells[row][col]) {
            board[row][col] = 0;
        } else {
            cout << "Ошибка: нельзя очистить фиксированную клетку.\n";
            system("pause");
        }
    }

    void startNewGame() {
        generate(35 + (rand() % 20)); // Новая игра со случайной сложностью
    }

    const vector<vector<int>>& getBoard() const {
        return board;
    }

    const vector<vector<bool>>& getFixedCells() const {
        return fixedCells;
    }
};

class GameController {
private:
    Sudoku game;
    bool isRunning;

    void printHelp() const {
        cout << "\nДоступные команды:\n";
        cout << "start - начать новую игру\n";
        cout << "exit - выйти из игры\n";
        cout << "help - показать это сообщение\n";
        cout << "rules - показать правила игры\n";
        cout << "clear X Y - очистить клетку (например, clear 1 A)\n";
        cout << "X Y N - поставить число N в клетку X Y (например, 1 A 5)\n\n";
    }

    void printRules() const {
        cout << "\nПравила игры Судоку:\n";
        cout << "1. Цель - заполнить сетку 9x9 цифрами от 1 до 9 так, чтобы:\n";
        cout << "   - Каждая строка содержала все цифры от 1 до 9 без повторений\n";
        cout << "   - Каждый столбец содержал все цифры от 1 до 9 без повторений\n";
        cout << "   - Каждый из 9 квадратов 3x3 содержал все цифры от 1 до 9 без повторений\n";
        cout << "2. Некоторые клетки уже заполнены (нельзя изменять)\n";
        cout << "3. Пустые клетки обозначены точкой (.)\n";
        cout << "4. Для ввода используйте координаты в формате: РЯД СТОЛБЕЦ ЧИСЛО (например, 5 B 7)\n\n";
    }

    bool parseInput(const string& input, int& row, int& col, int& num) {
        if (input.size() < 5) return false; // Если строка меньше 5 сим., то дальше движения нет

        try {
            size_t space1 = input.find(' '); // Ищем первый пробел
            if (space1 == string::npos) return false;

            size_t space2 = input.find(' ', space1 + 1); // Ищем второй пробел
            if (space2 == string::npos) return false;

            string rowStr = input.substr(0, space1); // Берем строковое значения ряда из фразы, от начала до первого пробела
            string colStr = input.substr(space1 + 1, space2 - space1 - 1); // Берем строковое значения столбца из фразы, от конца первого пробела до второго
            string numStr = input.substr(space2 + 1); // Берем строковое значения столбца из фразы, от второго пробела

            row = stoi(rowStr) - 1; // Перевод в int и перевод в индекс от 0 до 8
            char colChar = toupper(colStr[0]); // Перевод буквы в верхний регистр
            if (colChar < 'A' || colChar > 'I') return false;
            col = colChar - 'A'; // Преобразование в число

            num = stoi(numStr); // Перевод строки в int
            return true;
        } catch (...) {
            return false;
        }
    }

    bool parseClearCommand(const string& input, int& row, int& col) {
        if (input.size() < 7) return false; // Если строка меньше 7 сим., то дальше движения нет

        try {
            size_t space1 = input.find(' '); // Ищем первый пробел
            if (space1 == string::npos) return false;

            size_t space2 = input.find(' ', space1 + 1); // Ищем второй пробел
            if (space2 == string::npos) return false;

            string rowStr = input.substr(space1 + 1, space2 - space1 - 1); // Берем строковое значения ряда из фразы, от конца 1-го пробела до начала 2-го
            string colStr = input.substr(space2 + 1); // Берем строковое значения ряда из фразы, от начала 2-го пробела

            row = stoi(rowStr) - 1; // Перевод в int и перевод в индекс от 0 до 8
            char colChar = toupper(colStr[0]); // Перевод буквы в верхний регистр
            if (colChar < 'A' || colChar > 'I') return false;
            col = colChar - 'A'; // Преобразование в число

            return true;
        } catch (...) {
            return false;
        }
    }

    void clearDisplay() {
        system("cls");
    }

    void updateDisplay() {
        clearDisplay();
        game.print();
        cout << "\nДобро пожаловать! Введите команду (help - список команд или РЯД СТОЛБЕЦ ЧИСЛО (например, 1 A 5)):\n";
    }

public:
    GameController() : isRunning(true) {
        // Игра начинается автоматически с новым случайным полем
    }

void run() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, WHITE);

    updateDisplay();

    while (isRunning) {
        string input;
        cout << "> ";
        getline(cin, input);
        system("pause");
        system("cls");
        updateDisplay();

        if (input == "exit") {
            isRunning = false;
            cout << "Выход из игры...\n";
        }
        else if (input == "help") {
            printHelp();
        }
        else if (input == "rules") {
            printRules();
        }
        else if (input == "start") {
            game.startNewGame();
            updateDisplay();
        }
        else if (input.find("clear") == 0) {
            int row, col;
            if (parseClearCommand(input, row, col)) {
                game.clearCell(row, col);
                updateDisplay();
            } else {
                cout << "Неверный формат команды. Используйте: clear РЯД СТОЛБЕЦ (например, clear 1 A)\n";
            }
        }
        else {
            int row, col, num;
            if (parseInput(input, row, col, num)) {
                if (game.placeNumber(row, col, num)) {
                    if (game.isSolved()) {
                        clearDisplay();
                        cout << "\nПоздравляем! Вы успешно решили судоку!\n";
                        cout << "Нажмите Enter для выхода...\n";
                        string dummy;
                        getline(cin, dummy); // Пауза перед выходом
                        isRunning = false;
                    } else {
                        updateDisplay();
                    }
                }
            } else {
                cout << "Неверный формат ввода. Используйте: РЯД СТОЛБЕЦ ЧИСЛО (например, 1 A 5) или help для списка команд\n";
            }
        }
    }
}
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Инициализация генератора случайных чисел
    srand(static_cast<unsigned int>(time(nullptr)));

    GameController controller;
    controller.run();
    return 0;
}
