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
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Era.hpp"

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

// Linux XP2 RVA 0x23b4fb0
RequirementState GameEraAtLeastExpansion::Test() {
    const auto eEra = GameCore::Game::Eras::Get().GetCurrentEra();
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era) {
        const auto chronologyIndex = era->GetChronologyIndex();
        if (m_minGameEraChronIndex <= chronologyIndex)
            return RequirementState::AlwaysMet;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b5000
void GameEraAtLeastExpansion::OnGameEraChanged(GameCore::EraTypes, GameCore::EraTypes eEra) {
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era && era->GetChronologyIndex() >= m_minGameEraChronIndex) Invalidate();
}

} // namespace GameEffects::Requirements
