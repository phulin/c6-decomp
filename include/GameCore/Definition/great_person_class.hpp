#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GreatPersonClass : public IProperties {
public:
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

};
}
