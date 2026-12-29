#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
namespace GameCore::Definition {
inline const char * TurnSegment::GetTypeName() const {
    return m_TurnSegmentType.c_str();
}
}
namespace GameCore::Definition {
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
    if (turnSegmentType) {
        m_TurnSegmentType = turnSegmentType;
        m_TurnSegmentTypeHash = GameCore::Utilities::MakeHash(turnSegmentType);
    } else {
        m_TurnSegmentType.Empty();
        m_TurnSegmentTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void TurnSegment::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
