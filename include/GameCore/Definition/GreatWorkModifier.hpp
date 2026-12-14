#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class GreatWorkModifier : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2238f80
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22da6b0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // XP2 declaration 0x21fd960
    void SetGreatWorkType(const char * greatWorkType);
    // XP2 declaration 0x21fd980
    void SetModifierID(const char * modifierID);
    GreatWorkModifier();
    virtual ~GreatWorkModifier();
    // XP2 declaration 0x231c880
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_GreatWorkType;  // 0x18
    std::string m_ModifierID;  // 0x20
};

} // namespace GameCore::Definition
