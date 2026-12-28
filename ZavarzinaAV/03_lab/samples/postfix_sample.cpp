#include <windows.h>
#include <iostream>
#include <vector>
#include <clocale>
#include "postfix_form.h"

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8");
    setlocale(LC_NUMERIC, "C");

    try {
        string expression;
        cout << "Введите выражение: ";
        getline(cin, expression);

        ArithmeticExpression ae(expression);
        cout << "\nПостфиксная форма: " << ae.GetPostfix() << endl;

        vector<pair<char, double>> vars = ae.MakeVectorPair();
        const double result = ae.Compute(vars);
        cout << "\nРезультат: " << result << endl;
    }
    catch (const exception& error) {
        cerr << "\nОшибка: " << error.what() << endl;
        return 1;
    }

    return 0;
}
