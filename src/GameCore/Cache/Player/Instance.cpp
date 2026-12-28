#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Player/ScoringAccess.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Player/Congress.inl"
#include "GameCore/Player/Congress.hpp"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "GameCore/Player/Scoring.hpp"
#include "Types/VectorLifetime.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/AI/Diplomatic.hpp"
#include "GameCore/Cache/AI/GrandStrategic.hpp"
#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Cache/Player/EventStream/PlayerEntry.hpp"
#include "GameCore/Cache/Player/Governors.hpp"
#include "GameCore/Cache/Player/GreatPeoplePoints.hpp"
#include "GameCore/Cache/Player/Improvements.hpp"
#include "GameCore/Cache/Player/Influence.hpp"
#include "GameCore/Cache/Player/InstanceValues.hpp"
#include "GameCore/Cache/Player/Religion.hpp"
#include "GameCore/Cache/Player/Resources.hpp"
#include "GameCore/Cache/Player/Stats.hpp"
#include "GameCore/Cache/Player/Techs.hpp"
#include "GameCore/Cache/Player/Trade.hpp"
#include "GameCore/Cache/Player/Treasury.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Cache/Player/WMDs.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Cache/Player/Instance.cpp.h"

namespace GameCore::Cache::Player {













// Linux XP2 RVA 0x279b5a0
GameCore::TeamTypes Instance::GetTeam() const {
    return m_kConstant.m_team;
}

// Linux XP2 RVA 0x279b930
GameCore::Cache::Player::PlayerID Instance::GetComponentID() const {
    return {GameCore::PlayerTypes(m_kConstant.m_id), 0, GameCore::Player::ComponentID::PLAYER};
}

// Linux XP2 RVA 0x279b950
int Instance::GetScore() const {
    return m_kVariant.m_iScore;
}

// Linux XP2 RVA 0x279b960
GameCore::EraTypes Instance::GetEra() const {
    return m_kVariant.m_eEra;
}

// Linux XP2 RVA 0x279b970
bool Instance::IsMinor() const {
    return m_kVariant.m_bIsMinor;
}

// Linux XP2 RVA 0x279b980
bool Instance::IsAI() const {
    return WasEverAlive() && !IsHuman();
}

// Linux XP2 RVA 0x279e580
const ::Types::Vector<GameCore::AgendaTypes, ::Types::LinearAlloc::Default<1, 0> > & Instance::GetAgendas() const {
    return m_kVariant.m_aeAgendas;
}

// Linux XP2 RVA 0x279e630
const ::Data::TypedVariantMap & Instance::GetProperties() const {
    return m_kProperties;
}

// Linux XP2 RVA 0x27e2300
Instance::Instance(GameCore::PlayerTypes id)
    : m_pkValues(nullptr) {
    m_pkValues = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.cpp",
        113, 51, 0) GameCore::Cache::Player::InstanceValues(this);
    m_kVariant.m_bIsAlive = false;
    m_kVariant.m_bIsHuman = false;
    m_kConstant.m_bWasEverAlive = false;
    m_kConstant.m_team = static_cast<GameCore::TeamTypes>(-1);
    m_kConstant.m_id = id;
}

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

// Linux XP2 RVA 0x280edf0
bool Instance::IsFreeCities() const {
    return m_kVariant.m_bIsFreeCities;
}

// Linux XP2 RVA 0x28134a0
const ::Types::Vector<GameCore::DiplomaticVisibilityTypes, ::Types::LinearAlloc::Default<1, 0> > & Instance::GetAgendaVisibilities() const {
    return m_kVariant.m_aeAgendaVisibilities;
}

// Linux XP2 RVA 0x2c8d230
GameCore::CivilizationTypes Instance::GetCivilization() const {
    return m_kConstant.m_eCivilization;
}

// Linux XP2 RVA 0x2c8d240
bool Instance::IsSimultaneousTurns() const {
    return m_kVariant.m_bIsSimultaneousTurns;
}

// Linux XP2 RVA 0x2c8d250
bool Instance::NeedsTurnActiveUpdate() const {
    return m_kVariant.m_bNeedsTurnActiveUpdate;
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

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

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

// Linux XP2 RVA 0x27e3220
bool Instance::IsTurnActiveComplete() const {
    if (IsTurnActive()) {
        if (GameCore::Player::Manager::GetInstance().IsValid(m_kConstant.m_id)) return GameCore::Player::Manager::GetInstance().GetPlayer(m_kConstant.m_id).IsTurnActiveComplete();
        return false;
    }
    return false;
}

} // namespace GameCore::Cache::Player
