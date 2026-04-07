#ifndef ROLE_HPP
#define ROLE_HPP

#include <string>
#include <iostream>

namespace final {

    class Fighter;
    class Protector;
    class Caster;

    class Base {
        friend class Fighter;
        friend class Protector;
        friend class Caster;
    private:
        std::string name;
        int health, attack;
        bool alive, defensive;
        inline static int aliveNumber = 0;
    public:
        static int getAliveNumber() {
            return aliveNumber;
        }

        Base(const std::string& name, const int health, const int attack)
            : name(name), health(health), attack(attack), alive(true), defensive(false) {
            aliveNumber++;
        }

        virtual ~Base() {
            if (alive) {
                aliveNumber--;
                alive = false;
            }
        }

        virtual void launch_attack(Base* target) = 0;
        virtual void defend(bool flag) = 0;

        bool isAlive() {
            return alive;
        }

        bool isDefensive() {
            return defensive;
        }
    };

    class Fighter : public Base {
    public:
        Fighter(const std::string& name, const int health, const int attack) : Base(name, health, attack) {}

        ~Fighter() override = default;

        void launch_attack(Base* target) override;

        void defend(bool flag) override {
            if (flag) {
                defensive = true;
                health += 3;
                attack += 2;
            } else {
                defensive = false;
            }
        }
    };

    class Protector : public Base {
    public:
        Protector(const std::string& name, const int health, const int attack) : Base(name, health, attack) {}

        ~Protector() override = default;

        void launch_attack(Base* target) override;

        void defend(bool flag) override {
            if (flag) {
                defensive = true;
                health += 7;
                attack += 1;
            } else {
                defensive = false;
            }
        }
    };

    class Caster : public Base {
    public:
        Caster(const std::string& name, const int health, const int attack) : Base(name, health, attack) {}

        ~Caster() override = default;

        void launch_attack(Base* target) override;

        void defend(bool flag) override {
            if (flag) {
                defensive = true;
                health += 5;
            } else {
                defensive = false;
            }
        }
    };

    inline void Fighter::launch_attack(Base* target) {
        int multiplier = 1;
        if (dynamic_cast<Caster*>(target)) {
            multiplier = 2;
        }

        int damage = attack * multiplier;
        if (target->defensive) {
            int actual_damage = damage - target->attack;
            if (actual_damage > 0) {
                target->health -= actual_damage;
            }
            health -= target->attack;
        } else {
            target->health -= damage;
        }

        if (target->health <= 0) {
            target->alive = false;
            Base::aliveNumber--;
            std::string roleName;
            if (dynamic_cast<Fighter*>(target)) roleName = "Fighter";
            else if (dynamic_cast<Protector*>(target)) roleName = "Protector";
            else if (dynamic_cast<Caster*>(target)) roleName = "Caster";
            std::cout << roleName << " " << target->name << " is killed\n";
        }
        if (health <= 0) {
            alive = false;
            Base::aliveNumber--;
            std::cout << "Fighter " << name << " is killed\n";
        }
    }

    inline void Protector::launch_attack(Base* target) {
        int multiplier = 1;
        if (dynamic_cast<Fighter*>(target)) {
            multiplier = 2;
        }

        int damage = attack * multiplier;
        if (target->defensive) {
            int actual_damage = damage - target->attack;
            if (actual_damage > 0) {
                target->health -= actual_damage;
            }
            health -= target->attack;
        } else {
            target->health -= damage;
        }

        if (target->health <= 0) {
            target->alive = false;
            Base::aliveNumber--;
            std::string roleName;
            if (dynamic_cast<Fighter*>(target)) roleName = "Fighter";
            else if (dynamic_cast<Protector*>(target)) roleName = "Protector";
            else if (dynamic_cast<Caster*>(target)) roleName = "Caster";
            std::cout << roleName << " " << target->name << " is killed\n";
        }
        if (health <= 0) {
            alive = false;
            Base::aliveNumber--;
            std::cout << "Protector " << name << " is killed\n";
        }
    }

    inline void Caster::launch_attack(Base* target) {
        int multiplier = 1;
        if (dynamic_cast<Protector*>(target)) {
            multiplier = 2;
        }

        int damage = attack * multiplier;
        if (target->defensive) {
            int actual_damage = damage - target->attack;
            if (actual_damage > 0) {
                target->health -= actual_damage;
            }
            // Caster 不受反伤
        } else {
            target->health -= damage;
        }

        if (target->health <= 0) {
            target->alive = false;
            Base::aliveNumber--;
            std::string roleName;
            if (dynamic_cast<Fighter*>(target)) roleName = "Fighter";
            else if (dynamic_cast<Protector*>(target)) roleName = "Protector";
            else if (dynamic_cast<Caster*>(target)) roleName = "Caster";
            std::cout << roleName << " " << target->name << " is killed\n";
        }
        if (health <= 0) {
            alive = false;
            Base::aliveNumber--;
            std::cout << "Caster " << name << " is killed\n";
        }
    }

}

#endif // ROLE_HPP
