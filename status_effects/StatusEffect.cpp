//
// Created by vat on 23/06/2026.
//

#include "StatusEffect.h"
#include <random>

using namespace std;


StatusEffect::StatusEffect(StatusEffectId id, int turns)
    : id(id),
      remaining_turns(turns == USE_DEFAULT_DURATION ? GetDefaultDuration(id) : turns)
{
}

void StatusEffect::Tick() {
    if (remaining_turns != PERMANENT_EFFECT)
        remaining_turns--;
}

bool StatusEffect::IsExpired() const {
    if (remaining_turns == 0) {
        return true;
    }
    return false;
}

std::string StatusEffect::ToString() const {
    return IdToString(id);
}

std::string StatusEffect::IdToString(const StatusEffectId id) {
    switch (id) {
        case StatusEffectId::Sane:
            return "Sane";
        case StatusEffectId::Strength:
            return "Strength";
        case StatusEffectId::Weakness:
            return "Weakness";
        case StatusEffectId::Regeneration:
            return "Regeneration";
        case StatusEffectId::Poison:
            return "Poison";
        case StatusEffectId::Psychosis:
            return "Psychosis";
        case StatusEffectId::Slowness:
            return "Slowness";
        case StatusEffectId::Insane:
            return "Insane";
            // TODO: Add more here if needed
        default:
            return "Unknown";
    }
}

int StatusEffect::GetDefaultDuration(StatusEffectId effect_id) const{
    switch (effect_id) {
        case StatusEffectId::Sane:
        case StatusEffectId::Psychosis:
        case StatusEffectId::Insane:
            return PERMANENT_EFFECT;
        case StatusEffectId::Strength:
        case StatusEffectId::Weakness:
            return 4;
        case StatusEffectId::Regeneration: // this is called fall-through, multiple case labels for the same code
        case StatusEffectId::Poison:
            return 5;
            // TODO: Add more here if needed
        default:
            return 1;
    }
}

StatusEffectId StatusEffect::GetRandomStatusEffectId(std::vector<StatusEffectId> allowed_effect_ids) {
    // initialize random
    std::random_device rd;
    std::mt19937 gen(rd());

    // define interval
    std::uniform_int_distribution<> distrib(0, allowed_effect_ids.size()-1);

    StatusEffectId chosen = allowed_effect_ids[distrib(gen)];

    return chosen;
}

std::vector<StatusEffectId> StatusEffect::GetAllEffectIds() {
    return {
        StatusEffectId::Sane,
        StatusEffectId::Psychosis,
        StatusEffectId::Strength,
        StatusEffectId::Weakness,
        StatusEffectId::Regeneration,
        StatusEffectId::Poison,
        StatusEffectId::Slowness,
        StatusEffectId::Insane,
        // TODO: Add more here if needed
    };
}