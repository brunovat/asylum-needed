//
// Created by vat on 22/06/2026.
//

#include "Room.h"

int START_SCALING = 3;
int SCALING_MULT = 4;
int BOSS_BONUS_START = 3;
int BOSS_BONUS_STEP = 3;

void Room::SetupStartRoom() {
    description = "starting room :p";
}

void Room::SetupNormalRoom() {
    // TODO: pick description from a list
    description = "normal room :p";
    allowedEnemies = {EnemyClass::Nurse, EnemyClass::Doctor, EnemyClass::Therapist, EnemyClass::Security, EnemyClass::Relative};
    loot_table = {
        { ItemID::Bandage,    0.40f },
        { ItemID::Pills,      0.15f },
        { ItemID::Antidote,   0.10f },
        { ItemID::Adrenaline, 0.10f },
        { ItemID::Sedatives,  0.10f },
        { ItemID::Morphine,   0.05f },
        { ItemID::Syringe,    0.10f }
    };
    SpawnEnemies();
    SpawnItems();
}

void Room::SetupLoreRoom() {
    // TODO: pick description from a list
    description = "lore room :p";
}

void Room::SetupTreasureRoom() {
    // TODO: pick description from a list (normal list tbh)
    description = "treasure room :p";
    loot_table = {
        { ItemID::Pills,      0.25f },
        { ItemID::Antidote,   0.20f },
        { ItemID::Adrenaline, 0.20f },
        { ItemID::Sedatives,  0.15f },
        { ItemID::Morphine,   0.20f },
    };
    SpawnItems();
    SpawnItems();
    SpawnItems();
    SpawnItems();
}

void Room::SetupBossRoom() {
    // TODO: pick description from a list (DEPENDS ON BOSS, something to think about later)
    description = "boss room :p";
    SpawnBoss();
}
void Room::SetupEndRoom() {
    // TODO: pick description from a list (DEPENDS ON BOSS, something to think about later)
    description = "ending room :p";
    SpawnBoss();
}


Room::Room(const int room_number, RoomType type, int level, int x, int y, BossType boss)
    : room_number(room_number), type(type), level(level), x(x), y(y), gen(rd())
{
    scaling_level = START_SCALING + SCALING_MULT * (level - 1);
    switch(type)
    {
        case RoomType::Start:
            SetupStartRoom();
            break;

        case RoomType::Normal:
            SetupNormalRoom();
            break;

        case RoomType::Lore:
            SetupLoreRoom();
            break;

        case RoomType::Treasure:
            SetupTreasureRoom();
            break;

        case RoomType::Boss:
            this->boss = boss;
            SetupBossRoom();
            break;
        case RoomType::End:
            SetupEndRoom();
            break;
    }
}

Enemy* Room::GetRandomEnemy() {
    // define interval
    std::uniform_int_distribution<> distrib(0, allowedEnemies.size()-1);

    switch (EnemyClass chosen = allowedEnemies[distrib(gen)])
    {
        case EnemyClass::Nurse: {
            return new Nurse(scaling_level);
        };
        //TODO: complete cases when all enemies are implemented
        //case EnemyClass::Doctor: return new Doctor();
        //case EnemyClass::Therapist: return new Therapist();
        default: {
            return new Nurse(scaling_level);
        };
    }
}

void Room::SpawnEnemies() {
    int enemy_count;

    // Second room should never have 2 enemies, its an impossible fight
    // Level 1 should have a lower chance of enemy per room
    // Everything else 50/50
    if (room_number == 2) {
        enemy_count = 1;
    }  else if (level == 1) {
        std::uniform_int_distribution<> distrib(1, 10);
        int chance = distrib(gen);
        // 10% chance of 2 enemies for level 1
        if (chance > 9) {
            enemy_count = 2;
        }
        else enemy_count = 1;
    } else {
        // define interval
        std::uniform_int_distribution<> distrib(1, 2);

        enemy_count = distrib(gen);
    }

    for (int i = 0; i < enemy_count; i++) {
        enemies.push_back(GetRandomEnemy());
    }
}

void Room::SpawnBoss() {
    switch (boss) {
        case BossType::None: enemies.emplace_back(new Nurse(scaling_level));
        case BossType::HeadNurse: enemies.emplace_back(new HeadNurse(scaling_level + BOSS_BONUS_START + BOSS_BONUS_STEP * (level - 1)));
            //TODO: complete cases when all bosses are implemented
            //case 2: return new Doctor();
            //case 3: return new Therapist();
        default: {
            break;
        };
    }
}

void Room::SpawnItems() {
    // define interval
    std::uniform_int_distribution<> distrib(0, 2);

    int item_count = distrib(gen);

    for (int i = 0; i < item_count; i++) {
        PutItem(Item::GetRandomItemID(loot_table));
    }
}

std::vector<Enemy *> &Room::GetEnemies() {
    return enemies;
}

RoomType Room::GetType() const {
    return type;
}

std::vector<std::string> Room::GetExits() const{
    std::vector<std::string> exits;

    if (north != nullptr)
        exits.emplace_back("[N]orth");
    if (east != nullptr)
        exits.emplace_back("[E]ast");
    if (south != nullptr)
        exits.emplace_back("[S]outh");
    if (west != nullptr)
        exits.emplace_back("[W]est");

    return exits;
}

const std::vector<std::unique_ptr<Item>>& Room::GetItems() const {
    return items;
}

std::unique_ptr<Item> Room::TakeItem(int index) {
    // Player picks up the whole stack
    auto item = std::move(items[index]);
    items.erase(items.begin() + index);
    return item;
}

void Room::PutItem(ItemID item_id, int quantity) {
    for (auto& item : items) {
        if (item->id == item_id) {
            item->quantity += quantity;
            return;
        }
    }
    items.push_back(std::make_unique<Item>(item_id, quantity));
}

std::pair<int, int> Room::GetCoords() const {
    return {x,y};
}

std::vector<Direction> Room::GetFreeDirections() const {
    std::vector<Direction> directions;
    if (type == RoomType::Start or type == RoomType::Boss) {
        if (north == nullptr) {
            directions.emplace_back(Direction::North);
        }
    }
    else {
        if (north == nullptr) {
            directions.emplace_back(Direction::North);
        }
        if (south == nullptr) {
            directions.emplace_back(Direction::South);
        }
        if (east == nullptr) {
            directions.emplace_back(Direction::East);
        }
        if (west == nullptr) {
            directions.emplace_back(Direction::West);
        }
    }
    return directions;
}

void Room::ConnectRooms(Room* first_room, Room* second_room) {
    // Get room coords
    int first_x = first_room->GetCoords().first;
    int first_y = first_room->GetCoords().second;

    int second_x = second_room->GetCoords().first;
    int second_y = second_room->GetCoords().second;

    // Connect rooms
    // TODO: Maybe add guardrails so you dont overwrite a room?? shouldn't happen but could be good for debugging CheckEmpty() function
    if (first_x != second_x) {
        if (first_x == second_x-1) {
            first_room->east = second_room;
            second_room->west = first_room;
        } else if (first_x == second_x+1) {
            first_room->west = second_room;
            second_room->east = first_room;
        }
    }
    else if (first_y != second_y) {
        if (first_y == second_y-1) {
            first_room->north = second_room;
            second_room->south = first_room;
        } else if (first_y == second_y+1){
            first_room->south = second_room;
            second_room->north = first_room;
        }
    }
}

bool Room::CanBeSpecialRoom(Room *room) {
    if (room->type != RoomType::Normal)
        return false;

    if (!IsDeadEnd(room))
        return false;

    return true;
}

bool Room::IsDeadEnd(Room *room) {
    int cnt = 0;
    if (room->north != nullptr)
        cnt++;
    if (room->south != nullptr)
        cnt++;
    if (room->east != nullptr)
        cnt++;
    if (room->west != nullptr)
        cnt++;

    return cnt==1;
}

RoomType Room::GetRandomSpecialType() {
    // set up random
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> distrib(1, 2);
    switch (int choice = distrib(gen)) {
        case 1:
            return RoomType::Treasure;
        case 2:
            return RoomType::Lore;
        default:
            return RoomType::Treasure;
    }
}

void Room::ChangeRoomType(RoomType new_type) {
    // Room soft reset;
    description = ""; // optional

    // unique_ptr managed, can just call .clear()
    items.clear();

    // just enum values, safe to call .clear()
    allowedEnemies.clear();

    // just struct values, safe to call .clear()
    loot_table.clear();

    // raw pointers, need manual destruction
    for (Enemy* enemy : enemies) {
        delete enemy;
    }
    enemies.clear();
    type = new_type;

    switch(new_type)
    {
        case RoomType::Start:
            SetupStartRoom();
            break;
        case RoomType::Normal:
            SetupNormalRoom();
            break;
        case RoomType::Lore:
            SetupLoreRoom();
            break;
        case RoomType::Treasure:
            SetupTreasureRoom();
            break;
        case RoomType::Boss:
            SetupBossRoom();
            break;
        case RoomType::End:
            SetupEndRoom();
            break;
    }
}

int Room::GetLevel() const {
    return level;
}




