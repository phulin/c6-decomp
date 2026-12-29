#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
namespace GameCore::AI {
inline bool CultureAi::HasAnalyzedCivicTree() const {
    return m_threadedCivicAnalyzer.IsUpdated();
}
}
namespace GameCore::AI {
inline bool CultureAi::HasAnalyzedPolicyTree() const {
    return m_threadedPolicyAnalyzer.IsUpdated() && m_doneOffTurn.get();
}
}
namespace GameCore::AI {
inline bool CultureAi::HasNaturalist() const {
    return m_numNaturalists.get() > 0;
}
}
inline const ::Types::Vector<GameCore::AI::RockBandAnalysis, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::GetRockBandDestinations() const { return m_rockbandAnalyzers.get(); }
namespace GameCore::AI {
inline bool CultureAi::IsResolutionDisfavored(GameCore::ResolutionTypes res) const {
    return m_favoredResolutions.get().at(static_cast<std::size_t>(res)) < 0;
}
}
namespace GameCore::AI {
inline bool CultureAi::IsResolutionFavored(GameCore::ResolutionTypes res) const {
    return m_favoredResolutions.get().at(static_cast<std::size_t>(res)) > 0;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CultureAi::GetValueOfGovt(GameCore::GovernmentTypes govt) const {
    return m_govtValues.get()[static_cast<int>(govt)];
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CultureAi::BestPolicyValue(GameCore::GovernmentSlotTypes slotType) const {
    return m_bestSlotPolicyValues.get().at(static_cast<std::size_t>(slotType));
}
}
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
namespace GameCore::AI {
inline GameCore::Player::Culture & CultureAi::GetCulture() {
    return m_player->EditCulture();
}
}
namespace GameCore::AI {
inline bool CultureAi::IsDiscussionDisfavored(GameCore::DiscussionTypes res) const {
    return m_favoredDiscussions.get().at(static_cast<std::size_t>(res)) < 0;
}
}
namespace GameCore::AI {
inline bool CultureAi::IsDiscussionFavored(GameCore::DiscussionTypes res) const {
    return m_favoredDiscussions.get().at(static_cast<std::size_t>(res)) > 0;
}
}
