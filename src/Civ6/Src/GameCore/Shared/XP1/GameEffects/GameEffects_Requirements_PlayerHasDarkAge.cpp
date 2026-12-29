#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasDarkAge.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerDistrictThreshold.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerTypeMatches.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlayerHasDarkAge.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bcaf0
const char * PlayerHasDarkAge::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_DARK_AGE"; }

// Linux XP2 RVA 0x23bcb00
void PlayerHasDarkAge::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bcbc0
// Linux XP2 RVA 0x23bcc20
PlayerHasDarkAge::~PlayerHasDarkAge() {
    m_OnPlayerDarkAgeChanged.Unsubscribe();
}

// Linux XP2 RVA 0x23bcb10
bool PlayerHasDarkAge::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerDarkAgeChanged = signals.OnPlayerDarkAgeChanged.Subscribe(
        // Linux XP2 RVA 0x2413ec0
        [this](GameCore::PlayerTypes player, bool active) {
            OnPlayerDarkAgeChanged(player, active);
        });
    return true;
}

// Linux XP2 RVA 0x23bcc40
RequirementState PlayerHasDarkAge::Test() {
    const auto* player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* game = GetContext()->QueryInterface<IGameInterface>();
    if (player && game) {
        if (game->GetGame() && GameCore::Game::Eras::Get().HasDarkAge(player->GetID()))
            return RequirementState::Met;
        return RequirementState::NotMet;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bccc0
void PlayerHasDarkAge::OnPlayerDarkAgeChanged(GameCore::PlayerTypes player, bool) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == player) || (subject && subject->GetID() == player))
        Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasDarkAge>> autoregPlayerHasDarkAge;
}
