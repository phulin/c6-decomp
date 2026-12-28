#include "GameEffects/Requirements/FoundedNoReligion.hpp"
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
#include "au/GameEffects/Requirements/FoundedNoReligion.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2379c10
const char * FoundedNoReligion::GetTypeName() { return "REQUIREMENT_FOUNDED_NO_RELIGION"; }

// Linux XP2 RVA 0x2379c20
void FoundedNoReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2379ce0
// Linux XP2 RVA 0x2379d40
FoundedNoReligion::~FoundedNoReligion() {
    m_OnReligionFoundedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2379db0
void FoundedNoReligion::OnReligionFounded(GameCore::PlayerTypes, GameCore::ReligionTypes) {
    Invalidate();
}

// Linux XP2 RVA 0x2379c30
bool FoundedNoReligion::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnReligionFoundedHandle = signals.OnReligionFounded.Subscribe(
        // Linux XP2 RVA 0x23ff910
        [this](GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion) {
            OnReligionFounded(ePlayer, eReligion);
        });
    return true;
}

// Linux XP2 RVA 0x2379d60
RequirementState FoundedNoReligion::Test() {
    const auto* view = GetContext()->QueryInterface<IPlayerInterface>();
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
#include "GameEffects/Requirements/FoundedNoReligion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::FoundedNoReligion>> autoregFoundedNoReligion;
}
