#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Leader : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_LeaderTypeHash{};
    std::int32_t m_SameSexPercentage{};
    std::int32_t m_SceneLayers{};
    std::string m_LeaderType{};
    std::string m_Name{};
    std::string m_Sex{};
    std::optional<std::string> m_InheritFrom{};
    std::optional<std::string> m_OperationList{};
    bool m_IsBarbarianLeader{};
    DefinitionReferenceCollection<Civilization> m_CivilizationCollection{};
    const Leader* m_InheritLeaderReference{};
    DefinitionReferenceCollection<AgendaPreferredLeader> m_PreferredAgendaCollection{};
    ReligionReferenceCollection m_ReligionCollection{};
    DefinitionReferenceCollection<Trait> m_TraitCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] bool IsIsBarbarianLeader() const;
    void SetIsIsBarbarianLeader(bool isBarbarianLeader);
    void SetSameSexPercentage(std::int32_t sameSexPercentage);
    void SetSceneLayers(std::int32_t sceneLayers);
    void SetCivilizationCollection(CivilizationReferenceCollection&& civilizationCollection);
    void SetInheritLeaderReference(const Leader* inheritLeaderReference);
    void SetPreferredAgendaCollection(AgendaPreferredLeaderReferenceCollection&& preferredAgendaCollection);
    [[nodiscard]] const ReligionReferenceCollection& GetReligionCollection() const;
    void SetReligionCollection(ReligionReferenceCollection&& religionCollection);
    void SetTraitCollection(TraitReferenceCollection&& traitCollection);

    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetCivilizationCollection() const;
    [[nodiscard]] const Leader* GetInheritLeaderReference() const;
    [[nodiscard]] const char* GetLeaderType() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const DefinitionReferenceCollection<AgendaPreferredLeader>& GetPreferredAgendaCollection() const;
    [[nodiscard]] const char* GetSex() const;
    [[nodiscard]] const DefinitionReferenceCollection<Trait>& GetTraitCollection() const;
    [[nodiscard]] const char* GetTypeName() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetLeaderTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    const char * GetOperationList() const;
    void SetInheritFrom(const char * inheritFrom);
    void SetLeaderType(const char * leaderType);
    void SetName(const char * name);
    void SetOperationList(const char * operationList);
    void SetSex(const char * sex);
    Leader();
    ~Leader() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
