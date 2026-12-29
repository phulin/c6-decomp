#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class UnitReplace final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivUniqueUnitTypeHash;
    ::String::Basic m_CivUniqueUnitType;
    ::String::Basic m_ReplacesUnitType;
    const GameCore::Definition::Unit * m_BaseUnitReference;
    const GameCore::Definition::Unit * m_ReplacementUnitReference;
public:
    // XP2 declaration 0x2276a30
    UnitReplace() = default;
    // XP2 declaration 0x2281990
    // XP2 declaration 0x22819c0
    UnitReplace(const GameCore::Definition::UnitReplace &);
    UnitReplace(GameCore::Definition::UnitReplace &&);
    GameCore::Definition::UnitReplace & operator=(const GameCore::Definition::UnitReplace &);
    GameCore::Definition::UnitReplace & operator=(GameCore::Definition::UnitReplace &&);
    // XP2 declaration 0x23245c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2276a90
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2316250
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2316780
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f1d0
    const char * GetTypeName() const;
    const char * GetCivUniqueUnitType() const;
    uint32 GetCivUniqueUnitTypeHash() const;
    // XP2 declaration 0x221de70
    void SetCivUniqueUnitType(const char * civUniqueUnitType);
    const char * GetReplacesUnitType() const;
    // XP2 declaration 0x221deb0
    void SetReplacesUnitType(const char * replacesUnitType);
    // XP2 declaration 0x294d1f0
    const GameCore::Definition::Unit * GetBaseUnitReference() const;
    // XP2 declaration 0x23256c0
    void SetBaseUnitReference(const GameCore::Definition::Unit * baseUnitReference);
    // XP2 declaration 0x26aeb80
    const GameCore::Definition::Unit * GetReplacementUnitReference() const;
    // XP2 declaration 0x23256f0
    void SetReplacementUnitReference(const GameCore::Definition::Unit * replacementUnitReference);
    // XP2 declaration 0x231f1a0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitReplace; }

namespace GameCore::Definition {

class UnitReplaceCollectionBuilder {
public:
    // XP2 declaration 0x221ded0
    static GameCore::Definition::UnitReplace * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221df70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221df80
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::UnitReplace::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitReplace::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::UnitReplace::GetTypeHash() const {
    return m_CivUniqueUnitTypeHash;
}
inline int32 GameCore::Definition::UnitReplace::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {
inline void UnitReplace::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void UnitReplace::SetBaseUnitReference(const GameCore::Definition::Unit * baseUnitReference) { m_BaseUnitReference = baseUnitReference; }
}
namespace GameCore::Definition {
inline void UnitReplace::SetReplacementUnitReference(const GameCore::Definition::Unit * replacementUnitReference) { m_ReplacementUnitReference = replacementUnitReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Unit * UnitReplace::GetReplacementUnitReference() const { return m_ReplacementUnitReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Unit * UnitReplace::GetBaseUnitReference() const { return m_BaseUnitReference; }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f1d0
inline const char * UnitReplace::GetTypeName() const {
    return m_CivUniqueUnitType.c_str();
}

} // namespace GameCore::Definition
