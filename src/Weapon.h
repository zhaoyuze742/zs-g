#ifndef WEAPON_H
#define WEAPON_H

#include <string>

struct Weapon {
    std::string id;
    std::string name;
    int baseDamage;
    float fireRate; // seconds per shot
    float range;
    int magSize;
    int ammo;
    float recoil;
    // simple modifiers from attachments
    float dmgMul;
    float recoilMul;
    int magDelta; // additional magsize from attachments

    Weapon() : id(""), name(""), baseDamage(10), fireRate(0.2f), range(50.0f), magSize(30), ammo(30), recoil(1.0f), dmgMul(1.0f), recoilMul(1.0f), magDelta(0) {}
    Weapon(const std::string& _id, const std::string& _name, int dmg, float rate, float rng, int magsz)
        : id(_id), name(_name), baseDamage(dmg), fireRate(rate), range(rng), magSize(magsz), ammo(magsz), recoil(1.0f), dmgMul(1.0f), recoilMul(1.0f), magDelta(0) {}

    int getDamage() const { return static_cast<int>(baseDamage * dmgMul); }
    int getMagSize() const { return magSize + magDelta; }
    void reload() { ammo = getMagSize(); }
};

#endif
