//
// Created by vat on 05/06/2026.
//

#ifndef ASYLUM_NEEDED_ENEMY_H
#define ASYLUM_NEEDED_ENEMY_H

#include "Entity.h"
#include <string>

class CombatContext;
class Player;

enum class EnemyClass {
    Nurse, Doctor, Therapist, Security, Relative, HeadNurse, ChiefTherapist, Warden
};

enum class BossType {
    None,
    HeadNurse,
    ChiefTherapist,
    Warden
};

class Enemy: public Entity {
    protected:
        EnemyClass enemy_class;
        std::vector<ItemDrop> loot_table;

        Enemy(
            int initial_level,
            EnemyClass chosen_class,
            const std::vector<ItemDrop> &class_loot_table = {
                    { ItemID::Bandage,    1.00f },
                },
            double class_hp = 30,
            double class_atk = 6,
            double class_def = 6,
            double class_spd = 5,
            float class_dodge = 0.01f
            );

    public:
        static std::string ClassToString(EnemyClass c);
        std::string GetRandomName();
        void TakeTurn(CombatContext& ctx) override;
        int GetXPReward() const;
        std::vector<ItemID> DropItem() const;
        bool isBoss() const;
        virtual std::string GetBossBar() const;
};


#endif //ASYLUM_NEEDED_ENEMY_H
