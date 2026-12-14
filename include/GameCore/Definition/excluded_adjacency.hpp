#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class ExcludedAdjacency : public IProperties {
public:
    std::string m_TraitType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2292820
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2233010
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c9ce0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2292840
    void SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }

    std::string m_YieldChangeId{};
    const Trait* m_TraitReference{};

    // Linux XP2 RVA 0x2a414b0
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }
    // Linux XP2 RVA 0x2a41490
    [[nodiscard]] const char* GetYieldChangeId() const { return m_YieldChangeId.c_str(); }

    void SetTraitType(const char * traitType);
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x2232fb0
    static void Construct();
    // XP2 declaration 0x227bb00
    // XP2 declaration 0x227bb30
    void Destruct();
    // XP2 declaration 0x231be90
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
