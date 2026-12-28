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
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameEffects/Requirements/GameEraAtLeast.cpp.h"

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

// Linux XP2 RVA 0x237a100
bool GameEraAtLeast::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_eraDefIndex = static_cast<GameCore::EraTypes>(arguments.GetDefinitionIndex(
        "MinGameEra", GameCore::Definitions::GetEraDefinitions(), 0xffffffff));
    if (m_eraDefIndex == static_cast<GameCore::EraTypes>(-1)) return false;

    const auto* era = GameCore::Definitions::GetEraDefinitions().At(
        static_cast<unsigned>(m_eraDefIndex));
    if (era) m_minGameEraChronIndex = era->GetChronologyIndex();

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerChangeEraEventHandle = signals.OnPlayerChangeEra.Subscribe(
        // Linux XP2 RVA 0x23ffad0
        [this](GameCore::PlayerTypes player, GameCore::EraTypes oldEra, GameCore::EraTypes era) {
            OnPlayerChangeEra(player, oldEra, era);
        });
    return true;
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


// Linux XP2 RVA 0x237a010
void GameEraAtLeast::PushTextArguments(LocalizedString& str) const {
    str.PushArgument(SubRequirementStateIcon(IsEraReached() ? SubRequirementState::Completed : SubRequirementState::InProgress));
    str.NameArgument(str.GetArgumentCount(), "StatusIcon");
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/GameEraAtLeast.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameEraAtLeast>> autoregGameEraAtLeast;
}
