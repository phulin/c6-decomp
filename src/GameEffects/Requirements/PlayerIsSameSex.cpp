#include "GameEffects/Requirements/PlayerIsSameSex.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/AllianceSharesSecretSociety.hpp"
#include "GameEffects/Requirements/PlayerEraAtLeast.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include <cstring>
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "au/GameEffects/Requirements/PlayerIsSameSex.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bfd00
const char * PlayerIsSameSex::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SAME_SEX"; }

// Linux XP2 RVA 0x23bfd10
void PlayerIsSameSex::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bfd20
bool PlayerIsSameSex::OnInitialize(const GameEffects::RequirementParameters &) {
    return true;
}

// Linux XP2 RVA 0x23bfd30
RequirementState PlayerIsSameSex::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        const auto* owner = context->GetPlayer();
        const auto* player = subject->GetPlayer();
        const auto& leaders = GameCore::Definitions::GetLeaderDefinitions();
        const auto* first = leaders.Find(static_cast<unsigned>(owner->GetConfiguration().GetLeaderTypeID()));
        const auto* second = leaders.Find(static_cast<unsigned>(player->GetConfiguration().GetLeaderTypeID()));
        if (first && second && std::strcmp(first->GetSex(), second->GetSex()) == 0)
            return RequirementState::AlwaysMet;
    }
    return RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsSameSex.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSameSex>> autoregPlayerIsSameSex;
}
