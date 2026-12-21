#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/RandomAgendaInEra.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2244af0
void GameCore::Definition::RandomAgendaInEra::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2244b00
void GameCore::Definition::RandomAgendaInEra::SetNumAgendas(int32 numAgendas) {
    this->m_NumAgendas = numAgendas;
}

// Linux XP2 RVA 0x229c6a0
int32 GameCore::Definition::RandomAgendaInEra::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f8000
void GameCore::Definition::RandomAgendaInEra::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22f8530
uint32 GameCore::Definition::RandomAgendaInEra::GetTypeHash() const {
    return m_EraTypeHash;
}

// Linux XP2 RVA 0x29fba20
int32 GameCore::Definition::RandomAgendaInEra::GetNumAgendas() const {
    return m_NumAgendas;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208230
void RandomAgendaInEra::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2208270
void RandomAgendaInEra::SetVisibilityType(const char * visibilityType) {
    if (visibilityType) {
        m_VisibilityType = visibilityType;
    } else {
        m_VisibilityType.Empty();
    }
}

// Linux XP2 RVA 0x229c6f0
void RandomAgendaInEra::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }

// Linux XP2 RVA 0x229c720
void RandomAgendaInEra::SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference) { m_VisibilityReference = visibilityReference; }

// Linux XP2 RVA 0x231d9a0
void RandomAgendaInEra::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d9d0
const char * RandomAgendaInEra::GetTypeName() const {
    return m_EraType.c_str();
}

// Linux XP2 RVA 0x29fba10
const GameCore::Definition::Era * RandomAgendaInEra::GetEraReference() const { return m_EraReference; }

// Linux XP2 RVA 0x29fba40
const GameCore::Definition::Visibility * RandomAgendaInEra::GetVisibilityReference() const { return m_VisibilityReference; }

// Linux XP2 RVA 0x2244a80
RandomAgendaInEra::RandomAgendaInEra() = default;

// Linux XP2 RVA 0x227f2b0
// Linux XP2 RVA 0x227f2f0
RandomAgendaInEra::~RandomAgendaInEra() = default;

// Linux XP2 RVA 0x29fba30
const AgendaTagReferenceCollection & RandomAgendaInEra::GetAgendaTagCollection() const {
    return m_AgendaTagCollection;
}

// Linux XP2 RVA 0x229c6c0
void RandomAgendaInEra::SetAgendaTagCollection(AgendaTagReferenceCollection && agendaTagCollection) {
    m_AgendaTagCollection = std::move(agendaTagCollection);
}

} // namespace GameCore::Definition
