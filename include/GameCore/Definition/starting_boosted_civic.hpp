#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class StartingBoostedCivic : public IProperties {
public:
    const Civic* m_CivicReference{};

    // Linux XP2 RVA 0x2b2c540
    [[nodiscard]] const Civic* GetCivicReference() const { return m_CivicReference; }

public:
    // XP2 declaration 0x2218540
    void SetCivic(const char * civic);
    // XP2 declaration 0x2218560
    void SetEra(const char * era);
    // XP2 declaration 0x226f0e0
    static void Construct();
    // XP2 declaration 0x226f140
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2280630
    // XP2 declaration 0x2280660
    void Destruct();
    // XP2 declaration 0x2291740
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2307630
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e620
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2321110
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x2321140
    void SetEraReference(const GameCore::Definition::Era * eraReference);
};
}
