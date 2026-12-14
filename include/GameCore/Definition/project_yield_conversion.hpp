#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Project_YieldConversion : public IProperties {
public:
    std::string m_ProjectType{};
    std::string m_YieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Project* m_ProjectReference{};

    // Linux XP2 RVA 0x229b4f0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2243e50
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f3ab0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2243e60
    void SetPercentOfProductionRate(std::int32_t percentOfProductionRate) { m_PercentOfProductionRate = percentOfProductionRate; }
    // Linux XP2 RVA 0x229be60
    void SetProjectReference(const Project* projectReference) { m_ProjectReference = projectReference; }
    // Linux XP2 RVA 0x229be90
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x285f780
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_PercentOfProductionRate{};

    // Linux XP2 RVA 0x285f790
    [[nodiscard]] std::int32_t GetPercentOfProductionRate() const { return m_PercentOfProductionRate; }

    void SetProjectType(const char * projectType);
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2243df0
    static void Construct();
    // XP2 declaration 0x227ef00
    // XP2 declaration 0x227ef30
    void Destruct();
    // XP2 declaration 0x231d6c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
