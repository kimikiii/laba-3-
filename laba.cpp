#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <iomanip>
#include <clocale>
#include <windows.h>

using namespace std;

const int MAX_WORDS = 50;
const int MAX_WORD_LEN = 10;
const int ASCII_SIZE = 256;

// Базовые операции

bool isLowerChar(char c) {
    return c >= 'a' && c <= 'z';
}

bool isUpperChar(char c) {
    return c >= 'A' && c <= 'Z';
}

bool isLetterChar(char c) {
    return isLowerChar(c) || isUpperChar(c);
}

bool isDigitChar(char c) {
    return c >= '0' && c <= '9';
}

bool isPunctChar(char c) {
    string puncts = ".,!?:;-()\"'";
    for (int i = 0; i < (int)puncts.length(); i++) {
        if (puncts[i] == c) {
            return true;
        }
    }
    return false;
}

char toLowerChar(char c) {
    if (isUpperChar(c)) {
        return c + ('a' - 'A');
    }
    return c;
}

char toUpperChar(char c) {
    if (isLowerChar(c)) {
        return c - ('a' - 'A');
    }
    return c;
}

string inputFromKeyboard() {
    cout << "Введите строку (слова из латинских букв и цифр, в конце точка): ";
    string text;
    getline(cin, text);
    return text;
}

string inputFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка: не удалось открыть файл '" << filename << "'\n";
        return "";
    }
    string fullText = "";
    string line;
    while (getline(file, line)) {
        if (!fullText.empty()) {
            fullText += ' ';
        }
        fullText += line;
    }
    file.close();
    return fullText;
}


// 2. Редактирование входного текста

// 2.1. Удалить лишние пробелы (в начале, подряд идущие, перед точкой)
string removeExtraSpaces(const string& text) {
    string result = "";
    int n = (int)text.length();

    for (int i = 0; i < n; i++) {
        char c = text[i];

        if (c == ' ') {
            if (result.empty()) {
                continue;
            }
            if (result[result.length() - 1] == ' ') {
                continue;
            }
            result += ' ';
        } else {
            if (c == '.' && !result.empty() && result[result.length() - 1] == ' ') {
                string withoutLast = "";
                for (int k = 0; k < (int)result.length() - 1; k++) {
                    withoutLast += result[k];
                }
                result = withoutLast;
            }
            result += c;
        }
    }

    if (!result.empty() && result[result.length() - 1] == ' ') {
        string trimmed = "";
        for (int k = 0; k < (int)result.length() - 1; k++) {
            trimmed += result[k];
        }
        result = trimmed;
    }

    return result;
}

// 2.2. Удалить лишние знаки препинания
string removeExtraPunctuation(const string& text) {
    string result = "";
    int n = (int)text.length();
    int i = 0;

    while (i < n) {
        char c = text[i];

        if (isPunctChar(c)) {
            if (c == '.' && i + 2 < n && text[i + 1] == '.' && text[i + 2] == '.') {
                result += "...";
                while (i < n && text[i] == '.') {
                    i++;
                }
            } else {
                result += c;
                while (i < n && isPunctChar(text[i])) {
                    i++;
                }
            }
        } else {
            result += c;
            i++;
        }
    }

    return result;
}

// 2.3. Исправить регистр букв: «Первая прописная, остальные строчные»
string fixWordsCase(const string& text) {
    string result = "";
    int n = (int)text.length();
    bool inWord = false;
    bool fixThisWord = false;

    for (int i = 0; i < n; i++) {
        char c = text[i];

        if (isLetterChar(c) || isDigitChar(c)) {
            if (!inWord) {
                inWord = true;
                if (isLowerChar(c)) {
                    fixThisWord = true;
                    result += toUpperChar(c);
                } else {
                    fixThisWord = false;
                    result += c;
                }
            } else {
                if (fixThisWord) {
                    result += toLowerChar(c);
                } else {
                    result += c;
                }
            }
        } else {
            inWord = false;
            fixThisWord = false;
            result += c;
        }
    }

    return result;
}

string editFullText(const string& rawText) {
    string step1 = removeExtraSpaces(rawText);
    string step2 = removeExtraPunctuation(step1);
    string step3 = fixWordsCase(step2);
    return step3;
}

// Ручное разбиение строки на слова
vector<string> extractWords(const string& text) {
    vector<string> words;
    string currentWord = "";
    int n = (int)text.length();

    for (int i = 0; i < n; i++) {
        char c = text[i];

        if (isLetterChar(c) || isDigitChar(c)) {
            if ((int)currentWord.length() < MAX_WORD_LEN) {
                currentWord += c;
            }
        } else {
            if (!currentWord.empty()) {
                if ((int)words.size() < MAX_WORDS) {
                    words.push_back(currentWord);
                }
                currentWord = "";
            }
            if (c == '.') {
                break;
            }
        }
    }

    if (!currentWord.empty() && (int)words.size() < MAX_WORDS) {
        words.push_back(currentWord);
    }

    return words;
}





// 3. Задания на выборку слов

void printWords(const vector<string>& words) {
    if (words.empty()) {
        cout << "(нет подходящих слов)\n";
        return;
    }
    for (int i = 0; i < (int)words.size(); i++) {
        cout << words[i];
        if (i + 1 < (int)words.size()) {
            cout << " ";
        }
    }
    cout << "\n";
}

// 3.1. Слова в обратном порядке
vector<string> task3_1_ReverseOrder(const vector<string>& words) {
    vector<string> result;
    result.reserve(words.size());
    for (int i = (int)words.size() - 1; i >= 0; i--) {
        result.push_back(words[i]);
    }
    return result;
}

// 3.2. Слова в алфавитном порядке (ручная сортировка пузырьком)
vector<string> task3_2_AlphabeticalOrder(const vector<string>& words) {
    vector<string> copy = words;
    int n = (int)copy.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (copy[j] > copy[j + 1]) {
                string temp = copy[j];
                copy[j] = copy[j + 1];
                copy[j + 1] = temp;
            }
        }
    }

    return copy;
}

// 3.3. Слова, не содержащие цифр
vector<string> task3_3_WithoutDigits(const vector<string>& words) {
    vector<string> filtered;
    for (int i = 0; i < (int)words.size(); i++) {
        bool hasDigit = false;
        for (int j = 0; j < (int)words[i].length(); j++) {
            if (isDigitChar(words[i][j])) {
                hasDigit = true;
                break;
            }
        }
        if (!hasDigit) {
            filtered.push_back(words[i]);
        }
    }
    return filtered;
}

// 3.4. Слова, в которых встречаются одинаковые буквы
vector<string> task3_4_HasDuplicateLetters(const vector<string>& words) {
    vector<string> filtered;
    for (int i = 0; i < (int)words.size(); i++) {
        string w = words[i];
        bool foundDuplicate = false;

        for (int a = 0; a < (int)w.length(); a++) {
            if (!isLetterChar(w[a])) continue;
            for (int b = a + 1; b < (int)w.length(); b++) {
                if (toLowerChar(w[a]) == toLowerChar(w[b])) {
                    foundDuplicate = true;
                    break;
                }
            }
            if (foundDuplicate) break;
        }

        if (foundDuplicate) {
            filtered.push_back(w);
        }
    }
    return filtered;
}

// 3.5. Слова, в которых первая буква встречается в слове ещё раз
vector<string> task3_5_FirstLetterRepeats(const vector<string>& words) {
    vector<string> filtered;
    for (int i = 0; i < (int)words.size(); i++) {
        string w = words[i];
        if (w.empty() || !isLetterChar(w[0])) {
            continue;
        }

        char first = toLowerChar(w[0]);
        bool repeats = false;
        for (int j = 1; j < (int)w.length(); j++) {
            if (toLowerChar(w[j]) == first) {
                repeats = true;
                break;
            }
        }

        if (repeats) {
            filtered.push_back(w);
        }
    }
    return filtered;
}

// 3.6. Сначала только буквы, затем только цифры, затем и буквы, и цифры
struct CharTypeGroups {
    vector<string> onlyLetters;
    vector<string> onlyDigits;
    vector<string> mixed;
};

CharTypeGroups task3_6_GroupByCharType(const vector<string>& words) {
    CharTypeGroups groups;

    for (int i = 0; i < (int)words.size(); i++) {
        bool hasL = false;
        bool hasD = false;
        for (int j = 0; j < (int)words[i].length(); j++) {
            if (isLetterChar(words[i][j])) hasL = true;
            if (isDigitChar(words[i][j])) hasD = true;
        }

        if (hasL && !hasD) {
            groups.onlyLetters.push_back(words[i]);
        } else if (!hasL && hasD) {
            groups.onlyDigits.push_back(words[i]);
        } else if (hasL && hasD) {
            groups.mixed.push_back(words[i]);
        }
    }

    return groups;
}





// 4. Задания на преобразование слов

// 4.1. Заменить во всех словах первую букву на прописную
vector<string> task4_1_CapitalizeFirstLetter(const vector<string>& words) {
    vector<string> copy = words;
    for (int i = 0; i < (int)copy.size(); i++) {
        if (!copy[i].empty() && isLowerChar(copy[i][0])) {
            copy[i][0] = toUpperChar(copy[i][0]);
        }
    }
    return copy;
}

// 4.2. Количество символов в каждом слове
vector<int> task4_2_GetWordLengths(const vector<string>& words) {
    vector<int> lengths;
    lengths.reserve(words.size());
    for (int i = 0; i < (int)words.size(); i++) {
        lengths.push_back((int)words[i].length());
    }
    return lengths;
}

// 4.3. Удалить заданный пользователем набор букв и/или цифр
vector<string> task4_3_RemoveCustomChars(const vector<string>& words, const string& charsToRemove) {
    vector<string> result;

    for (int i = 0; i < (int)words.size(); i++) {
        string newWord = "";
        for (int j = 0; j < (int)words[i].length(); j++) {
            char current = words[i][j];
            bool shouldRemove = false;

            for (int k = 0; k < (int)charsToRemove.length(); k++) {
                if (current == charsToRemove[k]) {
                    shouldRemove = true;
                    break;
                }
            }

            if (!shouldRemove) {
                newWord += current;
            }
        }
        result.push_back(newWord.empty() ? "(пусто)" : newWord);
    }

    return result;
}

// 4.4. Заменить цифры 1..9 на буквы a..i (0 оставляем как есть)
vector<string> task4_4_DigitsToLetters(const vector<string>& words) {
    vector<string> copy = words;
    for (int i = 0; i < (int)copy.size(); i++) {
        for (int j = 0; j < (int)copy[i].length(); j++) {
            char c = copy[i][j];
            if (c >= '1' && c <= '9') {
                copy[i][j] = 'a' + (c - '1');
            }
        }
    }
    return copy;
}

// 4.5. Переместить все цифры в конец соответствующих слов
vector<string> task4_5_MoveDigitsToEnd(const vector<string>& words) {
    vector<string> result;
    for (int i = 0; i < (int)words.size(); i++) {
        string lettersPart = "";
        string digitsPart = "";

        for (int j = 0; j < (int)words[i].length(); j++) {
            char c = words[i][j];
            if (isDigitChar(c)) {
                digitsPart += c;
            } else {
                lettersPart += c;
            }
        }
        result.push_back(lettersPart + digitsPart);
    }
    return result;
}

// 4.6. Вывести слова вертикально (по одной букве в строке)
void task4_6_PrintVertically(const vector<string>& words) {
    cout << "4.6. Вертикальный вывод слов:\n";
    for (int i = 0; i < (int)words.size(); i++) {
        for (int j = 0; j < (int)words[i].length(); j++) {
            cout << "   " << words[i][j] << "\n";
        }
        cout << "\n";
    }
}

// 4.7. Вывести в 2 или 3 колонки с выравниванием по правому краю
void task4_7_PrintInColumns(const vector<string>& words) {
    int n = (int)words.size();
    if (n == 0) return;

    int cols = (n < 6) ? 2 : 3;

    int maxLen = 0;
    for (int i = 0; i < n; i++) {
        if ((int)words[i].length() > maxLen) {
            maxLen = (int)words[i].length();
        }
    }
    int colWidth = maxLen + 4;

    cout << "4.7. Вывод в " << cols << " колонки (выравнивание вправо):\n";
    for (int i = 0; i < n; i++) {
        int spacesNeeded = colWidth - (int)words[i].length();
        for (int s = 0; s < spacesNeeded; s++) {
            cout << " ";
        }
        cout << words[i];

        if ((i + 1) % cols == 0 || i == n - 1) {
            cout << "\n";
        }
    }
}

// Индивидуальное задание (вариант 7)
bool isPalindromeIgnorePunct(const string& text) {
    int left = 0;
    int right = (int)text.length() - 1;

    while (left < right) {
        while (left < right && !isLetterChar(text[left]) && !isDigitChar(text[left])) {
            left++;
        }
        while (left < right && !isLetterChar(text[right]) && !isDigitChar(text[right])) {
            right--;
        }

        if (toLowerChar(text[left]) != toLowerChar(text[right])) {
            return false;
        }

        left++;
        right--;
    }

    return true;
}

// 5. Поиск подстроки + замер скорости

// 1. Линейный поиск
vector<int> searchNaive(const string& text, const string& pattern) {
    vector<int> positions;
    int n = (int)text.length();
    int m = (int)pattern.length();

    if (m == 0 || m > n) return positions;

    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && text[i + j] == pattern[j]) {
            j++;
        }
        if (j == m) {
            positions.push_back(i);
        }
    }
    return positions;
}

// Префикс-функция для КМП
vector<int> buildPrefixFunction(const string& pattern) {
    int m = (int)pattern.length();
    vector<int> pi(m, 0);
    int j = 0;

    for (int i = 1; i < m; i++) {
        while (j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (pattern[i] == pattern[j]) {
            j++;
        }
        pi[i] = j;
    }
    return pi;
}

// 2. Алгоритм Кнута-Морриса-Пратта
vector<int> searchKMP(const string& text, const string& pattern) {
    vector<int> positions;
    int n = (int)text.length();
    int m = (int)pattern.length();

    if (m == 0 || m > n) return positions;

    vector<int> pi = buildPrefixFunction(pattern);
    int j = 0;

    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (text[i] == pattern[j]) {
            j++;
        }
        if (j == m) {
            positions.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }
    return positions;
}

// 3. Алгоритм Бойера-Мура (таблица плохого символа)
vector<int> searchBoyerMoore(const string& text, const string& pattern) {
    vector<int> positions;
    int n = (int)text.length();
    int m = (int)pattern.length();

    if (m == 0 || m > n) return positions;

    int badChar[ASCII_SIZE];
    for (int i = 0; i < ASCII_SIZE; i++) {
        badChar[i] = -1;
    }
    for (int i = 0; i < m; i++) {
        badChar[(unsigned char)pattern[i]] = i;
    }

    int shift = 0;
    while (shift <= n - m) {
        int j = m - 1;

        while (j >= 0 && pattern[j] == text[shift + j]) {
            j--;
        }

        if (j < 0) {
            positions.push_back(shift);
            if (shift + m < n) {
                shift += m - badChar[(unsigned char)text[shift + m]];
            } else {
                shift += 1;
            }
        } else {
            int step = j - badChar[(unsigned char)text[shift + j]];
            if (step < 1) {
                step = 1;
            }
            shift += step;
        }
    }

    return positions;
}

void printPositions(const string& algoName, const vector<int>& pos) {
    cout << "   " << algoName << ": ";
    if (pos.empty()) {
        cout << "не найдено";
    } else {
        for (int i = 0; i < (int)pos.size(); i++) {
            cout << pos[i] << (i + 1 < (int)pos.size() ? ", " : "");
        }
    }
    cout << "\n";
}

void printFirstDiff(const string& nameA, const vector<int>& a,
                    const string& nameB, const vector<int>& b) {
    if (a == b) return;
    cout << "  [Расхождение] " << nameA << " (размер " << a.size() << ") vs "
         << nameB << " (размер " << b.size() << "): ";

    size_t minSize = (a.size() < b.size()) ? a.size() : b.size();
    for (size_t i = 0; i < minSize; i++) {
        if (a[i] != b[i]) {
            cout << "первое отличие на индексе " << i
                 << " (" << a[i] << " != " << b[i] << ")\n";
            return;
        }
    }
    cout << "один результат является префиксом другого.\n";
}

void runUserSubstringSearch(const string& text) {
    cout << "Введите подстроку для поиска:\n> ";
    string pattern;
    getline(cin, pattern);

    vector<int> resNaive = searchNaive(text, pattern);
    vector<int> resKMP = searchKMP(text, pattern);
    vector<int> resBM = searchBoyerMoore(text, pattern);

    cout << "\nНайденные позиции (индексы с 0):\n";
    printPositions("Наивный поиск", resNaive);
    printPositions("КМП          ", resKMP);
    printPositions("Бойер-Мур    ", resBM);

    if (resNaive == resKMP && resKMP == resBM) {
        cout << "Проверка: результаты всех трёх алгоритмов полностью совпадают!\n";
    }
}

void runSearchBenchmark() {
    cout << "\nСравнение скорости алгоритмов поиска (Этап 7)\n";

    int textSizes[3] = {1000, 100000, 500000};
    int patSizes[3] = {5, 20, 50};
    int runsPerSize[3] = {1000, 50, 5};

    cout << "Текст         "
         << "Образец     "
         << "Прогоны   "
         << "Наивный (мкс)   "
         << "КМП (мкс)       "
         << "Бойер-Мур (мкс)   "
         << "Совпадение\n";
    cout << string(96, '-') << "\n";

    for (int t = 0; t < 3; t++) {
        int n = textSizes[t];
        int m = patSizes[t];
        int runs = runsPerSize[t];

        string text = "";
        for (int i = 0; i < n; i++) {
            text += (char)('a' + (i % 10));
        }

        string pattern = "";
        for (int j = 0; j < m - 1; j++) {
            pattern += 'x';
        }
        pattern += 'z';

        for (int k = 0; k < m; k++) {
            text[100 + k] = pattern[k];
            text[n / 2 + k] = pattern[k];
            text[n - m - 10 + k] = pattern[k];
        }

        vector<int> r1, r2, r3;

        auto start1 = chrono::steady_clock::now();
        for (int r = 0; r < runs; r++) r1 = searchNaive(text, pattern);
        auto end1 = chrono::steady_clock::now();
        double timeNaive = chrono::duration<double, micro>(end1 - start1).count() / runs;

        auto start2 = chrono::steady_clock::now();
        for (int r = 0; r < runs; r++) r2 = searchKMP(text, pattern);
        auto end2 = chrono::steady_clock::now();
        double timeKMP = chrono::duration<double, micro>(end2 - start2).count() / runs;

        auto start3 = chrono::steady_clock::now();
        for (int r = 0; r < runs; r++) r3 = searchBoyerMoore(text, pattern);
        auto end3 = chrono::steady_clock::now();
        double timeBM = chrono::duration<double, micro>(end3 - start3).count() / runs;

        bool match = (r1 == r2 && r2 == r3);

        cout << left
             << setw(14) << n
             << setw(12) << m
             << setw(10) << runs
             << setw(16) << fixed << setprecision(2) << timeNaive
             << setw(16) << timeKMP
             << setw(18) << timeBM
             << (match ? "ДА" : "НЕТ") << "\n";

        if (!match) {
            printFirstDiff("Наивный", r1, "КМП", r2);
            printFirstDiff("Наивный", r1, "Бойер-Мур", r3);
        }
    }
}

// Меню

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    string rawText = "   hEllo   world123   test!!   a1b2c   level   aba   12345  . ";
    string editedText = editFullText(rawText);
    vector<string> words = extractWords(rawText);

    int choice = -1;

    while (choice != 0) {
        cout << "ТЕКУЩИЙ ТЕКСТ: " << rawText << "\n";
        cout << "МЕНЮ\n";
        cout << "1. Ввести текст (с клавиатуры или из файла)\n";
        cout << "2. Редактирование входного текста (пробелы, знаки, регистр)\n";
        cout << "3. Выполнить все задания на выборку слов (пункт 3.1 - 3.6)\n";
        cout << "4. Выполнить все задания на преобразование слов (пункт 4.1 - 4.7)\n";
        cout << "5. Поиск подстроки в тексте (Наивный, КМП, Бойер-Мур)\n";
        cout << "6. Сравнение скорости алгоритмов поиска (таблица замеров)\n";
        cout << "7. Индивидуальное задание (Вариант 7: проверка палиндрома)\n";
        cout << "0. Выход\n";
        cout << "Выберите пункт меню: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка ввода! Введите число.\n";
            continue;
        }
        cin.ignore(10000, '\n');

        switch (choice) {
            case 1: {
                cout << "1 - Ввод с клавиатуры\n2 - Ввод из файла\nВаш выбор: ";
                int mode;
                cin >> mode;
                cin.ignore(10000, '\n');

                if (mode == 1) {
                    rawText = inputFromKeyboard();
                } else if (mode == 2) {
                    cout << "Введите имя файла (например, input.txt): ";
                    string fname;
                    getline(cin, fname);
                    string loaded = inputFromFile(fname);
                    if (!loaded.empty()) {
                        rawText = loaded;
                    }
                }
                editedText = editFullText(rawText);
                words = extractWords(rawText);
                cout << "Считано слов: " << words.size() << "\n";
                break;
            }
            case 2: {
                cout << "\nРедактирование текста\n";
                string s1 = removeExtraSpaces(rawText);
                string s2 = removeExtraPunctuation(s1);
                string s3 = fixWordsCase(s2);
                cout << "1) Без лишних пробелов:   " << s1 << "\n";
                cout << "2) Без лишних знаков:     " << s2 << "\n";
                cout << "3) Исправленный регистр:  " << s3 << "\n";
                break;
            }
            case 3: {
                if (words.empty()) {
                    cout << "Список слов пуст! Сначала введите текст (пункт 1).\n";
                    break;
                }
                cout << "\nЗадания на выборку слов\n";
                cout << "3.1. В обратном порядке: ";
                printWords(task3_1_ReverseOrder(words));

                cout << "3.2. В алфавитном порядке: ";
                printWords(task3_2_AlphabeticalOrder(words));

                cout << "3.3. Без цифр: ";
                printWords(task3_3_WithoutDigits(words));

                cout << "3.4. С одинаковыми буквами: ";
                printWords(task3_4_HasDuplicateLetters(words));

                cout << "3.5. Первая буква повторяется: ";
                printWords(task3_5_FirstLetterRepeats(words));

                CharTypeGroups groups = task3_6_GroupByCharType(words);
                cout << "3.6. Группировка:\n";
                cout << "   Только буквы: ";
                printWords(groups.onlyLetters);
                cout << "   Только цифры: ";
                printWords(groups.onlyDigits);
                cout << "   Буквы и цифры: ";
                printWords(groups.mixed);
                break;
            }
            case 4: {
                if (words.empty()) {
                    cout << "Список слов пуст! Сначала введите текст (пункт 1).\n";
                    break;
                }
                cout << "\nЗадания на преобразование слов\n";
                cout << "4.1. Первая буква прописная: ";
                printWords(task4_1_CapitalizeFirstLetter(words));

                vector<int> lengths = task4_2_GetWordLengths(words);
                cout << "4.2. Длина каждого слова:\n";
                for (int i = 0; i < (int)words.size(); i++) {
                    cout << "   " << words[i] << " -> " << lengths[i] << " симв.\n";
                }

                cout << "Введите символы (буквы/цифры), которые нужно удалить в п. 4.3: ";
                string delChars;
                getline(cin, delChars);
                cout << "4.3. После удаления символов '" << delChars << "': ";
                printWords(task4_3_RemoveCustomChars(words, delChars));

                cout << "4.4. Цифры заменены на буквы (0 без изменений): ";
                printWords(task4_4_DigitsToLetters(words));

                cout << "4.5. Цифры перенесены в конец слов: ";
                printWords(task4_5_MoveDigitsToEnd(words));

                task4_6_PrintVertically(words);
                task4_7_PrintInColumns(words);
                break;
            }
            case 5: {
                runUserSubstringSearch(rawText);
                break;
            }
            case 6: {
                runSearchBenchmark();
                break;
            }
            case 7: {
                cout << "\nИндивидуальное задание: Проверка палиндрома\n";
                cout << "Введите строку (например: A man, a plan, a canal: Panama):\n> ";
                string testStr;
                getline(cin, testStr);

                if (isPalindromeIgnorePunct(testStr)) {
                    cout << "Результат: TRUE (это палиндром)\n";
                } else {
                    cout << "Результат: FALSE (это не палиндром)\n";
                }
                break;
            }
            case 0:
                cout << "Выход из программы.\n";
                break;
            default:
                cout << "Неверный пункт меню.\n";
                continue;
        }
    }

    return 0;
}