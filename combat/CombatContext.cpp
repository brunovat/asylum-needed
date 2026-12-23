//
// Created by vat on 16/06/2026.
//

#include "CombatContext.h"
#include "../entities/Player.h"
#include "../entities/Enemy.h"

CombatContext::CombatContext(Player* player, std::vector<Enemy*>& enemies)
    : player(player), enemies(enemies) {}

void CombatContext::Log(const std::string& message) {
    combat_log.push_back(message);
}