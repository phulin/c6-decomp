#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerPillageLead.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/Requirements/PlayerPillageLead.cpp.h"

#include <cstdlib>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c27d0
const char * PlayerPillageLead::GetTypeName() { return "REQUIREMENT_PLAYER_PILLAGE_LEAD"; }

// Linux XP2 RVA 0x23c27e0
void PlayerPillageLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c27f0
bool PlayerPillageLead::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_MinimumDelta = std::abs(
        args.GetNumericValue("MinimumDelta", GameEffects::ArgumentNumeric(5)).AsInt());
    m_Ratio = args.GetNumericValue(
        "Ratio", GameEffects::ArgumentNumeric(1.3f)).AsFloat();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2416130
        [this](GameCore::Player::Instance* const& player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x23c2980
// Linux XP2 RVA 0x23c29e0
PlayerPillageLead::~PlayerPillageLead() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c2ad0
void PlayerPillageLead::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23c2a00
RequirementState PlayerPillageLead::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->EditPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->EditPlayer();
    const auto a = context->GetStats().GetNumtTilesPillaged();
    const auto b = subject->GetStats().GetNumtTilesPillaged();
    const auto delta = static_cast<std::int64_t>(a) - static_cast<std::int64_t>(b);
    if ((a > 0 || b > 0) && (delta < 0 ? -delta : delta) >= m_MinimumDelta &&
        (m_Ratio > 0 ? b >= a * m_Ratio : a >= -(b * m_Ratio)))
        return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerPillageLead>> autoregPlayerPillageLead;
}
