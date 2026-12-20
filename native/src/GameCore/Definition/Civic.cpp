#include "GameCore/Definition/Civic.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/Queue.hpp"

// Linux XP2 RVA 0x1fccdd0
uint32 GameCore::Definition::Civic::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20172a0
uint32 GameCore::Definition::Civic::GetTypeHash() const {
    return m_CivicTypeHash;
}

// Linux XP2 RVA 0x20a0e60
int32 GameCore::Definition::Civic::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x210bf90
int32 GameCore::Definition::Civic::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22286a0
void GameCore::Definition::Civic::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22286c0
void GameCore::Definition::Civic::SetCost(int32 cost) {
    this->m_Cost = cost;
}

// Linux XP2 RVA 0x22b5ec0
void GameCore::Definition::Civic::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x297acd0
uint32 GameCore::Definition::Civic::GetCivicTypeHash() const {
    return m_CivicTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20363d0
const GameCore::Definition::GovernmentReferenceCollection & Civic::GetGovernmentCollection() const {
    return m_GovernmentCollection;
}

// Linux XP2 RVA 0x2036490
const GameCore::Definition::PolicyReferenceCollection & Civic::GetPolicyCollection() const {
    return m_PolicyCollection;
}

// Linux XP2 RVA 0x21d55d0
const GameCore::Definition::UnitReferenceCollection & Civic::GetUnitCollection() const {
    return m_UnitCollection;
}

// Linux XP2 RVA 0x21d5620
const GameCore::Definition::BuildingReferenceCollection & Civic::GetBuildingCollectionReference() const {
    return m_BuildingCollectionReference;
}

// Linux XP2 RVA 0x21d5630
const GameCore::Definition::DistrictReferenceCollection & Civic::GetDistrictCollectionReference() const {
    return m_DistrictCollectionReference;
}

// Linux XP2 RVA 0x231b270
void Civic::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition
