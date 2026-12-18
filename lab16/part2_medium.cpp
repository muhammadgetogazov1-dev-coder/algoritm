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
