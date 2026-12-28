#include "GameEffects/Requirements/PlayerReligionNotReceived.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Cities.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Game/ReligionData.hpp"
#include "au/GameEffects/Requirements/PlayerReligionNotReceived.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23887e0
const char * PlayerReligionNotReceived::GetTypeName() { return "REQUIREMENT_PLAYER_RELIGION_NOT_RECEIVED"; }

// Linux XP2 RVA 0x23887f0
void PlayerReligionNotReceived::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2388800
bool PlayerReligionNotReceived::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_foundingDelay = args.GetNumericValue("FoundingDelay", ArgumentNumeric(0)).AsInt();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityChangesReligionEventHandle = signals.OnCityChangesReligion.Subscribe(
        // Linux XP2 RVA 0x2404de0
        [this](GameCore::City::Instance* const& city, const GameCore::ReligionTypes& eBefore, const GameCore::ReligionTypes& eAfter) {
            OnCityChangedReligion(city, eBefore, eAfter);
        });
    return true;
}

// Linux XP2 RVA 0x2388930
// Linux XP2 RVA 0x2388990
PlayerReligionNotReceived::~PlayerReligionNotReceived() {
    m_OnCityChangesReligionEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23889b0
RequirementState PlayerReligionNotReceived::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!context || !subject) return RequirementState::NotMet;
    const auto type = subject->GetPlayer()->GetReligion().GetReligionTypeCreated();
    if (type <= GameCore::ReligionTypes::RELIGION_PANTHEON) return RequirementState::NotMet;
    const auto* religion = GameCore::Game::Religion::Get().GetReligion(type);
    if (!religion) return RequirementState::Met;
    const unsigned turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (static_cast<int>(turn - religion->m_iTurnFounded) < m_foundingDelay) return RequirementState::NotMet;
    const auto& player = GameCore::Context::Globals::GetPlayer(context->GetPlayerId());
    for (const auto& city : player.GetCities()) {
        if (city.GetReligion().GetMajorityReligion() == type) return RequirementState::NotMet;
    }
    return RequirementState::Met;
}

// Linux XP2 RVA 0x2388b00
void PlayerReligionNotReceived::OnCityChangedReligion(
    const GameEffects::CityReference& city,
    const GameCore::ReligionTypes&,
    const GameCore::ReligionTypes&) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    if (context && context->GetPlayerId() == city->GetOwner()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerReligionNotReceived.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerReligionNotReceived>> autoregPlayerReligionNotReceived;
}
