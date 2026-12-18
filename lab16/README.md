# Лабораторная работа №16: Проектирование иерархии классов. Наследование и полиморфизм

Дисциплина: Алгоритмы и структуры данных (семестр 3)  
Студент: Гетогазов Мухаммад Умарович  
Группа: ПИЖ-б-о-25-2(1)  
Вариант: 6 (Средний уровень)  
Язык и компилятор: C++17, MinGW `g++`  

---

## Содержание
1. [Цель работы](#цель-работы)
2. [Теоретическая часть](#теоретическая-часть)
3. [Постановка задачи](#постановка-задачи)
4. [Диаграммы классов UML](#диаграммы-классов-uml)
5. [Структура папки и сборка](#структура-папки-и-сборка)
6. [Листинги программ](#листинги-программ)
7. [Результаты работы](#результаты-работы)
8. [Ответы на контрольные вопросы](#ответы-на-контрольные-вопросы)
9. [Выводы](#выводы)

---

## Цель работы

Изучить принципы объектно-ориентированного проектирования в C++: открытое наследование (`is-a`), абстрактные базовые классы и чисто виртуальные методы, динамический полиморфизм и виртуальные деструкторы, безопасное приведение типов `dynamic_cast`; применить статические счетчики объектов, конструкторы копирования, паттерн "Прототип" (`clone()`) и паттерн "Фабрика" (`CharacterFactory`), а также оформить UML-диаграммы классов.

---

## Теоретическая часть

**Наследование** позволяет строить производные классы на основе базового, переиспользуя его данные и интерфейс. Отношение "является" (`is-a`) выражается только через открытое (`public`) наследование.

| Тип наследования | `public` в базе | `protected` в базе | `private` в базе |
| :--- | :--- | :--- | :--- |
| `public` | `public` | `protected` | Недоступен |
| `protected` | `protected` | `protected` | Недоступен |
| `private` | `private` | `private` | Недоступен |

**Виртуальные методы и абстрактные классы:**
- При вызове `virtual`-метода через указатель или ссылку на базовый класс выбор реализации выполняется на этапе выполнения через таблицу виртуальных функций (`vtable`) - это называется **поздним связыванием**.
- Чисто виртуальный метод (`= 0`) не имеет реализации по умолчанию в базе и делает класс **абстрактным**: создавать его экземпляры напрямую нельзя.
- **Виртуальный деструктор** (`virtual ~Base()`) обязателен в любой полиморфной иерархии. При удалении объекта через `Base*` или `std::unique_ptr<Base>` без виртуального деструктора деструктор производного класса не вызывается, что приводит к утечкам ресурсов и ошибкам в статических счетчиках.

**Паттерны проектирования и UML:**
- В UML наследование рисуется сплошной линией с пустым треугольником у базового класса, композиция - закрашенным ромбом, агрегация - пустым ромбом, зависимость - пунктирной стрелкой.
- **Прототип (Prototype):** виртуальный метод `clone()` создает независимую копию объекта с сохранением его реального динамического типа.
- **Фабрика (Factory):** выделяет создание нужного производного класса по строковому идентификатору в отдельный метод.
- **Стратегия (Strategy):** инкапсулирует семейство взаимозаменяемых алгоритмов за общим интерфейсом.

---

## Постановка задачи

Вариант 6:

1. **Базовый уровень (`part1_basic.cpp`, тема "Студенты"):** реализовать абстрактный базовый класс `Student` (поля `name`, `course`, `group`, виртуальный деструктор, чисто виртуальные методы `getDegreeLevel()`, `study()`, `getScholarship()`) и три производных класса: `UndergradStudent` (`attendClass()`), `GradStudent` (`doResearch()`) и `PhdStudent` (`defendThesis()`). Продемонстрировать полиморфный вызов через `vector<unique_ptr<Student>>` и вызов специфичных методов через `dynamic_cast`.
2. **Средний уровень (`part2_medium.cpp`, тема "Игровые персонажи"):** реализовать иерархию из абстрактного класса `Character` и производных классов `Warrior`, `Mage`,  с расчетом урона `calculateDamage()`, методом атаки `attack(Character&)` и специфичными приемами (`slash()`, `castSpell()`, `shoot()`). Добавить статические счетчики общего числа персонажей (`Character::totalCount`) и каждого класса в отдельности (`warriorCount`, `mageCount`, `archerCount`), конструкторы копирования, виртуальные деструкторы, метод `clone()` и фабрику `CharacterFactory`. Проверить независимость клонов, обработку неизвестного типа в фабрике и возврат всех счетчиков к нулю при выходе из области видимости.

---

## Диаграммы классов UML

### Базовый уровень: иерархия `Student`

```mermaid
classDiagram
    class Student {
        <<abstract>>
        #string name
        #int course
        #string group
        +Student(name, course, group)
        +virtual ~Student()
        +virtual string getDegreeLevel()*
        +virtual void study()*
        +virtual double getScholarship()*
        +virtual void printInfo()
    }

    class UndergradStudent {
        -string specialization
        -double gpa
        +getDegreeLevel()
        +study()
        +getScholarship()
        +printInfo()
        +attendClass()
    }

    class GradStudent {
        -string researchTopic
        -int publications
        +getDegreeLevel()
        +study()
        +getScholarship()
        +printInfo()
        +doResearch()
    }

    class PhdStudent {
        -string dissertationTitle
        -string advisor
        +getDegreeLevel()
        +study()
        +getScholarship()
        +printInfo()
        +defendThesis()
    }

    Student <|-- UndergradStudent
    Student <|-- GradStudent
    Student <|-- PhdStudent
```

### Средний уровень: иерархия `Character` и `CharacterFactory`

```mermaid
classDiagram
    class Character {
        <<abstract>>
        #string name
        #int health
        #int maxHealth
        #int level
        #int basePower
        -static int totalCount
        +Character(name, maxHealth, level, basePower)
        +Character(other)
        +virtual ~Character()
        +static int getTotalCount()
        +virtual string getClassName()*
        +virtual int calculateDamage()*
        +virtual unique_ptr~Character~ clone()*
        +virtual void takeDamage(rawDamage)
        +virtual void attack(target)
        +virtual void printInfo()
    }

    class Warrior {
        -int armor
        -int strength
        -static int warriorCount
        +Warrior(name, level, armor, strength)
        +Warrior(other)
        +~Warrior()
        +static int getWarriorCount()
        +getClassName()
        +calculateDamage()
        +takeDamage(rawDamage)
        +clone()
        +slash(target)
    }

    class Mage {
        -int mana
        -int spellPower
        -static int mageCount
        +Mage(name, level, mana, spellPower)
        +Mage(other)
        +~Mage()
        +static int getMageCount()
        +getClassName()
        +calculateDamage()
        +attack(target)
        +clone()
        +castSpell(target)
    }

    class Archer {
        -int agility
        -int arrows
        -static int archerCount
        +Archer(name, level, agility, arrows)
        +Archer(other)
        +~Archer()
        +static int getArcherCount()
        +getClassName()
        +calculateDamage()
        +attack(target)
        +clone()
        +shoot(target)
    }

    class CharacterFactory {
        +static create(type, name, level) unique_ptr~Character~
    }

    Character <|-- Warrior
    Character <|-- Mage
    Character <|-- Archer
    CharacterFactory ..> Warrior : creates
    CharacterFactory ..> Mage : creates
    CharacterFactory ..> Archer : creates
```

---

## Структура папки и сборка

```text
lab16/
├── part1_basic.cpp   # Базовый уровень (вариант 6: Студенты)
├── part2_medium.cpp  # Средний уровень (вариант 6: Игровые персонажи, clone, Factory)
└── README.md         # Отчет по лабораторной работе
```

Команды сборки и запуска в PowerShell (MinGW `g++`):

```powershell
g++ -Wall -Wextra -Werror -std=c++17 part1_basic.cpp -o part1_basic.exe
.\part1_basic.exe

g++ -Wall -Wextra -Werror -std=c++17 part2_medium.cpp -o part2_medium.exe
.\part2_medium.exe
```

Обе программы собираются без предупреждений с флагом `-Werror`.

---

## Листинги программ

### Базовый уровень (`part1_basic.cpp`)

```cpp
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
```

### Средний уровень (`part2_medium.cpp`)

```cpp
#include <algorithm>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;

// Базовый абстрактный класс игрового персонажа (вариант 6, средний уровень)
class Character {
protected:
    string name;
    int health;
    int maxHealth;
    int level;
    int basePower;
    static int totalCount;

public:
    Character(const string& name, int maxHealth, int level, int basePower)
        : name(name), health(maxHealth), maxHealth(maxHealth), level(level), basePower(basePower) {
        ++totalCount;
    }

    Character(const Character& other)
        : name(other.name), health(other.health), maxHealth(other.maxHealth),
          level(other.level), basePower(other.basePower) {
        ++totalCount;
    }

    virtual ~Character() {
        --totalCount;
    }

    static int getTotalCount() { return totalCount; }

    string getName() const { return name; }
    void setName(const string& newName) { name = newName; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    int getLevel() const { return level; }
    bool isAlive() const { return health > 0; }

    virtual string getClassName() const = 0;
    virtual int calculateDamage() const = 0;
    virtual unique_ptr<Character> clone() const = 0; // паттерн Прототип

    virtual void takeDamage(int rawDamage) {
        int actual = max(1, rawDamage);
        health = max(0, health - actual);
        cout << "  " << name << " получает " << actual << " урона (HP: "
             << health << "/" << maxHealth << ")." << endl;
    }

    virtual void attack(Character& target) {
        int dmg = calculateDamage();
        cout << "[" << getClassName() << "] " << name << " атакует " << target.getName()
             << " (расчетный урон: " << dmg << "):" << endl;
        target.takeDamage(dmg);
    }

    virtual void printInfo() const {
        cout << "[" << getClassName() << "] " << name
             << " | Ур. " << level
             << " | HP: " << health << "/" << maxHealth
             << " | Расчетный урон: " << calculateDamage() << endl;
    }
};

int Character::totalCount = 0;

// Класс Воин
class Warrior : public Character {
private:
    int armor;
    int strength;
    static int warriorCount;

public:
    Warrior(const string& name, int level, int armor, int strength)
        : Character(name, 140 + level * 15, level, 12), armor(armor), strength(strength) {
        ++warriorCount;
    }

    Warrior(const Warrior& other)
        : Character(other), armor(other.armor), strength(other.strength) {
        ++warriorCount;
    }

    ~Warrior() override {
        --warriorCount;
    }

    static int getWarriorCount() { return warriorCount; }

    string getClassName() const override { return "Воин"; }

    int calculateDamage() const override {
        return basePower + strength * 2 + level * 3;
    }

    void takeDamage(int rawDamage) override {
        int blocked = armor / 2;
        int actual = max(1, rawDamage - blocked);
        health = max(0, health - actual);
        cout << "  " << name << " (броня снизила " << blocked << ") получает "
             << actual << " урона (HP: " << health << "/" << maxHealth << ")." << endl;
    }

    unique_ptr<Character> clone() const override {
        return make_unique<Warrior>(*this);
    }

    void printInfo() const override {
        Character::printInfo();
        cout << "  Броня: " << armor << ", сила: " << strength << endl;
    }

    // Специфичная способность воина
    void slash(Character& target) {
        int dmg = calculateDamage() + strength;
        cout << "[Воин] " << name << " применяет рубящий удар по " << target.getName()
             << " (урон: " << dmg << "):" << endl;
        target.takeDamage(dmg);
    }
};

int Warrior::warriorCount = 0;

// Класс Маг
class Mage : public Character {
private:
    int mana;
    int spellPower;
    static int mageCount;

public:
    Mage(const string& name, int level, int mana, int spellPower)
        : Character(name, 90 + level * 8, level, 8), mana(mana), spellPower(spellPower) {
        ++mageCount;
    }

    Mage(const Mage& other)
        : Character(other), mana(other.mana), spellPower(other.spellPower) {
        ++mageCount;
    }

    ~Mage() override {
        --mageCount;
    }

    static int getMageCount() { return mageCount; }

    string getClassName() const override { return "Маг"; }

    int calculateDamage() const override {
        return basePower + spellPower * 3 + level * 2;
    }

    void attack(Character& target) override {
        if (mana >= 15) {
            mana -= 15;
            int dmg = calculateDamage();
            cout << "[Маг] " << name << " читает заклинание против " << target.getName()
                 << " (мана: " << mana << ", урон: " << dmg << "):" << endl;
            target.takeDamage(dmg);
        } else {
            cout << "[Маг] " << name << " (мало маны) бьет посохом по " << target.getName()
                 << " (урон: " << basePower << "):" << endl;
            target.takeDamage(basePower);
        }
    }

    unique_ptr<Character> clone() const override {
        return make_unique<Mage>(*this);
    }

    void printInfo() const override {
        Character::printInfo();
        cout << "  Мана: " << mana << ", сила магии: " << spellPower << endl;
    }

    // Специфичная способность мага
    void castSpell(Character& target) {
        int cost = 25;
        int dmg = calculateDamage() + spellPower * 2;
        if (mana >= cost) {
            mana -= cost;
        } else {
            dmg = basePower;
        }
        cout << "[Маг] " << name << " применяет огненный шар по " << target.getName()
             << " (мана: " << mana << ", урон: " << dmg << "):" << endl;
        target.takeDamage(dmg);
    }
};

int Mage::mageCount = 0;

// Класс Лучник
class Archer : public Character {
private:
    int agility;
    int arrows;
    static int archerCount;

public:
    Archer(const string& name, int level, int agility, int arrows)
        : Character(name, 110 + level * 10, level, 10), agility(agility), arrows(arrows) {
        ++archerCount;
    }

    Archer(const Archer& other)
        : Character(other), agility(other.agility), arrows(other.arrows) {
        ++archerCount;
    }

    ~Archer() override {
        --archerCount;
    }

    static int getArcherCount() { return archerCount; }

    string getClassName() const override { return "Лучник"; }

    int calculateDamage() const override {
        return basePower + agility * 2 + (level * 5) / 2;
    }

    void attack(Character& target) override {
        if (arrows > 0) {
            --arrows;
            int dmg = calculateDamage();
            cout << "[Лучник] " << name << " пускает стрелу в " << target.getName()
                 << " (стрел: " << arrows << ", урон: " << dmg << "):" << endl;
            target.takeDamage(dmg);
        } else {
            cout << "[Лучник] " << name << " (нет стрел) бьет кинжалом " << target.getName()
                 << " (урон: " << basePower << "):" << endl;
            target.takeDamage(basePower);
        }
    }

    unique_ptr<Character> clone() const override {
        return make_unique<Archer>(*this);
    }

    void printInfo() const override {
        Character::printInfo();
        cout << "  Ловкость: " << agility << ", стрел: " << arrows << endl;
    }

    // Специфичная способность лучника
    void shoot(Character& target) {
        if (arrows > 0) --arrows;
        int dmg = calculateDamage() + agility;
        cout << "[Лучник] " << name << " делает прицельный выстрел в " << target.getName()
             << " (стрел: " << arrows << ", урон: " << dmg << "):" << endl;
        target.takeDamage(dmg);
    }
};

int Archer::archerCount = 0;

// Фабрика игровых персонажей (паттерн Фабрика)
class CharacterFactory {
public:
    static unique_ptr<Character> create(const string& type, const string& name, int level) {
        if (type == "warrior") {
            return make_unique<Warrior>(name, level, 12 + level * 2, 10 + level * 2);
        }
        if (type == "mage") {
            return make_unique<Mage>(name, level, 80 + level * 10, 11 + level * 2);
        }
        if (type == "archer") {
            return make_unique<Archer>(name, level, 11 + level * 2, 20);
        }
        throw invalid_argument("Неизвестный тип персонажа: " + type);
    }
};

void printCounts(const string& stage) {
    cout << stage << " -> Всего: " << Character::getTotalCount()
         << " (воинов: " << Warrior::getWarriorCount()
         << ", магов: " << Mage::getMageCount()
         << ", лучников: " << Archer::getArcherCount() << ")" << endl;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    printCounts("До создания персонажей");

    {
        vector<unique_ptr<Character>> party;

        cout << "\n=== 1. Создание персонажей через CharacterFactory ===" << endl;
        party.push_back(CharacterFactory::create("warrior", "Торвальд", 5));
        party.push_back(CharacterFactory::create("mage", "Элиара", 5));
        party.push_back(CharacterFactory::create("archer", "Лиандр", 4));
        printCounts("После создания через фабрику");

        cout << "\n=== 2. Клонирование через виртуальный метод clone() ===" << endl;
        auto warriorClone = party[0]->clone();
        warriorClone->setName("Торвальд-тень");
        party.push_back(move(warriorClone));

        auto mageClone = party[1]->clone();
        mageClone->setName("Элиара-иллюзия");
        party.push_back(move(mageClone));

        printCounts("После клонирования 2 персонажей");

        cout << "\n=== 3. Состав отряда ===" << endl;
        for (const auto& ch : party) {
            ch->printInfo();
        }

        cout << "\n=== 4. Полиморфные атаки attack(Character&) ===" << endl;
        party[0]->attack(*party[4]); // Воин атакует клона Мага
        party[1]->attack(*party[0]); // Маг атакует Воина (броня снижает урон)
        party[2]->attack(*party[3]); // Лучник атакует клона Воина

        cout << "\n=== 5. Специфичные приемы через dynamic_cast ===" << endl;
        for (size_t i = 0; i < 3; ++i) {
            if (auto* w = dynamic_cast<Warrior*>(party[i].get())) {
                w->slash(*party[4]);
            } else if (auto* m = dynamic_cast<Mage*>(party[i].get())) {
                m->castSpell(*party[3]);
            } else if (auto* a = dynamic_cast<Archer*>(party[i].get())) {
                a->shoot(*party[4]);
            }
        }

        cout << "\n=== 6. Проверка обработки неизвестного типа в фабрике ===" << endl;
        try {
            CharacterFactory::create("paladin", "Артур", 10);
        } catch (const invalid_argument& e) {
            cout << "Исключение фабрики: " << e.what() << endl;
        }
    } // выход из области видимости: unique_ptr вызывают виртуальные деструкторы

    cout << endl;
    printCounts("После выхода из области видимости");

    return 0;
}
```

---

## Результаты работы

### Вывод `part1_basic.exe`

```text
=== 1. Полиморфный вызов через базовый класс Student ===
[Бакалавр] Гетогазов Мухаммад | Курс: 2 | Группа: ПИЖ-б-о-25-2(1) | Стипендия: 4200 руб.
  Профиль: Программная инженерия, средний балл: 4.75
Гетогазов Мухаммад осваивает базовые дисциплины профиля "Программная инженерия".

[Магистрант] Петрова Марина | Курс: 1 | Группа: ПИЖ-м-о-26-1 | Стипендия: 8500 руб.
  Тема НИР: Алгоритмы поиска подстрок, публикаций: 3
Петрова Марина изучает спецкурсы по теме "Алгоритмы поиска подстрок".

[Аспирант] Соколов Денис | Курс: 3 | Группа: АСП-09.06.01 | Стипендия: 12000 руб.
  Диссертация: Оптимизация распределенных графовых систем, науч. рук.: проф. Иванов А.С.
Соколов Денис готовит диссертацию "Оптимизация распределенных графовых систем" (руководитель: проф. Иванов А.С.).

=== 2. Вызов специфичных методов через dynamic_cast ===
Гетогазов Мухаммад посещает лекцию в группе ПИЖ-б-о-25-2(1).
Петрова Марина проводит исследование по теме "Алгоритмы поиска подстрок" (статей: 3).
Соколов Денис защищает диссертацию "Оптимизация распределенных графовых систем".
```

Контейнер `vector<unique_ptr<Student>>` полиморфно вызвал `printInfo()` и `study()` для каждого типа студента, а `dynamic_cast` позволил безопасно обратиться к методам `attendClass()`, `doResearch()` и `defendThesis()`.

### Вывод `part2_medium.exe`

```text
До создания персонажей -> Всего: 0 (воинов: 0, магов: 0, лучников: 0)

=== 1. Создание персонажей через CharacterFactory ===
После создания через фабрику -> Всего: 3 (воинов: 1, магов: 1, лучников: 1)

=== 2. Клонирование через виртуальный метод clone() ===
После клонирования 2 персонажей -> Всего: 5 (воинов: 2, магов: 2, лучников: 1)

=== 3. Состав отряда ===
[Воин] Торвальд | Ур. 5 | HP: 215/215 | Расчетный урон: 67
  Броня: 22, сила: 20
[Маг] Элиара | Ур. 5 | HP: 130/130 | Расчетный урон: 81
  Мана: 130, сила магии: 21
[Лучник] Лиандр | Ур. 4 | HP: 150/150 | Расчетный урон: 58
  Ловкость: 19, стрел: 20
[Воин] Торвальд-тень | Ур. 5 | HP: 215/215 | Расчетный урон: 67
  Броня: 22, сила: 20
[Маг] Элиара-иллюзия | Ур. 5 | HP: 130/130 | Расчетный урон: 81
  Мана: 130, сила магии: 21

=== 4. Полиморфные атаки attack(Character&) ===
[Воин] Торвальд атакует Элиара-иллюзия (расчетный урон: 67):
  Элиара-иллюзия получает 67 урона (HP: 63/130).
[Маг] Элиара читает заклинание против Торвальд (мана: 115, урон: 81):
  Торвальд (броня снизила 11) получает 70 урона (HP: 145/215).
[Лучник] Лиандр пускает стрелу в Торвальд-тень (стрел: 19, урон: 58):
  Торвальд-тень (броня снизила 11) получает 47 урона (HP: 168/215).

=== 5. Специфичные приемы через dynamic_cast ===
[Воин] Торвальд применяет рубящий удар по Элиара-иллюзия (урон: 87):
  Элиара-иллюзия получает 87 урона (HP: 0/130).
[Маг] Элиара применяет огненный шар по Торвальд-тень (мана: 90, урон: 123):
  Торвальд-тень (броня снизила 11) получает 112 урона (HP: 56/215).
[Лучник] Лиандр делает прицельный выстрел в Элиара-иллюзия (стрел: 18, урон: 77):
  Элиара-иллюзия получает 77 урона (HP: 0/130).

=== 6. Проверка обработки неизвестного типа в фабрике ===
Исключение фабрики: Неизвестный тип персонажа: paladin

После выхода из области видимости -> Всего: 0 (воинов: 0, магов: 0, лучников: 0)
```

Статические счетчики корректно отслеживают все этапы жизни объектов: `0` до запуска блока, `3` (`1, 1, 1`) после создания через `CharacterFactory`, `5` (`2, 2, 1`) после клонирования Воина и Мага, и снова `0` (`0, 0, 0`) после выхода из области видимости. При атаке клона или изменении его имени оригинал не затрагивается, а броня Воина снижает входящий урон в `Warrior::takeDamage()`.

---

## Ответы на контрольные вопросы

### 1. Что такое наследование? Какие виды наследования есть в C++?
Наследование - механизм ООП, позволяющий создать новый (производный) класс на основе существующего (базового), унаследовав его поля и методы и дополнив или переопределив поведение. В C++ существуют три вида наследования: `public`, `protected` и `private` (различаются тем, до какого уровня ограничивается доступ к унаследованным `public` и `protected` членам базового класса).

### 2. Что такое открытое (public) наследование? Какое отношение оно реализует?
При `public`-наследовании все `public` члены базового класса остаются `public` в наследнике, а `protected` остаются `protected`. Оно моделирует отношение "является" (`is-a`): объект `Warrior` является `Character` и может использоваться везде, где ожидается базовый тип.

### 3. Что такое виртуальный метод? Для чего он нужен?
Виртуальный метод (`virtual`) в базовом классе может быть переопределен в наследниках так, чтобы при вызове через указатель или ссылку на базовый класс сработала реализация фактического динамического типа объекта (например, `ch->attack(*target)` вызывает `Mage::attack` для мага и `Archer::attack` для лучника).

### 4. Что такое чисто виртуальный метод и абстрактный класс?
Чисто виртуальный метод объявляется со спецификатором `= 0` (например, `virtual int calculateDamage() const = 0;`) и задает обязательный контракт без реализации в базе. Класс с хотя бы одним чисто виртуальным методом называется абстрактным: создавать объекты `Character` или `Student` напрямую запрещено, а производные классы обязаны переопределить все чисто виртуальные методы.

### 5. Почему деструктор базового класса должен быть виртуальным?
При удалении объекта производного класса через `Base*` или `unique_ptr<Character>` без виртуального деструктора вызывается только деструктор базового класса (неопределенное поведение по стандарту C++). В результате ресурсы наследника не освобождаются, а счетчики вроде `Warrior::warriorCount` никогда не уменьшаются.

### 6. Что такое позднее связывание (динамический полиморфизм)?
Позднее связывание - определение адреса вызываемого метода не во время компиляции, а во время выполнения программы по скрытому указателю `vptr` на таблицу виртуальных функций (`vtable`) конкретного объекта.

### 7. Как переопределить метод в производном классе? Что такое override?
В производном классе объявляется метод с точно совпадающей сигнатурой (имя, типы параметров, квалификатор `const`) и желательно со словом `override`. Модификатор `override` заставляет компилятор проверить наличие такого виртуального метода в базовом классе и выдает ошибку компиляции при случайной опечатке.

### 8. Что такое RTTI? Как работает dynamic_cast?
RTTI (Run-Time Type Information) - механизм хранения сведений о реальном типе полиморфного объекта на этапе выполнения. Оператор `dynamic_cast<Warrior*>(ptr)` проверяет, является ли объект по указателю `ptr` экземпляром `Warrior`: при успехе возвращает приведенный указатель, иначе `nullptr` (для ссылок при несоответствии типа бросает `std::bad_cast`).

### 9. Как вызвать метод базового класса из производного?
Через оператор разрешения области видимости с именем базового класса: `Character::printInfo();` или `Student::printInfo();`. Это избавляет от дублирования кода при выводе общих полей.

### 10. Что такое диаграмма классов UML? Какие основные элементы?
Диаграмма классов UML описывает статическую структуру программы: классы, их поля, методы и связи между ними. Основные элементы - блок класса (имя, атрибуты и операции с префиксами видимости `+` public, `#` protected, `-` private) и линии отношений (наследование с пустым треугольником, композиция с закрашенным ромбом, агрегация с пустым ромбом, зависимость пунктиром).

### 11. Что такое паттерн «Стратегия»? Где он применяется?
Паттерн "Стратегия" выносит семейство алгоритмов в отдельные классы за единым интерфейсом, позволяя переключать алгоритм в контексте во время выполнения без переписывания самого контекста. Применяется для сменных алгоритмов сортировки, шифрования, сжатия данных, расчета скидок или маршрутов.

### 12. Что такое виртуальный деструктор? Почему он важен?
Виртуальный деструктор - деструктор, объявленный в базовом классе с ключевым словом `virtual`. При разрушении объекта через указатель на базу он гарантирует вызов деструкторов в правильном порядке от самого производного класса к базовому, предотвращая утечки памяти и рассинхронизацию состояния программы.

---

## Выводы

Реализованы две полиморфные иерархии классов по варианту 6: учебная модель "Студенты" (`Student`, `UndergradStudent`, `GradStudent`, `PhdStudent`) для базового уровня и боевая модель "Игровые персонажи" (`Character`, `Warrior`, `Mage`, `Archer`) для среднего уровня. Применены виртуальные методы и `dynamic_cast`, добавлены конструкторы копирования, статические счетчики объектов, виртуальные деструкторы, клонирование (`clone()`), фабрика `CharacterFactory` и построены UML-диаграммы классов.
