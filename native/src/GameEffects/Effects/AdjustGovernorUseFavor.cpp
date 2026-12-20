#include "GameEffects/Effects/AdjustGovernorUseFavor.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0f80
const char * AdjustGovernorUseFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOVERNOR_FAVOR"; }

// Linux XP2 RVA 0x23d0f90
void AdjustGovernorUseFavor::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustGovernorUseFavor");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Game Effect for granting Favor through promoting the specified governor type OR neutralizing all governors of the specified type");
    info.Argument("GovernorType")
        .Description("A text value indicating the Governor type that grants favor when promoted.")
        .ArgumentType("text")
        .DefaultValue("NO_GOVERNOR");
    info.Argument("Neutralize")
        .Description("A boolean value determining if the Governor type should be neutralized.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("FavorAmount")
        .Description("An integer value indicating the amount of favor gained when the specified governor is promoted")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

} // namespace GameEffects::Effects
