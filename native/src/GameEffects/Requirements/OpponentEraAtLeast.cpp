#include "GameEffects/Requirements/OpponentEraAtLeast.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b65c0
const char * OpponentEraAtLeast::GetTypeName() {
    return "REQUIREMENT_OPPONENT_ERA_AT_LEAST";
}

// Linux XP2 RVA 0x23b65d0
void OpponentEraAtLeast::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("OpponentEraAtLeast");
    info.Description("Checks whether the opponent unit is from this era or later");
    info.Argument("MinimumEra")
        .ArgumentType("database")
        .DatabaseKind("KIND_ERA")
        .IsRequired();
    info.ContextInterface<GameEffects::IPlayerInterface>();
    info.SubjectInterface<GameEffects::IProposedCombatInterface>();
    info.SubjectInterface<GameEffects::IGameInterface>();
}

} // namespace GameEffects::Requirements
