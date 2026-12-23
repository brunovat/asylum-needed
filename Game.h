//
// Created by vat on 09/06/2026.
//

#ifndef ASYLUM_NEEDED_GAME_H
#define ASYLUM_NEEDED_GAME_H
#include <vector>
#include <optional>

#include "entities/Entity.h"
#include "entities/Player.h"
#include "entities/Enemy.h"
#include "combat/CombatContext.h"
#include "combat/CombatResult.h"
#include "map/Room.h"
#include "map/Map.h"


enum class GameState {
    Exploration,
    Combat,
    CombatResult,
    GameOver
};

class Game {
    public:
        Game();
        int Run();
    private:
        Player* player;
        //Map
        Map* map;
        Room* current_room;

        CombatContext* current_combat_context = nullptr;
        std::vector<std::string> game_log = {};
        void Log(const std::string& message);

        CombatResult* last_combat_result = nullptr;
        GameState state;
        bool hasWon = false;

        // Game
        void Render();
        void RenderGameOver();
        int RestartGame();
        int SaveGame();
        int LoadGame();
        void ChangeState(GameState newState);

        //Interacting
        void PickUpItem(int index);

        // Combat
        int RunCombat();
        int CombatSession(std::vector<Enemy*>& enemies);
        std::vector<Entity*> GetTurnOrder(std::vector<Enemy*> enemies);
        void SortBySpeed(std::vector<Entity*>& entities);
        void ShowCombatResult();


        // Exploration
        int RunExploration();
        void Move(Direction dir);
        std::optional<Direction> GetDirection();

        // UI
        void PrintTitle();
        void PrintRoom();

        void PrintMap();

        void PrintEnemies();
        void PrintItems();
        void PrintPlayer();

        void PrintLogs();
        void PrintCombatLog();
        void PrintGameLog();

        void PrintStatusEffects();

        void PrintExplorationChoices();
        void PrintDirectionChoices();

        void PrintGameOver();

};


#endif //ASYLUM_NEEDED_GAME_H
