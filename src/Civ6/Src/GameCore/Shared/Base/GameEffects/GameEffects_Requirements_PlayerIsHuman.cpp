#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsHuman.h"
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
#include "au/GameEffects/Requirements/PlayerIsHuman.cpp.h"

// Linux XP2 RVA 0x2386140
bool GameEffects::Requirements::PlayerIsHuman::IsEphemeral() const {
    return true;
}
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386120
const char * PlayerIsHuman::GetTypeName() { return "REQUIREMENT_PLAYER_IS_HUMAN"; }

// Linux XP2 RVA 0x2386130
void PlayerIsHuman::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2386280
// Linux XP2 RVA 0x2386300
PlayerIsHuman::~PlayerIsHuman() {
    m_OnPlayerConnectedHandle.Unsubscribe();
    m_OnPlayerDisconnectedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2386150
bool PlayerIsHuman::OnInitialize(const RequirementParameters& parameters) {
    auto& onPlayerDisconnected = parameters.GameEffects.GetSignals().OnPlayerDisconnected;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerConnectedHandle = signals.OnPlayerConnected.Subscribe(
        // Linux XP2 RVA 0x2404260
        [this](const GameCore::PlayerTypes& a) {
            OnPlayerConnect(a);
        });
    m_OnPlayerDisconnectedHandle = onPlayerDisconnected.Subscribe(
        // Linux XP2 RVA 0x2404340
        [this](const GameCore::PlayerTypes& a) {
            OnPlayerDisconnect(a);
        });
    return true;
}

// Linux XP2 RVA 0x2386320
RequirementState PlayerIsHuman::Test() {
    RequirementState state = RequirementState::NotMet;
    auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view) {
        const auto* player = view->GetPlayer();
        if (player && player->IsHuman()) state = RequirementState::Met;
    }
    return state;
}

// Linux XP2 RVA 0x2386360
void PlayerIsHuman::OnPlayerConnect(const GameCore::PlayerTypes& a) {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view && view->GetPlayerId() == a) Invalidate();
}

// Linux XP2 RVA 0x23863b0
void PlayerIsHuman::OnPlayerDisconnect(const GameCore::PlayerTypes& a) {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view && view->GetPlayerId() == a) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsHuman>> autoregPlayerIsHuman;
}
