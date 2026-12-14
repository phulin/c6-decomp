#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Leader : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::int32_t m_SameSexPercentage{};
    std::int32_t m_SceneLayers{};
    bool m_IsBarbarianLeader{};
    ReligionReferenceCollection m_ReligionCollection{};

    // Linux XP2 RVA 0x2282d80
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223da40
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e2270
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2104020
    [[nodiscard]] bool IsIsBarbarianLeader() const { return m_IsBarbarianLeader; }
    // Linux XP2 RVA 0x223da50
    void SetIsIsBarbarianLeader(bool isBarbarianLeader) { m_IsBarbarianLeader = isBarbarianLeader; }
    // Linux XP2 RVA 0x223da60
    void SetSameSexPercentage(std::int32_t sameSexPercentage) { m_SameSexPercentage = sameSexPercentage; }
    // Linux XP2 RVA 0x223da70
    void SetSceneLayers(std::int32_t sceneLayers) { m_SceneLayers = sceneLayers; }
    // Linux XP2 RVA 0x2299330
    void SetCivilizationCollection(CivilizationReferenceCollection&& civilizationCollection) { m_CivilizationCollection = std::move(civilizationCollection); }
    // Linux XP2 RVA 0x22993f0
    void SetInheritLeaderReference(const Leader* inheritLeaderReference) { m_InheritLeaderReference = inheritLeaderReference; }
    // Linux XP2 RVA 0x22996d0
    void SetPreferredAgendaCollection(AgendaPreferredLeaderReferenceCollection&& preferredAgendaCollection) { m_PreferredAgendaCollection = std::move(preferredAgendaCollection); }
    // Linux XP2 RVA 0x217a460
    [[nodiscard]] const ReligionReferenceCollection& GetReligionCollection() const { return m_ReligionCollection; }
    // Linux XP2 RVA 0x2299790
    void SetReligionCollection(ReligionReferenceCollection&& religionCollection) { m_ReligionCollection = std::move(religionCollection); }
    // Linux XP2 RVA 0x22997c0
    void SetTraitCollection(TraitReferenceCollection&& traitCollection) { m_TraitCollection = std::move(traitCollection); }

    std::string m_LeaderType{};
    std::string m_Name{};
    std::string m_Sex{};
    DefinitionReferenceCollection<Civilization> m_CivilizationCollection{};
    const Leader* m_InheritLeaderReference{};
    DefinitionReferenceCollection<AgendaPreferredLeader> m_PreferredAgendaCollection{};
    DefinitionReferenceCollection<Trait> m_TraitCollection{};

    // Linux XP2 RVA 0x21043a0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetCivilizationCollection() const { return m_CivilizationCollection; }
    // Linux XP2 RVA 0x214f690
    [[nodiscard]] const Leader* GetInheritLeaderReference() const { return m_InheritLeaderReference; }
    // Linux XP2 RVA 0x1fcc310
    [[nodiscard]] const char* GetLeaderType() const { return m_LeaderType.c_str(); }
    // Linux XP2 RVA 0x2792a40
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x29fbc40
    [[nodiscard]] const DefinitionReferenceCollection<AgendaPreferredLeader>& GetPreferredAgendaCollection() const { return m_PreferredAgendaCollection; }
    // Linux XP2 RVA 0x242a3d0
    [[nodiscard]] const char* GetSex() const { return m_Sex.c_str(); }
    // Linux XP2 RVA 0x2425a40
    [[nodiscard]] const DefinitionReferenceCollection<Trait>& GetTraitCollection() const { return m_TraitCollection; }
    // Linux XP2 RVA 0x231ccc0
    [[nodiscard]] const char* GetTypeName() const { return m_LeaderType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_LeaderTypeHash{};

    // Linux XP2 RVA 0x2104030
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2426500
    [[nodiscard]] std::uint32_t GetLeaderTypeHash() const { return m_LeaderTypeHash; }
    // Linux XP2 RVA 0x22e2790
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_LeaderTypeHash; }

    // XP2 declaration 0x214f660
    const char * GetOperationList() const;
    // XP2 declaration 0x2201350
    void SetInheritFrom(const char * inheritFrom);
    // XP2 declaration 0x22013b0
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x22013f0
    void SetName(const char * name);
    // XP2 declaration 0x2201410
    void SetOperationList(const char * operationList);
    // XP2 declaration 0x2201470
    void SetSex(const char * sex);
    // XP2 declaration 0x223d960
    static void Construct();
    // XP2 declaration 0x227db30
    // XP2 declaration 0x227dbb0
    void Destruct();
    // XP2 declaration 0x231cc90
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
