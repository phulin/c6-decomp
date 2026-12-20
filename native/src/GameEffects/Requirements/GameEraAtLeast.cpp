#include "GameEffects/Requirements/GameEraAtLeast.hpp"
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
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a000
void GameEraAtLeast::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237a2c0
GameEffects::RequirementState GameEraAtLeast::Test() {
    return IsEraReached() ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237a240
// Linux XP2 RVA 0x237a2a0
GameEraAtLeast::~GameEraAtLeast() {
    m_OnPlayerChangeEraEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2379ff0
const char* GameEraAtLeast::GetTypeName() {
    return "REQUIREMENT_GAME_ERA_ATLEAST";
}

// Linux XP2 RVA 0x237a2d0
void GameEraAtLeast::OnPlayerChangeEra(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes eEra) {
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era && era->GetChronologyIndex() >= m_minGameEraChronIndex) Invalidate();
}

// Linux XP2 RVA 0x237a050
bool GameEraAtLeast::IsEraReached() const {
    const auto* view = GetSubject()->QueryInterface<IGameInterface>();
    const auto* game = view ? view->GetGame() : nullptr;
    if (!game) return false;
    for (const auto* player : game->GetPlayerManager().GetAliveMajors()) {
        const auto eEra = player->GetEra();
        const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
        if (era && era->GetChronologyIndex() >= m_minGameEraChronIndex) return true;
    }
    return false;
}

} // namespace GameEffects::Requirements
