#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~UnitAbilityModifier();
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
