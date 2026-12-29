#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerTourismLead.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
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
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "au/GameEffects/Requirements/PlayerTourismLead.cpp.h"

#include <cstdlib>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c34a0
const char * PlayerTourismLead::GetTypeName() { return "REQUIREMENT_PLAYER_TOURISM_LEAD"; }

// Linux XP2 RVA 0x23c34b0
void PlayerTourismLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c34c0
bool PlayerTourismLead::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_MinimumDelta = std::abs(
        args.GetNumericValue("MinimumDelta", GameEffects::ArgumentNumeric(100)).AsInt());
    m_Ratio = args.GetNumericValue(
        "Ratio", GameEffects::ArgumentNumeric(1.3f)).AsFloat();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2416670
        [this](GameCore::Player::Instance* const& player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x23c3650
// Linux XP2 RVA 0x23c36b0
PlayerTourismLead::~PlayerTourismLead() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c37d0
void PlayerTourismLead::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23c36d0
RequirementState PlayerTourismLead::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->EditPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->EditPlayer();
    const auto a = context->GetStats().GetTourism().AsFloat();
    const auto b = subject->GetStats().GetTourism().AsFloat();
    if (a > 0 || b > 0) {
        if (std::abs(static_cast<std::int64_t>(a) - static_cast<std::int64_t>(b)) >= m_MinimumDelta) {
            if (m_Ratio > 0) {
                if (b >= a * m_Ratio) return RequirementState::Met;
            } else {
                if (a >= -(b * m_Ratio)) return RequirementState::Met;
            }
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerTourismLead>> autoregPlayerTourismLead;
}
