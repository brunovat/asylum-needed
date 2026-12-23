//
// Created by vat on 24/05/2026.
//

#ifndef ASYLUM_NEEDED_ENTITY_H
#define ASYLUM_NEEDED_ENTITY_H
#include <string>
#include <vector>
#include <memory>
#include "../status_effects/StatusEffect.h"
#include "../items/Item.h"

class CombatContext;

enum class EntityType {
    Player,
    Enemy
};

class Entity {
    protected:
        Entity(
            const std::string& name,
            EntityType type,
            int level,
            double hp,
            double atk,
            double def,
            double spd,
            float dodge_chance
            );
    public:
        std::string name;
        EntityType type;
        int level;
        double hp;
        double max_hp;
        double base_hp;
        double atk;
        double base_atk;
        double def;
        double base_def;
        double spd;
        float dodge_chance;
        std::vector<std::unique_ptr<StatusEffect>> status_effects;
        std::vector<std::unique_ptr<Item>> inventory;

        // SELF
        bool isAlive() const;
        void ChangeHp(double delta);
        void SetLevel(int level);
        void LevelUp();

        // COMBAT
        virtual double CalculateAttack();
        double Attack(Entity &target, bool& wasDodged);
        void PrintDamage(double damageDealt) const;
        virtual void TakeTurn(CombatContext& ctx) = 0; // =0 makes the method abstract, so no need to implement in the .cpp

        // STATUS EFFECTS
        void AddStatusEffect(StatusEffectId effect_id, int turns = USE_DEFAULT_DURATION);
        void RemoveStatusEffect(StatusEffectId effect_id);
        bool HasStatusEffect(StatusEffectId effect_id) const;
        void TickStatusEffects(); // remaining_turns += -1
        double ApplyDamageModifiers(double damage) const; // returns the damage that will be dealt int the attack
        void ApplyHealthStatusEffects();
        double GetEffectiveSpeed() const;

        //double ApplyDefenseStatusEffects(double defense) const;
        //double ApplySpeedStatusEffects(double speed) const;

        // INVENTORY
        void AddItem(ItemID item_id, int quantity = 1);
        void RemoveItem(ItemID item_id);
        bool HasItem(ItemID item_id) const;
        bool UseItem(int index);


};

#endif //ASYLUM_NEEDED_ENTITY_H
