#include "GameCore/Definition/Project.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"

// Linux XP2 RVA 0x1fe2770
uint32 GameCore::Definition::Project::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1fe2840
uint32 GameCore::Definition::Project::GetTypeHash() const {
    return m_ProjectTypeHash;
}

// Linux XP2 RVA 0x20a0f90
int32 GameCore::Definition::Project::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x210e3b0
int32 GameCore::Definition::Project::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x21d5fc0
uint32 GameCore::Definition::Project::GetProjectTypeHash() const {
    return m_ProjectTypeHash;
}

// Linux XP2 RVA 0x22421d0
void GameCore::Definition::Project::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22421f0
void GameCore::Definition::Project::SetCost(int32 cost) {
    this->m_Cost = cost;
}

// Linux XP2 RVA 0x2242200
void GameCore::Definition::Project::SetCostProgressionParam1(int32 costProgressionParam1) {
    this->m_CostProgressionParam1 = costProgressionParam1;
}

// Linux XP2 RVA 0x22f1150
void GameCore::Definition::Project::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x285f860
uint32 GameCore::Definition::Project::GetCostProgressionModelHash() const {
    return m_CostProgressionModelHash;
}

// Linux XP2 RVA 0x285f870
int32 GameCore::Definition::Project::GetCostProgressionParam1() const {
    return m_CostProgressionParam1;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d560
void Project::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x285f7a0
const GameCore::Definition::Building * Project::GetVisualBuildingReference() const {
    return m_VisualBuildingReference;
}

} // namespace GameCore::Definition
