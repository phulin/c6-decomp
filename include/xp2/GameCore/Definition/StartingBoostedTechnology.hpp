#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class StartingBoostedTechnology : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2218640
    void SetEra(const char * era);
    // XP2 declaration 0x2218660
    void SetTechnology(const char * technology);
    // XP2 declaration 0x226f350
    StartingBoostedTechnology();
    // XP2 declaration 0x226f3b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2280680
    // XP2 declaration 0x22806b0
    virtual ~StartingBoostedTechnology();
    // XP2 declaration 0x22921f0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2307930
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e650
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2321170
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x23211a0
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_Era;  // 0x18
    String::Basic m_Technology;  // 0x20
    const GameCore::Definition::Era * m_EraReference;  // 0x28
    const GameCore::Definition::Technology * m_TechnologyReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
