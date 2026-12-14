#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class MutuallyExclusiveDistrict : public IProperties {
public:
    std::string m_District{};
    std::string m_MutuallyExclusiveDistrict{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const District* m_DistrictReference{};

    // Linux XP2 RVA 0x228eb40
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223f7c0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e8b30
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2299eb0
    void SetDistrictReference(const District* districtReference) { m_DistrictReference = districtReference; }
    // Linux XP2 RVA 0x2299ee0
    void SetMutuallyExclusiveDistrictReference(const District* mutuallyExclusiveDistrictReference) { m_MutuallyExclusiveDistrictReference = mutuallyExclusiveDistrictReference; }

    const District* m_MutuallyExclusiveDistrictReference{};

    // Linux XP2 RVA 0x285fcd0
    [[nodiscard]] const District* GetMutuallyExclusiveDistrictReference() const { return m_MutuallyExclusiveDistrictReference; }

    void SetDistrict(const char * district);
    void SetMutuallyExclusiveDistrict(const char * mutuallyExclusiveDistrict);
    // XP2 declaration 0x223f760
    static void Construct();
    // XP2 declaration 0x227e1d0
    // XP2 declaration 0x227e200
    void Destruct();
    // XP2 declaration 0x231d0e0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
