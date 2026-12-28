#pragma once
#include "GameCore/AI/Targets.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Map/Area/Instance.inl"
#include "GameCore/Map/Region/Instance.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Player/Instance.inl"
inline int GameCore::AI::Targets::GetReleaseTurn() const { return m_releaseTurn.get(); }
inline const ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Targets::GetOperationStartPoints() const { return m_operationStartPoints.get(); }
namespace GameCore::AI {
inline void Targets::PlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes) {
    if (pkPlayer) m_knowledgeBase.edit().IntroducePlayer(pkPlayer->GetID());
}
}
#include "GameCore/Definition/TargetType.hpp"
inline bool GameCore::AI::Targets::IsInitialized() const {
    return m_Initialized;
}
inline void GameCore::AI::Targets::InitializePostLoad() {
}
namespace GameCore::AI {
inline const char * Targets::TargetName(const GameCore::AI::AiTargetType & type) {
    return Definitions::GetTargetTypeDefinitions().At(unsigned(type))->GetTargetType();
}
}
