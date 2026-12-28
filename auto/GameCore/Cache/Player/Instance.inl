#pragma once
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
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
#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Player/ScoringAccess.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Player/Congress.inl"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Scoring.hpp"
#include "Types/VectorLifetime.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Cache/AI/Diplomatic.hpp"
#include "GameCore/Cache/AI/GrandStrategic.hpp"
#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Cache/Player/EventStream/PlayerEntry.hpp"
#include "GameCore/Cache/Player/Governors.hpp"
#include "GameCore/Cache/Player/GreatPeoplePoints.hpp"
#include "GameCore/Cache/Player/Improvements.hpp"
#include "GameCore/Cache/Player/Influence.hpp"
#include "GameCore/Cache/Player/InstanceValues.hpp"
#include "GameCore/Cache/Player/Religion.hpp"
#include "GameCore/Cache/Player/Resources.hpp"
#include "GameCore/Cache/Player/Stats.hpp"
#include "GameCore/Cache/Player/Techs.hpp"
#include "GameCore/Cache/Player/Trade.hpp"
#include "GameCore/Cache/Player/Treasury.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Cache/Player/WMDs.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Platform/Memory.hpp"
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
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.cpp",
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
