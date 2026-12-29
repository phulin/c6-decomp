#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasGoldenAge.h"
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
#include "au/GameEffects/Requirements/PlayerHasGoldenAge.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bd540
const char * PlayerHasGoldenAge::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_GOLDEN_AGE"; }

// Linux XP2 RVA 0x23bd550
void PlayerHasGoldenAge::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bd610
// Linux XP2 RVA 0x23bd670
PlayerHasGoldenAge::~PlayerHasGoldenAge() {
    m_OnPlayerGoldenAgeChanged.Unsubscribe();
}

// Linux XP2 RVA 0x23bd560
bool PlayerHasGoldenAge::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerGoldenAgeChanged = signals.OnPlayerGoldenAgeChanged.Subscribe(
        // Linux XP2 RVA 0x2414240
        [this](GameCore::PlayerTypes player, bool active) {
            OnPlayerGoldenAgeChanged(player, active);
        });
    return true;
}

// Linux XP2 RVA 0x23bd690
RequirementState PlayerHasGoldenAge::Test() {
    const auto* player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* game = GetContext()->QueryInterface<IGameInterface>();
    if (player && game) {
        if (game->GetGame() && GameCore::Game::Eras::Get().HasGoldenAge(player->GetID()))
            return RequirementState::Met;
        return RequirementState::NotMet;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bd710
void PlayerHasGoldenAge::OnPlayerGoldenAgeChanged(GameCore::PlayerTypes player, bool) {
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
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGoldenAge>> autoregPlayerHasGoldenAge;
}
