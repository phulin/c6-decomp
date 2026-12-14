#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class District_Adjacency : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_DistrictType;
    std::string m_YieldChangeId;
    const Adjacency_YieldChange* m_YieldChangeReference{};

    District_Adjacency();
    ~District_Adjacency() override;

    // Linux XP2 RVA 0x21d5820
    [[nodiscard]] const Adjacency_YieldChange* GetYieldChangeReference() const { return m_YieldChangeReference; }

    void SetDistrictType(const char * districtType);
    void SetYieldChangeId(const char * yieldChangeId);
    void SetDatabaseRowId(int32_t rowId);
    int32_t GetDatabaseRowId() const;
    void SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
    void SetCollectionIndex(uint32_t index);
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
