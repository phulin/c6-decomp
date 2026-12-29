#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_FoundedNoReligion.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::FoundedNoReligion>> autoregFoundedNoReligion;
}
