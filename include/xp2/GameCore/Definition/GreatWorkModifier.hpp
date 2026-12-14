#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GreatWorkModifier : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fd960
    void SetGreatWorkType(const char * greatWorkType);
    // XP2 declaration 0x21fd980
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x2238f20
    GreatWorkModifier();
    // XP2 declaration 0x2238f80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227ce80
    // XP2 declaration 0x227ceb0
    virtual ~GreatWorkModifier();
    // XP2 declaration 0x22da6b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c880
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_GreatWorkType;  // 0x18
    String::Basic m_ModifierID;  // 0x20
};

} // namespace xp2::GameCore::Definition
