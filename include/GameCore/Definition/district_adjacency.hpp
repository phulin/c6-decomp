#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class District_Adjacency : public IProperties {
public:
    const Adjacency_YieldChange* m_YieldChangeReference{};

    // Linux XP2 RVA 0x21d5820
    [[nodiscard]] const Adjacency_YieldChange* GetYieldChangeReference() const { return m_YieldChangeReference; }

public:
    // XP2 declaration 0x21f5460
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f5480
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x2230220
    static void Construct();
    // XP2 declaration 0x2230280
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227b0f0
    // XP2 declaration 0x227b120
    void Destruct();
    // XP2 declaration 0x228d610
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228faa0
    void SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
    // XP2 declaration 0x22c3350
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ba60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
