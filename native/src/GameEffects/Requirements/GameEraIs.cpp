#include "GameEffects/Requirements/GameEraIs.hpp"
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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b52e0
void GameEraIs::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b5430
// Linux XP2 RVA 0x23b5490
GameEraIs::~GameEraIs() {
    m_OnGameEraChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b52d0
const char* GameEraIs::GetTypeName() {
    return "REQUIREMENT_GAME_ERA_IS";
}

// Linux XP2 RVA 0x23b54b0
RequirementState GameEraIs::Test() {
    const auto eEra = GameCore::Game::Eras::Get().GetCurrentEra();
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era) {
        const auto chronology = era->GetChronologyIndex();
        if (m_iGameEraIs == chronology) return RequirementState::AlwaysMet;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b5500
void GameEraIs::OnGameEraChanged(GameCore::EraTypes, GameCore::EraTypes eEra) {
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era && era->GetChronologyIndex() == m_iGameEraIs) Invalidate();
}

} // namespace GameEffects::Requirements
