#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class StartingBoostedTechnology : public IProperties {
public:
    const Technology* m_TechnologyReference{};

    // Linux XP2 RVA 0x2b2c580
    [[nodiscard]] const Technology* GetTechnologyReference() const { return m_TechnologyReference; }

public:
    // XP2 declaration 0x2218640
    void SetEra(const char * era);
    // XP2 declaration 0x2218660
    void SetTechnology(const char * technology);
    // XP2 declaration 0x226f350
    static void Construct();
    // XP2 declaration 0x226f3b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2280680
    // XP2 declaration 0x22806b0
    void Destruct();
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
};
}
