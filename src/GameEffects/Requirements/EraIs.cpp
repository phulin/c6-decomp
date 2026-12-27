#include "GameEffects/Requirements/EraIs.hpp"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "au/GameEffects/Requirements/EraIs.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2379700
void EraIs::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2379850
// Linux XP2 RVA 0x23798c0
EraIs::~EraIs() {
    m_OnGameEraChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23796f0
const char* EraIs::GetTypeName() {
    return "REQUIREMENT_ERA_IS";
}

// Linux XP2 RVA 0x2379710
bool EraIs::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_EraChronologyIndex = args.GetDefinitionIndex(
        "EraType", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX);
    if (m_EraChronologyIndex != -1) {
        const auto* const pEraInfo = GameCore::Definitions::GetEraDefinitions().At(
            static_cast<unsigned>(m_EraChronologyIndex));
        if (pEraInfo) m_EraChronologyIndex = pEraInfo->GetChronologyIndex();
    }

    auto& kEvents = parameters.GameEffects.GetSignals();
    auto gameEraChangedListener =
        // Linux XP2 RVA 0x23ff750
        [this](GameCore::EraTypes oldEra, GameCore::EraTypes era) {
            OnGameEraChanged(oldEra, era);
        };
    m_OnGameEraChangedEventHandle = kEvents.OnGameEraChanged.Subscribe(gameEraChangedListener);
    return true;
}

// Linux XP2 RVA 0x23798e0
RequirementState EraIs::Test() {
    const auto eEra = GameCore::Game::Eras::Get().GetCurrentEra();
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era) {
        const auto chronologyIndex = era->GetChronologyIndex();
        if (m_EraChronologyIndex == chronologyIndex)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2379980
void EraIs::OnGameEraChanged(GameCore::EraTypes, GameCore::EraTypes eEra) {
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era && era->GetChronologyIndex() == m_EraChronologyIndex) Invalidate();
}

// Linux XP2 RVA 0x2379930
void EraIs::OnPlayerChangeEra(GameCore::PlayerTypes playerID, GameCore::EraTypes, GameCore::EraTypes) {
    const auto* view = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* player = view ? view->GetPlayer() : nullptr;
    if (player && player->GetID() == playerID) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/EraIs.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::EraIs>> autoregEraIs;
}
