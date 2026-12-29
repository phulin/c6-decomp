#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerGotGreatPerson.h"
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
#include "au/GameEffects/Requirements/PlayerGotGreatPerson.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bb0b0
void PlayerGotGreatPerson::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bb240
// Linux XP2 RVA 0x23bb2a0
PlayerGotGreatPerson::~PlayerGotGreatPerson() {
    m_OnGreatPersonGainedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bb0a0
const char* PlayerGotGreatPerson::GetTypeName() {
    return "REQUIREMENT_PLAYER_GOT_GREAT_PERSON";
}

// Linux XP2 RVA 0x23bb0c0
bool PlayerGotGreatPerson::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_GreatPersonRatio = args.GetNumericValue("GreatPersonRatio", FixedPointT<8>(0)).AsFloat();
    m_MinimumDelta = args.GetNumericValue("MinimumDelta", FixedPointT<8>(1)).AsInt();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGreatPersonGainedHandle = signals.OnGreatPersonCreated.Subscribe(
        // Linux XP2 RVA 0x24132d0
        [this](GameCore::Unit::Instance * unit, GameCore::GreatPersonIndividualTypes,
               GameCore::YieldTypes, int) {
            if (unit) OnGreatPersonGained(unit);
        });
    return true;
}

// Linux XP2 RVA 0x23bb2c0
RequirementState PlayerGotGreatPerson::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto a = context->GetStats().GetNumGreatPeopleEarned();
    const auto b = subject->GetStats().GetNumGreatPeopleEarned();
    const auto delta = static_cast<unsigned>(a) - b;
    const int magnitude = static_cast<int>(static_cast<int>(delta) < 0 ? 0u - delta : delta);
    if ((a > 0 || b > 0) && magnitude >= m_MinimumDelta &&
        (m_GreatPersonRatio > 0 ? b >= a * m_GreatPersonRatio : a >= -(b * m_GreatPersonRatio)))
        return RequirementState::Met;
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bb390
void PlayerGotGreatPerson::OnGreatPersonGained(const GameEffects::UnitReference unit) {
    const auto * context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto * subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == unit->GetOwner() || subject->GetID() == unit->GetOwner())
        Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerGotGreatPerson>> autoregPlayerGotGreatPerson;
}
