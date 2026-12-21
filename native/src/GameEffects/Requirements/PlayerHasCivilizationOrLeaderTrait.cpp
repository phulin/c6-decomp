#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/Requirements/PlayerHasCivilizationOrLeaderTrait.hpp"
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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2380270
const char * PlayerHasCivilizationOrLeaderTrait::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CIVILIZATION_OR_LEADER_TRAIT"; }

// Linux XP2 RVA 0x2380280
void PlayerHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2380320
PlayerHasCivilizationOrLeaderTrait::~PlayerHasCivilizationOrLeaderTrait() = default;

// Linux XP2 RVA 0x2380290
bool PlayerHasCivilizationOrLeaderTrait::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    // Keep the definition's spelling alive instead of retaining a temporary string's c_str().
    struct TraitArguments : ArgumentProcessor {
        using ArgumentProcessor::ArgumentProcessor;
        using ArgumentProcessor::FindArgument;
    };
    TraitArguments args(parameters);
    const auto* trait = args.FindArgument("TraitType");
    m_szTrait = trait ? trait->Value.c_str() : "";
    return true;
}

} // namespace GameEffects::Requirements
