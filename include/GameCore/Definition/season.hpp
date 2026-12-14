#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

// GameCore::Definition::Season
namespace GameCore::Definition {
class Season : public GameCore::Definition::IProperties {
public:

public:
    // XP2 declaration 0x2217630
    void SetDescription(const char * description);
    // XP2 declaration 0x2217650
    void SetSeasonType(const char * seasonType);
    // XP2 declaration 0x226e1e0
    static void Construct();
    // XP2 declaration 0x226e240
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2280320
    // XP2 declaration 0x2280350
    void Destruct();
    // XP2 declaration 0x2303c50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x2304180
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231e310
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e340
    const char * GetTypeName() const;
    // XP2 declaration 0x29651f0
    const char * GetDescription() const;
};
}
