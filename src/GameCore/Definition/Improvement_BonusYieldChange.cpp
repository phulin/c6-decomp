#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ffd70
void Improvement_BonusYieldChange::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x21ffd90
void Improvement_BonusYieldChange::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21ffdf0
void Improvement_BonusYieldChange::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21ffe50
void Improvement_BonusYieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x223b920
Improvement_BonusYieldChange::Improvement_BonusYieldChange() = default;

// Linux XP2 RVA 0x227d670
// Linux XP2 RVA 0x227d6b0
Improvement_BonusYieldChange::~Improvement_BonusYieldChange() = default;

// Linux XP2 RVA 0x231ca70
void Improvement_BonusYieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22970b0
    [[nodiscard]] std::int32_t Improvement_BonusYieldChange::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223b9b0
    void Improvement_BonusYieldChange::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22de390
    void Improvement_BonusYieldChange::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x223b9c0
    void Improvement_BonusYieldChange::SetBonusYieldChange(std::int32_t bonusYieldChange) { m_BonusYieldChange = bonusYieldChange; }

    // Linux XP2 RVA 0x223b9d0
    void Improvement_BonusYieldChange::SetId(std::int32_t id) { m_Id = id; }

    // Linux XP2 RVA 0x2298a70
    void Improvement_BonusYieldChange::SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }

    // Linux XP2 RVA 0x2298aa0
    void Improvement_BonusYieldChange::SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

    // Linux XP2 RVA 0x2298ad0
    void Improvement_BonusYieldChange::SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    // Linux XP2 RVA 0x2298b00
    void Improvement_BonusYieldChange::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x2a41520
    [[nodiscard]] const Civic* Improvement_BonusYieldChange::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    // Linux XP2 RVA 0x2a41500
    [[nodiscard]] const Technology* Improvement_BonusYieldChange::GetPrereqTechReference() const { return m_PrereqTechReference; }

    // Linux XP2 RVA 0x2a414f0
    [[nodiscard]] const Yield* Improvement_BonusYieldChange::GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x2a41510
    [[nodiscard]] std::int32_t Improvement_BonusYieldChange::GetBonusYieldChange() const { return m_BonusYieldChange; }

}
