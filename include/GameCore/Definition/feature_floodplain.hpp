#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Feature_Floodplain : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_FeatureTypeHash{};
    std::string m_FeatureType{};

    // Linux XP2 RVA 0x2234b30
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22cb710
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22cbc40
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_FeatureTypeHash; }

    void SetFeatureType(const char * featureType);
    Feature_Floodplain();
    ~Feature_Floodplain() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
