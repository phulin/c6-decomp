#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

namespace GameCore::Game {

// Linux XP2 RVA 0x2988140
// Linux XP2 RVA 0x2988430
// Linux XP2 RVA 0x2988530
// Linux XP2 RVA 0x29885d0
// Linux XP2 RVA 0x2988610
// Linux XP2 RVA 0x2988810
template<class T>
const T DiplomaticRelations::GetSymmetricDealValue(
    PlayerTypes playerA, PlayerTypes playerB,
    const ::Types::Vector<DiplomaticRelationship<T>, ::Types::LinearAlloc::Default<1, 0> > & vector) const {
    const int count = m_maxNumPlayers.get();
    const int symmetricDealCount = (count * (count - 1)) >> 1;
    const int a = int(playerA);
    const int b = int(playerB);
    if (a < b)
        return vector[symmetricDealCount - ((b * (b + 1)) >> 1) + a].Value;
    return vector[symmetricDealCount - ((a * (a + 1)) >> 1) + b].Value;
}

// Linux XP2 RVA 0x2988180
// Linux XP2 RVA 0x2988470
// Linux XP2 RVA 0x2988650
// Linux XP2 RVA 0x2988850
template<class T>
int DiplomaticRelations::GetSymmetricDealGameTurn(
    PlayerTypes playerA, PlayerTypes playerB,
    const ::Types::Vector<DiplomaticRelationship<T>, ::Types::LinearAlloc::Default<1, 0> > & vector) const {
    const int count = m_maxNumPlayers.get();
    const int symmetricDealCount = (count * (count - 1)) >> 1;
    const int a = int(playerA);
    const int b = int(playerB);
    if (!Player::Manager::GetInstance().IsValid(playerA) ||
        !Player::Manager::GetInstance().IsValid(playerB)) return -1;
    if (a < b)
        return vector[symmetricDealCount - ((b * (b + 1)) >> 1) + a].GameTurn;
    return vector[symmetricDealCount - ((a * (a + 1)) >> 1) + b].GameTurn;
}

// Linux XP2 RVA 0x29886e0
template<class T>
int & DiplomaticRelations::EditSymmetricDealGameTurn(
    PlayerTypes playerA, PlayerTypes playerB,
    ::Types::Vector<DiplomaticRelationship<T>, ::Types::LinearAlloc::Default<1, 0> > & vector) {
    const int count = m_maxNumPlayers.get();
    const int symmetricDealCount = (count * (count - 1)) >> 1;
    if (!Player::Manager::GetInstance().IsValid(playerA) ||
        !Player::Manager::GetInstance().IsValid(playerB)) return vector[0].GameTurn;
    const int a = int(playerA);
    const int b = int(playerB);
    if (a < b)
        return vector[symmetricDealCount - ((b * (b + 1)) >> 1) + a].GameTurn;
    return vector[symmetricDealCount - ((a * (a + 1)) >> 1) + b].GameTurn;
}

// Linux XP2 RVA 0x2988110
// Linux XP2 RVA 0x2988350
// Linux XP2 RVA 0x2988500
// Linux XP2 RVA 0x2988570
// Linux XP2 RVA 0x29885a0
// Linux XP2 RVA 0x29887e0
template<class T>
DiplomaticRelationship<T> & DiplomaticRelations::GetSymmetricDeal(
    PlayerTypes playerA, PlayerTypes playerB,
    ::Types::Vector<DiplomaticRelationship<T>, ::Types::LinearAlloc::Default<1, 0> > & vector) {
    const int count = m_maxNumPlayers.get();
    const int symmetricDealCount = (count * (count - 1)) >> 1;
    const int a = int(playerA);
    const int b = int(playerB);
    if (a < b)
        return vector[symmetricDealCount - ((b * (b + 1)) >> 1) + a];
    return vector[symmetricDealCount - ((a * (a + 1)) >> 1) + b];
}

} // namespace GameCore::Game
