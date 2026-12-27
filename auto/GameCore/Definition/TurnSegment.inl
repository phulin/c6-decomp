#pragma once
#include "GameCore/Definition/TurnSegment.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
namespace GameCore::Definition {
inline const char * TurnSegment::GetTypeName() const {
    return m_TurnSegmentType.c_str();
}
}
namespace GameCore::Definition {
inline TurnSegment::~TurnSegment() = default;
}
namespace GameCore::Definition {
inline int32 TurnSegment::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void TurnSegment::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline uint32 TurnSegment::GetCollectionIndex() const {
    return m_CollectionIndex;
}
}
namespace GameCore::Definition {
inline void TurnSegment::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 TurnSegment::GetTypeHash() const {
    return m_TurnSegmentTypeHash;
}
}
namespace GameCore::Definition {
inline bool TurnSegment::IsAllowStrategicCommands() const {
    return m_AllowStrategicCommands;
}
}
namespace GameCore::Definition {
inline void TurnSegment::SetIsAllowStrategicCommands(bool allowStrategicCommands) {
    m_AllowStrategicCommands = allowStrategicCommands;
}
}
namespace GameCore::Definition {
inline bool TurnSegment::IsAllowTacticalCommands() const {
    return m_AllowTacticalCommands;
}
}
namespace GameCore::Definition {
inline void TurnSegment::SetIsAllowTacticalCommands(bool allowTacticalCommands) {
    m_AllowTacticalCommands = allowTacticalCommands;
}
}
namespace GameCore::Definition {
inline bool TurnSegment::IsAllowTurnUnready() const {
    return m_AllowTurnUnready;
}
}
namespace GameCore::Definition {
inline void TurnSegment::SetIsAllowTurnUnready(bool allowTurnUnready) {
    m_AllowTurnUnready = allowTurnUnready;
}
}
namespace GameCore::Definition {
inline const char * TurnSegment::GetName() const {
    return m_Name.IsValid() ? m_Name.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * TurnSegment::GetSound() const {
    return m_Sound.IsValid() ? m_Sound.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline int32 TurnSegment::GetTimeLimit_Base() const {
    return m_TimeLimit_Base;
}
}
namespace GameCore::Definition {
inline void TurnSegment::SetTimeLimit_Base(int32 timeLimit_Base) {
    m_TimeLimit_Base = timeLimit_Base;
}
}
namespace GameCore::Definition {
inline int32 TurnSegment::GetTimeLimit_PerCity() const {
    return m_TimeLimit_PerCity;
}
}
namespace GameCore::Definition {
inline void TurnSegment::SetTimeLimit_PerCity(int32 timeLimit_PerCity) {
    m_TimeLimit_PerCity = timeLimit_PerCity;
}
}
namespace GameCore::Definition {
inline int32 TurnSegment::GetTimeLimit_PerUnit() const {
    return m_TimeLimit_PerUnit;
}
}
namespace GameCore::Definition {
inline void TurnSegment::SetTimeLimit_PerUnit(int32 timeLimit_PerUnit) {
    m_TimeLimit_PerUnit = timeLimit_PerUnit;
}
}
namespace GameCore::Definition {
inline uint32 TurnSegment::GetTurnSegmentTypeHash() const {
    return m_TurnSegmentTypeHash;
}
}
namespace GameCore::Definition {
inline void TurnSegment::SetTurnSegmentType(const char * turnSegmentType) {
    if (turnSegmentType) m_TurnSegmentType = turnSegmentType;
    else m_TurnSegmentType.Empty();
    m_TurnSegmentTypeHash = turnSegmentType ? GameCore::Utilities::MakeHash(turnSegmentType) : 0;
}
}
namespace GameCore::Definition {
inline void TurnSegment::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
