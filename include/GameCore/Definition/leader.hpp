#pragma once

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

};
}
