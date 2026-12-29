#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.parts/InstanceValues.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTechs_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e2060
InstanceValues::InstanceValues(GameCore::Cache::Player::Instance * parent)
    : m_kCities(parent),
      m_kDistricts(parent),
      m_kTechs(parent),
      m_kUnits(parent),
      m_kCulture(parent),
      m_kDiplomacy(parent),
      m_kReligion(parent),
      m_kResources(parent),
      m_kTrade(parent),
      m_kTreasury(parent),
      m_kWMDs(parent),
      m_kImprovements(parent),
      m_kStats(parent),
      m_kGreatPeoplePoints(parent),
      m_kInfluence(parent),
      m_kDiplomaticAI(parent),
      m_kGrandStrategicAI(parent),
      m_kInfluenceMap(parent),
      m_kGovernors(parent) {}

} // namespace GameCore::Cache::Player

#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_WMDs.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_WMDs.inl"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e23f0
Instance::~Instance() {
    delete m_pkValues;
}

// Linux XP2 RVA 0x27e28d0
GameCore::Cache::Player::Cities & Instance::EditCities() {
    return m_pkValues->m_kCities;
}

// Linux XP2 RVA 0x27e28e0
GameCore::Cache::Player::Districts & Instance::EditDistricts() {
    return m_pkValues->m_kDistricts;
}

// Linux XP2 RVA 0x27e28f0
GameCore::Cache::Player::Units & Instance::EditUnits() {
    return m_pkValues->m_kUnits;
}

// Linux XP2 RVA 0x27e2900
GameCore::Cache::Player::Techs & Instance::EditTechs() {
    return m_pkValues->m_kTechs;
}

// Linux XP2 RVA 0x27e2910
GameCore::Cache::Player::Culture & Instance::EditCulture() {
    return m_pkValues->m_kCulture;
}

// Linux XP2 RVA 0x27e2920
GameCore::Cache::Player::Diplomacy & Instance::EditDiplomacy() {
    return m_pkValues->m_kDiplomacy;
}

// Linux XP2 RVA 0x27e2930
GameCore::Cache::AI::Diplomatic & Instance::EditDiplomaticAI() {
    return m_pkValues->m_kDiplomaticAI;
}

// Linux XP2 RVA 0x27e2940
GameCore::Cache::AI::GrandStrategic & Instance::EditGrandStrategicAI() {
    return m_pkValues->m_kGrandStrategicAI;
}

// Linux XP2 RVA 0x27e2950
GameCore::Cache::Player::Religion & Instance::EditReligion() {
    return m_pkValues->m_kReligion;
}

// Linux XP2 RVA 0x27e2960
GameCore::Cache::Player::Resources & Instance::EditResources() {
    return m_pkValues->m_kResources;
}

// Linux XP2 RVA 0x27e2970
GameCore::Cache::Player::Trade & Instance::EditTrade() {
    return m_pkValues->m_kTrade;
}

// Linux XP2 RVA 0x27e2980
GameCore::Cache::Player::Treasury & Instance::EditTreasury() {
    return m_pkValues->m_kTreasury;
}

// Linux XP2 RVA 0x27e2990
GameCore::Cache::Player::WMDs & Instance::EditWMDs() {
    return m_pkValues->m_kWMDs;
}

// Linux XP2 RVA 0x27e29a0
GameCore::Cache::Player::Improvements & Instance::EditImprovements() {
    return m_pkValues->m_kImprovements;
}

// Linux XP2 RVA 0x27e29b0
GameCore::Cache::Player::Stats & Instance::EditStats() {
    return m_pkValues->m_kStats;
}

// Linux XP2 RVA 0x27e29c0
GameCore::Cache::Player::GreatPeoplePoints & Instance::EditGreatPeoplePoints() {
    return m_pkValues->m_kGreatPeoplePoints;
}

// Linux XP2 RVA 0x27e29d0
GameCore::Cache::Player::Influence & Instance::EditInfluence() {
    return m_pkValues->m_kInfluence;
}

// Linux XP2 RVA 0x27e29e0
GameCore::Cache::AI::InfluenceMap & Instance::EditInfluenceMap() {
    return m_pkValues->m_kInfluenceMap;
}

// Linux XP2 RVA 0x27e29f0
GameCore::Cache::Player::Governors & Instance::EditGovernors() {
    return m_pkValues->m_kGovernors;
}

// Linux XP2 RVA 0x27e2a00
void Instance::Uninitialize() {
    EditCities().Uninitialize();
    EditDistricts().Uninitialize();
    EditUnits().Uninitialize();
    EditTechs().Uninitialize();
    EditCulture().Uninitialize();
    EditDiplomacy().Uninitialize();
    EditDiplomaticAI().Uninitialize();
    EditGrandStrategicAI().Uninitialize();
    EditReligion().Uninitialize();
    EditResources().Uninitialize();
    EditTrade().Uninitialize();
    EditTreasury().Uninitialize();
    EditWMDs().Uninitialize();
    EditImprovements().Uninitialize();
    EditStats().Uninitialize();
    EditGreatPeoplePoints().Uninitialize();
    EditInfluence().Uninitialize();
    EditInfluenceMap().Uninitialize();
    EditGovernors().Uninitialize();
}

// Linux XP2 RVA 0x27e32a0
const GameCore::Cache::Player::Cities & Instance::GetCities() const {
    return m_pkValues->m_kCities;
}

// Linux XP2 RVA 0x27e32b0
const GameCore::Cache::Player::Districts & Instance::GetDistricts() const {
    return m_pkValues->m_kDistricts;
}

// Linux XP2 RVA 0x27e32c0
const GameCore::Cache::Player::Techs & Instance::GetTechs() const {
    return m_pkValues->m_kTechs;
}

// Linux XP2 RVA 0x27e32d0
const GameCore::Cache::Player::Resources & Instance::GetResources() const {
    return m_pkValues->m_kResources;
}

// Linux XP2 RVA 0x27e32e0
const GameCore::Cache::Player::Culture & Instance::GetCulture() const {
    return m_pkValues->m_kCulture;
}

// Linux XP2 RVA 0x27e32f0
const GameCore::Cache::Player::Diplomacy & Instance::GetDiplomacy() const {
    return m_pkValues->m_kDiplomacy;
}

// Linux XP2 RVA 0x27e3300
const GameCore::Cache::AI::Diplomatic & Instance::GetDiplomaticAI() const {
    return m_pkValues->m_kDiplomaticAI;
}

// Linux XP2 RVA 0x27e3310
const GameCore::Cache::AI::GrandStrategic & Instance::GetGrandStrategicAI() const {
    return m_pkValues->m_kGrandStrategicAI;
}

// Linux XP2 RVA 0x27e3320
const GameCore::Cache::Player::Religion & Instance::GetReligion() const {
    return m_pkValues->m_kReligion;
}

// Linux XP2 RVA 0x27e3330
const GameCore::Cache::Player::Trade & Instance::GetTrade() const {
    return m_pkValues->m_kTrade;
}

// Linux XP2 RVA 0x27e3340
const GameCore::Cache::Player::Treasury & Instance::GetTreasury() const {
    return m_pkValues->m_kTreasury;
}

// Linux XP2 RVA 0x27e3350
const GameCore::Cache::Player::Units & Instance::GetUnits() const {
    return m_pkValues->m_kUnits;
}

// Linux XP2 RVA 0x27e3360
const GameCore::Cache::Player::WMDs & Instance::GetWMDs() const {
    return m_pkValues->m_kWMDs;
}

// Linux XP2 RVA 0x27e3370
const GameCore::Cache::Player::Improvements & Instance::GetImprovements() const {
    return m_pkValues->m_kImprovements;
}

// Linux XP2 RVA 0x27e3380
const GameCore::Cache::Player::Stats & Instance::GetStats() const {
    return m_pkValues->m_kStats;
}

// Linux XP2 RVA 0x27e3390
const GameCore::Cache::Player::GreatPeoplePoints & Instance::GetGreatPeoplePoints() const {
    return m_pkValues->m_kGreatPeoplePoints;
}

// Linux XP2 RVA 0x27e33a0
const GameCore::Cache::Player::Influence & Instance::GetInfluence() const {
    return m_pkValues->m_kInfluence;
}

// Linux XP2 RVA 0x27e33b0
const GameCore::Cache::AI::InfluenceMap & Instance::GetInfluenceMap() const {
    return m_pkValues->m_kInfluenceMap;
}

// Linux XP2 RVA 0x27e33c0
const GameCore::Cache::Player::Governors & Instance::GetGovernors() const {
    return m_pkValues->m_kGovernors;
}

// Linux XP2 RVA 0x27e3260
bool Instance::CanUnreadyTurn() const {
    if (!GameCore::Player::Manager::GetInstance().IsValid(m_kConstant.m_id)) return false;
    return GameCore::Player::Manager::GetInstance().GetPlayer(m_kConstant.m_id).CanUnreadyTurn();
}

// Linux XP2 RVA 0x27e2f00
void Instance::Update(const GameCore::Cache::Player::EventStream::PlayerEntry & kEventData, bool bUpdateChildObjects) {
    m_kVariant = kEventData.m_kVariants;
    m_kProperties.Copy(kEventData.m_kProperties, nullptr, false);
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e2fe0
int Instance::GetCategoryScore(int eCategory) const {
    auto* at = GameCore::Definitions::GetScoringCategoryDefinitions().At(eCategory);
    if (GameCore::Player::Manager::GetInstance().IsValid(m_kConstant.m_id)) {
        auto& scoring = GameCore::Player::Manager::GetInstance().GetPlayer(m_kConstant.m_id).GetScoring();
        return scoring.GetCategoryScore(at);
    }
    return 0;
}

// Linux XP2 RVA 0x27e30a0
int Instance::GetFavor() const {
    if (GameCore::Player::Manager::GetInstance().IsValid(m_kConstant.m_id)) return GameCore::Player::Congress::Get(m_kConstant.m_id).GetDiplomaticFavor();
    return 0;
}

// Linux XP2 RVA 0x27e31f0
int Instance::GetFavorEnteringCongress() const {
    if (GameCore::Player::Manager::GetInstance().IsValid(m_kConstant.m_id)) return GameCore::Player::Congress::Get(m_kConstant.m_id).GetDiplomaticFavorEnteringCongress();
    return 0;
}

// Linux XP2 RVA 0x27e30d0
GameCore::FixedPoint Instance::GetFavorPerTurn() const {
    if (GameCore::Player::Manager::GetInstance().IsValid(m_kConstant.m_id)) return GameCore::Player::Congress::Get(m_kConstant.m_id).GetDiplomaticFavorPerTurn(false).Value();
    return FixedPointT<8u>(0);
}

// Linux XP2 RVA 0x27e2f80
GameCore::FixedPoint Instance::GetYieldRate(GameCore::YieldTypes eYield) const {
    if (GameCore::Player::Manager::GetInstance().IsValid(m_kConstant.m_id)) return GameCore::Player::Manager::GetInstance().GetPlayer(m_kConstant.m_id).GetYieldRate(eYield);
    return FixedPointT<8u>(0);
}

// Linux XP2 RVA 0x27e3220
bool Instance::IsTurnActiveComplete() const {
    if (IsTurnActive() && GameCore::Player::Manager::GetInstance().IsValid(m_kConstant.m_id)) return GameCore::Player::Manager::GetInstance().GetPlayer(m_kConstant.m_id).IsTurnActiveComplete();
    return false;
}

} // namespace GameCore::Cache::Player

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"

namespace GameCore::Cache::Player {

FixedPoint Instance::GetCivilianLoyalty() const {
    auto& players = GameCore::Player::Manager::GetInstance();
    if (!players.IsValid(GetID())) return FixedPoint(0);
    return players.GetPlayer(GetID()).GetCulturalIdentity().GetCivWideLoyaltyPerCivilian();
}

} // namespace GameCore::Cache::Player
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
namespace GameCore::Cache::Player {

std::string Instance::GetFavorPerTurnToolTip() const {
    if (!GameCore::Player::Manager::GetInstance().IsValid(m_kConstant.m_id)) return "";
    return GameCore::Player::Congress::Get(m_kConstant.m_id).GetDiplomaticFavorPerTurn(true).GenerateToolTip();
}

} // namespace GameCore::Cache::Player
#endif

#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e2430
void Instance::Initialize(const GameCore::Player::Instance* pkPlayer, bool bInitializeChildObjects) {
    Fill(pkPlayer, &m_kConstant);
    Fill(pkPlayer, &m_kVariant, C6_CACHE_FULL);
    if (!bInitializeChildObjects) return;

    m_kProperties.Copy(pkPlayer->GetDynamicProperties(), nullptr, false);
    EditCities().Initialize(&pkPlayer->GetCities(), true);
    EditDistricts().Initialize(&pkPlayer->GetDistricts(), true);
    EditUnits().Initialize(&pkPlayer->GetUnits(), true);
    EditTechs().Initialize(&pkPlayer->GetTechs(), bInitializeChildObjects);
    EditCulture().Initialize(&pkPlayer->GetCulture(), bInitializeChildObjects);
    EditDiplomacy().Initialize(&pkPlayer->GetDiplomacy(), bInitializeChildObjects);
    EditDiplomaticAI().Initialize(&pkPlayer->GetDiplomaticAI(), bInitializeChildObjects);
    EditGrandStrategicAI().Initialize(&pkPlayer->GetGrandStrategicAI(), bInitializeChildObjects);
    EditGrandStrategicAI().Initialize(&pkPlayer->GetCultureAI(), bInitializeChildObjects);
    EditGrandStrategicAI().Initialize(&pkPlayer->GetResearchAI(), bInitializeChildObjects);
    EditReligion().Initialize(&pkPlayer->GetReligion(), bInitializeChildObjects);
    EditResources().Initialize(&pkPlayer->GetResources(), bInitializeChildObjects);
    EditTrade().Initialize(&pkPlayer->GetTrade(), bInitializeChildObjects);
    EditTreasury().Initialize(&pkPlayer->GetTreasury(), bInitializeChildObjects);
    EditWMDs().Initialize(&pkPlayer->GetWMDs());
    EditImprovements().Initialize(&pkPlayer->GetImprovements());
    EditStats().Initialize(&pkPlayer->GetStats(), true);
    EditGreatPeoplePoints().Initialize(&pkPlayer->GetGreatPeoplePoints(), bInitializeChildObjects);
    EditInfluence().Initialize(&pkPlayer->GetInfluence(), bInitializeChildObjects);
    EditInfluenceMap().Initialize(&pkPlayer->GetInfluenceMap());
    EditGovernors().Initialize(&GameCore::Player::Governors::Get(pkPlayer), bInitializeChildObjects);
}

// Linux XP2 RVA 0x27e2750
void Instance::Fill(const GameCore::Player::Instance* pkPlayer, GameCore::Player::Reflection::Constants1* pkData) {
    pkData->m_id = pkPlayer->GetID();
    pkData->m_team = pkPlayer->GetTeam();
    pkData->m_eCivilization = pkPlayer->GetCivilizationType();
    pkData->m_bWasEverAlive = pkPlayer->m_bWasEverAlive.get();
}

// Linux XP2 RVA 0x27e2790
void Instance::Fill(const GameCore::Player::Instance* pkPlayer, GameCore::Player::Reflection::Variants1* pkData, bool) {
    pkData->m_iScore = pkPlayer->GetScore();
    pkData->m_eEra = pkPlayer->GetEras().GetEra();
    pkData->m_bIsAlive = pkPlayer->m_bIsAlive.get();
    pkData->m_bIsMajor = pkPlayer->IsMajor();
    pkData->m_bIsMinor = pkPlayer->IsMinor();
    pkData->m_bIsFreeCities = pkPlayer->IsFreeCities();
    pkData->m_bIsTurnActive = pkPlayer->m_bIsTurnActive.get();
    pkData->m_bNeedsTurnActiveUpdate = GameCore::Player::Processor::NeedsTurnActivateUpdate(*pkPlayer);
    pkData->m_bDynamicTurnsSimultaneousMode = pkPlayer->m_bDynamicTurnsSimultaneousMode.get();
    pkData->m_bIsSimultaneousTurns = pkPlayer->IsSimultaneousTurns();
    pkData->m_bIsHuman = pkPlayer->IsHuman();
    pkData->m_eEndTurnBlockingType = pkPlayer->m_eEndTurnBlockingType;
    pkData->m_aeAgendas = pkPlayer->GetAgendas();
    pkData->m_aeAgendaVisibilities.assign(pkData->m_aeAgendas.size(), static_cast<DiplomaticVisibilityTypes>(-1));
    for (uint i = 0; i < pkData->m_aeAgendas.size(); ++i)
        pkData->m_aeAgendaVisibilities[i] = pkPlayer->GetVisibilityForAgenda(pkData->m_aeAgendas[i]);
}

// Linux XP2 RVA 0x27e2b50
void Instance::Update(const GameCore::Player::Instance* pkPlayer, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::Player::Reflection::Variants1 kVariants;
        Fill(pkPlayer, &kVariants, C6_CACHE_FULL);
    }
    Fill(pkPlayer, &m_kVariant, C6_CACHE_FULL);
    if (!bUpdateChildObjects) return;

    m_kProperties.Copy(pkPlayer->GetDynamicProperties(), nullptr, false);
    EditCities().Update(&pkPlayer->GetCities(), true, bSyncCheck);
    EditDistricts().Update(&pkPlayer->GetDistricts(), true, bSyncCheck);
    EditUnits().Update(&pkPlayer->GetUnits(), true, bSyncCheck);
    EditTechs().Update(&pkPlayer->GetTechs(), true, bSyncCheck);
    EditCulture().Update(&pkPlayer->GetCulture(), true, bSyncCheck);
    EditDiplomacy().Update(&pkPlayer->GetDiplomacy(), true, bSyncCheck);
    EditDiplomaticAI().Update(&pkPlayer->GetDiplomaticAI(), true);
    auto&& r_ = EditGrandStrategicAI();
    r_.Update(&pkPlayer->GetGrandStrategicAI(), true);
    r_.Update(&pkPlayer->GetCultureAI(), true);
    r_.Update(&pkPlayer->GetResearchAI(), true);
    EditReligion().Update(&pkPlayer->GetReligion(), true, bSyncCheck);
    EditResources().Update(&pkPlayer->GetResources(), true, bSyncCheck);
    EditTrade().Update(&pkPlayer->GetTrade(), true, bSyncCheck);
    EditTreasury().Update(&pkPlayer->GetTreasury(), true, bSyncCheck);
    EditWMDs().Update(&pkPlayer->GetWMDs(), true, bSyncCheck);
    EditImprovements().Update(&pkPlayer->GetImprovements(), true, bSyncCheck);
    EditStats().Update(&pkPlayer->GetStats(), true, bSyncCheck);
    EditGreatPeoplePoints().Update(&pkPlayer->GetGreatPeoplePoints(), true, bSyncCheck);
    EditInfluence().Update(&pkPlayer->GetInfluence(), true, bSyncCheck);
    EditInfluenceMap().Update(&pkPlayer->GetInfluenceMap(), bSyncCheck);
    EditGovernors().Update(&GameCore::Player::Governors::Get(pkPlayer), true, bSyncCheck);
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e2f40
bool Instance::IsBarbarian() const {
    if (!GameCore::Player::Manager::GetInstance().IsValid(m_kConstant.m_id)) return false;
    return GameCore::Player::Manager::GetInstance().GetPlayer(m_kConstant.m_id).IsBarbarian();
}

} // namespace GameCore::Cache::Player
