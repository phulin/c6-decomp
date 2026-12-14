#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class StartingCivic : public IProperties {
public:
    const Civic* m_CivicReference{};

    // Linux XP2 RVA 0x2b2c4f0
    [[nodiscard]] const Civic* GetCivicReference() const { return m_CivicReference; }

public:
    // XP2 declaration 0x22189a0
    void SetCivic(const char * civic);
    // XP2 declaration 0x22189c0
    void SetEra(const char * era);
    // XP2 declaration 0x226fa70
    static void Construct();
    // XP2 declaration 0x226fad0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2280730
    // XP2 declaration 0x2280760
    void Destruct();
    // XP2 declaration 0x22892e0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2307f30
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e6b0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2321290
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x23212c0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
};
}
