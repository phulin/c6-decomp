#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Yield : public IProperties {
public:
    std::string m_IconString{};
    std::string m_Name{};
    std::string m_YieldType{};

    // Linux XP2 RVA 0x2bcd380
    [[nodiscard]] const char* GetIconString() const { return m_IconString.c_str(); }
    // Linux XP2 RVA 0x21e3ab0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x20e2bf0
    [[nodiscard]] const char* GetTypeName() const { return m_YieldType.c_str(); }
    // Linux XP2 RVA 0x1fe47c0
    [[nodiscard]] const char* GetYieldType() const { return m_YieldType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_YieldTypeHash{};

    // Linux XP2 RVA 0x1fe51e0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x1ff73b0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_YieldTypeHash; }
    // Linux XP2 RVA 0x24295a0
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

public:
    // XP2 declaration 0x206f3a0
    float GetDefaultValue() const;
    // XP2 declaration 0x2110120
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x221f7d0
    void SetIconString(const char * iconString);
    // XP2 declaration 0x221f7f0
    void SetName(const char * name);
    // XP2 declaration 0x221f810
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2277a70
    static void Construct();
    // XP2 declaration 0x2277b20
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2277b30
    void SetDefaultValue(float defaultValue);
    // XP2 declaration 0x2277b40
    void SetOccupiedCityChange(float occupiedCityChange);
    // XP2 declaration 0x2281e60
    // XP2 declaration 0x2281ec0
    void Destruct();
    // XP2 declaration 0x231a190
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231f490
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2325830
    void SetFeatureChange_Refs(GameCore::Definition::Feature_YieldChangeReferenceCollection && featureChange_Refs);
    // XP2 declaration 0x2325860
    void SetImprovementChange_Refs(GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs);
    // XP2 declaration 0x2325890
    void SetResourceChange_Refs(GameCore::Definition::Resource_YieldChangeReferenceCollection && resourceChange_Refs);
    // XP2 declaration 0x2325b70
    void SetTerrainChange_Refs(GameCore::Definition::Terrain_YieldChangeReferenceCollection && terrainChange_Refs);
};
}
