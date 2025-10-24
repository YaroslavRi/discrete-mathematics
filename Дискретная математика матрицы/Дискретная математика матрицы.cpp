#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;


vector<vector<bool>> readMatrixFromFile(const string& filename) {
    ifstream file(filename);
    vector<vector<bool>> matrix;

    if (!file.is_open()) {
        cout << "Не удалось открыть файл: " << filename << endl;
        return matrix;
    }

    string line;
    while (getline(file, line)) {
        vector<bool> row;
        for (char c : line) {
            if (c == '0' || c == '1') {
                row.push_back(c == '1');
            }

        }
        if (!row.empty()) {
            matrix.push_back(row);
        }
    }

    file.close();
    return matrix;
}
void Partial_Order(bool antisymmetric, bool transitive, bool reflexive, bool antireflexive, bool connected) {
    bool a1 = antireflexive && antisymmetric && transitive && connected;
    bool a2 = antireflexive && antisymmetric && transitive;
    bool a3 = reflexive && antisymmetric && transitive && connected;
    bool a4 = reflexive && antisymmetric && transitive;
    cout << "Отношение строгого полного порядка: " << (a1 ? "да" : "нет") << endl;
    cout << "Отношение строгого частичного порядка: " << (a2 ? "да" : "нет") << endl;
    cout << "Отношение нестрогого полного порядка: " << (a3 ? "да" : "нет") << endl;
    cout << "Отношение нестрогого частичного порядка: " << (a4 ? "да" : "нет") << endl;
}

bool check_Reflexive(const vector<vector<bool>>& matrix) {
    for (int i = 0; i < matrix.size(); i++) {
        if (matrix[i][i] == 0) {
            return false;
        }
    }
    return true;
}

bool check_Antireflexive(const vector<vector<bool>>& matrix) {
    for (int i = 0; i < matrix.size(); i++) {
        if (matrix[i][i] == 1) {
            return false;
        }
    }
    return true;
}

bool check_Symmetric(const vector<vector<bool>>& matrix) {
    int n = matrix.size();
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (matrix[i][j] != matrix[j][i]) {
                return false;
            }
        }
    }
    return true;
}

bool check_Antisymmetric(const vector<vector<bool>>& matrix) {
    int n = matrix.size();
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (matrix[i][j] && matrix[j][i]) {
                return false;
            }
        }
    }
    return true;
}

bool check_Asymmetric(const vector<vector<bool>>& matrix) {
    int n = matrix.size();
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            if (matrix[i][j] && matrix[j][i]) {
                return false;
            }
        }
    }
    return true;
}

bool check_Transitive(const vector<vector<bool>>& matrix) {
    int n = matrix.size();
    vector<vector<bool>> R2(n, vector<bool>(n, false));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                if (matrix[i][k] && matrix[k][j]) {
                    R2[i][j] = true;
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (R2[i][j] && !matrix[i][j]) {
                return false;
            }
        }
    }
    return true;
}

bool check_Connected(const vector<vector<bool>>& matrix) {
    int n = matrix.size();
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (!matrix[i][j] && !matrix[j][i]) {
                return false;
            }
        }
    }
    return true;
}

void print_Matrix(const vector<vector<bool>>& matrix) {
    for (auto row : matrix) {
        for (bool element : row) {
            cout << element << " ";
        }
        cout << endl;
    }
}

void analyze_Matrix(const vector<vector<bool>>& matrix, int matrixNumber) {
    bool reflexive = check_Reflexive(matrix);
    bool antireflexive = check_Antireflexive(matrix);
    bool symmetric = check_Symmetric(matrix);
    bool antisymmetric = check_Antisymmetric(matrix);
    bool asymmetric = check_Asymmetric(matrix);
    bool transitive = check_Transitive(matrix);
    bool connected = check_Connected(matrix);

    cout << "Результаты анализа матрицы " << matrixNumber << ":" << endl;
    cout << "Рефлексивность: " << (reflexive ? "да" : "нет") << endl;
    cout << "Антирефлексивность: " << (antireflexive ? "да" : "нет") << endl;
    cout << "Симметричность: " << (symmetric ? "да" : "нет") << endl;
    cout << "Антисимметричность: " << (antisymmetric ? "да" : "нет") << endl;
    cout << "Асимметричность: " << (asymmetric ? "да" : "нет") << endl;
    cout << "Транзитивность: " << (transitive ? "да" : "нет") << endl;
    cout << "Связность: " << (connected ? "да" : "нет") << endl;
    cout << endl;

    bool isEquivalence = reflexive && symmetric && transitive;
    cout << "Типы отношений для матрицы " << matrixNumber << ":" << endl;
    cout << "Отношение эквивалентности: " << (isEquivalence ? "да" : "нет") << endl;
    Partial_Order(antisymmetric, transitive, reflexive, antireflexive, connected);
    cout << endl;
}



int main() {
    setlocale(LC_ALL, "rus");

    vector<string> filenames = {
        "m1.txt", "m2.txt", "m3.txt", "m4.txt",
        "m5.txt", "m6.txt", "m7.txt", "m8.txt"
    };
    for (int i = 0; i < filenames.size(); i++) {
        cout << "матрица " << (i + 1) << " из файла: " << filenames[i] << endl;
        cout << "----------------------------------------" << endl;

        vector<vector<bool>> matrix = readMatrixFromFile(filenames[i]);

        if (matrix.empty()) {
            cout << "Не удалось загрузить матрицу из файла " << filenames[i] << endl;
            cout << "Проверьте наличие файла и его формат." << endl << endl;
            continue;
        }

        cout << "Загруженная матрица " << matrix.size() << "x" << matrix.size() << ":" << endl;
        print_Matrix(matrix);
        cout << endl;

        analyze_Matrix(matrix, i + 1);
        cout << "========================================" << endl << endl;
    }

    return 0;
}