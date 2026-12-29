#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsReligionFounder.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlayerIsReligionFounder.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386be0
const char * PlayerIsReligionFounder::GetTypeName() { return "REQUIREMENT_PLAYER_IS_RELIGION_FOUNDER"; }

// Linux XP2 RVA 0x2386bf0
void PlayerIsReligionFounder::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2386c00
RequirementState PlayerIsReligionFounder::Test() {
    const auto* context = GetContext()->QueryInterface<IReligionInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context) {
        if (subject) {
            const auto  c6b39 = context->GetReligion(); auto& founder = std::get<0>(c6b39); (void)founder; auto& type = std::get<1>(c6b39); (void)type;
            if (const auto* player = subject->GetPlayer()) {
                const auto& religion = player->GetReligion();
                if (religion.IsReligionCreatedBy(type, founder))
                    return RequirementState::AlwaysMet;
                if (religion.GetReligionInMajorityOfCities() == type &&
                    religion.GainsFounderBeliefOfMajorityReligion())
                    return RequirementState::AlwaysMet;
            }
        }
    }
    return RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsReligionFounder>> autoregPlayerIsReligionFounder;
}
