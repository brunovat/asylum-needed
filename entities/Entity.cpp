//
// Created by vat on 24/05/2026.
//

#include "Entity.h"
#include "../combat/CombatContext.h"
#include <algorithm>
#include <cmath>
#include <iostream>

using namespace std;

double const STAT_GROWTH_RATE = 0.15; // 15% per level
double const DEF_GROWTH_RATE = 0.05; // deliberately much slower

Entity::Entity(const string& name, EntityType type, int level, double hp, double atk, double def, double spd, float dodge_chance)
{
    this->name = name;
    this->type = type;

    this->hp = hp;
    this->max_hp = hp;
    this->base_hp = hp;

    this->atk = atk;
    this->base_atk = atk;

    this->def = def;
    this->base_def = def;

    this->spd = spd;

    this->dodge_chance = dodge_chance;

    this->level = 0;
    SetLevel(level);
}

bool Entity::isAlive() const {
    return hp > 0;
}

void Entity::ChangeHp(double delta) {
    hp = min(max_hp, floor(hp+delta));
}

void Entity::SetLevel(int newLevel) {
    while (level < newLevel) {
        level++;
        LevelUp();
    }
}

void Entity::LevelUp() {
    double old_max_hp = max_hp;

    atk = floor(base_atk * pow(1 + STAT_GROWTH_RATE, level));
    max_hp = floor(base_hp * pow(1 + STAT_GROWTH_RATE, level));
    def = floor(base_def * pow(1 + DEF_GROWTH_RATE, level));

    ChangeHp(max_hp - old_max_hp);
}

double Entity::CalculateAttack() {
    return atk;
}

void Entity::PrintDamage(double damageDealt) const {
    cout << name << " dealt " << damageDealt << " damage!\n";
}

void Entity::AddStatusEffect(StatusEffectId effect_id, int turns) {
    for (auto& effect : status_effects) {
        if (effect->id == effect_id) {
            effect->stack++;
            effect->remaining_turns = turns == USE_DEFAULT_DURATION ? effect->GetDefaultDuration(effect_id) : turns;
            return;
        }
    }
    status_effects.push_back(std::make_unique<StatusEffect>(effect_id, turns));
}

void Entity::RemoveStatusEffect(StatusEffectId effect_id) {
    for (auto it = status_effects.begin(); it != status_effects.end(); ) {
        unique_ptr<StatusEffect>& effect = *it;

        if (effect->id == effect_id) {
            effect->stack--;

            if (effect->stack <= 0) {
                it = status_effects.erase(it);
                continue;
            }
            return;
        }
        ++it;
    }
}

bool Entity::HasStatusEffect(StatusEffectId effect_id) const {
    for (auto& effect : status_effects) {
        if (effect->id == effect_id) {
            return true;
        }
    }
    return false;
}

void Entity::TickStatusEffects() {
    for (auto it = status_effects.begin(); it != status_effects.end(); ) {
        auto& effect = *it;

        effect->Tick();

        if (effect->IsExpired()) {
            it = status_effects.erase(it);
        }
        else {
            ++it;
        }
    }
}

double Entity::ApplyDamageModifiers(double damage) const {
    if (status_effects.empty())
        return damage;

    double total_modifier = 0;
    for (auto& effect : status_effects) {
        if (effect->id == StatusEffectId::Strength) {
            total_modifier += 0.2*effect->stack;
        }
        if (effect->id == StatusEffectId::Weakness) {
            total_modifier -= 0.2*effect->stack;
        }
    }

    damage *= max(0.1,1 + total_modifier);
    return damage;
}

void Entity::ApplyHealthStatusEffects(){
    double health_delta = 0;
    double healing_boost = 0;
    for (auto& effect : status_effects) {
        if (effect->id == StatusEffectId::Sane) {
            // Sane effect, boosts healing, not stackable
            healing_boost += 0.2;
        }
        if (effect->id == StatusEffectId::Regeneration) {
            health_delta += 3;
        }
        if (effect->id == StatusEffectId::Insane) {
            health_delta -= 5;
        }
        if (effect->id == StatusEffectId::Poison) {
            health_delta -= 1;
        }
    }
    if (health_delta > 0) {
        health_delta *= 1 + healing_boost;
    }
    ChangeHp(health_delta);
}

double Entity::GetEffectiveSpeed() const {
    double speed = spd;
    for (auto& effect : status_effects) {
        if (effect->id == StatusEffectId::Slowness) {
            speed -= 10 * effect->stack;
        }
    }
    return std::max(0.0, speed);
}

double Entity::Attack(Entity &target, bool& wasDodged) {
    // set up random
    std::random_device rd;
    std::mt19937 gen(rd());

    // define interval
    std::uniform_real_distribution<> distrib(0.0, 1.0);
    auto roll_dodge = distrib(gen);

    wasDodged = roll_dodge < target.dodge_chance;
    if (wasDodged) {
        return 0;
    }

    const double damage_dealt = max(0.0, ApplyDamageModifiers(CalculateAttack()) - target.def * 0.5); // put max so if defense is bigger than attack we don't accidentally heal enemies;
    target.ChangeHp(-damage_dealt);
    return damage_dealt;
}

void Entity::AddItem(ItemID item_id, const int quantity) {
    for (auto& item : inventory) {
        if (item->id == item_id) {
            item->quantity += quantity;
            return;
        }
    }
    inventory.push_back(std::make_unique<Item>(item_id, quantity));
}

void Entity::RemoveItem(ItemID item_id) {
    for (auto it = inventory.begin(); it != inventory.end(); ) {
        unique_ptr<Item>& item = *it;

        if (item->id == item_id) {
            item->quantity--;

            if (item->quantity <= 0) {
                it = inventory.erase(it);
                continue;
            }
            return;
        }
        ++it;
    }
}

bool Entity::HasItem(ItemID item_id) const {
    for (auto& item : inventory) {
        if (item->id == item_id) {
            return true;
        }
    }
    return false;
}

bool Entity::UseItem(int index) {
    if (index < 0 || index >= inventory.size())
        return false;

    auto& item = inventory[index];
    if (item->Use(*this)) {
        RemoveItem(item->id);
        return true;
    }
    return false;
}

