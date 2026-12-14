#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class GovernorPromotionPrereq : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fbde0
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x21fbe00
    void SetPrereqGovernorPromotion(const char * prereqGovernorPromotion);
    // XP2 declaration 0x22372f0
    GovernorPromotionPrereq();
    // XP2 declaration 0x2237350
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227ca40
    // XP2 declaration 0x227ca70
    virtual ~GovernorPromotionPrereq();
    // XP2 declaration 0x22d6ef0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c680
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_GovernorPromotionType;  // 0x18
    std::string m_PrereqGovernorPromotion;  // 0x20
};

} // namespace GameCore::Definition
