#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class TechnologyPrereq : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2280be0
    // XP2 declaration 0x2280c10
    virtual ~TechnologyPrereq();
    // XP2 declaration 0x230ae90
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e920
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2322440
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23227a0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x23227d0
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_PrereqTech;  // 0x18
    String::Basic m_Technology;  // 0x20
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0x28
    const GameCore::Definition::Technology * m_TechnologyReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
