#include "GameEffects/Requirements/GameEraAtLeastExpansion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/AllianceSharesSecretSociety.hpp"
#include "GameEffects/Requirements/PlayerEraAtLeast.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b4de0
void GameEraAtLeastExpansion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b4f30
// Linux XP2 RVA 0x23b4f90
GameEraAtLeastExpansion::~GameEraAtLeastExpansion() {
    m_OnGameEraChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b4dd0
const char* GameEraAtLeastExpansion::GetTypeName() {
    return "REQUIREMENT_GAME_ERA_ATLEAST_EXPANSION";
}

} // namespace GameEffects::Requirements
