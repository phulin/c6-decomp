#include "GameCore/Definition/Technology.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Utilities/Queue.hpp"

// Linux XP2 RVA 0x1fccd30
uint32 GameCore::Definition::Technology::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20165d0
uint32 GameCore::Definition::Technology::GetTypeHash() const {
    return m_TechnologyTypeHash;
}

// Linux XP2 RVA 0x210ce20
int32 GameCore::Definition::Technology::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2270b20
void GameCore::Definition::Technology::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2270b40
void GameCore::Definition::Technology::SetCost(int32 cost) {
    this->m_Cost = cost;
}

// Linux XP2 RVA 0x2309e70
void GameCore::Definition::Technology::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2a2e560
uint32 GameCore::Definition::Technology::GetTechnologyTypeHash() const {
    return m_TechnologyTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6270
const GameCore::Definition::UnitReferenceCollection & Technology::GetUnitCollection() const {
    return m_UnitCollection;
}

// Linux XP2 RVA 0x21d6280
const GameCore::Definition::Improvement_TourismReferenceCollection & Technology::GetImprovementTourismCollection() const {
    return m_ImprovementTourismCollection;
}

// Linux XP2 RVA 0x21d62a0
const GameCore::Definition::BuildingReferenceCollection & Technology::GetBuildingCollectionReference() const {
    return m_BuildingCollectionReference;
}

// Linux XP2 RVA 0x21d62b0
const GameCore::Definition::DistrictReferenceCollection & Technology::GetDistrictCollectionReference() const {
    return m_DistrictCollectionReference;
}

// Linux XP2 RVA 0x21d62c0
const GameCore::Definition::ProjectReferenceCollection & Technology::GetProjectCollection() const {
    return m_ProjectCollection;
}

// Linux XP2 RVA 0x21d62d0
const GameCore::Definition::ImprovementReferenceCollection & Technology::GetImprovementCollection() const {
    return m_ImprovementCollection;
}

// Linux XP2 RVA 0x21d6300
const GameCore::Definition::PolicyReferenceCollection & Technology::GetPolicyCollection() const {
    return m_PolicyCollection;
}

// Linux XP2 RVA 0x231e860
void Technology::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition
