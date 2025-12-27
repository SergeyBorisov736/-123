#include <iostream>
#include <string>
#include <cmath>
#include <iomanip>
#include <limits>

using namespace std;

// Прототипы функций
void showMenu();
void inputData();
void calculate(double income, int companies, double tax, double growth, int holidayYears, int totalYears);
void testProgram();
string checkEff(double eff);

int main() {
    int choice;
    
    while(true) {
        showMenu();
        
        if(!(cin >> choice)) {
            cout << "Ошибка, введите число от 1 до 3(1-3)\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        
        if(choice == 1) {
            inputData();
        }
        else if(choice == 2) {
            testProgram();
        }
        else if(choice == 3) {
            cout << "Выход из программы, До свидания!\n";
            break;
        }
        else {
            cout << "Ошибка, введите число от 1 до 3(1-3)\n";
        }
        
        cout << "\nНажмите Enter...";
        cin.ignore();
        cin.get();
    }
    
    return 0;
}

void showMenu() {
    system("cls");
    cout << "=== ГЛАВНОЕ МЕНЮ ===\n";
    cout << "1. Выполнение\n";
    cout << "2. Тестирование\n";
    cout << "3. Выход\n";
    cout << "====================\n";
    cout << "Выберите действие (1-3): ";
}

void inputData() {
    system("cls");
    cout << "=== ВВОД ДАННЫХ ===\n\n";
    
    double income;
    int companies;
    double tax;
    double growth;
    int holidayYears;
    int totalYears;
    
    // Ввод среднего дохода
    while(true) {
        cout << "Средний доход предприятия (руб., от 10000 до 1e9): ";
        if(!(cin >> income)) {
            cout << "Ошибка, введите число.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        if(income < 10000) {
            cout << "Введена неверная сумма, введите от 10000\n";
        }
        else if(income > 1000000000) {
            cout << "Введена неверная сумма, введите до 1е9\n";
        }
        else {
            break;
        }
    }
    
    // Ввод количества предприятий
    while(true) {
        cout << "Количество предприятий (от 1 до 100000): ";
        if(!(cin >> companies)) {
            cout << "Ошибка, введите число.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        if(companies < 1) {
            cout << "Введено неверное количество, введите от 1\n";
        }
        else if(companies > 100000) {
            cout << "Введено неверное количество, введите до 100000\n";
        }
        else {
            break;
        }
    }
    
    // Ввод налоговой нагрузки
    while(true) {
        cout << "Налоговая нагрузка (%, от 1 до 50): ";
        if(!(cin >> tax)) {
            cout << "Ошибка, введено неверное значение\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        if(tax < 1) {
            cout << "Введена неверная нагрузка, введите от 1%\n";
        }
        else if(tax > 50) {
            cout << "Введена неверная нагрузка, введите до 50%\n";
        }
        else {
            tax = tax / 100;
            break;
        }
    }
    
    // Ввод роста производства
    while(true) {
        cout << "Прогнозируемый рост производства (%, от 0 до 100): ";
        if(!(cin >> growth)) {
            cout << "Ошибка, введено неверное значение\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        if(growth < 0) {
            cout << "Введен неверный рост, введите от 0%\n";
        }
        else if(growth > 100) {
            cout << "Введен неверный рост, введите до 100%\n";
        }
        else {
            break;
        }
    }
    
    // Ввод срока налоговых каникул
    while(true) {
        cout << "Срок налоговых каникул (лет, от 1 до 10): ";
        if(!(cin >> holidayYears)) {
            cout << "Ошибка, введено неверное значение\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        if(holidayYears < 1) {
            cout << "Введен неверный срок, введите от 1 года\n";
        }
        else if(holidayYears > 10) {
            cout << "Введен неверный срок, введите до 10 лет\n";
        }
        else {
            break;
        }
    }
    
    // Ввод периода оценки
    while(true) {
        cout << "Период оценки долгосрочного эффекта (лет, от " << holidayYears+1 << " до 20): ";
        if(!(cin >> totalYears)) {
            cout << "Ошибка, введено неверное значение\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        if(totalYears <= holidayYears) {
            cout << "Введен неверный период, должен быть больше " << holidayYears << " лет\n";
        }
        else if(totalYears > 20) {
            cout << "Введен неверный период, введите до 20 лет\n";
        }
        else {
            break;
        }
    }
    
    calculate(income, companies, tax, growth, holidayYears, totalYears);
}

void calculate(double income, int companies, double tax, double growth, int holidayYears, int totalYears) {
    system("cls");
    
    double losses = income * companies * tax * holidayYears;
    double extra = (income * (growth / 100)) * companies;
    double effect = 0;
    double payback = 0;
    double efficiency = 0;
    
    if(totalYears > holidayYears) {
        effect = (extra * tax) * (totalYears - holidayYears);
    }
    
    if(extra * tax > 0) {
        payback = losses / (extra * tax);
    }
    
    if(losses > 0) {
        efficiency = effect / losses;
    }
    
    cout << fixed << setprecision(2);
    cout << "=== РЕЗУЛЬТАТЫ ===\n\n";
    cout << "1. Потери бюджета: " << losses << " руб\n\n";
    cout << "2. Долгосрочный эффект: " << effect << " руб\n\n";
    cout << "3. Срок окупаемости: " << payback << " лет\n\n";
    cout << "4. Эффективность: " << efficiency;
    cout << " (" << checkEff(efficiency) << ")\n\n";
}

string checkEff(double eff) {
    if(eff < 1.0) return "низкая";
    else if(eff < 2.0) return "средняя";
    else return "высокая";
}

void testProgram() {
    system("cls");
    cout << "=== ТЕСТИРОВАНИЕ ===\n\n";
    
    cout << "ТЕСТ 1: Пример из задания\n";
    calculate(500000, 2, 0.06, 10, 5, 15);
    
    cout << "\nТЕСТ 2: Минимальные значения\n";
    calculate(10000, 1, 0.01, 0, 1, 2);
    
    cout << "\nТЕСТ 3: Максимальные значения\n";
    calculate(1000000000, 100000, 0.50, 100, 10, 20);
    
    cout << "\nТЕСТ 4: Низкая эффективность\n";
    calculate(100000, 5, 0.08, 2, 3, 10);
    
    cout << "\nТЕСТ 5: Высокая эффективность\n";
    calculate(2000000, 100, 0.08, 25, 2, 15);
    
    cout << "\n=== ТЕСТЫ ЗАВЕРШЕНЫ ===\n";
}
