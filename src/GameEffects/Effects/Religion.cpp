#include "Simulation/Religion/Types.hpp"
#include "GameEffects/Effects/Religion.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/EventInterfaces.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Combat/Ranged.hpp"

#include "GameCore/Game/Religion.hpp"
namespace GameEffects::Effects {
namespace {
int negate(int value) { return int(0u - std::uint32_t(value)); }
} // namespace

// Linux XP2 RVA 0x23479a0
bool AdjustCityReligionExtraPromotions::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2347a20
bool AdjustCityReligionExtraPromotions::Apply(CityReference city) {
    city->EditReligion().ChangeNumExtraPromotions(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2347a40
bool AdjustCityReligionExtraPromotions::Remove(CityReference city) {
    city->EditReligion().ChangeNumExtraPromotions(negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a9450
bool AdjustUnitFaithOnDistrictPlunder::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a94d0
bool AdjustUnitFaithOnDistrictPlunder::Apply(UnitReference unit) {
    unit->EditReligion().ChangeDistrictFaithOnPlunder(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a94f0
bool AdjustUnitFaithOnDistrictPlunder::Remove(UnitReference unit) {
    unit->EditReligion().ChangeDistrictFaithOnPlunder(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a9530
bool AdjustUnitFaithOnImprovementPlunder::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a95b0
bool AdjustUnitFaithOnImprovementPlunder::Apply(UnitReference unit) {
    unit->EditReligion().ChangeImprovementFaithOnPlunder(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a95d0
bool AdjustUnitFaithOnImprovementPlunder::Remove(UnitReference unit) {
    unit->EditReligion().ChangeImprovementFaithOnPlunder(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a8630
bool AdjustReligionAwardsEnvoyReligiousPressure::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a86b0
bool AdjustReligionAwardsEnvoyReligiousPressure::Apply(BeliefReference belief) {
    const int type = static_cast<int>(std::get<1>(std::get<1>(belief)));
    auto* active = GameCore::Context::Globals::GetGame();
    auto* game = active && active->components ? GameCore::Game::Religion::Edit(*active->components) : nullptr;
    if (!game || !game->EditReligion(type)) return false;
    game->EditReligion(type)->SetAwardsEnvoyReligiousPressure(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a8710
bool AdjustReligionAwardsEnvoyReligiousPressure::Remove(BeliefReference) { return false; }

// Linux XP2 RVA 0x23ae5f0
bool GrantReligiousPressureVersusEmergencyMembers::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Owner = parameters.Owner;
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Range = GameCore::FixedPoint::AsInt(args.GetNumericValue("Range", 0));
    return true;
}

// Linux XP2 RVA 0x23ae710
bool GrantReligiousPressureVersusEmergencyMembers::Apply(CityReference subject) {
    auto* active = GameCore::Context::Globals::GetGame();
    auto* components = active ? active->components : nullptr;
    auto* manager = components ? GameCore::Emergency::Manager::Edit(*components) : nullptr;
    const auto* view = m_Owner ? m_Owner->QueryInterface<IEmergencyInterface>() : nullptr;
    if (!view || !manager || !manager->congress) return true;
    const auto [target, emergencyType, start] = view->GetEmergency();
    auto* emergency = manager->Session().emergencies.EditEmergency({int(target), int(emergencyType), start});
    if (!emergency) return true;
    auto* game = GameCore::Game::Religion::Edit(*components);
    if (!game) return false;

    const auto founded = [&](int player) {
        const auto* data = game->GetReligionCreatedByPlayer(player);
        return data ? data->type : Simulation::Religion::none;
    };
    const int type = founded(emergency->GetTarget());
    if (type == Simulation::Religion::none) return false;
    // Pressure reports can change the emergency roster synchronously.
    std::vector<int> members;
    for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it)
        members.push_back(founded(*it));

    const auto amount = GameCore::FixedPoint(m_Amount).GetRaw();
    for (auto* city : game->ever_alive_cities) {
        if (game->map.GetPlotDistance(city->GetCity().location, subject->GetLocation()) > m_Range) continue;
        city->AddReligiousPressure(type, amount, Simulation::Religion::none, *game);
        for (int member : members) {
            if (member != Simulation::Religion::none)
                city->RemovePressureOneReligion(member, amount, emergency->GetTarget(), *game);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23aea20
bool GrantReligiousPressureVersusEmergencyMembers::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x23aea30
bool GrantReligiousPressureVersusEmergencyMembers::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2357310
bool AdjustUnitEvictPercent::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2357390
bool AdjustUnitEvictPercent::Apply(UnitReference unit) {
    unit->EditReligion().ChangeEvictPercent(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23573b0
bool AdjustUnitEvictPercent::Remove(UnitReference unit) {
    unit->EditReligion().ChangeEvictPercent(negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2357930
bool AdjustUnitForeignSpread::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23579b0
bool AdjustUnitForeignSpread::Apply(UnitReference unit) {
    unit->EditReligion().ChangeForeignSpreadModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23579d0
bool AdjustUnitForeignSpread::Remove(UnitReference unit) {
    unit->EditReligion().ChangeForeignSpreadModifier(negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2359c50
bool AdjustUnitNoForeignSpread::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_NoSpread = args.GetBooleanValue("NoSpread", false);
    return true;
}

// Linux XP2 RVA 0x2359cb0
bool AdjustUnitNoForeignSpread::Apply(UnitReference unit) {
    unit->EditReligion().SetNoForeignSpread(m_NoSpread);
    return true;
}

// Linux XP2 RVA 0x2359cd0
bool AdjustUnitNoForeignSpread::Remove(UnitReference unit) {
    unit->EditReligion().SetNoForeignSpread(!m_NoSpread);
    return true;
}

// Linux XP2 RVA 0x2359480
bool AdjustUnitLandVictorySpread::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bLandVictorySpread = args.GetBooleanValue("LandVictorySpread", false);
    return true;
}

// Linux XP2 RVA 0x23594e0
bool AdjustUnitLandVictorySpread::Apply(UnitReference unit) {
    unit->EditReligion().AddLandVictorySpread();
    return true;
}

// Linux XP2 RVA 0x2359500
bool AdjustUnitLandVictorySpread::Remove(UnitReference unit) {
    unit->EditReligion().RemoveLandVictorySpread();
    return true;
}

// Linux XP2 RVA 0x2359330
bool AdjustUnitInitiationYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23593f0
bool AdjustUnitInitiationYield::Apply(UnitReference unit) {
    unit->EditReligion().SetInitiationYield(static_cast<int>(m_Yield));
    unit->EditReligion().SetInitiationAmount(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2359430
bool AdjustUnitInitiationYield::Remove(UnitReference unit) {
    unit->EditReligion().SetInitiationYield(-1);
    unit->EditReligion().SetInitiationAmount(0);
    return true;
}

// Linux XP2 RVA 0x23d8110
bool AdjustUnitInitiationYieldPopulation::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d81d0
bool AdjustUnitInitiationYieldPopulation::Apply(UnitReference unit) {
    unit->EditReligion().ChangeInitiationYieldPopulation(static_cast<int>(m_Yield), m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d81f0
bool AdjustUnitInitiationYieldPopulation::Remove(UnitReference unit) {
    unit->EditReligion().ChangeInitiationYieldPopulation(static_cast<int>(m_Yield), negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23455d0
bool AdjustBuildingSpreadCharges::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2345650
bool AdjustBuildingSpreadCharges::Apply(UnitReference unit) {
    auto services = unit->unit_services.lock();
    if (!services || !services->unit_reports) return false;
    unit->EditReligion().ChangeSpreadCharges(m_Amount, *services->unit_reports);
    return true;
}

// Linux XP2 RVA 0x2345670
bool AdjustBuildingSpreadCharges::Remove(UnitReference unit) {
    auto services = unit->unit_services.lock();
    if (!services || !services->unit_reports) return false;
    unit->EditReligion().ChangeSpreadCharges(static_cast<int>(0u - m_Amount), *services->unit_reports);
    return true;
}

// Linux XP2 RVA 0x235b580
bool AdjustUnitSpreadCharges::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Owner = parameters.Owner;
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x235b650
void AdjustUnitSpreadCharges::AttachModifier(int) {
    auto* owner = m_Owner ? m_Owner->QueryInterface<IPlayerInterface>() : nullptr;
    auto* player = owner ? owner->EditPlayer() : nullptr;
    if (auto* units = player ? player->EditUnits() : nullptr)
        units->units.Native().ChangeExtraSpreadCharges(m_Amount);
}

// Linux XP2 RVA 0x235b680
void AdjustUnitSpreadCharges::DetachModifier(int) {
    auto* owner = m_Owner ? m_Owner->QueryInterface<IPlayerInterface>() : nullptr;
    auto* player = owner ? owner->EditPlayer() : nullptr;
    if (auto* units = player ? player->EditUnits() : nullptr)
        units->units.Native().ChangeExtraSpreadCharges(negate(m_Amount));
}

// Linux XP2 RVA 0x235b6c0
bool AdjustUnitSpreadCharges::Apply(UnitReference unit) {
    if (unit->GetReligion().GetSpreadCharges() <= 0) return true;
    auto services = unit->unit_services.lock();
    if (!services || !services->unit_reports) return false;
    unit->EditReligion().ChangeSpreadCharges(m_Amount, *services->unit_reports);
    return true;
}

// Linux XP2 RVA 0x235b700
bool AdjustUnitSpreadCharges::Remove(UnitReference unit) {
    if (unit->GetReligion().GetSpreadCharges() <= 0) return true;
    auto services = unit->unit_services.lock();
    if (!services || !services->unit_reports) return false;
    auto* manager = services->lifetime;
    if (!manager || manager->EditUnit({GameCore::PlayerTypes(unit->owner), unit->id, GameCore::Player::ComponentID::UNIT}) != unit)
        return false;
    unit->EditReligion().ChangeSpreadCharges(negate(m_Amount), *services->unit_reports);
    if (unit->GetReligion().GetSpreadCharges() == 0) manager->Kill(unit, true, -1);
    return true;
}

// Linux XP2 RVA 0x23a3720
bool AdjustCityReligionPressure::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a37a0
bool AdjustCityReligionPressure::Apply(CityReference city) {
    city->EditReligion().ChangePressureModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a37c0
bool AdjustCityReligionPressure::Remove(CityReference city) {
    city->EditReligion().ChangePressureModifier(negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a3650
bool AdjustCityReligionIgnorePressure::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bEnable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x23a36b0
bool AdjustCityReligionIgnorePressure::Apply(CityReference city) {
    city->EditReligion().SetReligionIgnorePressure(m_bEnable);
    return true;
}

// Linux XP2 RVA 0x23a36d0
bool AdjustCityReligionIgnorePressure::Remove(CityReference city) {
    city->EditReligion().SetReligionIgnorePressure(!m_bEnable);
    return true;
}

// Linux XP2 RVA 0x234bf90
bool AdjustFaithPeacefulReligionFounders::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234c010
bool AdjustFaithPeacefulReligionFounders::Apply(PlayerReference player) {
    player->EditReligion()->ChangeFaithPerPeacefulReligionFounder(m_amount);
    return true;
}

// Linux XP2 RVA 0x234c030
bool AdjustFaithPeacefulReligionFounders::Remove(PlayerReference player) {
    player->EditReligion()->ChangeFaithPerPeacefulReligionFounder(static_cast<int>(0u - m_amount));
    return true;
}

// Linux XP2 RVA 0x234c9d0
bool AdjustGainsAllFollowerBeliefs::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x234ca40
bool AdjustGainsAllFollowerBeliefs::Apply(PlayerReference player) {
    player->EditReligion()->SetGainsAllFollowerBeliefs(m_Enable != 0);
    return true;
}

// Linux XP2 RVA 0x234ca70
bool AdjustGainsAllFollowerBeliefs::Remove(PlayerReference player) {
    player->EditReligion()->SetGainsAllFollowerBeliefs(!m_Enable);
    return true;
}

// Linux XP2 RVA 0x234cac0
bool AdjustGainsFounderBeliefMajorityReligion::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x234cb20
bool AdjustGainsFounderBeliefMajorityReligion::Apply(PlayerReference player) {
    player->EditReligion()->SetFounderBeliefOfMajorityReligion(m_Enable);
    return true;
}

// Linux XP2 RVA 0x234cb40
bool AdjustGainsFounderBeliefMajorityReligion::Remove(PlayerReference player) {
    player->EditReligion()->SetFounderBeliefOfMajorityReligion(!m_Enable);
    return true;
}

// Linux XP2 RVA 0x235cef0
bool AdoptAllyFoundedReligions::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bAdopt = args.GetBooleanValue("Adopt", false);
    return true;
}

// Linux XP2 RVA 0x235cf50
bool AdoptAllyFoundedReligions::Apply(PlayerReference player) {
    player->EditReligion()->SetAdoptsAllyFoundedReligions(m_bAdopt);
    return true;
}

// Linux XP2 RVA 0x235cf70
bool AdoptAllyFoundedReligions::Remove(PlayerReference player) {
    player->EditReligion()->SetAdoptsAllyFoundedReligions(!m_bAdopt);
    return true;
}

// Linux XP2 RVA 0x2353ad0
bool AdjustReligiousSpreadDistance::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iDistanceChange = GameCore::FixedPoint::AsInt(args.GetNumericValue("DistanceChange", 0));
    return true;
}

// Linux XP2 RVA 0x2353b50
bool AdjustReligiousSpreadDistance::Apply(BeliefReference belief) {
    auto& player = GameCore::Context::Globals::GetPlayer(std::get<0>(std::get<1>(belief)));
    player.EditReligion()->ChangeSpreadDistance(m_iDistanceChange);
    return true;
}

// Linux XP2 RVA 0x2353b90
bool AdjustReligiousSpreadDistance::Remove(BeliefReference belief) {
    auto& player = GameCore::Context::Globals::GetPlayer(std::get<0>(std::get<1>(belief)));
    player.EditReligion()->ChangeSpreadDistance(negate(m_iDistanceChange));
    return true;
}

// Linux XP2 RVA 0x2353bd0
bool AdjustReligiousSpreadDistance::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2353c00
bool AdjustReligiousSpreadStrength::Initialize(const EffectParameters& parameters) {
    const auto& technologies = GameCore::Definitions::GetTechnologyDefinitions();
    ArgumentProcessor args(parameters);
    m_iSpreadMultiplier = GameCore::FixedPoint::AsInt(args.GetNumericValue("SpreadMultiplier", 0));
    m_eSpreadEnhancingTech = static_cast<GameCore::TechTypes>(
        args.GetDefinitionIndex("EnhancingTechType", technologies, UINT32_MAX));
    m_iTechEnabledSpreadMultiplier = GameCore::FixedPoint::AsInt(args.GetNumericValue("TechEnabledSpreadMultiplier", 0));
    return true;
}

// Linux XP2 RVA 0x2353d20
bool AdjustReligiousSpreadStrength::Apply(BeliefReference belief) {
    auto& player = GameCore::Context::Globals::GetPlayer(std::get<0>(std::get<1>(belief)));
    player.EditReligion()->SetSpreadModifier(
        m_iSpreadMultiplier, static_cast<int>(m_eSpreadEnhancingTech), m_iTechEnabledSpreadMultiplier);
    return true;
}

// Linux XP2 RVA 0x2353d60
bool AdjustReligiousSpreadStrength::Remove(BeliefReference belief) {
    auto& player = GameCore::Context::Globals::GetPlayer(std::get<0>(std::get<1>(belief)));
    player.EditReligion()->SetSpreadModifier(0, -1, 0);
    return true;
}

// Linux XP2 RVA 0x23536c0
bool AdjustReligionAwardsEnvoy::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x2353730
bool AdjustReligionAwardsEnvoy::Apply(BeliefReference belief) {
    const int type = static_cast<int>(std::get<1>(std::get<1>(belief)));
    auto* active = GameCore::Context::Globals::GetGame();
    auto* game = active && active->components ? GameCore::Game::Religion::Edit(*active->components) : nullptr;
    if (!game || !game->EditReligion(type)) return false;
    game->EditReligion(type)->SetAwardsEnvoy(m_Enable != 0);
    return true;
}

// Linux XP2 RVA 0x2353790
bool AdjustReligionAwardsEnvoy::Remove(BeliefReference) { return false; }

// Linux XP2 RVA 0x23538a0
bool AdjustReligionEnableAutoSpread::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x2353910
bool AdjustReligionEnableAutoSpread::Apply(BeliefReference belief) {
    const int type = static_cast<int>(std::get<1>(std::get<1>(belief)));
    auto* active = GameCore::Context::Globals::GetGame();
    auto* game = active && active->components ? GameCore::Game::Religion::Edit(*active->components) : nullptr;
    if (!game || !game->EditReligion(type)) return false;
    game->EditReligion(type)->SetAutoSpreadsToNewCities(m_Enable != 0);
    return true;
}

// Linux XP2 RVA 0x2353970
bool AdjustReligionEnableAutoSpread::Remove(BeliefReference) { return false; }

// Linux XP2 RVA 0x2343e70
bool AddPlayerBeliefYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_BeliefYieldType = GameCore::Definition::Utility::NameToBeliefYieldType(
        static_cast<int>(GameCore::Utilities::MakeHash(args.GetStringValue("BeliefYieldType", "").c_str())));
    m_DistrictType = static_cast<GameCore::DistrictTypes>(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_iPerXItems = GameCore::FixedPoint::AsInt(args.GetNumericValue("PerXItems", 0));
    m_YieldType = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2344030
bool AddPlayerBeliefYield::Apply(PlayerReference player) {
    player->EditReligion()->AddBeliefYield(static_cast<Simulation::Religion::BeliefYieldType>(m_BeliefYieldType),
        static_cast<int>(m_YieldType), m_iAmount, m_iPerXItems, static_cast<int>(m_DistrictType));
    return true;
}

// Linux XP2 RVA 0x2344060
bool AddPlayerBeliefYield::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x2344070
bool AddPlayerBeliefYield::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2344180
bool AddReligiousBeliefYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_BeliefYieldType = GameCore::Definition::Utility::NameToBeliefYieldType(
        static_cast<int>(GameCore::Utilities::MakeHash(args.GetStringValue("BeliefYieldType", "").c_str())));
    m_DistrictType = static_cast<GameCore::DistrictTypes>(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_iPerXItems = GameCore::FixedPoint::AsInt(args.GetNumericValue("PerXItems", 0));
    m_YieldType = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2344340
bool AddReligiousBeliefYield::Apply(PlayerReference player) {
    player->EditReligion()->AddBeliefYield(static_cast<Simulation::Religion::BeliefYieldType>(m_BeliefYieldType),
        static_cast<int>(m_YieldType), m_iAmount, m_iPerXItems, static_cast<int>(m_DistrictType));
    return true;
}

// Linux XP2 RVA 0x2344370
bool AddReligiousBeliefYield::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x2344380
bool AddReligiousBeliefYield::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23443b0
bool AddReligiousBuilding::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Building = static_cast<GameCore::BuildingTypes>(
        args.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2344420
bool AddReligiousBuilding::Apply(BeliefReference belief) {
    const int type = static_cast<int>(std::get<1>(std::get<1>(belief)));
    auto* active = GameCore::Context::Globals::GetGame();
    auto* game = active && active->components ? GameCore::Game::Religion::Edit(*active->components) : nullptr;
    if (!game || !game->EditReligion(type)) return false;
    game->AddBuilding(type, static_cast<int>(m_Building));
    return true;
}

// Linux XP2 RVA 0x2344470
bool AddReligiousBuilding::Remove(BeliefReference) { return false; }

// Linux XP2 RVA 0x2344480
bool AddReligiousBuilding::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2344610
bool AddReligiousUnit::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Unit = static_cast<GameCore::UnitTypes>(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2344680
bool AddReligiousUnit::Apply(BeliefReference belief) {
    const int type = static_cast<int>(std::get<1>(std::get<1>(belief)));
    auto* active = GameCore::Context::Globals::GetGame();
    auto* game = active && active->components ? GameCore::Game::Religion::Edit(*active->components) : nullptr;
    if (!game || !game->EditReligion(type)) return false;
    game->AddUnit(type, static_cast<int>(m_Unit));
    return true;
}

// Linux XP2 RVA 0x23446d0
bool AddReligiousUnit::Remove(BeliefReference) { return false; }

// Linux XP2 RVA 0x23446e0
bool AddReligiousUnit::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23444b0
bool AddReligiousBuildingMultiplier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iMultiplier = GameCore::FixedPoint::AsInt(args.GetNumericValue("Multiplier", 0));
    m_YieldType = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_bFounder = args.GetBooleanValue("Founder", false);
    return true;
}

// Linux XP2 RVA 0x23445a0
bool AddReligiousBuildingMultiplier::Apply(PlayerReference player) {
    player->EditReligion()->AddReligiousBuildingModifier(static_cast<int>(m_YieldType), m_iMultiplier, m_bFounder);
    return true;
}

// Linux XP2 RVA 0x23445d0
bool AddReligiousBuildingMultiplier::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x23445e0
bool AddReligiousBuildingMultiplier::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x234e6b0
bool AdjustPlayerFaithFromDispersal::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234e730
bool AdjustPlayerFaithFromDispersal::Apply(PlayerReference player) {
    player->EditReligion()->ChangeFaithFromDispersal(m_Amount);
    return false;
}

// Linux XP2 RVA 0x234e750
bool AdjustPlayerFaithFromDispersal::Remove(PlayerReference player) {
    player->EditReligion()->ChangeFaithFromDispersal(negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23537c0
bool AdjustReligionBuildingDiscount::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iDiscount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Discount", 0));
    return true;
}

// Linux XP2 RVA 0x2353840
bool AdjustReligionBuildingDiscount::Apply(PlayerReference player) {
    player->EditReligion()->ChangeReligionBuildingDiscount(m_iDiscount);
    return true;
}

// Linux XP2 RVA 0x2353860
bool AdjustReligionBuildingDiscount::Remove(PlayerReference player) {
    player->EditReligion()->ChangeReligionBuildingDiscount(negate(m_iDiscount));
    return true;
}

// Linux XP2 RVA 0x236bb30
bool GrantPlayerFaithFromHarvest::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236bbb0
bool GrantPlayerFaithFromHarvest::Apply(PlayerReference player) {
    player->EditReligion()->ChangeFaithHarvestModifier(m_Amount);
    return false;
}

// Linux XP2 RVA 0x236bbd0
bool GrantPlayerFaithFromHarvest::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x236bbe0
bool GrantPlayerFaithFromHarvest::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236bc10
bool GrantPlayerFaithFromRemoveFeature::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236bc90
bool GrantPlayerFaithFromRemoveFeature::Apply(PlayerReference player) {
    player->EditReligion()->ChangeFaithChopModifier(m_Amount);
    return false;
}

// Linux XP2 RVA 0x236bcb0
bool GrantPlayerFaithFromRemoveFeature::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x236bcc0
bool GrantPlayerFaithFromRemoveFeature::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236bed0
bool GrantPlayerReligiousPressureGreatPersonActivated::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236bf50
bool GrantPlayerReligiousPressureGreatPersonActivated::Apply(PlayerReference player) {
    player->EditReligion()->ChangeReligiousPressurePerGreatPersonActivated(m_Amount);
    return true;
}

// Linux XP2 RVA 0x236bf70
bool GrantPlayerReligiousPressureGreatPersonActivated::Remove(PlayerReference player) {
    player->EditReligion()->ChangeReligiousPressurePerGreatPersonActivated(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x236fce0
bool NaturalWonderRelic::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236fd60
bool NaturalWonderRelic::Apply(PlayerReference player) {
    player->EditReligion()->SetNaturalWonderRelic(m_Amount);
    return false;
}

// Linux XP2 RVA 0x236fd80
bool NaturalWonderRelic::Remove(PlayerReference player) {
    player->EditReligion()->SetNaturalWonderRelic(negate(m_Amount));
    return false;
}

// Linux XP2 RVA 0x236fda0
bool NaturalWonderRelic::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23719b0
bool TreatCapitalAsHolyCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bValue = args.GetBooleanValue("Value", false);
    return true;
}

// Linux XP2 RVA 0x2371a10
bool TreatCapitalAsHolyCity::Apply(PlayerReference player) {
    player->EditReligion()->SetTreatAllyCapitalAsHolyCity(m_bValue);
    return true;
}

// Linux XP2 RVA 0x2371a30
bool TreatCapitalAsHolyCity::Remove(PlayerReference player) {
    player->EditReligion()->SetTreatAllyCapitalAsHolyCity(!m_bValue);
    return true;
}

// Linux XP2 RVA 0x23af780
bool TreatHolySiteAsHolyCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bValue = args.GetBooleanValue("Value", false);
    return true;
}

// Linux XP2 RVA 0x23af7e0
bool TreatHolySiteAsHolyCity::Apply(PlayerReference player) {
    player->EditReligion()->SetTreatHolySitesAsHolyCities(m_bValue);
    return true;
}

// Linux XP2 RVA 0x23af800
bool TreatHolySiteAsHolyCity::Remove(PlayerReference player) {
    player->EditReligion()->SetTreatHolySitesAsHolyCities(!m_bValue);
    return true;
}

// Linux XP2 RVA 0x23d57c0
bool AdjustPlayerTradeRouteReligiousPressure::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    b_AffectsOrigin = args.GetBooleanValue("Origin", false);
    b_AffectsDestination = args.GetBooleanValue("Destination", false);
    return true;
}

// Linux XP2 RVA 0x23d58a0
bool AdjustPlayerTradeRouteReligiousPressure::Apply(PlayerReference player) {
    if (b_AffectsDestination) player->EditReligion()->ChangeSpreadTradeRoutePressureDestinationModifier(m_Amount);
    if (b_AffectsOrigin) player->EditReligion()->ChangeSpreadTradeRoutePressureOriginModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d58f0
bool AdjustPlayerTradeRouteReligiousPressure::Remove(PlayerReference player) {
    if (b_AffectsDestination)
        player->EditReligion()->ChangeSpreadTradeRoutePressureDestinationModifier(negate(m_Amount));
    if (b_AffectsOrigin)
        player->EditReligion()->ChangeSpreadTradeRoutePressureOriginModifier(negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2356f10
bool AdjustUnitEnableWallAttackWholeGameSameReligion::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    return true;
}

// Linux XP2 RVA 0x2356f30
bool AdjustUnitEnableWallAttackWholeGameSameReligion::Apply(PlayerReference player) {
    player->EditReligion()->ChangeEnableWallAttackWholeGameSameReligion(1);
    return true;
}

// Linux XP2 RVA 0x2356f50
bool AdjustUnitEnableWallAttackWholeGameSameReligion::Remove(PlayerReference player) {
    player->EditReligion()->ChangeEnableWallAttackWholeGameSameReligion(-1);
    return true;
}

// Linux XP2 RVA 0x2356f90
bool AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_PromotionClass = static_cast<GameCore::UnitPromotionClassTypes>(
        args.GetDefinitionIndex("PromotionClass", GameCore::Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2357000
bool AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::Apply(PlayerReference player) {
    player->EditReligion()->ChangeEnableWallAttackWholeGameSameReligionPromotionClass(1, m_PromotionClass);
    return true;
}

// Linux XP2 RVA 0x2357020
bool AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::Remove(PlayerReference player) {
    player->EditReligion()->ChangeEnableWallAttackWholeGameSameReligionPromotionClass(-1, m_PromotionClass);
    return true;
}

// Linux XP2 RVA 0x2343e50
const char* AddPlayerBeliefYield::GetTypeName() { return "EFFECT_ADD_PLAYER_BELIEF_YIELD"; }

// Linux XP2 RVA 0x2343e60
void AddPlayerBeliefYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2344160
const char* AddReligiousBeliefYield::GetTypeName() { return "EFFECT_ADD_RELIGIOUS_BELIEF_YIELD"; }

// Linux XP2 RVA 0x2344170
void AddReligiousBeliefYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2344390
const char* AddReligiousBuilding::GetTypeName() { return "EFFECT_ADD_RELIGIOUS_BUILDING"; }

// Linux XP2 RVA 0x23443a0
void AddReligiousBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2344490
const char* AddReligiousBuildingMultiplier::GetTypeName() { return "EFFECT_ADD_RELIGIOUS_BUILDING_MULTIPLIER"; }

// Linux XP2 RVA 0x23444a0
void AddReligiousBuildingMultiplier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23445f0
const char* AddReligiousUnit::GetTypeName() { return "EFFECT_ADD_RELIGIOUS_UNIT"; }

// Linux XP2 RVA 0x2344600
void AddReligiousUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23455b0
const char* AdjustBuildingSpreadCharges::GetTypeName() { return "EFFECT_ADJUST_BUILDING_SPREAD_CHARGES"; }

// Linux XP2 RVA 0x23455c0
void AdjustBuildingSpreadCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2347980
const char* AdjustCityReligionExtraPromotions::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_EXTRA_PROMOTIONS"; }

// Linux XP2 RVA 0x2347990
void AdjustCityReligionExtraPromotions::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a3630
const char* AdjustCityReligionIgnorePressure::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_IGNORE_PRESSURE"; }

// Linux XP2 RVA 0x23a3640
void AdjustCityReligionIgnorePressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a3700
const char* AdjustCityReligionPressure::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_PRESSURE"; }

// Linux XP2 RVA 0x23a3710
void AdjustCityReligionPressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234bf70
const char* AdjustFaithPeacefulReligionFounders::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FAITH_PEACEFUL_FOUNDERS"; }

// Linux XP2 RVA 0x234bf80
void AdjustFaithPeacefulReligionFounders::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234c9b0
const char* AdjustGainsAllFollowerBeliefs::GetTypeName() { return "EFFECT_ADJUST_GAINS_ALL_FOLLOWER_BELIEFS"; }

// Linux XP2 RVA 0x234c9c0
void AdjustGainsAllFollowerBeliefs::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234caa0
const char* AdjustGainsFounderBeliefMajorityReligion::GetTypeName() { return "EFFECT_ADJUST_GAINS_FOUNDER_BELIEF_MAJORITY_RELIGION"; }

// Linux XP2 RVA 0x234cab0
void AdjustGainsFounderBeliefMajorityReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234e690
const char* AdjustPlayerFaithFromDispersal::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FAITH_FROM_DISPERSAL"; }

// Linux XP2 RVA 0x234e6a0
void AdjustPlayerFaithFromDispersal::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d57a0
const char* AdjustPlayerTradeRouteReligiousPressure::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_RELIGIOUS_PRESSURE"; }

// Linux XP2 RVA 0x23d57b0
void AdjustPlayerTradeRouteReligiousPressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23536a0
const char* AdjustReligionAwardsEnvoy::GetTypeName() { return "EFFECT_ENABLE_RELIGION_AWARDS_ENVOY"; }

// Linux XP2 RVA 0x23536b0
void AdjustReligionAwardsEnvoy::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a8610
const char* AdjustReligionAwardsEnvoyReligiousPressure::GetTypeName() { return "EFFECT_ENABLE_RELIGION_AWARDS_ENVOY_RELIGIOUS_PRESSURE"; }

// Linux XP2 RVA 0x23a8620
void AdjustReligionAwardsEnvoyReligiousPressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23537a0
const char* AdjustReligionBuildingDiscount::GetTypeName() { return "EFFECT_ADJUST_RELIGION_BUILDING_DISCOUNT"; }

// Linux XP2 RVA 0x23537b0
void AdjustReligionBuildingDiscount::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2353880
const char* AdjustReligionEnableAutoSpread::GetTypeName() { return "EFFECT_ENABLE_RELIGION_AUTO_SPREAD"; }

// Linux XP2 RVA 0x2353890
void AdjustReligionEnableAutoSpread::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2353ab0
const char* AdjustReligiousSpreadDistance::GetTypeName() { return "EFFECT_ADJUST_RELIGIOUS_SPREAD_DISTANCE"; }

// Linux XP2 RVA 0x2353ac0
void AdjustReligiousSpreadDistance::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2353be0
const char* AdjustReligiousSpreadStrength::GetTypeName() { return "EFFECT_ADJUST_RELIGIOUS_SPREAD_STRENGTH"; }

// Linux XP2 RVA 0x2353bf0
void AdjustReligiousSpreadStrength::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2356ef0
const char* AdjustUnitEnableWallAttackWholeGameSameReligion::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME_SAME_RELIGION"; }

// Linux XP2 RVA 0x2356f00
void AdjustUnitEnableWallAttackWholeGameSameReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2356f70
const char* AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME_SAME_RELIGION_PROMOTION_CLASS"; }

// Linux XP2 RVA 0x2356f80
void AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23572f0
const char* AdjustUnitEvictPercent::GetTypeName() { return "EFFECT_ADJUST_UNIT_EVICT_PERCENT"; }

// Linux XP2 RVA 0x2357300
void AdjustUnitEvictPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a9430
const char* AdjustUnitFaithOnDistrictPlunder::GetTypeName() { return "EFFECT_ADJUST_UNIT_FAITH_ON_DISTRICT_PLUNDER"; }

// Linux XP2 RVA 0x23a9440
void AdjustUnitFaithOnDistrictPlunder::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a9510
const char* AdjustUnitFaithOnImprovementPlunder::GetTypeName() { return "EFFECT_ADJUST_UNIT_FAITH_ON_IMPROVEMENT_PLUNDER"; }

// Linux XP2 RVA 0x23a9520
void AdjustUnitFaithOnImprovementPlunder::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2357910
const char* AdjustUnitForeignSpread::GetTypeName() { return "EFFECT_ADJUST_UNIT_FOREIGN_SPREAD_MODIFIER"; }

// Linux XP2 RVA 0x2357920
void AdjustUnitForeignSpread::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2359310
const char* AdjustUnitInitiationYield::GetTypeName() { return "EFFECT_ADJUST_UNIT_INITIATION_YIELD"; }

// Linux XP2 RVA 0x2359320
void AdjustUnitInitiationYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d80f0
const char* AdjustUnitInitiationYieldPopulation::GetTypeName() { return "EFFECT_ADJUST_UNIT_INITIATION_YIELD_POPULATION"; }

// Linux XP2 RVA 0x23d8100
void AdjustUnitInitiationYieldPopulation::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2359460
const char* AdjustUnitLandVictorySpread::GetTypeName() { return "EFFECT_ADJUST_UNIT_LAND_VICTORY_SPREAD"; }

// Linux XP2 RVA 0x2359470
void AdjustUnitLandVictorySpread::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2359c30
const char* AdjustUnitNoForeignSpread::GetTypeName() { return "EFFECT_ADJUST_UNIT_NO_FOREIGN_SPREAD"; }

// Linux XP2 RVA 0x2359c40
void AdjustUnitNoForeignSpread::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235b560
const char* AdjustUnitSpreadCharges::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPREAD_CHARGES"; }

// Linux XP2 RVA 0x235b570
void AdjustUnitSpreadCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235ced0
const char* AdoptAllyFoundedReligions::GetTypeName() { return "EFFECT_ADOPT_ALLY_FOUNDED_RELIGIONS"; }

// Linux XP2 RVA 0x235cee0
void AdoptAllyFoundedReligions::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236bb10
const char* GrantPlayerFaithFromHarvest::GetTypeName() { return "EFFECT_GRANT_PLAYER_FAITH_FROM_HARVEST"; }

// Linux XP2 RVA 0x236bb20
void GrantPlayerFaithFromHarvest::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236bbf0
const char* GrantPlayerFaithFromRemoveFeature::GetTypeName() { return "EFFECT_GRANT_PLAYER_FAITH_FROM_REMOVE_FEATURE"; }

// Linux XP2 RVA 0x236bc00
void GrantPlayerFaithFromRemoveFeature::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236beb0
const char* GrantPlayerReligiousPressureGreatPersonActivated::GetTypeName() { return "EFFECT_GRANT_PLAYER_RELIGIOUS_PRESSURE_GREAT_PERSON_ACTIVATED"; }

// Linux XP2 RVA 0x236bec0
void GrantPlayerReligiousPressureGreatPersonActivated::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ae5d0
const char* GrantReligiousPressureVersusEmergencyMembers::GetTypeName() { return "EFFECT_GRANT_RELIGIOUS_PRESSURE_BURST"; }

// Linux XP2 RVA 0x23ae5e0
void GrantReligiousPressureVersusEmergencyMembers::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236fca0
const char* NaturalWonderRelic::GetTypeName() { return "EFFECT_ADJUST_NATURAL_WONDER_RELIC"; }

// Linux XP2 RVA 0x236fcb0
void NaturalWonderRelic::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x2371970
const char* TreatCapitalAsHolyCity::GetTypeName() { return "EFFECT_TREAT_CAPITAL_AS_HOLY_CITY"; }

// Linux XP2 RVA 0x2371980
void TreatCapitalAsHolyCity::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Value")
        .ArgumentType("bool")
        .IsRequired();
}

// Linux XP2 RVA 0x23af740
const char* TreatHolySiteAsHolyCity::GetTypeName() { return "EFFECT_TREAT_HOLY_SITE_AS_HOLY_CITY"; }

// Linux XP2 RVA 0x23af750
void TreatHolySiteAsHolyCity::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Value")
        .ArgumentType("bool")
        .IsRequired();
}

} // namespace GameEffects::Effects
