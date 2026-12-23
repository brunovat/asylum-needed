//
// Created by vat on 22/06/2026.
//

#ifndef ASYLUM_NEEDED_ROOM_H
#define ASYLUM_NEEDED_ROOM_H

#include <vector>
#include "../entities/Enemy.h"
#include "../enemy_classes/enemy_class_headers.h"
#include <random>

enum class RoomType {
    Start,
    Normal,
    Lore,
    Treasure,
    Boss,
    End
};

enum class Direction {
    North,
    South,
    East,
    West
};

class Room {
    private:
        RoomType type;
        std::vector<EnemyClass> allowedEnemies;
        // TODO: turn this vector to unique_ptr
        std::vector<Enemy*> enemies;
        int level;
        int scaling_level;
        BossType boss;
        std::vector<std::unique_ptr<Item>> items;
        std::vector<ItemDrop> loot_table;

        std::random_device rd;
        std::mt19937 gen;

        int x;
        int y;

        void SetupStartRoom();
        void SetupNormalRoom();
        void SetupLoreRoom();
        void SetupTreasureRoom();
        void SetupBossRoom();
        void SetupEndRoom();

        void SpawnItems();
        Enemy* GetRandomEnemy();
        void SpawnEnemies();
        void SpawnBoss();
    public:
        int room_number;

        Room(int room_number, RoomType type, int level, int x, int y, BossType boss = BossType::None);

        RoomType GetType() const;
        std::vector<Enemy*> &GetEnemies();
        std::vector<std::string> GetExits() const;
        const std::vector<std::unique_ptr<Item>>& GetItems() const;
        std::unique_ptr<Item> TakeItem(int index);
        void PutItem(ItemID item_id, int quantity = 1);

        std::string description;

        Room* north = nullptr;
        Room* south = nullptr;
        Room* east = nullptr;
        Room* west = nullptr;

        std::pair<int, int> GetCoords() const;
        std::vector<Direction> GetFreeDirections() const;
        static void ConnectRooms(Room* first_room, Room* second_room);
        static bool CanBeSpecialRoom(Room* room);
        static bool IsDeadEnd(Room* room);
        static RoomType GetRandomSpecialType();
        void ChangeRoomType(RoomType type);

        int GetLevel() const;
};


#endif //ASYLUM_NEEDED_ROOM_H
