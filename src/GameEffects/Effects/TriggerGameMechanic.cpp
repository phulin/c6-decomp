#include "GameEffects/Effects/TriggerGameMechanic.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AddBelief.hpp"
#include "GameEffects/Effects/AddUpgradeMilitaryFormationOnCityConquest.hpp"
#include "GameEffects/Effects/AdjustAccumulatingBonus.hpp"
#include "GameEffects/Effects/AdjustActiveBuildingProduction.hpp"
#include "GameEffects/Effects/AdjustAnyonePlunderFavor.hpp"
#include "GameEffects/Effects/AdjustAnyoneTradeToFavor.hpp"
#include "GameEffects/Effects/AdjustBonusRate.hpp"
#include "GameEffects/Effects/AdjustCityProperty.hpp"
#include "GameEffects/Effects/AdjustCultureBombConvertsCity.hpp"
#include "GameEffects/Effects/AdjustDisablePatronage.hpp"
#include "GameEffects/Effects/AdjustGovernorUseFavor.hpp"
#include "GameEffects/Effects/AdjustPlayerBanPolicy.hpp"
#include "GameEffects/Effects/AdjustPlayerBanUnitProductionYield.hpp"
#include "GameEffects/Effects/AdjustPlayerEraScore.hpp"
#include "GameEffects/Effects/AdjustPlayerGainTilesEnRoute.hpp"
#include "GameEffects/Effects/AdjustPlayerImmediateTradingPost.hpp"
#include "GameEffects/Effects/AdjustPlayerImprovedRouteLevel.hpp"
#include "GameEffects/Effects/AdjustPlayerNoOccupationPenalties.hpp"
#include "GameEffects/Effects/AdjustPlayerProperty.hpp"
#include "GameEffects/Effects/AdjustPlayerScienceVP.hpp"
#include "GameEffects/Effects/AdjustPlayerValidUnitBuild.hpp"
#include "GameEffects/Effects/AdjustValidFeaturesWonders.hpp"
#include "GameEffects/Effects/AssignPlayerProperty.hpp"
#include "GameEffects/Effects/CityGrantHero.hpp"
#include "GameEffects/Effects/CityRemoveOtherReligions.hpp"
#include "GameEffects/Effects/GrantCityOwnerInfluenceTokenWonder.hpp"
#include "GameEffects/Effects/GrantYieldPerResourceTypeInCity.hpp"
#include "GameEffects/Effects/PlayerDiscoverHero.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/TriggerGameMechanic.cpp.h"

namespace Platform {
int strcmp(const char *, const char *);
}

// Linux XP2 RVA 0x2371bd0
bool GameEffects::Effects::TriggerGameMechanic::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371a60
const char * TriggerGameMechanic::GetTypeName() { return "EFFECT_TRIGGER_GAME_MECHANIC"; }

// Linux XP2 RVA 0x2371a70
void TriggerGameMechanic::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("MechanicName")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .IsRequired();
}

// Linux XP2 RVA 0x2371aa0
bool TriggerGameMechanic::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_MechanicName = args.GetStringValue("MechanicName", "").c_str();
    return true;
}

// Linux XP2 RVA 0x2371b50
bool TriggerGameMechanic::Apply(GameEffects::GameReference) {
    if (Platform::strcmp(m_MechanicName.c_str(), "GenerateLandAntiquities") == 0) {
        GameCore::Game::Archaeology::Edit().GenerateLandSites();
        return true;
    }
    if (Platform::strcmp(m_MechanicName.c_str(), "GenerateSeaAntiquities") == 0) {
        GameCore::Game::Archaeology::Edit().GenerateNavalSites();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2371bc0
bool TriggerGameMechanic::Remove(GameEffects::GameReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/TriggerGameMechanic.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic>> autoregTriggerGameMechanic;
}
