//
// Created by vat on 01/07/2026.
//

#include "Item.h"

#include "../entities/Entity.h"
#include "../entities/Player.h"
#include <cassert>

Item::Item(ItemID id, int quantity) : id(id), quantity(quantity) {
}

// Bandage, // +5HP
// Morphine, // Full heal, -10 sanity
// Pills, // Regeneration effect
// Antidote, // Removes poison
// Sedatives, // +20 sanity, speed down for 5 turns, weakness for 3 turns
// Adrenaline, // Strength
// Syringe, // Random status effect for 3 turns.

Player* GetPlayer(Entity& e) {
    return dynamic_cast<Player*>(&e);
}

//return if succeeded
bool Item::Use(Entity &entity) {
    switch (id) {
        case ItemID::Bandage:
            if (entity.hp != entity.max_hp) {
                entity.ChangeHp(5);
                return true;
            }
            return false;

        case ItemID::Morphine:
            entity.ChangeHp(entity.max_hp);
            // Only player has sanity stat, so we need a dynamic cast to be able to use that method
            if (auto* player = GetPlayer(entity)) {
                player->ChangeSanity(-10);
            }
            return true;

        case ItemID::Pills:
            entity.AddStatusEffect(StatusEffectId::Regeneration);
            return true;

        case ItemID::Antidote:
            if (!entity.HasStatusEffect(StatusEffectId::Poison))
                return false;
            entity.RemoveStatusEffect(StatusEffectId::Poison);
            return true;

        case ItemID::Sedatives:
            entity.AddStatusEffect(StatusEffectId::Slowness, 5);
            entity.AddStatusEffect(StatusEffectId::Weakness, 3);
            // Same as Morphine
            if (auto* player = GetPlayer(entity)) {
                player->ChangeSanity(+20);
            }
            return true;

        case ItemID::Adrenaline:
            entity.AddStatusEffect(StatusEffectId::Strength);
            return true;

        case ItemID::Syringe:
            auto all_effect_ids = StatusEffect::GetAllEffectIds();
            entity.AddStatusEffect(StatusEffect::GetRandomStatusEffectId(all_effect_ids),3);
            return true;
    }
    return false;
};

// TODO: alter to show quantity (will have to remove from UI)
std::string Item::ToString() const {
    return IdToString(id);
}

std::string Item::IdToString(const ItemID id) {
    switch (id) {
        case ItemID::Bandage:
            return "Bandage";
        case ItemID::Morphine:
            return "Morphine";
        case ItemID::Pills:
            return "Pills";
        case ItemID::Antidote:
            return "Antidote";
        case ItemID::Sedatives:
            return "Sedatives";
        case ItemID::Adrenaline:
            return "Adrenaline";
        case ItemID::Syringe:
            return "Syringe";
            // TODO: Add more here if needed
        default:
            return "Unknown";
    }
}

std::string Item::GetUse() const {
    switch (id) {
        case ItemID::Bandage:
            return "recovered 5 HP.";
        case ItemID::Morphine:
            return "recovered all HP, but lost 10 sanity.";
        case ItemID::Pills:
            return "got Regeneration.";
        case ItemID::Antidote:
            return "cured Poison.";
        case ItemID::Sedatives:
            return "gained +20 sanity, but got Slowness and Weakness.";
        case ItemID::Adrenaline:
            return "got Strength";
        case ItemID::Syringe:
            return "got a random effect.";
            // TODO: Add more here if needed
        default:
            return "Unknown";
    }
}

std::string Item::GetDescription() const {
    switch (id) {
        case ItemID::Bandage:
            return "Restores 5 HP.";
        case ItemID::Morphine:
            return "Fully restores HP, at a cost...";
        case ItemID::Pills:
            return "Grants Regeneration.";
        case ItemID::Antidote:
            return "Cures Poison.";
        case ItemID::Sedatives:
            return "Grants +20 sanity, at a cost...";
        case ItemID::Adrenaline:
            return "Grants Strength.";
        case ItemID::Syringe:
            return "Grants a random status effect.";
            // TODO: Add more here if needed
        default:
            return "Unknown";
    }
}

// Cumulative probability
ItemID Item::GetRandomItemID(const std::vector<ItemDrop> &loot_table) {
    // set up random
    std::random_device rd;
    std::mt19937 gen(rd());

    // define interval
    std::uniform_real_distribution<> distrib(0.0, 1.0);
    auto roll = distrib(gen);

    float cumulative = 0;
    for (auto drop : loot_table) {
        cumulative += drop.chance;
        if (roll < cumulative)
            return drop.id;
    }
    assert(false && "Loot table probabilities invalid");
    return loot_table.front().id;
}