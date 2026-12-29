#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Unit_MODE final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_UnitTypeHash;
    int32 m_ActionCharges;
    ::String::Basic m_UnitType;
public:
    // XP2 declaration 0x2277230
    Unit_MODE() = default;
    // XP2 declaration 0x2281ae0
    // XP2 declaration 0x2281b10
    Unit_MODE(const GameCore::Definition::Unit_MODE &);
    Unit_MODE(GameCore::Definition::Unit_MODE &&);
    GameCore::Definition::Unit_MODE & operator=(const GameCore::Definition::Unit_MODE &);
    GameCore::Definition::Unit_MODE & operator=(GameCore::Definition::Unit_MODE &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2277270
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23101f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21d7440
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ed50
    const char * GetTypeName() const;
    // XP2 declaration 0x21d64a0
    int32 GetActionCharges() const;
    // XP2 declaration 0x2277280
    void SetActionCharges(int32 actionCharges);
    const char * GetUnitType() const;
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x221e490
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231ed20
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit_MODE; }

namespace GameCore::Definition {

class Unit_MODECollectionBuilder {
public:
    // XP2 declaration 0x221e4d0
    static GameCore::Definition::Unit_MODE * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e580
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::Unit_MODE::GetActionCharges() const {
    return m_ActionCharges;
}
inline uint32 GameCore::Definition::Unit_MODE::GetTypeHash() const {
    return m_UnitTypeHash;
}
inline void GameCore::Definition::Unit_MODE::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Unit_MODE::SetActionCharges(int32 actionCharges) {
    this->m_ActionCharges = actionCharges;
}
inline void GameCore::Definition::Unit_MODE::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void Unit_MODE::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ed50
inline const char * Unit_MODE::GetTypeName() const {
    return m_UnitType.c_str();
}

} // namespace GameCore::Definition
