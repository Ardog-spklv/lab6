#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Создание целевого паттерна (рамка)
vector<vector<int>> createTargetPattern(int N, int M, int borderValue) {
    vector<vector<int>> target(N, vector<int>(M, 1 - borderValue));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (i == 0 || i == N - 1 || j == 0 || j == M - 1) {
                target[i][j] = borderValue;
            }
        }
    }
    return target;
}

// Подсчёт количества отличающихся клеток
int countDifferences(const vector<vector<int>>& board, const vector<vector<int>>& target) {
    int N = board.size();
    int M = board[0].size();
    int diff = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (board[i][j] != target[i][j]) {
                diff++;
            }
        }
    }
    return diff;
}

// Вывод доски
void printBoard(const vector<vector<int>>& board, const string& name) {
    cout << name << ":\n";
    for (const auto& row : board) {
        for (int val : row) {
            cout << val << " ";
        }
        cout << endl;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    
    int N, M;
    cout << "Введите размеры доски N и M: ";
    cin >> N >> M;
    
    vector<vector<int>> board(N, vector<int>(M));
    
    cout << "Введите начальную доску (" << N << "x" << M << ", 0 - орёл, 1 - решка):\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> board[i][j];
        }
    }
    
    // Два возможных паттерна
    auto pattern0 = createTargetPattern(N, M, 0); // граница = 0, внутри = 1
    auto pattern1 = createTargetPattern(N, M, 1); // граница = 1, внутри = 0
    
    cout << "\n";
    printBoard(pattern0, "Целевой паттерн (граница=0, внутри=1)");
    cout << "\n";
    printBoard(pattern1, "Целевой паттерн (граница=1, внутри=0)");
    
    int diff0 = countDifferences(board, pattern0);
    int diff1 = countDifferences(board, pattern1);
    
    cout << "\n========================================" << endl;
    cout << "РЕЗУЛЬТАТ:" << endl;
    cout << "========================================" << endl;
    cout << "Количество отличающихся клеток для паттерна A: " << diff0 << endl;
    cout << "Количество отличающихся клеток для паттерна B: " << diff1 << endl;
    
    // Проверка на чётность и вычисление ходов
    bool possible0 = (diff0 % 2 == 0);
    bool possible1 = (diff1 % 2 == 0);
    
    cout << "\n";
    if (possible0 && possible1) {
        int moves = min(diff0, diff1) / 2;
        cout << "Минимальное количество ходов: " << moves << endl;
    } else if (possible0) {
        cout << "Минимальное количество ходов: " << diff0 / 2 << endl;
    } else if (possible1) {
        cout << "Минимальное количество ходов: " << diff1 / 2 << endl;
    } else {
        cout << "РЕШЕНИЯ НЕ СУЩЕСТВУЕТ!" << endl;
    }
    cout << "========================================" << endl;
    
    return 0;
}
