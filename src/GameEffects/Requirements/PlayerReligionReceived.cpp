#include "GameEffects/Requirements/PlayerReligionReceived.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Cities.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/City/Religion.hpp"
#include "au/GameEffects/Requirements/PlayerReligionReceived.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2388b50
const char * PlayerReligionReceived::GetTypeName() { return "REQUIREMENT_PLAYER_RELIGION_RECEIVED"; }

// Linux XP2 RVA 0x2388b60
void PlayerReligionReceived::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2388c20
// Linux XP2 RVA 0x2388c80
PlayerReligionReceived::~PlayerReligionReceived() {
    m_OnCityChangesReligionEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2388db0
void PlayerReligionReceived::OnCityChangedReligion(
    GameCore::City::Instance* const& city,
    const GameCore::ReligionTypes&,
    const GameCore::ReligionTypes&) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    if (context && context->GetPlayerId() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x2388b70
bool PlayerReligionReceived::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityChangesReligionEventHandle = signals.OnCityChangesReligion.Subscribe(
        // Linux XP2 RVA 0x2404ec0
        [this](GameCore::City::Instance* const& city, GameCore::ReligionTypes const& eBefore, GameCore::ReligionTypes const& eAfter) {
            OnCityChangedReligion(city, eBefore, eAfter);
        });
    return true;
}

// Linux XP2 RVA 0x2388ca0
RequirementState PlayerReligionReceived::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!context || !subject) return RequirementState::NotMet;
    const auto type = subject->GetPlayer()->GetReligion().GetReligionTypeCreated();
    if (type <= GameCore::ReligionTypes::RELIGION_PANTHEON) return RequirementState::NotMet;
    const auto& player = GameCore::Context::Globals::GetPlayer(context->GetPlayerId());
    for (const auto& city : player.GetCities()) {
        if (city.GetReligion().GetMajorityReligion() == type) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerReligionReceived.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerReligionReceived>> autoregPlayerReligionReceived;
}
