#include "GameEffects/Requirements/PlayerGotGreatPerson.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerGotGreatPerson.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerGotGreatPerson>> autoregPlayerGotGreatPerson;
}
