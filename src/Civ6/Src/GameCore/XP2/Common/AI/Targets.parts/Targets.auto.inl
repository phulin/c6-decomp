#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
inline int GameCore::AI::Targets::GetReleaseTurn() const { return m_releaseTurn.get(); }
inline const ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Targets::GetOperationStartPoints() const { return m_operationStartPoints.get(); }
namespace GameCore::AI {
inline void Targets::PlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes) {
    if (pkPlayer) m_knowledgeBase.edit().IntroducePlayer(pkPlayer->GetID());
}
}
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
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
