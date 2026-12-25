#include "EASTL/vector.h"
#include "RecycledIDContainer.inl"
#include "GameCore/Cache/Governor/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Cache/Player/Governors.hpp"
#include "GameCore/Player/Governors.hpp"
#include "Localization/String.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d7830
void Governors::Update(const GameCore::Player::Governors* pkGovernors, bool, bool) { Fill(pkGovernors, m_kValues, false); }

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
