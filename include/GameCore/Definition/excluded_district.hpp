#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class ExcludedDistrict : public IProperties {
public:
    std::string m_DistrictType{};
    std::string m_TraitType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x228e440
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2233180
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c9fe0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2292890
    void SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }

    const Trait* m_TraitReference{};

    // Linux XP2 RVA 0x2ae4820
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }

    void SetDistrictType(const char * districtType);
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2233120
    static void Construct();
    // XP2 declaration 0x227bb50
    // XP2 declaration 0x227bb80
    void Destruct();
    // XP2 declaration 0x231bea0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
