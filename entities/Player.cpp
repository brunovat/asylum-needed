//
// Created by vat on 23/05/2026.
//

#include "Player.h"
#include "../combat/CombatContext.h"
#include "Enemy.h"
#include <iostream>
#include <format>

using namespace std;

Player::Player(
    const string& player_name,
    const PlayerClass chosen_class,
    double class_hp,
    double class_atk,
    double class_def,
    double class_spd,
    double class_sanity,
    float class_dodge
    ) : Entity(player_name, EntityType::Player, 1, class_hp, class_atk, class_def, class_spd, class_dodge)
{
    player_class = chosen_class;
    xp = 0;
    sanity = class_sanity;
}

void Player::OnSanityChanged() {
    if (sanity >= 90 and !HasStatusEffect(StatusEffectId::Sane))
        AddStatusEffect(StatusEffectId::Sane);
    else if (sanity < 90 and HasStatusEffect(StatusEffectId::Sane))
        RemoveStatusEffect(StatusEffectId::Sane);
    if (sanity <= 5 and !HasStatusEffect(StatusEffectId::Insane))
        AddStatusEffect(StatusEffectId::Insane);
    else if (sanity > 5 and HasStatusEffect(StatusEffectId::Insane))
        RemoveStatusEffect(StatusEffectId::Insane);
    }


void Player::ChangeSanity(double delta) {
    sanity += delta;

    // Clamping
    if (sanity <= 0)
        sanity = 0;
    else if (sanity > 100)
        sanity = 100;

    OnSanityChanged();
}

void Player::TakeTurn(CombatContext& ctx) {
    // TODO: make "valid input" function to validate inputs
    bool turn_taken = false;
    while (turn_taken == false) {
        int choice;
        PrintCombatChoices();
        cin >> choice;
        cin.clear();
        cin.ignore();

        switch (choice) {
            case 1: {
                // if attack, choose target first
                Entity* target = ChooseTarget(ctx.enemies);
                if (target == nullptr)
                    break;
                bool wasDodged = false;
                double damage = Attack(*target, wasDodged);

                if (wasDodged)
                    ctx.Log(format("{} dodged the attack!", target->name));

                ctx.Log(
                format("Player {} dealt {} damage to {}",
                    name,
                    round(damage),
                    target->name
                    )
                );
                turn_taken = true;
                break;
            }
            case 2: {
                if (inventory.empty()) {
                    cout << "\n";
                    cout << "--------------\n";
                    cout << "Inventory:\n";
                    cout << "(empty)\n";
                    cout << "\nPress enter to go back...";
                    cin.get();
                    break;
                }
                // if use item, choose item first
                int item_idx = ChooseItem();
                if (item_idx == -1)
                    break;

                // TODO: change this to a "get item name" method, that will get the item by id and give the name
                auto& item = inventory.at(item_idx);
                const string used_item = format("{} used {} and {}", name, item->ToString(), item->GetUse());
                if (UseItem(item_idx))
                    //cout << used_item;
                    ctx.Log(used_item);
                else
                    ctx.Log(format("Could not use item: {}", item->ToString()));
                turn_taken = true;
                break;
            }
        }
    }
}

Entity* Player::ChooseTarget(vector<Enemy*>& enemies) {
    // if there's only one enemy attack it right away
    if (enemies.size() == 1) {
        return enemies.front();
    }

    // else choose target
    int target_choice;
    PrintEnemies(enemies);
    cout << "[0] go back\n";
    cin >> target_choice;
    cin.clear();
    cin.ignore();

    if (target_choice == 0) {
        return nullptr;
    }

    return enemies[target_choice-1];
}

int Player::ChooseItem() {
    int item_idx;
    PrintInventory();
    cout << "[0] go back\n";
    cin >> item_idx;
    cin.clear();
    cin.ignore();

    return (item_idx - 1);
}

// Level player and return amount of levels gained
int Player::GainXP(int amount) {
    xp += amount;
    int initial_level = level;

    while (xp >= XPToNextLevel())
    {
        xp -= XPToNextLevel();
        SetLevel(level + 1);
    }

    return level-initial_level;
}

int Player::XPToNextLevel() const {
    return level * 15;
}

int Player::GetXP() const {
    return xp;
}

double Player::GetSanity() const {
    return sanity;
}

string Player::ClassToString(const PlayerClass c) {
    switch (c) {
        case PlayerClass::Schizophrenic:
            return "Schizophrenic";
        case PlayerClass::Bipolar:
            return "Bipolar";
        case PlayerClass::Paranoid:
            return "Paranoid";
        case PlayerClass::Insomniac:
            return "Insomniac";
        case PlayerClass::Addict:
            return "Addict";
        default:
            return "Unknown";
    }
}

void Player::PrintStats() const {
    //TODO: use formatted strings
    cout << "\n";
    cout << "CLASS : " << ClassToString(player_class) << "\n";
    cout << "LEVEL : " << level << "\n";
    cout << "HP : " << hp << "/"<< max_hp << "\n";
    cout << "ATK : " << atk << "\n";
    cout << "DEF : " << def << "\n";
    cout << "SPD : " << spd << "\n";
    cout << "DODGE CHANCE : " << dodge_chance << "\n";
    cout << "SANITY : " << sanity << "\n";
}

void Player::PrintCombatChoices() {
    cout << "\n";
    cout << "--------------\n";
    cout << "Choose action:\n";
    cout << "[1] attack\n";
    cout << "[2] use item\n";
    // Add more if needed
    cout << "\n";
}

void Player::PrintEnemies(vector<Enemy *> &enemies) {
    int count = 1;

    cout << "\n";
    cout << "--------------\n";
    cout << "Choose target:\n";
    //cout << "[1] Nurse Mary";
    for ( Enemy* enemy : enemies) {
        string print_enemy = format("[{}] {}\n", count, enemy->name);
        cout << print_enemy;
        count++;
    }
    cout << "\n";
}

void Player::PrintInventory() const {
    int count = 1;

    cout << "\n";
    cout << "--------------\n";
    cout << "Inventory:\n";
    for ( auto& item : inventory) {
        string print_item = format("[{}] {} x{} - {}\n", count, item->ToString(), item->quantity, item->GetDescription());
        cout << print_item;
        count++;
    }
    cout << "\n";
}
