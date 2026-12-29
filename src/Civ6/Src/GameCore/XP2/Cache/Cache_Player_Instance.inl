#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Cache::Player {
inline bool Instance::WasEverAlive() const {
    return m_kConstant.m_bWasEverAlive;
}
}
namespace GameCore::Cache::Player {
inline GameCore::PlayerTypes Instance::GetID() const {
    return m_kConstant.m_id;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsTurnActive() const {
    return m_kVariant.m_bIsTurnActive;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsAlive() const {
    return m_kVariant.m_bIsAlive;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsMajor() const {
    return m_kVariant.m_bIsMajor;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsHuman() const {
    return m_kVariant.m_bIsHuman;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsInitialized() const {
    return static_cast<int>(m_kConstant.m_id) >= 0;
}
}
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.parts/InstanceValues.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_WMDs.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Cache::Player {
inline GameCore::TeamTypes Instance::GetTeam() const {
    return m_kConstant.m_team;
}
}
namespace GameCore::Cache::Player {
inline GameCore::Cache::Player::PlayerID Instance::GetComponentID() const {
    return {GameCore::PlayerTypes(m_kConstant.m_id), 0, GameCore::Player::ComponentID::PLAYER};
}
}
namespace GameCore::Cache::Player {
inline int Instance::GetScore() const {
    return m_kVariant.m_iScore;
}
}
namespace GameCore::Cache::Player {
inline GameCore::EraTypes Instance::GetEra() const {
    return m_kVariant.m_eEra;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsMinor() const {
    return m_kVariant.m_bIsMinor;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsAI() const {
    return WasEverAlive() && !IsHuman();
}
}
namespace GameCore::Cache::Player {
inline const ::Types::Vector<GameCore::AgendaTypes, ::Types::LinearAlloc::Default<1, 0> > & Instance::GetAgendas() const {
    return m_kVariant.m_aeAgendas;
}
}
namespace GameCore::Cache::Player {
inline const ::Data::TypedVariantMap & Instance::GetProperties() const {
    return m_kProperties;
}
}
namespace GameCore::Cache::Player {
inline Instance::Instance(GameCore::PlayerTypes id)
    : m_pkValues(nullptr) {
    m_pkValues = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Player_Instance.cpp"),
        113, 51, 0) GameCore::Cache::Player::InstanceValues(this);
    m_kVariant.m_bIsAlive = false;
    m_kVariant.m_bIsHuman = false;
    m_kConstant.m_bWasEverAlive = false;
    m_kConstant.m_team = static_cast<GameCore::TeamTypes>(-1);
    m_kConstant.m_id = id;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsFreeCities() const {
    return m_kVariant.m_bIsFreeCities;
}
}
namespace GameCore::Cache::Player {
inline const ::Types::Vector<GameCore::DiplomaticVisibilityTypes, ::Types::LinearAlloc::Default<1, 0> > & Instance::GetAgendaVisibilities() const {
    return m_kVariant.m_aeAgendaVisibilities;
}
}
namespace GameCore::Cache::Player {
inline GameCore::CivilizationTypes Instance::GetCivilization() const {
    return m_kConstant.m_eCivilization;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsSimultaneousTurns() const {
    return m_kVariant.m_bIsSimultaneousTurns;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::NeedsTurnActiveUpdate() const {
    return m_kVariant.m_bNeedsTurnActiveUpdate;
}
}
