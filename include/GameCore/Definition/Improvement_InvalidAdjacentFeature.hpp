#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_InvalidAdjacentFeature : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_FeatureType{};
    std::string m_ImprovementType{};
    const Feature* m_FeatureReference{};
    const Improvement* m_ImprovementReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetFeatureReference(const Feature* featureReference);
    void SetImprovementReference(const Improvement* improvementReference);

    [[nodiscard]] const Feature* GetFeatureReference() const;

    void SetFeatureType(const char * featureType);
    void SetImprovementType(const char * improvementType);
    Improvement_InvalidAdjacentFeature();
    ~Improvement_InvalidAdjacentFeature() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
