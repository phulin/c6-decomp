#include "EASTL/vector.h"
#include "RecycledIDContainer.inl"
#include "GameCore/Cache/Governor/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Cache/Player/Governors.hpp"
#include "GameCore/Player/Governors.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/Player/GovernorsUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d7820
void Governors::Initialize(const GameCore::Player::Governors* pkSource, bool bInitializeChildObjects) { Update(pkSource, bInitializeChildObjects, false); }

// Linux XP2 RVA 0x27d7830
void Governors::Update(const GameCore::Player::Governors* pkGovernors, bool bUpdateChildObjects, bool) { Fill(pkGovernors, m_kValues, bUpdateChildObjects); }

// Linux XP2 RVA 0x27d7880
void Governors::Check(const GameCore::Player::Governors*, const Values&) {}

// Linux XP2 RVA 0x27d7890
void Governors::Fill(const GameCore::Player::Governors* pkGovernors, Values& kValues, bool) {
    kValues.m_aPlayerGovernors.clear();
    const auto& kGovernors = pkGovernors->m_aPlayerGovernors;
    for (auto it = kGovernors.Begin(); it != kGovernors.End(); it++) {
        Governor::Instance kGovernor;
        kGovernor.Initialize(&*it, true);
        kValues.m_aPlayerGovernors.push_back(kGovernor);
    }
    kValues.m_iGovernorPoints = pkGovernors->GetGovernorPoints();
    kValues.m_iGovernorPointsSpent = pkGovernors->GetGovernorPointsSpent();
    kValues.m_bCanAppoint = pkGovernors->CanAppoint();
    kValues.m_bCanPromote = pkGovernors->CanPromote();
    kValues.m_iBaseTurnsToEstablish = pkGovernors->GetBaseTurnsUntilEstablished();
}

} // namespace GameCore::Cache::Player
