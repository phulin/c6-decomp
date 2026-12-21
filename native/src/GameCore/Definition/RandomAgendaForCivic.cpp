#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2244730
void GameCore::Definition::RandomAgendaForCivic::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2244740
void GameCore::Definition::RandomAgendaForCivic::SetNumAgendas(int32 numAgendas) {
    this->m_NumAgendas = numAgendas;
}

// Linux XP2 RVA 0x229c240
int32 GameCore::Definition::RandomAgendaForCivic::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f77d0
void GameCore::Definition::RandomAgendaForCivic::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22f7d00
uint32 GameCore::Definition::RandomAgendaForCivic::GetTypeHash() const {
    return m_CivicTypeHash;
}

// Linux XP2 RVA 0x2b02770
int32 GameCore::Definition::RandomAgendaForCivic::GetNumAgendas() const {
    return m_NumAgendas;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22080b0
void RandomAgendaForCivic::SetCivicType(const char * civicType) {
    if (civicType) {
        m_CivicType = civicType;
        m_CivicTypeHash = GameCore::Utilities::MakeHash(civicType);
    } else {
        m_CivicType.Empty();
        m_CivicTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22080f0
void RandomAgendaForCivic::SetVisibilityType(const char * visibilityType) {
    if (visibilityType) {
        m_VisibilityType = visibilityType;
    } else {
        m_VisibilityType.Empty();
    }
}

// Linux XP2 RVA 0x229c5d0
void RandomAgendaForCivic::SetCivicReference(const GameCore::Definition::Civic * civicReference) { m_CivicReference = civicReference; }

// Linux XP2 RVA 0x229c660
void RandomAgendaForCivic::SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference) { m_VisibilityReference = visibilityReference; }

// Linux XP2 RVA 0x231d960
void RandomAgendaForCivic::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d990
const char * RandomAgendaForCivic::GetTypeName() const {
    return m_CivicType.c_str();
}

// Linux XP2 RVA 0x2b02760
const GameCore::Definition::Civic * RandomAgendaForCivic::GetCivicReference() const { return m_CivicReference; }

// Linux XP2 RVA 0x2b02790
const GameCore::Definition::Visibility * RandomAgendaForCivic::GetVisibilityReference() const { return m_VisibilityReference; }

// Linux XP2 RVA 0x22446c0
RandomAgendaForCivic::RandomAgendaForCivic() = default;

// Linux XP2 RVA 0x227f220
// Linux XP2 RVA 0x227f260
RandomAgendaForCivic::~RandomAgendaForCivic() = default;

// Linux XP2 RVA 0x2b02780
const AgendaTagReferenceCollection & RandomAgendaForCivic::GetAgendaTagCollection() const {
    return m_AgendaTagCollection;
}

// Linux XP2 RVA 0x229c510
void RandomAgendaForCivic::SetAgendaTagCollection(AgendaTagReferenceCollection && agendaTagCollection) {
    m_AgendaTagCollection = std::move(agendaTagCollection);
}

} // namespace GameCore::Definition
