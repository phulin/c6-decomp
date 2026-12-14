#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ExcludedGreatPersonClass : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x22928d0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22332f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ca2e0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22928f0
    void SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }

    const Trait* m_TraitReference{};

    // Linux XP2 RVA 0x29d3cf0
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }

    // XP2 declaration 0x21f8510
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x21f8530
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2233290
    static void Construct();
    // XP2 declaration 0x227bba0
    // XP2 declaration 0x227bbd0
    void Destruct();
    // XP2 declaration 0x231beb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
