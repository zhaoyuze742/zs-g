#include "WeaponSystem.h"
#include <cstdio>

WeaponSystem::WeaponSystem() : currentIndex(0), cooldown(0.0f), lastFireInterval(0.0f) {
    initDefaultWeapons();
}

WeaponSystem::~WeaponSystem() {}

void WeaponSystem::initDefaultWeapons() {
    arsenal.clear();
    arsenal.emplace_back("glock18", "Glock-18", 20, 0.15f, 50.0f, 18);
    arsenal.emplace_back("mp9", "MP9", 25, 0.08f, 60.0f, 32);
    arsenal.emplace_back("p90", "P90", 26, 0.055f, 60.0f, 50);
    arsenal.emplace_back("ak47", "AK-47", 36, 0.10f, 120.0f, 30);
    arsenal.emplace_back("m4a4", "M4A4", 32, 0.09f, 100.0f, 30);
    arsenal.emplace_back("awp", "AWP", 90, 1.00f, 300.0f, 5);
    // initialize ammo for all
    for (auto& w : arsenal) {
        w.ammo = w.getMagSize();
    }
}

void WeaponSystem::switchWeapon(int index) {
    if (index >= 0 && index < (int)arsenal.size()) {
        currentIndex = index;
        // ensure ammo equals mag size when switching
        arsenal[currentIndex].ammo = arsenal[currentIndex].getMagSize();
    }
}

Weapon* WeaponSystem::getCurrentWeapon() {
    if (arsenal.empty()) return nullptr;
    return &arsenal[currentIndex];
}

void WeaponSystem::applyAttachment(const std::string& type, const std::string& id) {
    Weapon* w = getCurrentWeapon();
    if (!w) return;
    // Very simple attachment effects based on type/id
    if (type == "muzzle") {
        if (id == "silencer") {
            w->dmgMul *= 0.9f;
            w->recoilMul *= 1.1f;
        } else if (id == "compensator") {
            w->recoilMul *= 0.85f;
        }
    } else if (type == "scope") {
        // scopes improve accuracy; ignored in this minimal demo
    } else if (type == "grip") {
        w->recoilMul *= 0.9f;
    } else if (type == "magazine") {
        if (id == "extended") {
            w->magDelta += 10;
        } else if (id == "quick") {
            // quick mag - negligible in this model
        }
        // refresh ammo to full size
        w->ammo = w->getMagSize();
    } else if (type == "skin") {
        // skins do not affect stats in this simplified model
    }
}

void WeaponSystem::fire() {
    Weapon* w = getCurrentWeapon();
    if (!w) return;
    if (canFire()) {
        // consume one round
        if (w->ammo > 0) {
            w->ammo -= 1;
        }
        cooldown = w->fireRate * w->recoilMul;
        lastFireInterval = w->fireRate;
        // Simple logging for testing
        printf("[Fire] %s - DMG=%d, ammo=%d/%d\n", w->name.c_str(), w->getDamage(), w->ammo, w->getMagSize());
    }
}

bool WeaponSystem::canFire() const {
    return cooldown <= 0.0f;
}

void WeaponSystem::updateCooldown(float dt) {
    if (cooldown > 0.0f) cooldown -= dt;
}
