#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class TurnSegment final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TurnSegmentTypeHash;
    int32 m_TimeLimit_Base;
    int32 m_TimeLimit_PerCity;
    int32 m_TimeLimit_PerUnit;
    ::String::Basic m_TurnSegmentType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Sound;
    bool m_AllowStrategicCommands : 1;
    bool m_AllowTacticalCommands : 1;
    bool m_AllowTurnUnready : 1;
public:
    // XP2 declaration 0x2273130
    TurnSegment() = default;
    // XP2 declaration 0x2281080
    // XP2 declaration 0x22810c0
    TurnSegment(const GameCore::Definition::TurnSegment &);
    TurnSegment(GameCore::Definition::TurnSegment &&);
    GameCore::Definition::TurnSegment & operator=(const GameCore::Definition::TurnSegment &);
    GameCore::Definition::TurnSegment & operator=(GameCore::Definition::TurnSegment &&);
    // XP2 declaration 0x2323810
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22731b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295d230
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230de50
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230e380
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ebb0
    const char * GetTypeName() const;
    // XP2 declaration 0x2a55bb0
    bool IsAllowStrategicCommands() const;
    // XP2 declaration 0x22731c0
    void SetIsAllowStrategicCommands(bool allowStrategicCommands);
    // XP2 declaration 0x2a55bc0
    bool IsAllowTacticalCommands() const;
    // XP2 declaration 0x22731d0
    void SetIsAllowTacticalCommands(bool allowTacticalCommands);
    // XP2 declaration 0x2a55bd0
    bool IsAllowTurnUnready() const;
    // XP2 declaration 0x22731e0
    void SetIsAllowTurnUnready(bool allowTurnUnready);
    // XP2 declaration 0x295d3a0
    const char * GetName() const;
    // XP2 declaration 0x221a9d0
    void SetName(const char * name);
    // XP2 declaration 0x2a55bf0
    const char * GetSound() const;
    // XP2 declaration 0x221aa30
    void SetSound(const char * sound);
    // XP2 declaration 0x2a55c80
    int32 GetTimeLimit_Base() const;
    // XP2 declaration 0x22731f0
    void SetTimeLimit_Base(int32 timeLimit_Base);
    // XP2 declaration 0x2a55c90
    int32 GetTimeLimit_PerCity() const;
    // XP2 declaration 0x2273200
    void SetTimeLimit_PerCity(int32 timeLimit_PerCity);
    // XP2 declaration 0x2a55ca0
    int32 GetTimeLimit_PerUnit() const;
    // XP2 declaration 0x2273210
    void SetTimeLimit_PerUnit(int32 timeLimit_PerUnit);
    const char * GetTurnSegmentType() const;
    // XP2 declaration 0x2a55c70
    uint32 GetTurnSegmentTypeHash() const;
    // XP2 declaration 0x221aa90
    void SetTurnSegmentType(const char * turnSegmentType);
    // XP2 declaration 0x231eb80
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class TurnSegment; }

namespace GameCore::Definition {

class TurnSegmentCollectionBuilder {
public:
    // XP2 declaration 0x221aad0
    static GameCore::Definition::TurnSegment * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221ac80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221ac90
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
namespace GameCore::Definition {
inline const char * TurnSegment::GetTypeName() const {
    return m_TurnSegmentType.c_str();
}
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
inline void TurnSegment::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
