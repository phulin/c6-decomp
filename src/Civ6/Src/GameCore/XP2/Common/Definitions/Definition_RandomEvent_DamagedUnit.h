#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class RandomEvent_DamagedUnit final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_RandomEventTypeHash;
    uint32 m_UnitTypeHash;
    ::String::Basic m_RandomEventType;
    ::String::Basic m_UnitType;
public:
    // XP2 declaration 0x2245d10
    RandomEvent_DamagedUnit() = default;
    // XP2 declaration 0x227f5e0
    // XP2 declaration 0x227f610
    RandomEvent_DamagedUnit(const GameCore::Definition::RandomEvent_DamagedUnit &);
    RandomEvent_DamagedUnit(GameCore::Definition::RandomEvent_DamagedUnit &&);
    GameCore::Definition::RandomEvent_DamagedUnit & operator=(const GameCore::Definition::RandomEvent_DamagedUnit &);
    GameCore::Definition::RandomEvent_DamagedUnit & operator=(GameCore::Definition::RandomEvent_DamagedUnit &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2245d70
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f9340
    void SetCollectionIndex(uint32 index);
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2a13960
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2208fb0
    void SetRandomEventType(const char * randomEventType);
    const char * GetUnitType() const;
    // XP2 declaration 0x2a13950
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x2208ff0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231da50
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_DamagedUnit; }

namespace GameCore::Definition {

class RandomEvent_DamagedUnitCollectionBuilder {
public:
    // XP2 declaration 0x2209030
    static GameCore::Definition::RandomEvent_DamagedUnit * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22090d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22090e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

// Linux XP2 RVA 0x2a13950
inline uint32 GameCore::Definition::RandomEvent_DamagedUnit::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}

// Linux XP2 RVA 0x2a13960
inline uint32 GameCore::Definition::RandomEvent_DamagedUnit::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RandomEvent_DamagedUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_DamagedUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void RandomEvent_DamagedUnit::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_DamagedUnit::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_DamagedUnit::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
