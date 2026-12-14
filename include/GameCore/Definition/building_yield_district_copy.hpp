#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_YieldDistrictCopy : public IProperties {
public:
    const Yield* m_NewYieldTypeReference{};
    const Yield* m_OldYieldTypeReference{};

    // Linux XP2 RVA 0x2869a80
    [[nodiscard]] const Yield* GetNewYieldTypeReference() const { return m_NewYieldTypeReference; }
    // Linux XP2 RVA 0x2869a70
    [[nodiscard]] const Yield* GetOldYieldTypeReference() const { return m_OldYieldTypeReference; }

public:
    // XP2 declaration 0x21ee8f0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21ee910
    void SetNewYieldType(const char * newYieldType);
    // XP2 declaration 0x21ee930
    void SetOldYieldType(const char * oldYieldType);
    // XP2 declaration 0x2227fa0
    static void Construct();
    // XP2 declaration 0x2228020
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22797c0
    // XP2 declaration 0x2279800
    void Destruct();
    // XP2 declaration 0x2286db0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2287cc0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2287cf0
    void SetNewYieldTypeReference(const GameCore::Definition::Yield * newYieldTypeReference);
    // XP2 declaration 0x2287d20
    void SetOldYieldTypeReference(const GameCore::Definition::Yield * oldYieldTypeReference);
    // XP2 declaration 0x22b3720
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b0e0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
