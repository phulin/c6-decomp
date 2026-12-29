#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerStandingArmyLead.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameEffects/Requirements/PlayerStandingArmyLead.cpp.h"

#include <cstdlib>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2388e10
void PlayerStandingArmyLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2388e20
bool PlayerStandingArmyLead::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_MinimumDelta = std::abs(
        args.GetNumericValue("MinimumDelta", FixedPointT<8>(5)).AsInt());
    m_StrengthRatio = args.GetNumericValue(
        "StrengthRatio", FixedPointT<8>(0)).AsFloat();

    m_OnUnitCreatedHandle = parameters.GameEffects.GetSignals().OnUnitCreated.Subscribe(
        // Linux XP2 RVA 0x2404fa0
        [this](const GameCore::Unit::Instance *, const GameCore::City::Instance *) {
            OnUnitChanged();
        });
    m_OnUnitPromotionEarnedHandle = parameters.GameEffects.GetSignals().OnUnitPromotionEarned.Subscribe(
        // Linux XP2 RVA 0x2405080
        [this](const GameCore::Unit::Instance *, GameCore::UnitPromotionTypes) {
            OnUnitChanged();
        });
    m_OnUnitDestroyedHandle = parameters.GameEffects.GetSignals().OnUnitDestroyed.Subscribe(
        // Linux XP2 RVA 0x2405160
        [this](const GameCore::Unit::Instance *) {
            OnUnitChanged();
        });
    return true;
}

// Linux XP2 RVA 0x2389290
void PlayerStandingArmyLead::OnUnitChanged() { Invalidate(); }

// Linux XP2 RVA 0x23890e0
// Linux XP2 RVA 0x2389190
PlayerStandingArmyLead::~PlayerStandingArmyLead() {
    m_OnUnitCreatedHandle.Unsubscribe();
    m_OnUnitPromotionEarnedHandle.Unsubscribe();
    m_OnUnitDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2388e00
const char* PlayerStandingArmyLead::GetTypeName() {
    return "REQUIREMENT_PLAYER_STANDING_ARMY_LEAD";
}

// Linux XP2 RVA 0x23891b0
RequirementState PlayerStandingArmyLead::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto a = context->GetStats().GetMilitaryStrength(GameCore::DomainTypes::DOMAIN_LAND, true);
    const auto b = subject->GetStats().GetMilitaryStrength(GameCore::DomainTypes::DOMAIN_LAND, true);
    const auto delta = static_cast<unsigned>(a) - b;
    const int magnitude = static_cast<int>(static_cast<int>(delta) < 0 ? 0u - delta : delta);
    if ((a > 0 || b > 0) && magnitude >= m_MinimumDelta &&
        (m_StrengthRatio > 0 ? b >= a * m_StrengthRatio : a >= -(b * m_StrengthRatio)))
        return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerStandingArmyLead>> autoregPlayerStandingArmyLead;
}
