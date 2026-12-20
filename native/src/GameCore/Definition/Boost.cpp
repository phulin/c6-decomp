#include "GameCore/Definition/Boost.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Utilities/Queue.hpp"

// Linux XP2 RVA 0x1fcd100
int32 GameCore::Definition::Boost::GetNumItems() const {
    return m_NumItems;
}

// Linux XP2 RVA 0x2223760
void GameCore::Definition::Boost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2223770
void GameCore::Definition::Boost::SetBoost(int32 boost) {
    this->m_Boost = boost;
}

// Linux XP2 RVA 0x2223780
void GameCore::Definition::Boost::SetBoostID(int32 boostID) {
    this->m_BoostID = boostID;
}

// Linux XP2 RVA 0x2223790
void GameCore::Definition::Boost::SetNumItems(int32 numItems) {
    this->m_NumItems = numItems;
}

// Linux XP2 RVA 0x22237c0
void GameCore::Definition::Boost::SetTriggerId(int32 triggerId) {
    this->m_TriggerId = triggerId;
}

// Linux XP2 RVA 0x2284260
int32 GameCore::Definition::Boost::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22afba0
void GameCore::Definition::Boost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2849bd0
int32 GameCore::Definition::Boost::GetBoost() const {
    return m_Boost;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231af20
void Boost::ResolveProperties(::Database::IDatabaseQuery1 *) {}

} // namespace GameCore::Definition
