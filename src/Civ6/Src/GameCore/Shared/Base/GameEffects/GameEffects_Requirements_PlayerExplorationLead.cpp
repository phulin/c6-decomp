#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerExplorationLead.h"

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

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include <cstdlib>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237e750
const char * PlayerExplorationLead::GetTypeName() { return "REQUIREMENT_PLAYER_EXPLORATION_LEAD"; }

// Linux XP2 RVA 0x237e760
void PlayerExplorationLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237e770
bool PlayerExplorationLead::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_MinimumDelta = std::abs(
        args.GetNumericValue("MinimumDelta", GameEffects::ArgumentNumeric(5)).AsInt());
    m_ExplorationRatio = args.GetNumericValue(
        "ExplorationRatio", GameEffects::ArgumentNumeric(0)).AsFloat();
    m_OnPlayerTurnStartHandle = parameters.GameEffects.GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2400a50
        [this](GameCore::Player::Instance* const& player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x237e900
// Linux XP2 RVA 0x237e960
PlayerExplorationLead::~PlayerExplorationLead() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237e980
RequirementState PlayerExplorationLead::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->EditPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->EditPlayer();
#ifdef _WIN32
    const auto a = context->GetVisibility().GetNumRevealedHexes();
    const auto b = subject->GetVisibility().GetNumRevealedHexes();
#else
    const auto a = context->EditVisibility().GetNumRevealedHexes();
    const auto b = subject->EditVisibility().GetNumRevealedHexes();
#endif
    if ((a > 0 || b > 0) && std::abs(static_cast<std::int64_t>(a) - static_cast<std::int64_t>(b)) >= m_MinimumDelta) {
        if (m_ExplorationRatio > 0) {
            if (b >= a * m_ExplorationRatio) return RequirementState::Met;
        } else {
            if (a >= -(b * m_ExplorationRatio)) return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x237ea50
void PlayerExplorationLead::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerExplorationLead>> autoregPlayerExplorationLead;

} // namespace
