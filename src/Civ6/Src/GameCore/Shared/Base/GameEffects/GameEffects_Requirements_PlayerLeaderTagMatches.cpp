#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerLeaderTagMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerLeaderTagMatches>> autoregPlayerLeaderTagMatches;
}
