#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/TurnSegment.hpp"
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

// Linux XP2 RVA 0x231ebb0
const char * TurnSegment::GetTypeName() const {
    return m_TurnSegmentType.c_str();
}

// Linux XP2 RVA 0x2273130
TurnSegment::TurnSegment() = default;

// Linux XP2 RVA 0x2281080
// Linux XP2 RVA 0x22810c0
TurnSegment::~TurnSegment() = default;

// Linux XP2 RVA 0x2323810
int32 TurnSegment::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22731b0
void TurnSegment::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x295d230
uint32 TurnSegment::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x230de50
void TurnSegment::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x230e380
uint32 TurnSegment::GetTypeHash() const {
    return m_TurnSegmentTypeHash;
}

// Linux XP2 RVA 0x2a55bb0
bool TurnSegment::IsAllowStrategicCommands() const {
    return m_AllowStrategicCommands;
}

// Linux XP2 RVA 0x22731c0
void TurnSegment::SetIsAllowStrategicCommands(bool allowStrategicCommands) {
    m_AllowStrategicCommands = allowStrategicCommands;
}

// Linux XP2 RVA 0x2a55bc0
bool TurnSegment::IsAllowTacticalCommands() const {
    return m_AllowTacticalCommands;
}

// Linux XP2 RVA 0x22731d0
void TurnSegment::SetIsAllowTacticalCommands(bool allowTacticalCommands) {
    m_AllowTacticalCommands = allowTacticalCommands;
}

// Linux XP2 RVA 0x2a55bd0
bool TurnSegment::IsAllowTurnUnready() const {
    return m_AllowTurnUnready;
}

// Linux XP2 RVA 0x22731e0
void TurnSegment::SetIsAllowTurnUnready(bool allowTurnUnready) {
    m_AllowTurnUnready = allowTurnUnready;
}

// Linux XP2 RVA 0x295d3a0
const char * TurnSegment::GetName() const {
    return m_Name.IsValid() ? m_Name.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x221a9d0
void TurnSegment::SetName(const char * name) {
    if (name) m_Name = ::String::Basic(name);
    else m_Name.Clear();
}

// Linux XP2 RVA 0x2a55bf0
const char * TurnSegment::GetSound() const {
    return m_Sound.IsValid() ? m_Sound.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x221aa30
void TurnSegment::SetSound(const char * sound) {
    if (sound) m_Sound = ::String::Basic(sound);
    else m_Sound.Clear();
}

// Linux XP2 RVA 0x2a55c80
int32 TurnSegment::GetTimeLimit_Base() const {
    return m_TimeLimit_Base;
}

// Linux XP2 RVA 0x22731f0
void TurnSegment::SetTimeLimit_Base(int32 timeLimit_Base) {
    m_TimeLimit_Base = timeLimit_Base;
}

// Linux XP2 RVA 0x2a55c90
int32 TurnSegment::GetTimeLimit_PerCity() const {
    return m_TimeLimit_PerCity;
}

// Linux XP2 RVA 0x2273200
void TurnSegment::SetTimeLimit_PerCity(int32 timeLimit_PerCity) {
    m_TimeLimit_PerCity = timeLimit_PerCity;
}

// Linux XP2 RVA 0x2a55ca0
int32 TurnSegment::GetTimeLimit_PerUnit() const {
    return m_TimeLimit_PerUnit;
}

// Linux XP2 RVA 0x2273210
void TurnSegment::SetTimeLimit_PerUnit(int32 timeLimit_PerUnit) {
    m_TimeLimit_PerUnit = timeLimit_PerUnit;
}

// Linux XP2 RVA 0x2a55c70
uint32 TurnSegment::GetTurnSegmentTypeHash() const {
    return m_TurnSegmentTypeHash;
}

// Linux XP2 RVA 0x221aa90
void TurnSegment::SetTurnSegmentType(const char * turnSegmentType) {
    if (turnSegmentType) m_TurnSegmentType = turnSegmentType;
    else m_TurnSegmentType.Empty();
    m_TurnSegmentTypeHash = turnSegmentType ? GameCore::Utilities::MakeHash(turnSegmentType) : 0;
}

// Linux XP2 RVA 0x231eb80
void TurnSegment::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition
