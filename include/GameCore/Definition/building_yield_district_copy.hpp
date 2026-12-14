#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Building_YieldDistrictCopy : public IProperties {
public:
    std::string m_BuildingType{};
    std::string m_NewYieldType{};
    std::string m_OldYieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Building* m_BuildingReference{};

    // Linux XP2 RVA 0x2286db0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2228020
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b3720
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2287cc0
    void SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }
    // Linux XP2 RVA 0x2287cf0
    void SetNewYieldTypeReference(const Yield* newYieldTypeReference) { m_NewYieldTypeReference = newYieldTypeReference; }
    // Linux XP2 RVA 0x2287d20
    void SetOldYieldTypeReference(const Yield* oldYieldTypeReference) { m_OldYieldTypeReference = oldYieldTypeReference; }

    const Yield* m_NewYieldTypeReference{};
    const Yield* m_OldYieldTypeReference{};

    // Linux XP2 RVA 0x2869a80
    [[nodiscard]] const Yield* GetNewYieldTypeReference() const { return m_NewYieldTypeReference; }
    // Linux XP2 RVA 0x2869a70
    [[nodiscard]] const Yield* GetOldYieldTypeReference() const { return m_OldYieldTypeReference; }

    void SetBuildingType(const char * buildingType);
    void SetNewYieldType(const char * newYieldType);
    void SetOldYieldType(const char * oldYieldType);
    // XP2 declaration 0x2227fa0
    static void Construct();
    // XP2 declaration 0x22797c0
    // XP2 declaration 0x2279800
    void Destruct();
    // XP2 declaration 0x231b0e0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
