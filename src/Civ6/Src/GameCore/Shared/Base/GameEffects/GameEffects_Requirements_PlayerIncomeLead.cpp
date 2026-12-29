#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIncomeLead.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "au/GameEffects/Requirements/PlayerIncomeLead.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2385970
const char * PlayerIncomeLead::GetTypeName() { return "REQUIREMENT_PLAYER_INCOME_LEAD"; }

// Linux XP2 RVA 0x2385980
void PlayerIncomeLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2385990
bool PlayerIncomeLead::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_MinimumDelta = std::abs(
        args.GetNumericValue("MinimumDelta", GameEffects::ArgumentNumeric(5)).AsInt());
    m_YieldRatio = args.GetNumericValue("YieldRatio", GameEffects::ArgumentNumeric(0)).AsFloat();
    m_OnTurnStartHandle = parameters.GameEffects.GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x24040a0
        [this](GameCore::Player::Instance * player) {
            if (player) OnTurnStarted(player);
        });
    return true;
}

// Linux XP2 RVA 0x2385b20
// Linux XP2 RVA 0x2385b80
PlayerIncomeLead::~PlayerIncomeLead() {
    m_OnTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2385da0
void PlayerIncomeLead::OnTurnStarted(const GameCore::Player::Instance * player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2385ba0
RequirementState PlayerIncomeLead::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    auto ownerIncome = context->GetTreasury().GetLastIncome();
    auto opponentIncome = subject->GetTreasury().GetLastIncome();
    if (opponentIncome > 0 && std::abs((ownerIncome - opponentIncome).AsInt()) >= m_MinimumDelta) {
        if (m_YieldRatio > 0) {
            if (ownerIncome < 0 || opponentIncome >= ownerIncome * m_YieldRatio)
                return RequirementState::Met;
        }
    }
    if (ownerIncome > 0 && std::abs((ownerIncome - opponentIncome).AsInt()) >= m_MinimumDelta) {
        if (m_YieldRatio < 0) {
            if (opponentIncome < 0 || ownerIncome >= opponentIncome * -m_YieldRatio)
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIncomeLead>> autoregPlayerIncomeLead;
}
