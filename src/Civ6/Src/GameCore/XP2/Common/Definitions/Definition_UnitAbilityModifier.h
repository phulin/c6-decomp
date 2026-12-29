#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class UnitAbilityModifier final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ModifierId;
    ::String::Basic m_UnitAbilityType;
public:
    // XP2 declaration 0x2275410
    UnitAbilityModifier() = default;
    // XP2 declaration 0x22814e0
    // XP2 declaration 0x2281510
    UnitAbilityModifier(const GameCore::Definition::UnitAbilityModifier &);
    UnitAbilityModifier(GameCore::Definition::UnitAbilityModifier &&);
    GameCore::Definition::UnitAbilityModifier & operator=(const GameCore::Definition::UnitAbilityModifier &);
    GameCore::Definition::UnitAbilityModifier & operator=(GameCore::Definition::UnitAbilityModifier &&);
    // XP2 declaration 0x2324a40
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2275470
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2312570
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20dfbf0
    const char * GetModifierId() const;
    // XP2 declaration 0x221c420
    void SetModifierId(const char * modifierId);
    const char * GetUnitAbilityType() const;
    // XP2 declaration 0x221c440
    void SetUnitAbilityType(const char * unitAbilityType);
    // XP2 declaration 0x231eec0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitAbilityModifier; }

namespace GameCore::Definition {

class UnitAbilityModifierCollectionBuilder {
public:
    // XP2 declaration 0x221c460
    static GameCore::Definition::UnitAbilityModifier * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c500
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c510
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::UnitAbilityModifier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitAbilityModifier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::UnitAbilityModifier::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const char * UnitAbilityModifier::GetModifierId() const {
    return m_ModifierId.c_str();
}
}
namespace GameCore::Definition {
inline void UnitAbilityModifier::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitAbilityModifier::SetUnitAbilityType(const char * unitAbilityType) {
    if (unitAbilityType) {
        m_UnitAbilityType = unitAbilityType;
    } else {
        m_UnitAbilityType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitAbilityModifier::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
