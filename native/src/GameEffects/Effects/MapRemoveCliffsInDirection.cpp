#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/MapRemoveCliffsInDirection.hpp"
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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236f940
const char * MapRemoveCliffsInDirection::GetTypeName() { return "EFFECT_MAP_REMOVE_CLIFFS_IN_DIRECTION"; }

// Linux XP2 RVA 0x236f950
void MapRemoveCliffsInDirection::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236f960
bool MapRemoveCliffsInDirection::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iRadius = args.GetNumericValue("Radius", 0).AsInt();
    m_uiDirectionMask = 0x3f;
    return true;
}

// Linux XP2 RVA 0x236fc90
bool MapRemoveCliffsInDirection::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects
