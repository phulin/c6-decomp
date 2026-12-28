#include "EASTL/vector.h"
#include "FAutoVariableAccess.inl"
#include "GameCore/Cache/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/Player/GreatPeoplePointsUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27dadd0
void GreatPeoplePoints::Initialize(const GameCore::Player::GreatPeoplePoints* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27dade0
void GreatPeoplePoints::Update(const GameCore::Player::GreatPeoplePoints* pkSource, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 kVariants;
        Fill(pkSource, &kVariants, C6_CACHE_FULL);
    }
    Fill(pkSource, &m_Variants, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x27dae60
void GreatPeoplePoints::Fill(const GameCore::Player::GreatPeoplePoints* pkSource,
                             GameCore::PlayerGreatPeoplePoints::Reflection::Variants1* pkBuffer, bool) {
    const int iCount = pkSource->m_axPointsTotal.get().size();
    pkBuffer->m_axPointsTotal.resize(iCount, 0);
    pkBuffer->m_axPointsPerTurn.resize(iCount, 0);
    for (int i = 0; i < iCount; ++i) {
        const auto eClass = static_cast<GreatPersonClassTypes>(i);
        pkBuffer->m_axPointsTotal[i] = pkSource->GetPointsTotal(eClass);
        pkBuffer->m_axPointsPerTurn[i] = pkSource->GetPointsEarnedThisTurn(eClass);
    }
}

} // namespace GameCore::Cache::Player
