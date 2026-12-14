#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Project_YieldConversion : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x285f780
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_PercentOfProductionRate{};

    // Linux XP2 RVA 0x285f790
    [[nodiscard]] std::int32_t GetPercentOfProductionRate() const { return m_PercentOfProductionRate; }

public:
    // XP2 declaration 0x2207400
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2207420
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2243df0
    static void Construct();
    // XP2 declaration 0x2243e50
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2243e60
    void SetPercentOfProductionRate(int32_t percentOfProductionRate);
    // XP2 declaration 0x227ef00
    // XP2 declaration 0x227ef30
    void Destruct();
    // XP2 declaration 0x229b4f0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229be60
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x229be90
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22f3ab0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d6c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
