#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class TechnologyRandomCost : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2280c30
    // XP2 declaration 0x2280c60
    virtual ~TechnologyRandomCost();
    // XP2 declaration 0x230b190
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e950
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x23227f0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2322810
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_Cost;  // 0x18
    String::Basic m_TechnologyType;  // 0x20
    const GameCore::Definition::Technology * m_TechnologyReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
