#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b06290
Goody_Hut::~Goody_Hut() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b06380
void Goody_Hut::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b06320
void Goody_Hut::Reset() {
    m_applyingGoody = false;
    m_aiPlayerGoodies.edit().clear();
    m_aiPlayerGoodies.edit().resize(Definitions::GetGoodyHutDefinitions().GetCount(), 0);
}

} // namespace GameCore::Player
