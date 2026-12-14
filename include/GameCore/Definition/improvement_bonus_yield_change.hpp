#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_BonusYieldChange : public IProperties {
public:
    std::string m_ImprovementType{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    std::string m_YieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_Id{};
    const Improvement* m_ImprovementReference{};

    // Linux XP2 RVA 0x22970b0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223b9b0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22de390
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x223b9c0
    void SetBonusYieldChange(std::int32_t bonusYieldChange) { m_BonusYieldChange = bonusYieldChange; }
    // Linux XP2 RVA 0x223b9d0
    void SetId(std::int32_t id) { m_Id = id; }
    // Linux XP2 RVA 0x2298a70
    void SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }
    // Linux XP2 RVA 0x2298aa0
    void SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
    // Linux XP2 RVA 0x2298ad0
    void SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
    // Linux XP2 RVA 0x2298b00
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2a41520
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x2a41500
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x2a414f0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_BonusYieldChange{};

    // Linux XP2 RVA 0x2a41510
    [[nodiscard]] std::int32_t GetBonusYieldChange() const { return m_BonusYieldChange; }

    void SetImprovementType(const char * improvementType);
    void SetPrereqCivic(const char * prereqCivic);
    void SetPrereqTech(const char * prereqTech);
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x223b920
    static void Construct();
    // XP2 declaration 0x227d670
    // XP2 declaration 0x227d6b0
    void Destruct();
    // XP2 declaration 0x231ca70
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
