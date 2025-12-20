#include <iostream>
#include <vector>
#include <iomanip>
#include <bitset>
#include <math.h>
using namespace std;

void inputFunctions(vector<string>& functions) {
    cout << "Введите количество функций";
    int count;
    cin >> count;
    cout << "Введите таблицы истинности" << endl;
    string func;
    for (int i = 0; i < count; i++) {
        cin >> func;
        functions.push_back(func);
    }
}

bool preservesZero(string truthTable) {
    if (truthTable[0] == '0') return true;
    return false;
}

bool preservesOne(string truthTable) {
    if (truthTable[truthTable.length() - 1] == '1') return true;
    return false;
}

bool isSelfDual(string truthTable) {
    for (int i = 0; i < truthTable.length() / 2; i++) {
        if (truthTable[i] == truthTable[truthTable.length() - 1 - i]) return false;
    }
    return true;
}

bool checkMonotonicRecursive(const string& truthTable, int current, int variables) {
    for (int i = 0; i < variables; i++) {
        bitset<3> binarySet(current);
        if (binarySet[i] == 0) {
            binarySet[i] = 1;
            int next = (int)binarySet.to_ulong();

            if (truthTable[current] > truthTable[next]) {
                return false;
            }
            if (!checkMonotonicRecursive(truthTable, next, variables)) {
                return false;
            }
        }
    }
    return true;
}

bool isMonotonic(string truthTable) {
    int length = truthTable.length();
    int variables = log2(length);
    return checkMonotonicRecursive(truthTable, 0, variables);
}

bool isLinear(string truthTable) {
    int length = truthTable.length();
    int variables = log2(length);
    vector<bool> coefficients(length);

    for (int i = 0; i < length; i++) {
        coefficients[i] = (truthTable[i] == '1');
    }

    for (int i = 0; i < length; i++) {
        for (int j = length - 1; j > i; j--) {
            coefficients[j] = coefficients[j] ^ coefficients[j - 1];
        }
    }

    for (int i = 0; i < length; i++) {
        if (coefficients[i]) {
            bitset<3> binarySet(i);
            int weight = binarySet.count();
            if (weight > 1) {
                return false;
            }
        }
    }

    return true;
}

void createClassMatrix(vector<string>& functions, vector<vector<bool>>& classMatrix) {
    for (int i = 0; i < functions.size(); i++) {
        classMatrix[i][0] = preservesZero(functions[i]);
        classMatrix[i][1] = preservesOne(functions[i]);
        classMatrix[i][2] = isSelfDual(functions[i]);
        classMatrix[i][3] = isMonotonic(functions[i]);
        classMatrix[i][4] = isLinear(functions[i]);
    }
}

void printClassMatrix(const vector<string>& functions, const vector<vector<bool>>& classMatrix) {
    cout << "\nМатрица принадлежности к классу\n";
    cout << setw(15) << "Функция" << setw(5) << "T0" << setw(5) << "T1"
        << setw(5) << "S" << setw(5) << "M" << setw(5) << "L" << endl;
    cout << string(40, '-') << endl;

    for (int i = 0; i < functions.size(); i++) {
        cout << setw(8) << functions[i];
        for (int j = 0; j < 5; j++) {
            cout << setw(5) << (classMatrix[i][j] ? "+" : "-");
        }
        cout << endl;
    }
}

bool isCompleteSystem(const vector<vector<bool>>& classMatrix) {
    vector<bool> hasNonMember(5, false);
    for (int classIndex = 0; classIndex < 5; classIndex++) {
        for (int funcIndex = 0; funcIndex < classMatrix.size(); funcIndex++) {
            if (!classMatrix[funcIndex][classIndex]) {
                hasNonMember[classIndex] = true;
                break;
            }
        }
    }
    return hasNonMember[0] && hasNonMember[1] && hasNonMember[2] &&
        hasNonMember[3] && hasNonMember[4];
}

bool isBasis(const vector<vector<bool>>& classMatrix) {
    for (int i = 0; i < classMatrix.size(); i++) {
        vector<vector<bool>> reducedMatrix;
        for (int k = 0; k < classMatrix.size(); k++) {
            if (k != i) {
                reducedMatrix.push_back(classMatrix[k]);
            }
        }
        if (isCompleteSystem(reducedMatrix)) {
            return false;
        }
    }
    return true;
}

void analyzeSystemCompleteness(const vector<vector<bool>>& classMatrix) {
    bool complete = isCompleteSystem(classMatrix);

    if (complete) {
        cout << "Система полная" << endl;

        bool basis = isBasis(classMatrix);
        if (basis) {
            cout << "система является базисом" << endl;
        }
        else {
            cout << "система не является базисом" << endl;
        }
    }
    else {
        cout << "Система является неполной" << endl;
    }
}

int main() {
    setlocale(LC_ALL, "Rus");
    vector<string> functions;
    inputFunctions(functions);

    vector<vector<bool>> classMatrix(functions.size(), vector<bool>(5, false));
    createClassMatrix(functions, classMatrix);

    printClassMatrix(functions, classMatrix);
    analyzeSystemCompleteness(classMatrix);

    return 0;
}