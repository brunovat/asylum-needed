//
// Created by vat on 09/06/2026.
//

#include "Nurse.h"

Nurse::Nurse(int initial_level)
    : Enemy(
    initial_level, EnemyClass::Nurse,  {
            { ItemID::Bandage,    0.70f },
            { ItemID::Sedatives,  0.20f },
            { ItemID::Syringe,    0.10f },
            }
        ) {
};