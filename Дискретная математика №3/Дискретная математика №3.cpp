#include <iostream>
#include <vector>
#include <iomanip>
#include <bitset>
using namespace std;

void InitializeTruthTable(string str, vector<int>& truthTable) {
    truthTable.resize(str.length());
    cout << "Таблица истинности:" << endl;
    for (int i = 0; i < str.length(); i++) {
        truthTable[i] = i;
        cout << "индекс " << i << ": " << bitset<4>(truthTable[i]) << " = " << str[i] << endl;
    }
}


void BuildSDNF(string str, vector<int>& truthTable, vector<string>& sdnf) {
    for (int i = 0; i < str.size(); i++) {
        if (str[i] == '1') {
            bitset<4> bs(truthTable[i]);
            string binaryString = bs.to_string();
            sdnf.push_back(binaryString);
        }
    }
}

void ShowLogicalExpression(vector<string>& vec) {
    string variables = "xyzw";
    for (int i = 0; i < vec.size(); i++) {
        for (int j = 0; j < 4; j++) {
            if (vec[i][j] != 'x') {
                if (vec[i][j] == '1') cout << variables[j];
                else cout << "~" << variables[j];
            }
        }
        if (i != vec.size() - 1) {
            cout << " + ";
        }
    }
    cout << endl;
}


int CheckSingleDifference(string str, string str1) {
    int diffCount = 0;
    int diffPosition = 0;
    for (int i = 0; i < str.length(); i++) {
        if (str[i] != str1[i]) {
            diffCount += 1;
            diffPosition = i;
        }
    }
    if (diffCount == 1) return diffPosition;
    return -1;
}


string CreateNewString(string str, int position) {
    string temp;
    for (int i = 0; i < str.length(); i++) {
        if (i != position) temp += str[i];
        else temp += 'x';
    }
    return temp;
}


void PerformBonding(vector<string> vec, vector<string>& mdnf) {
    vector<string> temp;
    vector<bool> used(vec.size(), false);

    for (int i = 0; i < vec.size() - 1; i++) {
        for (int j = i + 1; j < vec.size(); j++) {
            int diffPos = CheckSingleDifference(vec[i], vec[j]);
            if (diffPos != -1) {
                used[i] = true;
                used[j] = true;
                temp.push_back(CreateNewString(vec[i], diffPos));
            }
        }
    }

    for (int i = 0; i < used.size(); i++) {
        if (!used[i]) mdnf.push_back(vec[i]);
    }

    cout << "Основные импликанты";
    for (int i = 0; i < mdnf.size(); i++) {
        cout << mdnf[i] << " ";
    }
    cout << endl;

    cout << "Новые комбинации";
    for (int i = 0; i < temp.size(); i++) {
        cout << temp[i] << " ";
    }
    cout << endl;

    if (temp.size() != 0) {
        PerformBonding(temp, mdnf);
    }
}

bool CheckAbsorption(string implicant1, string implicant2) {
    for (int i = 0; i < implicant1.length(); i++) {
        if (implicant1[i] != 'x' && implicant1[i] != implicant2[i]) {
            return false;
        }
    }
    return true;
}


void PerformAbsorption(vector<string>& mdnf) {
    vector<string> result;
    vector<bool> absorbed(mdnf.size(), false);

    for (int i = 0; i < mdnf.size(); i++) {
        if (absorbed[i]) continue;
        bool isAbsorbed = false;

        for (int j = 0; j < mdnf.size(); j++) {
            if (i != j && !absorbed[j] && CheckAbsorption(mdnf[j], mdnf[i])) {
                absorbed[i] = true;
                isAbsorbed = true;
                break;
            }
        }

        if (!isAbsorbed) {
            result.push_back(mdnf[i]);
        }
    }

    mdnf = result;
}

bool CheckCoverage(string implicant, string minterm) {
    for (int i = 0; i < implicant.length(); i++) {
        if (implicant[i] != 'x' && implicant[i] != minterm[i]) {
            return false;
        }
    }
    return true;
}


void BuildImplicantMatrix(vector<string>& mdnf, vector<string>& sdnf) {
    int implicantsCount = mdnf.size();
    int mintermsCount = sdnf.size();
    vector<vector<bool>> implicantMatrix(implicantsCount, vector<bool>(mintermsCount, false));

    for (int i = 0; i < implicantsCount; i++) {
        for (int j = 0; j < mintermsCount; j++) {
            if (CheckCoverage(mdnf[i], sdnf[j])) {
                implicantMatrix[i][j] = true;
            }
        }
    }

    cout << "Импликантная матрица" << endl;
    string variables = "xyzw";

    for (int i = 0; i < mintermsCount; i++) {
        cout << "  ";
        for (int j = 0; j < 4; j++) {
            if (sdnf[i][j] != 'x') {
                if (sdnf[i][j] == '1') cout << variables[j];
                else cout << "~" << variables[j];
            }
        }
        cout << "  ";
    }
    cout << endl;

    for (int i = 0; i < implicantsCount; i++) {
        for (int j = 0; j < 4; j++) {
            if (mdnf[i][j] != 'x') {
                if (mdnf[i][j] == '1') cout << variables[j];
                else cout << "~" << variables[j];
            }
        }
        cout << "          ";

        for (int j = 0; j < mintermsCount; j++) {
            if (implicantMatrix[i][j]) cout << "    +     ";
            else cout << "          ";
        }
        cout << endl;
    }

    vector<bool> covered(mintermsCount, false);
    vector<bool> used(implicantsCount, false);
    vector<string> minimalDNF;
    for (int j = 0; j < mintermsCount; j++) {
        int coverCount = 0;
        int lastCoverIndex = -1;

        for (int i = 0; i < implicantsCount; i++) {
            if (implicantMatrix[i][j]) {
                coverCount++;
                lastCoverIndex = i;
            }
        }

        if (coverCount == 1 && !used[lastCoverIndex]) {
            minimalDNF.push_back(mdnf[lastCoverIndex]);
            used[lastCoverIndex] = true;
            for (int k = 0; k < mintermsCount; k++) {
                if (implicantMatrix[lastCoverIndex][k]) {
                    covered[k] = true;
                }
            }
        }
    }
    bool allCovered = true;
    for (int j = 0; j < mintermsCount; j++) {
        if (!covered[j]) {
            allCovered = false;
            break;
        }
    }
    if (!allCovered) {
        while (!allCovered) {
            int bestImplicant = -1;
            int maxCoverage = 0;

            for (int i = 0; i < implicantsCount; i++) {
                if (used[i]) continue;
                int currentCoverage = 0;

                for (int j = 0; j < mintermsCount; j++) {
                    if (!covered[j] && implicantMatrix[i][j]) {
                        currentCoverage++;
                    }
                }

                if (currentCoverage > maxCoverage) {
                    maxCoverage = currentCoverage;
                    bestImplicant = i;
                }
            }

            if (bestImplicant != -1) {
                minimalDNF.push_back(mdnf[bestImplicant]);
                used[bestImplicant] = true;
                for (int j = 0; j < mintermsCount; j++) {
                    if (implicantMatrix[bestImplicant][j]) {
                        covered[j] = true;
                    }
                }

                allCovered = true;
                for (int j = 0; j < mintermsCount; j++) {
                    if (!covered[j]) {
                        allCovered = false;
                        break;
                    }
                }
            }
            else {
                break;
            }
        }
    }

    cout << "МДНФ" << endl;
    ShowLogicalExpression(minimalDNF);
}

int main() {
    setlocale(LC_ALL, "rus");
    string inputString;
    cout << "Введите строку таблицы истинности";
    cin >> inputString;
    if (inputString.length() != 16) {
        cout << "Ошибка" << endl;
        return 1;
    }
    for (char c : inputString) {
        if (c != '0' && c != '1') {
            cout << "Ошибка" << endl;
            return 1;
        }
    }

    vector<int> truthTable;
    vector<string> sdnf;
    vector<string> mdnf;

    cout << "\nОбработка таблицы истинности с помощью " << inputString.length() << "записи" << endl;

    InitializeTruthTable(inputString, truthTable);
    BuildSDNF(inputString, truthTable, sdnf);

    cout << "\nСДНФ" << endl;
    ShowLogicalExpression(sdnf);

    PerformBonding(sdnf, mdnf);

    cout << "\nимпликанты" << endl;
    ShowLogicalExpression(mdnf);

    cout << "\nимплеканты после поглощения" << endl;
    PerformAbsorption(mdnf);
    ShowLogicalExpression(mdnf);

    cout << "\nокончательная минимализация" << endl;
    BuildImplicantMatrix(mdnf, sdnf);

    return 0;
}