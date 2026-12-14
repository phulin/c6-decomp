#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Techs {
public:
    // XP2 declaration 0x2b8a800
    ~Techs();
    // XP2 declaration 0x2b8b9b0
    int EstimateTurnsTo(GameCore::TechTypes eTech) const;
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Techs>"> m_syncArchive;  // 0x0
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x98
    xp2::Type<"FAutoVariable<int, GameCore::Player::Techs>"> m_iModifiedBoost;  // 0xa0
    xp2::Type<"FAutoVariable<GameCore::Utilities::Queue<GameCore::TechTypes, 4>, GameCore::Player::Techs>"> m_kResearchQueue;  // 0xb8
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Techs>"> m_xResearchOverflow;  // 0x100
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Techs>"> m_xScienceRateChange;  // 0x118
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Techs>"> m_abHasTech;  // 0x130
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Techs>"> m_abBoostTriggered;  // 0x158
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Techs>"> m_axResearchProgress;  // 0x180
    xp2::Type<"FAutoVariable<int, GameCore::Player::Techs>"> m_iNumRandomTechBoostsOnNewEra;  // 0x1a8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Techs>"> m_iNumTechsRepeated;  // 0x1c0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Techs>"> m_iFreeTechBoostWonderEra;  // 0x1d8
};

} // namespace xp2::GameCore::Player
