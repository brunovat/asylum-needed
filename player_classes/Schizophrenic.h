//
// Created by vat on 23/05/2026.
//

#ifndef ASYLUM_NEEDED_KNIGHT_H
#define ASYLUM_NEEDED_KNIGHT_H
#include "../entities/Player.h"


class Schizophrenic : public Player {
    public:
        Schizophrenic(const std::string& playerName);
        double CalculateAttack() override;
        void OnSanityChanged() override;
};


#endif //ASYLUM_NEEDED_KNIGHT_H
