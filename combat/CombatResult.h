//
// Created by vat on 23/06/2026.
//

#ifndef ASYLUM_NEEDED_COMBATRESULT_H
#define ASYLUM_NEEDED_COMBATRESULT_H
#include "CombatContext.h"


class CombatResult {
    public:
        int xp_gained = 0;
        int level_ups = 0;
        int sanity_lost = 0;

        CombatResult();
};


#endif //ASYLUM_NEEDED_COMBATRESULT_H
