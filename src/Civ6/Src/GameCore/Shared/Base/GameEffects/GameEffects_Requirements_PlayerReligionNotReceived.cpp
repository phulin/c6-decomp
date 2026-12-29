#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerReligionNotReceived.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerReligionNotReceived>> autoregPlayerReligionNotReceived;
}
