#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_Tourism : public IProperties {
public:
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

public:
    // XP2 declaration 0x21d5e70
    int32_t GetScalingFactor() const;
    // XP2 declaration 0x21d6290
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2200270
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x22002b0
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2200310
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2200370
    void SetTourismSource(const char * tourismSource);
    // XP2 declaration 0x223c0c0
    static void Construct();
    // XP2 declaration 0x223c150
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223c160
    void SetScalingFactor(int32_t scalingFactor);
    // XP2 declaration 0x227d770
    // XP2 declaration 0x227d7b0
    void Destruct();
    // XP2 declaration 0x2288860
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298bd0
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2298c00
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2298c30
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x22df1e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231caf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cb20
    const char * GetTypeName() const;
};
}
