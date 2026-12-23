//
// Created by vat on 23/06/2026.
//

#ifndef ASYLUM_NEEDED_STATUSEFFECT_H
#define ASYLUM_NEEDED_STATUSEFFECT_H
#include <string>
#include <vector>


enum class StatusEffectId {
    Sane, // if 100-90 sanity, health items heal more - passive
    Psychosis, // more damage, schizophrenic exclusive (sanity<40)
    Strength, // 120% attack - 4 turns
    Weakness, // 80% attack - 4 turns
    Regeneration, // +3 hp per turn - 5 turns
    Poison, // -1 hp per turn - 5 turns
    Slowness, // -10 speed - 5 turns
    Insane, // if sanity = 0, -3hp per turn
};

constexpr int USE_DEFAULT_DURATION = -1;
constexpr int PERMANENT_EFFECT = -2;

class StatusEffect {

    public:
        StatusEffectId id;

        int remaining_turns;
        int GetDefaultDuration(StatusEffectId effect_id) const;

        int stack = 1;

        StatusEffect(
            StatusEffectId id,
            int turns = USE_DEFAULT_DURATION
            );

        void Tick();
        bool IsExpired() const;
        std::string ToString() const;

        static std::string IdToString(StatusEffectId id) ;

        static std::vector<StatusEffectId> GetAllEffectIds();
        static StatusEffectId GetRandomStatusEffectId(std::vector<StatusEffectId> allowed_effect_ids) ;

};


#endif //ASYLUM_NEEDED_STATUSEFFECT_H
