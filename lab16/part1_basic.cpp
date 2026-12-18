#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;

// Базовый абстрактный класс для студентов различных уровней подготовки (вариант 6, базовый уровень)
class Student {
protected:
    string name;
    int course;
    string group;

public:
    Student(const string& name, int course, const string& group)
        : name(name), course(course), group(group) {}

    virtual ~Student() = default;

    string getName() const { return name; }
    int getCourse() const { return course; }
    string getGroup() const { return group; }

    // Чисто виртуальные методы
    virtual string getDegreeLevel() const = 0;
    virtual void study() const = 0;
    virtual double getScholarship() const = 0;

    // Виртуальный метод вывода общей информации
    virtual void printInfo() const {
        cout << "[" << getDegreeLevel() << "] " << name
             << " | Курс: " << course
             << " | Группа: " << group
             << " | Стипендия: " << fixed << setprecision(0) << getScholarship() << " руб." << endl;
    }
};

// Студент бакалавриата
class UndergradStudent : public Student {
private:
    string specialization;
    double gpa;

public:
    UndergradStudent(const string& name, int course, const string& group,
                     const string& specialization, double gpa)
        : Student(name, course, group), specialization(specialization), gpa(gpa) {}

    string getDegreeLevel() const override { return "Бакалавр"; }

    void study() const override {
        cout << name << " осваивает базовые дисциплины профиля \"" << specialization << "\"." << endl;
    }

    double getScholarship() const override {
        return gpa >= 4.5 ? 4200.0 : 2800.0;
    }

    void printInfo() const override {
        Student::printInfo();
        cout << "  Профиль: " << specialization << ", средний балл: "
             << fixed << setprecision(2) << gpa << endl;
    }

    // Специфичный метод производного класса
    void attendClass() const {
        cout << name << " посещает лекцию в группе " << group << "." << endl;
    }
};

// Магистрант
class GradStudent : public Student {
private:
    string researchTopic;
    int publications;

public:
    GradStudent(const string& name, int course, const string& group,
                const string& researchTopic, int publications)
        : Student(name, course, group), researchTopic(researchTopic), publications(publications) {}

    string getDegreeLevel() const override { return "Магистрант"; }

    void study() const override {
        cout << name << " изучает спецкурсы по теме \"" << researchTopic << "\"." << endl;
    }

    double getScholarship() const override {
        return 5500.0 + publications * 1000.0;
    }

    void printInfo() const override {
        Student::printInfo();
        cout << "  Тема НИР: " << researchTopic << ", публикаций: " << publications << endl;
    }

    // Специфичный метод производного класса
    void doResearch() const {
        cout << name << " проводит исследование по теме \"" << researchTopic
             << "\" (статей: " << publications << ")." << endl;
    }
};

// Аспирант
class PhdStudent : public Student {
private:
    string dissertationTitle;
    string advisor;

public:
    PhdStudent(const string& name, int course, const string& group,
               const string& dissertationTitle, const string& advisor)
        : Student(name, course, group), dissertationTitle(dissertationTitle), advisor(advisor) {}

    string getDegreeLevel() const override { return "Аспирант"; }

    void study() const override {
        cout << name << " готовит диссертацию \"" << dissertationTitle
             << "\" (руководитель: " << advisor << ")." << endl;
    }

    double getScholarship() const override {
        return 12000.0;
    }

    void printInfo() const override {
        Student::printInfo();
        cout << "  Диссертация: " << dissertationTitle << ", науч. рук.: " << advisor << endl;
    }

    // Специфичный метод производного класса
    void defendThesis() const {
        cout << name << " защищает диссертацию \"" << dissertationTitle << "\"." << endl;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    vector<unique_ptr<Student>> students;
    students.push_back(make_unique<UndergradStudent>(
        "Гетогазов Мухаммад", 2, "ПИЖ-б-о-25-2(1)", "Программная инженерия", 4.75));
    students.push_back(make_unique<GradStudent>(
        "Петрова Марина", 1, "ПИЖ-м-о-26-1", "Алгоритмы поиска подстрок", 3));
    students.push_back(make_unique<PhdStudent>(
        "Соколов Денис", 3, "АСП-09.06.01", "Оптимизация распределенных графовых систем", "проф. Иванов А.С."));

    cout << "=== 1. Полиморфный вызов через базовый класс Student ===" << endl;
    for (const auto& s : students) {
        s->printInfo();
        s->study();
        cout << endl;
    }

    cout << "=== 2. Вызов специфичных методов через dynamic_cast ===" << endl;
    for (const auto& s : students) {
        if (const auto* ug = dynamic_cast<const UndergradStudent*>(s.get())) {
            ug->attendClass();
        } else if (const auto* grad = dynamic_cast<const GradStudent*>(s.get())) {
            grad->doResearch();
        } else if (const auto* phd = dynamic_cast<const PhdStudent*>(s.get())) {
            phd->defendThesis();
        }
    }

    return 0;
}
