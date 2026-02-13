#ifndef WEAPON_SYSTEM_H
#define WEAPON_SYSTEM_H

#include <vector>
#include <string>
#include "Weapon.h"

class WeaponSystem {
public:
    WeaponSystem();
    ~WeaponSystem();

    void initDefaultWeapons();
    void switchWeapon(int index);
    Weapon* getCurrentWeapon();
    void applyAttachment(const std::string& type, const std::string& id);
    void fire();
    bool canFire() const;
    void updateCooldown(float dt);

private:
    std::vector<Weapon> arsenal;
    int currentIndex;
    float cooldown; // time remaining until next shot
    float lastFireInterval;
};

#endif
