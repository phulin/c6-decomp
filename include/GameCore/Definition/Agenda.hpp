#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Agenda : public IProperties {

public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_AgendaTypeHash{};
    std::string m_AgendaType{};
    std::string m_Description{};
    std::string m_Name{};
    std::optional<std::string> m_OperationList{};
    DefinitionReferenceCollection<Agenda> m_FirstExclusions{};
    DefinitionReferenceCollection<RandomAgenda> m_RandomAgendaCollection{};
    DefinitionReferenceCollection<Agenda> m_SecondExclusions{};
    TraitReferenceCollection m_TraitCollection{};

    void SetCollectionIndex(std::uint32_t index);
    void SetRandomAgendaCollection(RandomAgendaReferenceCollection&& randomAgendaCollection);
    void SetSecondExclusions(AgendaReferenceCollection&& secondExclusions);
    [[nodiscard]] const TraitReferenceCollection& GetTraitCollection() const;
    void SetTraitCollection(TraitReferenceCollection&& traitCollection);

    [[nodiscard]] const char* GetAgendaType() const;
    [[nodiscard]] const DefinitionReferenceCollection<Agenda>& GetFirstExclusions() const;
    [[nodiscard]] const DefinitionReferenceCollection<RandomAgenda>& GetRandomAgendaCollection() const;
    [[nodiscard]] const DefinitionReferenceCollection<Agenda>& GetSecondExclusions() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

public:
    int32_t GetDatabaseRowId() const;
    const char * GetOperationList() const;
    void SetAgendaType(const char * agendaType);
    void SetDescription(const char * description);
    void SetName(const char * name);
    void SetOperationList(const char * operationList);
    Agenda();
    void SetDatabaseRowId(int32_t rowId);
    ~Agenda() override;
    void SetFirstExclusions(GameCore::Definition::AgendaReferenceCollection && firstExclusions);
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetName() const;
};
}
