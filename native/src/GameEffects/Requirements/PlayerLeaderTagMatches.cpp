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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23870d0
const char * PlayerLeaderTagMatches::GetTypeName() { return "REQUIREMENT_PLAYER_LEADER_TAG_MATCHES"; }

// Linux XP2 RVA 0x23870e0
void PlayerLeaderTagMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Tag")
        .ArgumentType("text")
        .IsRequired();
    info.SubjectInterface<GameEffects::IPlayerInterface>();
}

// Linux XP2 RVA 0x2387110
bool PlayerLeaderTagMatches::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    const auto tag = arguments.GetStringValue("Tag", "");

    auto state = GameEffects::RequirementState::NeverMet;
    if (!tag.empty()) {
        const auto* subject = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
        if (subject) {
            const auto* configuration = GameCore::Context::Globals::GetConfiguration();
            const auto playerId = subject->GetPlayerId();
            const auto& playerConfiguration =
                configuration->GetPlayerConfiguration(static_cast<unsigned>(playerId));
            const auto leaderId = playerConfiguration.GetLeaderTypeID();
            const auto* leader = GameCore::Definitions::GetLeaderDefinitions().Find(
                static_cast<unsigned>(leaderId));
            if (leader) {
                const auto* tags = GameCore::Context::Globals::GetTags();
                const auto leaderTypeHash = leader->GetLeaderTypeHash();
                if (tags->HasTag(leaderTypeHash, tag))
                    state = GameEffects::RequirementState::AlwaysMet;
            }
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements
