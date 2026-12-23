//
// Created by vat on 23/05/2026.
//

#ifndef ASYLUM_NEEDED_PLAYER_H
#define ASYLUM_NEEDED_PLAYER_H

#include "Entity.h"
#include <string>
#include <vector>

class Enemy;
class CombatContext;

enum class PlayerClass {
    Schizophrenic , Bipolar, Paranoid, Insomniac, Addict
};

class Player : public Entity {
    protected:
        PlayerClass player_class;
        double sanity;
        int xp;

        Player(
            const std::string& player_name,
            PlayerClass chosen_class,
            double class_hp = 30,
            double class_atk = 12,
            double class_def = 12,
            double class_spd = 10,
            double class_sanity = 80,
            float class_dodge  = 0.05f
            );


    public:
        void PrintStats() const;
        static void PrintCombatChoices();
        static void PrintEnemies(std::vector<Enemy *> &enemies);
        void PrintInventory() const;

        int GetXP() const;
        int GainXP(int amount);
        int XPToNextLevel() const;

        double GetSanity() const;
        void ChangeSanity(double delta);
        virtual void OnSanityChanged();

        static std::string ClassToString(PlayerClass c);
        void TakeTurn(CombatContext& ctx) override;
        Entity* ChooseTarget(std::vector<Enemy*>& enemies);
        int ChooseItem();
};


#endif //ASYLUM_NEEDED_PLAYER_H
