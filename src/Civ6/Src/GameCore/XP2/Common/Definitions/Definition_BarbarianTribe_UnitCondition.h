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

class BarbarianTribe_UnitCondition final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TribeTypeHash;
    uint32 m_UnitTypeHash;
    uint32 m_ReplacesUnitTypeHash;
    int32 m_MaxPerTribe;
    ::String::Basic m_TribeType;
    ::String::Basic m_UnitType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ReplacesUnitType;
public:
    // XP2 declaration 0x2222cf0
    BarbarianTribe_UnitCondition() = default;
    // XP2 declaration 0x2278ad0
    // XP2 declaration 0x2278b10
    BarbarianTribe_UnitCondition(const GameCore::Definition::BarbarianTribe_UnitCondition &);
    BarbarianTribe_UnitCondition(GameCore::Definition::BarbarianTribe_UnitCondition &&);
    GameCore::Definition::BarbarianTribe_UnitCondition & operator=(const GameCore::Definition::BarbarianTribe_UnitCondition &);
    GameCore::Definition::BarbarianTribe_UnitCondition & operator=(GameCore::Definition::BarbarianTribe_UnitCondition &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222d70
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ad730
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x263d610
    int32 GetMaxPerTribe() const;
    // XP2 declaration 0x2222d80
    void SetMaxPerTribe(int32 maxPerTribe);
    // XP2 declaration 0x263d550
    const char * GetReplacesUnitType() const;
    // XP2 declaration 0x263d580
    uint32 GetReplacesUnitTypeHash() const;
    // XP2 declaration 0x21eacd0
    void SetReplacesUnitType(const char * replacesUnitType);
    const char * GetTribeType() const;
    // XP2 declaration 0x263d530
    uint32 GetTribeTypeHash() const;
    // XP2 declaration 0x21ead50
    void SetTribeType(const char * tribeType);
    const char * GetUnitType() const;
    // XP2 declaration 0x263d540
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x21ead90
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231ade0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribe_UnitCondition; }

namespace GameCore::Definition {

class BarbarianTribe_UnitConditionCollectionBuilder {
public:
    // XP2 declaration 0x21eadd0
    static GameCore::Definition::BarbarianTribe_UnitCondition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eaed0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eaee0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::BarbarianTribe_UnitCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BarbarianTribe_UnitCondition::SetMaxPerTribe(int32 maxPerTribe) {
    this->m_MaxPerTribe = maxPerTribe;
}
inline void GameCore::Definition::BarbarianTribe_UnitCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BarbarianTribe_UnitCondition::GetTribeTypeHash() const {
    return m_TribeTypeHash;
}
inline uint32 GameCore::Definition::BarbarianTribe_UnitCondition::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}
inline uint32 GameCore::Definition::BarbarianTribe_UnitCondition::GetReplacesUnitTypeHash() const {
    return m_ReplacesUnitTypeHash;
}
inline int32 GameCore::Definition::BarbarianTribe_UnitCondition::GetMaxPerTribe() const {
    return m_MaxPerTribe;
}

namespace GameCore::Definition {
inline void BarbarianTribe_UnitCondition::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_UnitCondition::GetReplacesUnitType() const {
    return m_ReplacesUnitType.IsValid() ? m_ReplacesUnitType.Get().c_str() : nullptr;
}
}
