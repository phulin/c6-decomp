#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerFoundedNoReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFoundedNoReligion>> autoregPlayerFoundedNoReligion;
}
