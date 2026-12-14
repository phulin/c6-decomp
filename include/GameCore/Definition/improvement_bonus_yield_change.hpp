#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_BonusYieldChange : public IProperties {
public:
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

public:
    // XP2 declaration 0x21ffd70
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x21ffd90
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x21ffdf0
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x21ffe50
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x223b920
    static void Construct();
    // XP2 declaration 0x223b9b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223b9c0
    void SetBonusYieldChange(int32_t bonusYieldChange);
    // XP2 declaration 0x223b9d0
    void SetId(int32_t id);
    // XP2 declaration 0x227d670
    // XP2 declaration 0x227d6b0
    void Destruct();
    // XP2 declaration 0x22970b0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298a70
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2298aa0
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2298ad0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2298b00
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22de390
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ca70
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
