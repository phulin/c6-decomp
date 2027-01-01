#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasCivilizationOrLeaderTrait.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2380270
const char * PlayerHasCivilizationOrLeaderTrait::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CIVILIZATION_OR_LEADER_TRAIT"; }

// Linux XP2 RVA 0x2380280
void PlayerHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2380290
bool PlayerHasCivilizationOrLeaderTrait::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    ArgumentProcessor args(parameters);
    // XP2 stores the temporary's buffer and destroys the string immediately.
    // The pointer is dangling when Test later hashes it.
    m_szTrait = args.GetStringValue("TraitType", "").c_str();
    return true;
}

// Linux XP2 RVA 0x2380320
PlayerHasCivilizationOrLeaderTrait::~PlayerHasCivilizationOrLeaderTrait() {}

// Linux XP2 RVA 0x2380340
RequirementState PlayerHasCivilizationOrLeaderTrait::Test() {
    const auto* gameInterface = GetContext()->QueryInterface<IGameInterface>();
    if (gameInterface) {
        const auto& subject = GetSubject();
        auto* playerInterface = subject->QueryInterface<IPlayerInterface>();
        if (!playerInterface) {
            playerInterface = subject->QueryInterface<IPlayerInterface>();
        }

        if (playerInterface) {
            const auto* subPlayerInstance = playerInterface->GetPlayer();
            const auto eCivilization = subPlayerInstance->GetConfiguration().GetCivilizationTypeID();
            const auto& kCivs = GameCore::Definitions::GetCivilizationDefinitions();
            const auto* civ = kCivs.Find(static_cast<uint>(eCivilization));
            const auto eLeader = subPlayerInstance->GetConfiguration().GetLeaderTypeID();
            const auto& kLeaders = GameCore::Definitions::GetLeaderDefinitions();
            const auto* leader = kLeaders.Find(static_cast<uint>(eLeader));

            const uint uiTraitHash = GameCore::Utilities::MakeHash(m_szTrait);
            const auto& kTraits = GameCore::Definitions::GetTraitDefinitions();
            const auto* trait = kTraits.Find(uiTraitHash);
            if (trait) {
                if (civ) {
                    if (civ->GetTraitCollection().Contains(trait)) static_cast<void>(RequirementState::Met);
                }
                if (leader) {
                    if (leader->GetTraitCollection().Contains(trait)) static_cast<void>(RequirementState::Met);
                }
            }
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait>> autoregPlayerHasCivilizationOrLeaderTrait;

} // namespace
