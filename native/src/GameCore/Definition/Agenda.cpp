#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Agenda.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21040b0
uint32 GameCore::Definition::Agenda::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x210b400
int32 GameCore::Definition::Agenda::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2115210
uint32 GameCore::Definition::Agenda::GetTypeHash() const {
    return m_AgendaTypeHash;
}

// Linux XP2 RVA 0x2220850
void GameCore::Definition::Agenda::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22a6e30
void GameCore::Definition::Agenda::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fce7f0
const char * Agenda::GetAgendaType() const { return m_AgendaType.c_str(); }

// Linux XP2 RVA 0x214f8a0
const char * Agenda::GetOperationList() const {
    return m_OperationList.IsValid() ? m_OperationList.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x21e7f80
void Agenda::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
        m_AgendaTypeHash = GameCore::Utilities::MakeHash(agendaType);
    } else {
        m_AgendaType.Empty();
        m_AgendaTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21e7fc0
void Agenda::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21e7fe0
void Agenda::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21e8000
void Agenda::SetOperationList(const char * operationList) {
    if (operationList) m_OperationList = operationList;
    else m_OperationList.Clear();
}

// Linux XP2 RVA 0x2282510
void Agenda::SetFirstExclusions(GameCore::Definition::AgendaReferenceCollection && firstExclusions) {
    m_FirstExclusions = std::move(firstExclusions);
}

// Linux XP2 RVA 0x231a990
void Agenda::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231a9c0
const char * Agenda::GetTypeName() const {
    return m_AgendaType.c_str();
}

// Linux XP2 RVA 0x26ae8e0
const char * Agenda::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2220790
Agenda::Agenda() = default;

// Linux XP2 RVA 0x2278180
// Linux XP2 RVA 0x22781f0
Agenda::~Agenda() = default;

// Linux XP2 RVA 0x2b35380
const AgendaReferenceCollection & Agenda::GetFirstExclusions() const {
    return m_FirstExclusions;
}

// Linux XP2 RVA 0x29fbb30
const RandomAgendaReferenceCollection & Agenda::GetRandomAgendaCollection() const {
    return m_RandomAgendaCollection;
}

// Linux XP2 RVA 0x2282890
void Agenda::SetRandomAgendaCollection(RandomAgendaReferenceCollection && randomAgendaCollection) {
    m_RandomAgendaCollection = std::move(randomAgendaCollection);
}

// Linux XP2 RVA 0x2b35390
const AgendaReferenceCollection & Agenda::GetSecondExclusions() const {
    return m_SecondExclusions;
}

// Linux XP2 RVA 0x2282950
void Agenda::SetSecondExclusions(AgendaReferenceCollection && secondExclusions) {
    m_SecondExclusions = std::move(secondExclusions);
}

// Linux XP2 RVA 0x2915650
const TraitReferenceCollection & Agenda::GetTraitCollection() const {
    return m_TraitCollection;
}

// Linux XP2 RVA 0x2282c40
void Agenda::SetTraitCollection(TraitReferenceCollection && traitCollection) {
    m_TraitCollection = std::move(traitCollection);
}

} // namespace GameCore::Definition
