#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameEffects/Effects/AdjustPlayerBanUnitProductionYield.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerBanUnitProductionYield.cpp.h"

// Linux XP2 RVA 0x23d2cf0
bool GameEffects::Effects::AdjustPlayerBanUnitProductionYield::SupportsRemove() const {
    return true;
}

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

// Linux XP2 RVA 0x23d2c40
bool AdjustPlayerBanUnitProductionYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eProductionYield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerBanUnitProductionYield.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>> autoregAdjustPlayerBanUnitProductionYield;
}
