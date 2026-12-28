#include "GameEffects/Requirements/PlayerLeaderTagMatches.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "au/GameEffects/Requirements/PlayerLeaderTagMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23870d0
const char * PlayerLeaderTagMatches::GetTypeName() { return "REQUIREMENT_PLAYER_LEADER_TAG_MATCHES"; }

// Linux XP2 RVA 0x23870e0
void PlayerLeaderTagMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Tag")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .IsRequired();
    info.SubjectInterface<GameEffects::IPlayerInterface>();
}

// Linux XP2 RVA 0x2387110
bool PlayerLeaderTagMatches::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    const std::string tag = args.GetStringValue("Tag", "");

    GameEffects::RequirementState state = GameEffects::RequirementState::NeverMet;
    if (!tag.empty()) {
        GameEffects::IPlayerInterface* playerInterface =
            GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
        if (playerInterface) {
            const GameCore::LeaderTypes leaderType =
                GameCore::Context::Globals::GetConfiguration()
                    ->GetPlayerConfiguration(static_cast<unsigned>(playerInterface->GetPlayerId()))
                    .GetLeaderTypeID();
            const GameCore::Definition::Leader* leader =
                GameCore::Definitions::GetLeaderDefinitions().Find(static_cast<unsigned>(leaderType));
            if (leader) {
                const GameCore::Tag::Repository* tags = GameCore::Context::Globals::GetTags();
                if (tags->HasTag(leader->GetLeaderTypeHash(), tag))
                    state = GameEffects::RequirementState::AlwaysMet;
            }
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerLeaderTagMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerLeaderTagMatches>> autoregPlayerLeaderTagMatches;
}
