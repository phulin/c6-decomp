#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GreatWorkModifier final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_GreatWorkType;
    ::String::Basic m_ModifierID;
public:
    // XP2 declaration 0x2238f20
    GreatWorkModifier() = default;
    // XP2 declaration 0x227ce80
    // XP2 declaration 0x227ceb0
    virtual ~GreatWorkModifier();
    GreatWorkModifier(const GameCore::Definition::GreatWorkModifier &);
    GreatWorkModifier(GameCore::Definition::GreatWorkModifier &&);
    GameCore::Definition::GreatWorkModifier & operator=(const GameCore::Definition::GreatWorkModifier &);
    GameCore::Definition::GreatWorkModifier & operator=(GameCore::Definition::GreatWorkModifier &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2238f80
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22da6b0
    void SetCollectionIndex(uint32 index);
    const char * GetGreatWorkType() const;
    // XP2 declaration 0x21fd960
    void SetGreatWorkType(const char * greatWorkType);
    const char * GetModifierID() const;
    // XP2 declaration 0x21fd980
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x231c880
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
