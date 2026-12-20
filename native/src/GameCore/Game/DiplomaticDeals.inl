#pragma once

#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/DiplomaticRelationship.hpp"
#include "GameCore/Player/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "Types/Vector.inl"

namespace GameCore::Game {

namespace {
inline int symmetricDealIndex(int count, PlayerTypes playerA, PlayerTypes playerB) {
    const int a = static_cast<int>(playerA);
    const int b = static_cast<int>(playerB);
    const int high = a < b ? b : a;
    const int low = a < b ? a : b;
    return ((count * (count - 1)) >> 1) - ((high * (high + 1)) >> 1) + low;
}
} // namespace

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
    return vector[symmetricDealIndex(count, playerA, playerB)].Value;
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
    if (!Player::Manager::GetInstance().IsValid(playerA) ||
        !Player::Manager::GetInstance().IsValid(playerB)) return -1;
    return vector[symmetricDealIndex(count, playerA, playerB)].GameTurn;
}

// Linux XP2 RVA 0x29886e0
template<class T>
int & DiplomaticRelations::EditSymmetricDealGameTurn(
    PlayerTypes playerA, PlayerTypes playerB,
    ::Types::Vector<DiplomaticRelationship<T>, ::Types::LinearAlloc::Default<1, 0> > & vector) {
    const int count = m_maxNumPlayers.get();
    if (!Player::Manager::GetInstance().IsValid(playerA) ||
        !Player::Manager::GetInstance().IsValid(playerB)) return vector[0].GameTurn;
    return vector[symmetricDealIndex(count, playerA, playerB)].GameTurn;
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
    return vector[symmetricDealIndex(count, playerA, playerB)];
}

} // namespace GameCore::Game
