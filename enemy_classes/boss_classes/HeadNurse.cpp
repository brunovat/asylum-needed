//
// Created by vat on 13/07/2026.
//

#include "HeadNurse.h"
#include "../../combat/CombatContext.h"
#include "../../entities/Player.h"
#include <format>

HeadNurse::HeadNurse(int initial_level)
    : Enemy(
    initial_level, EnemyClass::HeadNurse,  {
            { ItemID::Bandage,    0.70f },
            { ItemID::Sedatives,  0.20f },
            { ItemID::Syringe,    0.10f },
            }, 100, 6, 12, 5, 0.05
        ) {
    AddStatusEffect(StatusEffectId::Regeneration,PERMANENT_EFFECT);

}

void HeadNurse::TakeTurn(CombatContext &ctx) {
    Enemy::TakeTurn(ctx);

    //After attack, chance to also inject the player with a syringe (random effect)
    std::random_device rd;
    std::mt19937 gen(rd());

    // define interval
    std::uniform_int_distribution<> distrib(1, 5);

    if (distrib(gen) == 1) {
        const auto random_effect_id = StatusEffect::GetRandomStatusEffectId(StatusEffect::GetAllEffectIds());
        ctx.player->AddStatusEffect(random_effect_id,3);
        ctx.Log(std::format("{} injected {} with a syringe!", name, ctx.player->name));
        ctx.Log(std::format("{} gained {}.", ctx.player->name, StatusEffect::IdToString(random_effect_id)));
    }
};
