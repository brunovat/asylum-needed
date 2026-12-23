//
// Created by vat on 05/06/2026.
//

#include "Enemy.h"

#include <algorithm>

#include "../combat/CombatContext.h"
#include "Player.h"

#include <vector>
#include <string>
#include <random>
#include <format>

int EXP_REWARD_MULT = 12;
int EXP_BOSS_MULT = 5;

Enemy::Enemy(
    int initial_level,
    const EnemyClass chosen_class,
    const std::vector<ItemDrop> &class_loot_table,
    double class_hp,
    double class_atk,
    double class_def,
    double class_spd,
    float class_dodge
    ) : Entity(
    ClassToString(chosen_class) + " " + GetRandomName(),
        EntityType::Enemy,
        initial_level,
        class_hp,
        class_atk,
        class_def,
        class_spd,
        class_dodge
        )
{
    enemy_class = chosen_class;
    loot_table = class_loot_table;
}

void Enemy::TakeTurn(CombatContext& ctx) {
    Player* player = ctx.player;

    // TODO: Implement Enemy AI decision tree
    // right now enemies just attack the player
    bool wasDodged = false;
    double damage = Attack(*player, wasDodged);

    if (wasDodged)
        ctx.Log(std::format("{} dodged the attack!", player->name));

    ctx.Log(
    std::format("Enemy {} dealt {} damage to {}",
        name,
        damage,
        player->name
        )
    );
}

int Enemy::GetXPReward() const {
    int xp = level * EXP_REWARD_MULT;
    if (isBoss())
        xp *= EXP_BOSS_MULT;
    return xp;
}


std::vector<ItemID> Enemy::DropItem() const {
    std::random_device rd;
    std::mt19937 gen(rd());

    // define interval
    std::uniform_int_distribution<> distrib(1, 2);
    int item_count = distrib(gen);

    std::vector<ItemID> result = {};
    for (int i = 0; i < item_count; i++) {
        ItemID item_id = Item::GetRandomItemID(loot_table);
        result.push_back(item_id);
    }
    return result;
}

bool Enemy::isBoss() const {
    std::vector<EnemyClass> boss_classes = {EnemyClass::HeadNurse, EnemyClass::ChiefTherapist, EnemyClass::Warden};
    if (auto cnt = std::ranges::count(boss_classes, enemy_class); cnt > 0) {
        return true;
    }
    return false;
}

std::string Enemy::GetBossBar() const {
    int BAR_SIZE = 17;
    std::string bar;

    int health_chars = std::ceil(hp*BAR_SIZE/max_hp);
    for (int i = 1;i < BAR_SIZE;i++) {
        if (i <= health_chars) {
            bar += "#";
        }
        else bar += "-";
    }
    return bar;
}

std::string Enemy::ClassToString(const EnemyClass c) {
    switch (c) {
        case EnemyClass::Nurse:
            return "Nurse";
        case EnemyClass::Doctor:
            return "Doctor";
        case EnemyClass::Therapist:
            return "Therapist";
        case EnemyClass::Security:
            return "Security";
        case EnemyClass::HeadNurse:
            return "Head Nurse";
        case EnemyClass::ChiefTherapist:
            return "Chief Therapist";
        case EnemyClass::Warden:
            return "Warden";
        default:
            return "Unknown";
    }
}

static const std::vector<std::string> enemy_names = {
    "Mary",
    "Missy",
    "George",
    "Connie",
    "Mandy",
    "Sheldon",
    "Jeff",
    "Paige",
    "Tonya",
    "Gale",
    "Leonard",
    "Howard",
    "Rajesh",
    "Penny",
    "Bernadette",
    "Priya"
};

std::string Enemy::GetRandomName() {
    // Create the generator (seeded automatically)
    std::random_device rd;
    std::mt19937 gen(rd());

    // Define the range [0, size-1]
    std::uniform_int_distribution<> distrib(0, static_cast<int>(enemy_names.size()) - 1);

    int random_index = distrib(gen);
    return enemy_names[random_index];
}