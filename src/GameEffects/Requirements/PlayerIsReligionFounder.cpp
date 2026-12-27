#include "GameEffects/Requirements/PlayerIsReligionFounder.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IReligionInterface.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsReligionFounder.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsReligionFounder>> autoregPlayerIsReligionFounder;
}
