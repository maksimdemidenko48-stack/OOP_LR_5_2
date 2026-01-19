#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

// Клас Tax — рахує ЄСВ, ПДФО і чисту зарплату
class Tax {
private:
    double salary; // нарахована зарплата

public:
    Tax(double s = 0) : salary(s) {}

    void setSalary(double s) { salary = s; }

    // Єдиний соціальний внесок — 6.1%
    double calcESV() const {
        return salary * 0.061;
    }

    // ПДФО — 15% від (ЗП - ЄСВ)
    double calcPDFO() const {
        double taxable = salary - calcESV();
        return taxable * 0.15;
    }

    // Загальна сума утримань
    double totalTaxes() const {
        return calcESV() + calcPDFO();
    }

    // Чиста зарплата (до видачі)
    double netSalary() const {
        return salary - totalTaxes();
    }
};

// Базовий клас Teacher — інформація про викладача
class Teacher {
protected:
    string lastName, firstName, middleName;
    int department;
    int yearStart;
    double okład;
    double vacationPay;
    double materialAid;
    double bonus;
public:
    Teacher() :
        department(0), yearStart(2000), okład(0),
        vacationPay(0), materialAid(0), bonus(0) {
    }

    // Стаж
    int getExperience(int currentYear = 2025) const {
        return currentYear - yearStart;
    }

    // Доплата за вислугу років
    double seniorityBonus() const {
        int st = getExperience();
        if (st > 20) return okład * 0.30;
        if (st > 10) return okład * 0.20;
        if (st > 3)  return okład * 0.10;
        return 0;
    }

    // Загальна нарахована зарплата (до податків)
    virtual double calcAccruedSalary() const {
        return okład + seniorityBonus() + vacationPay + materialAid + bonus;
    }

    // Чиста зарплата (інкапсуємо Tax)
    virtual double calcNetSalary() const {
        Tax tax(calcAccruedSalary());
        return tax.netSalary();
    }

    // Віртуальні методи читання/запису у файл
    virtual void writeToFile(ofstream& fout) const {
        fout << lastName << " "
            << firstName << " "
            << middleName << " "
            << department << " "
            << yearStart << " "
            << okład << " "
            << vacationPay << " "
            << materialAid << " "
            << bonus << endl;
    }

    virtual void readFromFile(ifstream& fin) {
        fin >> lastName >> firstName >> middleName
            >> department >> yearStart
            >> okład >> vacationPay >> materialAid >> bonus;
    }

    // Ввід з клавіатури
    virtual void input() {
        cout << "Прізвище: ";
        cin >> lastName;
        cout << "Ім'я: ";
        cin >> firstName;
        cout << "По батькові: ";
        cin >> middleName;
        cout << "Номер підрозділу: ";
        cin >> department;
        cout << "Рік прийняття: ";
        cin >> yearStart;
        cout << "Оклад: ";
        cin >> okład;
        cout << "Оплата відпустки: ";
        cin >> vacationPay;
        cout << "Матеріальна допомога: ";
        cin >> materialAid;
        cout << "Надбавка: ";
        cin >> bonus;
    }

    // Вивід
    virtual void print() const {
        cout << "Викладач: " << lastName << " " << firstName
            << " " << middleName << endl;
        cout << "Підрозділ: " << department << endl;
        cout << "Рік прийняття: " << yearStart << endl;
        cout << "Стаж: " << getExperience() << " років" << endl;
        cout << "Оклад: " << okład << endl;
        cout << "Доплата за вислугу: " << seniorityBonus() << endl;
        cout << "Нарахована зарплата: " << calcAccruedSalary() << endl;
        cout << "Зарплата до видачі: " << calcNetSalary() << endl;
    }
};

// Похідний клас AssistProfessor — додає доплати
class AssistProfessor : public Teacher {
public:
    // Доплата за науковий ступінь — 15%
    double degreeBonus() const {
        return okład * 0.15;
    }

    // Доплата за звання доцента — 25%
    double titleBonus() const {
        return okład * 0.25;
    }

    // Нарахована зарплата з урахуванням доплат
    double calcAccruedSalary() const override {
        return Teacher::calcAccruedSalary() + degreeBonus() + titleBonus();
    }

    void print() const override {
        cout << "Доцент:\n";
        Teacher::print();
        cout << "Доплата за науковий ступінь: " << degreeBonus() << endl;
        cout << "Доплата за звання доцента: " << titleBonus() << endl;
        cout << "Підсумкова ЗП до видачі: " << calcNetSalary() << endl;
    }
};

int main() {

	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

    AssistProfessor prof;

    cout << "=== Введення даних доцента ===\n";
    prof.input();

    cout << "\n=== Інформація про доцента ===\n";
    prof.print();

    // Запис у файл
    ofstream fout("teacher.txt");
    prof.writeToFile(fout);
    fout.close();

    // Зчитування назад
    AssistProfessor prof2;
    ifstream fin("teacher.txt");
    prof2.readFromFile(fin);
    fin.close();

    cout << "\n=== Дані, прочитані з файлу ===\n";
    prof2.print();

    return 0;
}