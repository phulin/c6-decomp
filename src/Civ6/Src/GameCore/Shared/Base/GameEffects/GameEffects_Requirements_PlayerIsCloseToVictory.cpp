#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsCloseToVictory.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "au/GameEffects/Requirements/PlayerIsCloseToVictory.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386050
void PlayerIsCloseToVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2385f10
// Linux XP2 RVA 0x2385f70
PlayerIsCloseToVictory::~PlayerIsCloseToVictory() {
    m_OnOwnerTurnStart.Unsubscribe();
}

// Linux XP2 RVA 0x2386040
const char* PlayerIsCloseToVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_CLOSE_TO_VICTORY";
}

// Linux XP2 RVA 0x2385f90
bool PlayerIsCloseToVictory::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnOwnerTurnStart = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2404180
        [this](GameCore::Player::Instance* a) {
            OnTurnStart(a);
        });
    return true;
}

// Linux XP2 RVA 0x2386060
RequirementState PlayerIsCloseToVictory::Test() {
    RequirementState result = RequirementState::NotMet;
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner && target) {
        if (owner->GetPlayer()->GetDiplomaticAI().IsMajorThreat(target->GetPlayerId()))
            result = RequirementState::Met;
    }
    return result;
}

// Linux XP2 RVA 0x23860d0
void PlayerIsCloseToVictory::OnTurnStart(const GameEffects::PlayerReference player) {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    if (context && context->GetPlayerId() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsCloseToVictory>> autoregPlayerIsCloseToVictory;
}
