#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class StartBiasFeature : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetTier(std::int32_t tier);
    void SetCivilizationReference(const Civilization* civilizationReference);
    void SetFeatureReference(const Feature* featureReference);

    void SetCivilizationType(const char * civilizationType);
    void SetFeatureType(const char * featureType);
    StartBiasFeature();
    virtual ~StartBiasFeature();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const Civilization* civilization_reference() const;
    [[nodiscard]] const Feature* feature_reference() const;
private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_CivilizationTypeHash;  // 0x18
    std::int32_t m_Tier;  // 0x1c
    std::string m_CivilizationType;  // 0x20
    std::string m_FeatureType;  // 0x28
    const Civilization* m_CivilizationReference;  // 0x30
    const Feature* m_FeatureReference;  // 0x38
};

} // namespace GameCore::Definition
