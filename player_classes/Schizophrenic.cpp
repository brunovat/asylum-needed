//
// Created by vat on 23/05/2026.
//

#include "Schizophrenic.h"

Schizophrenic::Schizophrenic(const std::string& playerName)
    : Player(
        playerName,
        PlayerClass::Schizophrenic,
        18,
        20,
        6,
        10,
        60,
        0.10f )
{}

double Schizophrenic::CalculateAttack() {
    double damage = Entity::CalculateAttack();

    // Class passive: boost damage when sanity is low
    if (HasStatusEffect(StatusEffectId::Psychosis)) {
        damage *= sanity <= 5 ? 3 : 2;
    }
    return damage;
}

void Schizophrenic::OnSanityChanged() {
    Player::OnSanityChanged();
    if (sanity <= 40 and !HasStatusEffect(StatusEffectId::Psychosis)) {
        AddStatusEffect(StatusEffectId::Psychosis);
    }
    else if (sanity > 40 and HasStatusEffect(StatusEffectId::Psychosis)) {
        RemoveStatusEffect(StatusEffectId::Psychosis);
    }
}
