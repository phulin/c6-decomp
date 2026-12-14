#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Leader : public IProperties {
public:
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

public:
    // XP2 declaration 0x2104020
    bool IsIsBarbarianLeader() const;
    // XP2 declaration 0x214f660
    const char * GetOperationList() const;
    // XP2 declaration 0x217a460
    const GameCore::Definition::ReligionReferenceCollection & GetReligionCollection() const;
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
    // XP2 declaration 0x223da40
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223da50
    void SetIsIsBarbarianLeader(bool isBarbarianLeader);
    // XP2 declaration 0x223da60
    void SetSameSexPercentage(int32_t sameSexPercentage);
    // XP2 declaration 0x223da70
    void SetSceneLayers(int32_t sceneLayers);
    // XP2 declaration 0x227db30
    // XP2 declaration 0x227dbb0
    void Destruct();
    // XP2 declaration 0x2282d80
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299330
    void SetCivilizationCollection(GameCore::Definition::CivilizationReferenceCollection && civilizationCollection);
    // XP2 declaration 0x22993f0
    void SetInheritLeaderReference(const GameCore::Definition::Leader * inheritLeaderReference);
    // XP2 declaration 0x22996d0
    void SetPreferredAgendaCollection(GameCore::Definition::AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection);
    // XP2 declaration 0x2299790
    void SetReligionCollection(GameCore::Definition::ReligionReferenceCollection && religionCollection);
    // XP2 declaration 0x22997c0
    void SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection);
    // XP2 declaration 0x22e2270
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cc90
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
