#include "GameEffects/Requirements/PlayerMilitaryStrengthLead.hpp"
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
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameEffects/Requirements/PlayerMilitaryStrengthLead.cpp.h"

#include <cstdlib>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2387ed0
const char * PlayerMilitaryStrengthLead::GetTypeName() { return "REQUIREMENT_PLAYER_MILITARY_STRENGTH_LEAD"; }

// Linux XP2 RVA 0x2387ee0
void PlayerMilitaryStrengthLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2387ef0
bool PlayerMilitaryStrengthLead::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_MinimumDelta = std::abs(
        args.GetNumericValue("MinimumDelta", GameEffects::ArgumentNumeric(5)).AsInt());
    m_StrengthRatio = args.GetNumericValue(
        "StrengthRatio", GameEffects::ArgumentNumeric(0)).AsFloat();
    m_MilitaryType = GameCore::Definition::Utility::NameToDomainType(
        GameCore::Utilities::MakeHash(args.GetStringValue("DomainType", "").c_str()));
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnTurnStartedHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2404c20
        [this](GameCore::Player::Instance * player) {
            OnTurnStarted(player);
        });
    return true;
}

// Linux XP2 RVA 0x23880e0
// Linux XP2 RVA 0x2388140
PlayerMilitaryStrengthLead::~PlayerMilitaryStrengthLead() {
    m_OnTurnStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2388240
void PlayerMilitaryStrengthLead::OnTurnStarted(const GameEffects::PlayerReference player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2388160
RequirementState PlayerMilitaryStrengthLead::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto a = context->GetStats().GetMilitaryStrength(m_MilitaryType, false);
    const auto b = subject->GetStats().GetMilitaryStrength(m_MilitaryType, false);
    const auto delta = static_cast<unsigned>(a) - b;
    const int magnitude = static_cast<int>(static_cast<int>(delta) < 0 ? 0u - delta : delta);
    if ((a > 0 || b > 0) && magnitude >= m_MinimumDelta &&
        (m_StrengthRatio > 0 ? b >= a * m_StrengthRatio : a >= -(b * m_StrengthRatio)))
        return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerMilitaryStrengthLead.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMilitaryStrengthLead>> autoregPlayerMilitaryStrengthLead;
}
