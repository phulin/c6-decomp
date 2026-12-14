#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class GovernorPromotionSet : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x22373c0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d71f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // XP2 declaration 0x21fbee0
    void SetGovernorPromotion(const char * governorPromotion);
    // XP2 declaration 0x21fbf00
    void SetGovernorType(const char * governorType);
    GovernorPromotionSet();
    virtual ~GovernorPromotionSet();
    // XP2 declaration 0x231c6b0
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_GovernorPromotion;  // 0x18
    std::string m_GovernorType;  // 0x20
};

} // namespace GameCore::Definition
