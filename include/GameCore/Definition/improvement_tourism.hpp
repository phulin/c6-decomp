#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_Tourism : public IProperties {
public:
    std::string m_ImprovementType{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    std::string m_TourismSource{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_ScalingFactor{};
    const Improvement* m_ImprovementReference{};

    // Linux XP2 RVA 0x2288860
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223c150
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22df1e0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x21d5e70
    [[nodiscard]] std::int32_t GetScalingFactor() const { return m_ScalingFactor; }
    // Linux XP2 RVA 0x223c160
    void SetScalingFactor(std::int32_t scalingFactor) { m_ScalingFactor = scalingFactor; }
    // Linux XP2 RVA 0x21d6290
    [[nodiscard]] const Improvement* GetImprovementReference() const { return m_ImprovementReference; }
    // Linux XP2 RVA 0x2298bd0
    void SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }
    // Linux XP2 RVA 0x2298c00
    void SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
    // Linux XP2 RVA 0x2298c30
    void SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};

    // Linux XP2 RVA 0x28831d0
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x28831e0
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }

    std::uint32_t m_ImprovementTypeHash{};
    std::uint32_t m_TourismSourceHash{};

    // Linux XP2 RVA 0x21d5e60
    [[nodiscard]] std::uint32_t GetTourismSourceHash() const { return m_TourismSourceHash; }
    // Linux XP2 RVA 0x22df710
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ImprovementTypeHash; }

    void SetImprovementType(const char * improvementType);
    void SetPrereqCivic(const char * prereqCivic);
    void SetPrereqTech(const char * prereqTech);
    void SetTourismSource(const char * tourismSource);
    // XP2 declaration 0x223c0c0
    static void Construct();
    // XP2 declaration 0x227d770
    // XP2 declaration 0x227d7b0
    void Destruct();
    // XP2 declaration 0x231caf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
