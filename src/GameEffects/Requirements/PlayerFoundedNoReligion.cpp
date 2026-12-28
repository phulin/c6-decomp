#include "GameEffects/Requirements/PlayerFoundedNoReligion.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "au/GameEffects/Requirements/PlayerFoundedNoReligion.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23baef0
const char * PlayerFoundedNoReligion::GetTypeName() { return "REQUIREMENT_PLAYER_FOUNDED_NO_RELIGION"; }

// Linux XP2 RVA 0x23baf00
void PlayerFoundedNoReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bafc0
// Linux XP2 RVA 0x23bb020
PlayerFoundedNoReligion::~PlayerFoundedNoReligion() {
    m_OnReligionFoundedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bb090
void PlayerFoundedNoReligion::OnReligionFounded(GameCore::PlayerTypes, GameCore::ReligionTypes) {
    Invalidate();
}

// Linux XP2 RVA 0x23baf10
bool PlayerFoundedNoReligion::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnReligionFoundedHandle = signals.OnReligionFounded.Subscribe(
        // Linux XP2 RVA 0x24131f0
        [this](GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion) {
            OnReligionFounded(ePlayer, eReligion);
        });
    return true;
}

// Linux XP2 RVA 0x23bb040
RequirementState PlayerFoundedNoReligion::Test() {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    const auto* player = view ? view->GetPlayer() : nullptr;
    auto state = RequirementState::NeverMet;
    if (!player || player->GetReligion().GetReligionTypeCreated() == GameCore::ReligionTypes::NO_RELIGION) {
        state = RequirementState::Met;
    }
    return state;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerFoundedNoReligion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFoundedNoReligion>> autoregPlayerFoundedNoReligion;
}
