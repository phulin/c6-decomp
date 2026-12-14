#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GreatWork : public IProperties {
public:
    std::string m_GreatWorkObjectType{};
    std::string m_GreatWorkType{};
    std::string m_Name{};
    std::optional<std::string> m_GreatPersonIndividualType{};
    const Era* m_EraReference{};
    const GreatWorkObjectType* m_GreatWorkObjectReference{};
    DefinitionReferenceCollection<GreatWork_YieldChange> m_YieldChanges{};

    // Linux XP2 RVA 0x2059230
    [[nodiscard]] const Era* GetEraReference() const { return m_EraReference; }
    // Linux XP2 RVA 0x2869c90
    [[nodiscard]] const char* GetGreatPersonIndividualType() const { return m_GreatPersonIndividualType ? m_GreatPersonIndividualType->c_str() : nullptr; }
    // Linux XP2 RVA 0x203b8f0
    [[nodiscard]] const GreatWorkObjectType* GetGreatWorkObjectReference() const { return m_GreatWorkObjectReference; }
    // Linux XP2 RVA 0x2869ba0
    [[nodiscard]] const char* GetGreatWorkObjectType() const { return m_GreatWorkObjectType.c_str(); }
    // Linux XP2 RVA 0x264ce80
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x231c770
    [[nodiscard]] const char* GetTypeName() const { return m_GreatWorkType.c_str(); }
    // Linux XP2 RVA 0x20592c0
    [[nodiscard]] const DefinitionReferenceCollection<GreatWork_YieldChange>& GetYieldChanges() const { return m_YieldChanges; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatWorkObjectTypeHash{};
    std::uint32_t m_GreatWorkTypeHash{};
    std::int32_t m_Tourism{};

    // Linux XP2 RVA 0x264cd10
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x264cd00
    [[nodiscard]] std::uint32_t GetGreatWorkObjectTypeHash() const { return m_GreatWorkObjectTypeHash; }
    // Linux XP2 RVA 0x297aa30
    [[nodiscard]] std::uint32_t GetGreatWorkTypeHash() const { return m_GreatWorkTypeHash; }
    // Linux XP2 RVA 0x2059310
    [[nodiscard]] std::int32_t GetTourism() const { return m_Tourism; }
    // Linux XP2 RVA 0x22d8d70
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GreatWorkTypeHash; }

};
}
