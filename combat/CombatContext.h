//
// Created by vat on 16/06/2026.
//

#ifndef ASYLUM_NEEDED_COMBATCONTEXT_H
#define ASYLUM_NEEDED_COMBATCONTEXT_H
#include <vector>
#include <string>

class Player;
class Enemy;

class CombatContext {
public:
    Player* player;
    std::vector<Enemy*>& enemies;
    std::vector<std::string> combat_log = {};

    CombatContext(
        Player* player,
        std::vector<Enemy*>& enemies
        );

    void Log(const std::string& message);
};

#endif //ASYLUM_NEEDED_COMBATCONTEXT_H
