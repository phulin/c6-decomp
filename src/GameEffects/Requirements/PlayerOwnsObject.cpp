#include "GameEffects/Requirements/PlayerOwnsObject.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "au/GameEffects/Requirements/PlayerOwnsObject.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23886b0
const char * PlayerOwnsObject::GetTypeName() { return "REQUIREMENT_PLAYER_OWNS_OBJECT"; }

// Linux XP2 RVA 0x23886c0
void PlayerOwnsObject::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23886d0
bool PlayerOwnsObject::OnInitialize(const RequirementParameters&) {
    const auto context = GetContext();
    const auto subject = GetSubject();
    const auto* owner = context && subject ? context->QueryInterface<IPlayerInterface>() : nullptr;
    const auto* target = owner ? subject->QueryInterface<IPlayerInterface>() : nullptr;
    const bool met = target && owner->GetPlayer()->GetID() == target->GetPlayer()->GetID();
    SetState(met ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerOwnsObject.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerOwnsObject>> autoregPlayerOwnsObject;
}
