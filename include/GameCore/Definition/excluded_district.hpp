#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ExcludedDistrict : public IProperties {
public:
    const Trait* m_TraitReference{};

    // Linux XP2 RVA 0x2ae4820
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }

public:
    // XP2 declaration 0x21f8400
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f8420
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2233120
    static void Construct();
    // XP2 declaration 0x2233180
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227bb50
    // XP2 declaration 0x227bb80
    void Destruct();
    // XP2 declaration 0x228e440
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2292890
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x22c9fe0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bea0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
