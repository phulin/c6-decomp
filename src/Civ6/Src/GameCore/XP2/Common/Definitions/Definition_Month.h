#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Month final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_MonthTypeHash;
    ::String::Basic m_Description;
    ::String::Basic m_MonthType;
public:
    // XP2 declaration 0x223f480
    Month() = default;
    // XP2 declaration 0x227e130
    // XP2 declaration 0x227e160
    Month(const GameCore::Definition::Month &);
    Month(GameCore::Definition::Month &&);
    GameCore::Definition::Month & operator=(const GameCore::Definition::Month &);
    GameCore::Definition::Month & operator=(GameCore::Definition::Month &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223f4e0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e8020
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e8550
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d0c0
    const char * GetTypeName() const;
    // XP2 declaration 0x29651a0
    const char * GetDescription() const;
    // XP2 declaration 0x22033e0
    void SetDescription(const char * description);
    const char * GetMonthType() const;
    uint32 GetMonthTypeHash() const;
    // XP2 declaration 0x2203400
    void SetMonthType(const char * monthType);
    // XP2 declaration 0x231d090
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Month; }

namespace GameCore::Definition {

class MonthCollectionBuilder {
public:
    // XP2 declaration 0x2203440
    static GameCore::Definition::Month * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22034e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22034f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Month::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Month::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Month::GetTypeHash() const {
    return m_MonthTypeHash;
}

namespace GameCore::Definition {
inline void Month::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d0c0
inline const char * Month::GetTypeName() const {
    return m_MonthType.c_str();
}

// Linux XP2 RVA 0x29651a0
inline const char * Month::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition
