#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class GovernorPromotionPrereq : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    void SetGovernorPromotionType(const char * governorPromotionType);
    void SetPrereqGovernorPromotion(const char * prereqGovernorPromotion);
    GovernorPromotionPrereq();
    virtual ~GovernorPromotionPrereq();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_GovernorPromotionType;  // 0x18
    std::string m_PrereqGovernorPromotion;  // 0x20
};

} // namespace GameCore::Definition
