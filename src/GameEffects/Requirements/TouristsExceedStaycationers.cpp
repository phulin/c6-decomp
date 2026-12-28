#include "GameEffects/Requirements/TouristsExceedStaycationers.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameEffects/Requirements/TouristsExceedStaycationers.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2395ba0
void TouristsExceedStaycationers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2395c60
// Linux XP2 RVA 0x2395cc0
TouristsExceedStaycationers::~TouristsExceedStaycationers() {
    m_OnPlayerTurnStartedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2395b90
const char* TouristsExceedStaycationers::GetTypeName() {
    return "REQUIREMENT_TOURISTS_EXCEED_STAYCATIONERS";
}

// Linux XP2 RVA 0x2395bb0
bool TouristsExceedStaycationers::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartedEventHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2409670
        [this](GameCore::Player::Instance* const& player) {
            OnPlayerTurnStarted(player);
        });
    return true;
}

// Linux XP2 RVA 0x2395ce0
RequirementState TouristsExceedStaycationers::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        if (!subject->GetPlayer()->IsMajor()) return RequirementState::Met;
        if (context->GetPlayer()->GetID() == subject->GetPlayer()->GetID())
            return RequirementState::Met;
        if (context->GetPlayer()->GetCulture().GetTouristsTo() >
            subject->GetPlayer()->GetCulture().GetStaycationers())
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2395db0
bool TouristsExceedStaycationers::GetProgress(int& current, int& total) const {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!context || !subject) return false;

    if (!subject->GetPlayer()->IsMajor() ||
        context->GetPlayer()->GetID() == subject->GetPlayer()->GetID()) {
        current = 1;
        total = 1;
    } else {
        current = context->GetPlayer()->GetCulture().GetTouristsTo();
        total = subject->GetPlayer()->GetCulture().GetStaycationers();
    }
    if (current > total) current = total;
    return true;
}

// Linux XP2 RVA 0x2395ea0
void TouristsExceedStaycationers::OnPlayerTurnStarted(const GameEffects::PlayerReference& player) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (subject && player->IsMajor()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/TouristsExceedStaycationers.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TouristsExceedStaycationers>> autoregTouristsExceedStaycationers;
}
