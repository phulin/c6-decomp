#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GreatPersonClass : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x2287690
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22377b0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d7810
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22377c0
    void SetIsAvailableInTimeline(bool availableInTimeline) { m_AvailableInTimeline = availableInTimeline; }
    // Linux XP2 RVA 0x22377d0
    void SetIsGenerateDuplicateIndividuals(bool generateDuplicateIndividuals) { m_GenerateDuplicateIndividuals = generateDuplicateIndividuals; }
    // Linux XP2 RVA 0x22377e0
    void SetMaxPlayerInstances(const std::optional<std::int32_t>& maxPlayerInstances) { m_MaxPlayerInstances = maxPlayerInstances; }
    // Linux XP2 RVA 0x2295b80
    void SetDistrictReference(const District* districtReference) { m_DistrictReference = districtReference; }
    // Linux XP2 RVA 0x2295e60
    void SetExclusionReference(ExcludedGreatPersonClassReferenceCollection&& exclusionReference) { m_ExclusionReference = std::move(exclusionReference); }
    // Linux XP2 RVA 0x2295f20
    void SetPseudoYieldReference(const PseudoYield* pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }
    // Linux XP2 RVA 0x2295f50
    void SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }

    std::optional<std::int32_t> m_MaxPlayerInstances{};
    std::string m_GreatPersonClassType{};
    std::string m_Name{};
    bool m_AvailableInTimeline{};
    bool m_GenerateDuplicateIndividuals{};
    const District* m_DistrictReference{};
    DefinitionReferenceCollection<ExcludedGreatPersonClass> m_ExclusionReference{};
    const PseudoYield* m_PseudoYieldReference{};
    const Unit* m_UnitReference{};

    // Linux XP2 RVA 0x29d4110
    [[nodiscard]] const District* GetDistrictReference() const { return m_DistrictReference; }
    // Linux XP2 RVA 0x29d3cc0
    [[nodiscard]] const DefinitionReferenceCollection<ExcludedGreatPersonClass>& GetExclusionReference() const { return m_ExclusionReference; }
    // Linux XP2 RVA 0x26d76d0
    [[nodiscard]] const char* GetGreatPersonClassType() const { return m_GreatPersonClassType.c_str(); }
    // Linux XP2 RVA 0x2127c60
    [[nodiscard]] std::optional<std::int32_t> GetMaxPlayerInstances() const { return m_MaxPlayerInstances; }
    // Linux XP2 RVA 0x28e11b0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x20ddcd0
    [[nodiscard]] const PseudoYield* GetPseudoYieldReference() const { return m_PseudoYieldReference; }
    // Linux XP2 RVA 0x20e2c60
    [[nodiscard]] const char* GetTypeName() const { return m_GreatPersonClassType.c_str(); }
    // Linux XP2 RVA 0x29d3d30
    [[nodiscard]] const Unit* GetUnitReference() const { return m_UnitReference; }
    // Linux XP2 RVA 0x27581d0
    [[nodiscard]] bool IsAvailableInTimeline() const { return m_AvailableInTimeline; }
    // Linux XP2 RVA 0x29d41b0
    [[nodiscard]] bool IsGenerateDuplicateIndividuals() const { return m_GenerateDuplicateIndividuals; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatPersonClassTypeHash{};
    std::uint32_t m_UnitTypeHash{};

    // Linux XP2 RVA 0x20a1080
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x29393b0
    [[nodiscard]] std::uint32_t GetGreatPersonClassTypeHash() const { return m_GreatPersonClassTypeHash; }
    // Linux XP2 RVA 0x20e2d20
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GreatPersonClassTypeHash; }
    // Linux XP2 RVA 0x2429d60
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const { return m_UnitTypeHash; }

    // XP2 declaration 0x21fc200
    void SetActionIcon(const char * actionIcon);
    // XP2 declaration 0x21fc220
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21fc240
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x21fc280
    void SetIconString(const char * iconString);
    // XP2 declaration 0x21fc2a0
    void SetName(const char * name);
    // XP2 declaration 0x21fc2c0
    void SetPseudoYieldType(const char * pseudoYieldType);
    // XP2 declaration 0x21fc320
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x22376a0
    static void Construct();
    // XP2 declaration 0x227cb90
    // XP2 declaration 0x227cc00
    void Destruct();
    // XP2 declaration 0x231c6d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2c970d0
    const char * GetIconString() const;
};
}
