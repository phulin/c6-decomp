#include "GameEffects/Requirements/PlayerFavorLead.hpp"
#include "GameCore/Game/Signals.hpp"
#include "c6elems.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Congress.hpp"
#include "au/GameEffects/Requirements/PlayerFavorLead.cpp.h"

#include <cstdlib>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f2b10
bool PlayerFavorLead::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_MinimumDelta = std::abs(
        args.GetNumericValue("MinimumDelta", GameEffects::ArgumentNumeric(10)).AsInt());
    m_Ratio = args.GetNumericValue("Ratio", GameEffects::ArgumentNumeric(1.3f)).AsFloat();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x241a600
        [this](GameCore::Player::Instance* const& player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x23f2af0
const char * PlayerFavorLead::GetTypeName() { return "REQUIREMENT_PLAYER_FAVOR_LEAD"; }

// Linux XP2 RVA 0x23f2b00
void PlayerFavorLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f2ca0
// Linux XP2 RVA 0x23f2d00
PlayerFavorLead::~PlayerFavorLead() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f2e00
void PlayerFavorLead::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23f2d20
RequirementState PlayerFavorLead::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->EditPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->EditPlayer();
    const auto a = GameCore::Player::Congress::Get(context->GetID()).GetDiplomaticFavor();
    const auto b = GameCore::Player::Congress::Get(subject->GetID()).GetDiplomaticFavor();
    const auto delta = static_cast<std::int64_t>(a) - static_cast<std::int64_t>(b);
    if ((a > 0 || b > 0) && (delta < 0 ? -delta : delta) >= m_MinimumDelta) {
        if (m_Ratio > 0) {
            if (b >= a * m_Ratio) return RequirementState::Met;
        } else if (a >= -(b * m_Ratio)) {
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerFavorLead.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFavorLead>> autoregPlayerFavorLead;
}
