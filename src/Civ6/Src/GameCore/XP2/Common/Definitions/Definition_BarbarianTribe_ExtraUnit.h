#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class BarbarianTribe_ExtraUnit final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TribeTypeHash;
    uint32 m_UnitTypeHash;
    int32 m_Number;
    ::String::Basic m_TribeType;
    ::String::Basic m_UnitType;
public:
    // XP2 declaration 0x2222910
    BarbarianTribe_ExtraUnit() = default;
    // XP2 declaration 0x22789c0
    // XP2 declaration 0x22789f0
    BarbarianTribe_ExtraUnit(const GameCore::Definition::BarbarianTribe_ExtraUnit &);
    BarbarianTribe_ExtraUnit(GameCore::Definition::BarbarianTribe_ExtraUnit &&);
    GameCore::Definition::BarbarianTribe_ExtraUnit & operator=(const GameCore::Definition::BarbarianTribe_ExtraUnit &);
    GameCore::Definition::BarbarianTribe_ExtraUnit & operator=(GameCore::Definition::BarbarianTribe_ExtraUnit &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222970
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ac900
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x28298e0
    int32 GetNumber() const;
    // XP2 declaration 0x2222980
    void SetNumber(int32 number);
    const char * GetTribeType() const;
    // XP2 declaration 0x28298b0
    uint32 GetTribeTypeHash() const;
    // XP2 declaration 0x21ea630
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x28298d0
    const char * GetUnitType() const;
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x21ea670
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231ad60
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribe_ExtraUnit; }

namespace GameCore::Definition {

class BarbarianTribe_ExtraUnitCollectionBuilder {
public:
    // XP2 declaration 0x21ea6b0
    static GameCore::Definition::BarbarianTribe_ExtraUnit * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ea770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ea780
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::BarbarianTribe_ExtraUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BarbarianTribe_ExtraUnit::SetNumber(int32 number) {
    this->m_Number = number;
}
inline void GameCore::Definition::BarbarianTribe_ExtraUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BarbarianTribe_ExtraUnit::GetTribeTypeHash() const {
    return m_TribeTypeHash;
}
inline int32 GameCore::Definition::BarbarianTribe_ExtraUnit::GetNumber() const {
    return m_Number;
}

namespace GameCore::Definition {
inline void BarbarianTribe_ExtraUnit::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_ExtraUnit::GetUnitType() const { return m_UnitType.c_str(); }
}
