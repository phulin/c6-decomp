#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class GreatWorkCollectionAnalysis {
public:
    // XP2 declaration 0x202a540
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x202af40
    GreatWorkCollectionAnalysis();
    // XP2 declaration 0x203d0f0
    ~GreatWorkCollectionAnalysis();
    // XP2 declaration 0x203d2f0
    GreatWorkCollectionAnalysis(const GameCore::AI::GreatWorkCollectionAnalysis &);
    // XP2 declaration 0x203d3f0
    GreatWorkCollectionAnalysis(GameCore::AI::GreatWorkCollectionAnalysis &&);
private:
    xp2::Type<"GameCore::Player::CityID"> m_homeCity;  // 0x0
    GameCore::BuildingTypes m_building;  // 0x8
    GameCore::GreatWorkObjectTypes m_collectionType;  // 0xc
    bool m_collectionComplete;  // 0x10
    xp2::Type<"GameCore::Player::CityID"> m_moveToCity;  // 0x18
    GameCore::BuildingTypes m_moveToBuilding;  // 0x20
    xp2::Type<"GameCore::Player::CityID"> m_moveFromCity;  // 0x28
    GameCore::GreatWorkListIndex m_neededGreatWork;  // 0x30
    int m_destinationSlot;  // 0x34
    xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> m_ownedGreatWorks;  // 0x38
    xp2::Type<"Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1, 0> >"> m_greatWorksInBuilding;  // 0x50
    bool m_isInvalid;  // 0x68
};

} // namespace GameCore::AI
