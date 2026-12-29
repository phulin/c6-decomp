#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TouristsExceedStaycationers.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TouristsExceedStaycationers>> autoregTouristsExceedStaycationers;
}
