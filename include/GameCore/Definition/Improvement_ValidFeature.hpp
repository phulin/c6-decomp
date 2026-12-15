#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {
class Improvement_ValidFeature : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_FeatureType{};
    std::string m_ImprovementType{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    const Feature* m_FeatureReference{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetFeatureReference(const Feature* featureReference);
    void SetPrereqCivicReference(const Civic* prereqCivicReference);
    void SetPrereqTechReference(const Technology* prereqTechReference);

    [[nodiscard]] const char* GetFeatureType() const;
    [[nodiscard]] const char* GetImprovementType() const;
    [[nodiscard]] const char* GetPrereqCivic() const;
    [[nodiscard]] const Civic* GetPrereqCivicReference() const;
    [[nodiscard]] const char* GetPrereqTech() const;
    [[nodiscard]] const Technology* GetPrereqTechReference() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;

    void SetFeatureType(const char * featureType);
    void SetImprovementType(const char * improvementType);
    void SetPrereqCivic(const char * prereqCivic);
    void SetPrereqTech(const char * prereqTech);
    Improvement_ValidFeature();
    ~Improvement_ValidFeature() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
