#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Formation {

class Instance {
public:
    // XP2 declaration 0x293bdf0
    ~Instance();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Formation::Instance>"> m_syncArchive;  // 0x0
    GameCore::Player::Instance * m_pPlayer;  // 0x98
    xp2::Type<"FAutoVariable<unsigned int, GameCore::Formation::Instance>"> m_id;  // 0xa0
    xp2::Type<"FAutoVariable<GameCore::PlotCoord, GameCore::Formation::Instance>"> m_kLocation;  // 0xb8
    xp2::Type<"FAutoVariable<GameCore::PlayerTypes, GameCore::Formation::Instance>"> m_eOwner;  // 0xd0
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Formation::Instance>"> m_xMovesRemaining;  // 0xe8
    xp2::Type<"FAutoVariable<GameCore::DomainTypes, GameCore::Formation::Instance>"> m_eDomain;  // 0x100
    xp2::Type<"FAutoVariable<bool, GameCore::Formation::Instance>"> m_bIsEmbarked;  // 0x118
    xp2::Type<"FAutoVariable<bool, GameCore::Formation::Instance>"> m_bCanEmbark;  // 0x130
    xp2::Type<"FAutoVariable<bool, GameCore::Formation::Instance>"> m_bCanAttack;  // 0x148
    xp2::Type<"FAutoVariable<bool, GameCore::Formation::Instance>"> m_bIsRangedCombat;  // 0x160
    xp2::Type<"FAutoVariable<bool, GameCore::Formation::Instance>"> m_bCanCapture;  // 0x178
    xp2::Type<"FAutoVariable<bool, GameCore::Formation::Instance>"> m_bHasMoved;  // 0x190
    xp2::Type<"FAutoVariable<bool, GameCore::Formation::Instance>"> m_bHasMovedIntoZOC;  // 0x1a8
    xp2::Type<"FAutoVariable<bool, GameCore::Formation::Instance>"> m_bIgnoresZOC;  // 0x1c0
    xp2::Type<"FAutoVariable<bool, GameCore::Formation::Instance>"> m_bEvaluatingOperation;  // 0x1d8
    xp2::Type<"FAutoVariable<GameCore::Pathfinder::ResultNodeArray, GameCore::Formation::Instance>"> m_kLastPath;  // 0x1f0
    xp2::Type<"FAutoVariable<GameCore::PlotCoord, GameCore::Formation::Instance>"> m_kLastPathCacheLocation;  // 0x218
    xp2::Type<"FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4, 1, 51> >, GameCore::Formation::Instance>"> m_kUnitIDList;  // 0x230
};

} // namespace xp2::GameCore::Formation
