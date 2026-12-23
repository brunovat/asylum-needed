//
// Created by vat on 01/07/2026.
//

#ifndef ASYLUM_NEEDED_ITEM_H
#define ASYLUM_NEEDED_ITEM_H
#include <string>
#include "../status_effects/StatusEffect.h"

class Entity;
#include <random>

enum class ItemID {
    Bandage, // +5HP
    Morphine, // Full heal, -10 sanity
    Pills, // Regeneration
    Antidote, // Removes poison
    Sedatives, // +20 sanity, speed down for 5 turns, weakness for 3 turns
    Adrenaline, // Strength
    Syringe, // Random status effect
};

struct ItemDrop {
    ItemID id;
    float chance; // 0.0 – 1.0
};


class Item {
    public:
        ItemID id;
        int quantity;

    Item(ItemID id, int quantity = 1);

    bool Use(Entity& entity);
    std::string ToString() const;
    static std::string IdToString(ItemID id);
    std::string GetUse() const;
    std::string GetDescription() const;

    static ItemID GetRandomItemID(const std::vector<ItemDrop> &loot_table);
};


#endif //ASYLUM_NEEDED_ITEM_H
