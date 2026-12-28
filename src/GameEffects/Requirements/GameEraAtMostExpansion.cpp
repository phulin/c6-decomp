#include "GameEffects/Requirements/GameEraAtMostExpansion.hpp"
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
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/AllianceSharesSecretSociety.hpp"
#include "GameEffects/Requirements/PlayerEraAtLeast.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Era.inl"
#include "au/GameEffects/Requirements/GameEraAtMostExpansion.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b5060
void GameEraAtMostExpansion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b51b0
// Linux XP2 RVA 0x23b5210
GameEraAtMostExpansion::~GameEraAtMostExpansion() {
    m_OnGameEraChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b5050
const char* GameEraAtMostExpansion::GetTypeName() {
    return "REQUIREMENT_GAME_ERA_ATMOST_EXPANSION";
}

// Linux XP2 RVA 0x23b5070
bool GameEraAtMostExpansion::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_eraDefIndex = static_cast<GameCore::EraTypes>(args.GetDefinitionIndex(
        "EraType", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    if (m_eraDefIndex == static_cast<GameCore::EraTypes>(-1)) return false;
    if (const auto* definition = GameCore::Definitions::GetEraDefinitions().At(
            static_cast<unsigned>(m_eraDefIndex)))
        m_maxGameEraChronIndex = definition->GetChronologyIndex();

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameEraChangedEventHandle = signals.OnGameEraChanged.Subscribe(
        // Linux XP2 RVA 0x2411300
        [this](GameCore::EraTypes oldEra, GameCore::EraTypes era) {
            OnGameEraChanged(oldEra, era);
        });
    return true;
}

// Linux XP2 RVA 0x23b5230
RequirementState GameEraAtMostExpansion::Test() {
    const auto eEra = GameCore::Game::Eras::Get().GetCurrentEra();
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era) {
        const auto chronologyIndex = era->GetChronologyIndex();
        if (m_maxGameEraChronIndex >= chronologyIndex)
            return RequirementState::AlwaysMet;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b5280
void GameEraAtMostExpansion::OnGameEraChanged(GameCore::EraTypes, GameCore::EraTypes eEra) {
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era && era->GetChronologyIndex() <= m_maxGameEraChronIndex) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/GameEraAtMostExpansion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameEraAtMostExpansion>> autoregGameEraAtMostExpansion;
}
