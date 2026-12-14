#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ExcludedAdjacency : public IProperties {
public:
    std::string m_YieldChangeId{};
    const Trait* m_TraitReference{};

    // Linux XP2 RVA 0x2a414b0
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }
    // Linux XP2 RVA 0x2a41490
    [[nodiscard]] const char* GetYieldChangeId() const { return m_YieldChangeId.c_str(); }

public:
    // XP2 declaration 0x21f82f0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x21f8310
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x2232fb0
    static void Construct();
    // XP2 declaration 0x2233010
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227bb00
    // XP2 declaration 0x227bb30
    void Destruct();
    // XP2 declaration 0x2292820
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2292840
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x22c9ce0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231be90
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
