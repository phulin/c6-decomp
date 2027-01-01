#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerBanUnitProductionYield.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2bd0
const char * AdjustPlayerBanUnitProductionYield::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_UNIT_PRODUCTION_YIELD"; }

// Linux XP2 RVA 0x23d2be0
void AdjustPlayerBanUnitProductionYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustPlayerBanUnitProductionYield");
    info.Description("Game Effect for banning a specified unit production yield type (Production, Gold, or Faith)");
    info.Argument("YieldType")
        .Description("A text value indicating the YieldType to be banned from player use.")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .DefaultValue("NO_YIELD");
}

// Linux XP2 RVA 0x23d2c40
bool AdjustPlayerBanUnitProductionYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eProductionYield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d2cb0
bool AdjustPlayerBanUnitProductionYield::Apply(GameEffects::PlayerReference object) {
    object->EditUnits().SetBannedProductionYield(m_eProductionYield);
    return true;
}

// Linux XP2 RVA 0x23d2cd0
bool AdjustPlayerBanUnitProductionYield::Remove(GameEffects::PlayerReference object) {
    object->EditUnits().SetBannedProductionYield(GameCore::YieldTypes::NO_YIELD);
    return true;
}

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x23d2cf0
bool GameEffects::Effects::AdjustPlayerBanUnitProductionYield::SupportsRemove() const {
    return true;
}

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>> autoregAdjustPlayerBanUnitProductionYield;

} // namespace
