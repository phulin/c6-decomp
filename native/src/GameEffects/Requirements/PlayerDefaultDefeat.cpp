#include "GameEffects/Requirements/PlayerDefaultDefeat.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237d2d0
const char * PlayerDefaultDefeat::GetTypeName() { return "REQUIREMENT_PLAYER_DEFAULT_DEFEAT"; }

// Linux XP2 RVA 0x237d2e0
void PlayerDefaultDefeat::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("PlayerDefaultDefeat");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Requirement for handling the most common causes of a player being defeated.");
    info.Argument("IgnoreCities")
        .Description("If set, the requirement will ignore checking the player's cities.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("IgnoreUnits")
        .Description("If set, the requirement will ignore checking the player's units.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("UnitType")
        .Description("If defined, the player must possess at least 1 'UnitType' or (if IgnoreCities is false) the player must possess at least one city.")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .DefaultValue("UNIT_SETTLER");
}

// Linux XP2 RVA 0x237d770
// Linux XP2 RVA 0x237d7f0
PlayerDefaultDefeat::~PlayerDefaultDefeat() {
    m_OnCityDestroyedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237da90
void PlayerDefaultDefeat::OnCityDestroyed(GameCore::City::Instance* city) {
    if (city && city->GetOwner() == m_PlayerId) Invalidate();
}

// Linux XP2 RVA 0x237dac0
void PlayerDefaultDefeat::OnUnitDestroyed(GameCore::Unit::Instance* unit) {
    if (unit && unit->GetOwner() == m_PlayerId &&
        (m_SettlerType == GameCore::UnitTypes::NO_UNIT || unit->GetType() == m_SettlerType)) Invalidate();
}

} // namespace GameEffects::Requirements
