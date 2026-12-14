#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ExcludedGreatPersonClass : public IProperties {
public:
    const Trait* m_TraitReference{};

    // Linux XP2 RVA 0x29d3cf0
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }

public:
    // XP2 declaration 0x21f8510
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x21f8530
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2233290
    static void Construct();
    // XP2 declaration 0x22332f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227bba0
    // XP2 declaration 0x227bbd0
    void Destruct();
    // XP2 declaration 0x22928d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22928f0
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x22ca2e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231beb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
