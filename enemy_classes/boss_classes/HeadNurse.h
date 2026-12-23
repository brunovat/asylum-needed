//
// Created by vat on 13/07/2026.
//

#ifndef ASYLUM_NEEDED_HEADNURSE_H
#define ASYLUM_NEEDED_HEADNURSE_H

#include "../../entities/Enemy.h"

class HeadNurse : public Enemy {
    public:
        HeadNurse(int initial_level);
        void TakeTurn(CombatContext& ctx) override;
};


#endif //ASYLUM_NEEDED_HEADNURSE_H
