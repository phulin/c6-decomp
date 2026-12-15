#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_Tourism : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ImprovementTypeHash{};
    std::uint32_t m_TourismSourceHash{};
    std::int32_t m_ScalingFactor{};
    std::string m_ImprovementType{};
    std::string m_TourismSource{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    const Improvement* m_ImprovementReference{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::int32_t GetScalingFactor() const;
    void SetScalingFactor(std::int32_t scalingFactor);
    [[nodiscard]] const Improvement* GetImprovementReference() const;
    void SetImprovementReference(const Improvement* improvementReference);
    void SetPrereqCivicReference(const Civic* prereqCivicReference);
    void SetPrereqTechReference(const Technology* prereqTechReference);

    [[nodiscard]] const Civic* GetPrereqCivicReference() const;
    [[nodiscard]] const Technology* GetPrereqTechReference() const;

    [[nodiscard]] std::uint32_t GetTourismSourceHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetImprovementType(const char * improvementType);
    void SetPrereqCivic(const char * prereqCivic);
    void SetPrereqTech(const char * prereqTech);
    void SetTourismSource(const char * tourismSource);
    Improvement_Tourism();
    ~Improvement_Tourism() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
