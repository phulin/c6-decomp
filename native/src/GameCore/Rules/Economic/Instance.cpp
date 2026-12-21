#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Happiness_XP1.hpp"
#include "GameCore/Optional.inl"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Manager.hpp"
#include "FixedPointT.inl"
#include <cmath>
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Civics/Functions.hpp"
#include "GameCore/Rules/Civilizations/Functions.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Governments/Functions.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Religions/Functions.hpp"
#include "GameCore/Rules/Techs/Functions.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Yields/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Component/IInstance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "Platform/Memory.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be2e60
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2be2de0
bool Instance::IsKindOf(uint type) const {
    if (type == 0xe2d56ff4) return true;
    if (type) return false;
    return true;
}

// Linux XP2 RVA 0x2be2e00
bool Instance::IsFinalKindOf(uint type) const { return type == 0xe2d56ff4; }

// Linux XP2 RVA 0x2be52f0
int Instance::GetFavorForEmergency() {
    return GameCore::Context::Globals::GetParameters()->EMERGENCY_FAVOR();
}

// Linux XP2 RVA 0x2be5c90
uint Instance::GetID() const { return 0xe2d56ff4; }

} // namespace GameCore::Rules::Economic

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be36f0
bool Instance::IsPopulationDistrict(GameCore::DistrictTypes eDistrict) {
    const auto* row = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(eDistrict));
    return row && (row->GetHousing() > 0 || row->IsAqueduct() || row->IsCityCenter());
}

} // namespace GameCore::Rules::Economic

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be2e10
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Economic

// Linux XP2 RVA 0x2be2e40
void GameCore::Rules::Economic::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Economic {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2be2d80
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Economic.cpp",
            58, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2be2dd0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2be2e30
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2be2e50
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2be2e70
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Economic

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be31c0
int Instance::GetAmenitiesNeeded(int population) {
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xc7762424)) return 0;
    const int perAmenity = std::max(1, Context::Globals::GetParameters()->CITY_POP_PER_AMENITY());
    const int needed = (population + perAmenity - 1) / perAmenity;
    return std::max(0, needed - Context::Globals::GetParameters()->CITY_AMENITIES_FOR_FREE());
}

// Linux XP2 RVA 0x2be3230
int Instance::GetGrowthThreshold(int population) {
    FixedPoint threshold(Context::Globals::GetParameters()->CITY_GROWTH_THRESHOLD());
    --population;
    threshold += FixedPoint(Context::Globals::GetParameters()->CITY_GROWTH_MULTIPLIER() * population);
    threshold += FixedPoint(std::pow(static_cast<float>(population),
                                    Context::Globals::GetParameters()->CITY_GROWTH_EXPONENT()));
    threshold = AdjustForGameSpeed(threshold);
    return threshold.AsInt();
}

// Linux XP2 RVA 0x2be3380
int Instance::GetFoodConsumption(int population) {
    return Context::Globals::GetParameters()->CITY_FOOD_CONSUMPTION_PER_POPULATION() * population;
}

// Linux XP2 RVA 0x2be33a0
FixedPoint Instance::GetHousingSurplusReduction(int surplus) {
    if (surplus < Context::Globals::GetParameters()->CITY_HOUSING_LEFT_ZERO_GROWTH()) return FixedPoint(0);
    if (surplus <= Context::Globals::GetParameters()->CITY_HOUSING_LEFT_25PCT_GROWTH()) return FixedPoint(0.25f);
    if (surplus == Context::Globals::GetParameters()->CITY_HOUSING_LEFT_50PCT_GROWTH()) return FixedPoint(0.5f);
    return FixedPoint(1);
}

// Linux XP2 RVA 0x2be3500
FixedPoint Instance::GetHappinessGrowthModifier(HappinessTypes type) {
    const FixedPoint zero(0);
    if (type == HappinessTypes::NO_HAPPINESS_LEVEL) return zero;
    const auto* row = Definitions::GetHappinessDefinitions().At(static_cast<uint>(type));
    if (!row || !row->GetGrowthModifier().IsValid()) return zero;
    return FixedPoint(row->GetGrowthModifier().Get());
}

// Linux XP2 RVA 0x2be3590
FixedPoint Instance::GetHappinessNonFoodYieldModifier(const City::Instance& city,
                                                     HappinessTypes type, YieldTypes yield) {
    const FixedPoint zero(0);
    if (type == HappinessTypes::NO_HAPPINESS_LEVEL) return zero;
    const auto* row = Definitions::GetHappinessDefinitions().At(static_cast<uint>(type));
    if (!row || !row->GetNonFoodYieldModifier().IsValid()) return zero;
    return FixedPoint(row->GetNonFoodYieldModifier().Get())
        + city.GetCityHappinessYieldModifier(type, yield);
}

// Linux XP2 RVA 0x2be3680
int Instance::GetHappinessIdentityPerTurnChange(HappinessTypes type) {
    if (type == HappinessTypes::NO_HAPPINESS_LEVEL) return 0;
    const auto hash = Types::GetHash(type);
    const auto* row = Definitions::GetHappiness_XP1Definitions().Find(hash);
    return row ? row->GetIdentityPerTurnChange() : 0;
}

// Linux XP2 RVA 0x2be36b0
FixedPoint Instance::GetPowerYieldModifier(YieldTypes, const City::Instance&) { return FixedPoint(0); }

// Linux XP2 RVA 0x2be36c0
bool Instance::IsSpecialtyDistrict(DistrictTypes type) {
    const auto* row = Definitions::GetDistrictDefinitions().At(static_cast<uint>(type));
    return row && row->IsRequiresPopulation();
}

// Linux XP2 RVA 0x2be38f0
int Instance::GetDiplomaticActionCost(uint actionHash) {
    const int cost = AdjustForGameSpeed(Definitions::GetDiplomaticActionDefinitions().Find(actionHash)->GetCost());
    return cost - cost % Context::Globals::GetParameters()->PURCHASE_DIVISOR();
}

// Linux XP2 RVA 0x2be5250
int Instance::GetFavorCostOfVotes(int votes) {
    const uint count = votes < 0 ? 0u - static_cast<uint>(votes) : static_cast<uint>(votes);
    const uint previousCount = count - 1;
    return static_cast<int>(static_cast<uint>(AdjustForGameSpeed(5)) * count * previousCount);
}

// Linux XP2 RVA 0x2be5280
int Instance::GetMaxVoteswithFavor(int favor) {
    if (favor <= 0) return 1;
    const float scaled = 4.0f * favor / AdjustForGameSpeed(5);
    return static_cast<int>((std::sqrt(scaled + 1.0f) + 1.0f) * 0.5f);
}

// Linux XP2 RVA 0x2be5300
int Instance::GetPlayerFavorForMemberSucceedEmergency(PlayerTypes player) {
    const int favor = GetFavorForEmergency();
    if (!Player::Manager::HasInstance()) return favor;
    const int modifier = Player::Congress::Get(player).GetEmergencyMemberFavorModifier();
    return static_cast<int>(static_cast<uint>(favor) * (100u + modifier)) / 100;
}

// Linux XP2 RVA 0x2be5350
int Instance::GetPlayerFavorForTargetSucceedEmergency(PlayerTypes player) {
    if (player == PlayerTypes::NO_PLAYER) return 0;
    const int favor = GetFavorForEmergency();
    if (!Player::Manager::HasInstance()) return favor;
    const int modifier = Player::Congress::Get(player).GetEmergencyTargetFavorModifier();
    return static_cast<int>(static_cast<uint>(favor) * (100u + modifier)) / 100;
}

// Linux XP2 RVA 0x2be3300
FixedPoint Instance::AdjustForGameSpeed(FixedPoint value) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const auto& speeds = Definitions::GetGameSpeedDefinitions();
    const int multiplier = speed == GameSpeedTypes::NO_GAMESPEED
        ? 100 : speeds.At(static_cast<uint>(speed))->GetCostMultiplier();
    return value.ScaleByPercentageClamped(FixedPoint(multiplier), nullptr);
}

// Linux XP2 RVA 0x2be38b0
int Instance::AdjustForGameSpeed(int value) {
    return AdjustForGameSpeed(FixedPoint(value)).AsInt();
}

// Linux XP2 RVA 0x2be3930
int Instance::AdjustForGameSpeedInverted(int value) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const int multiplier = Definitions::GetGameSpeedDefinitions().At(static_cast<uint>(speed))->GetCostMultiplier();
    return multiplier > 0 ? Utilities::ScaleByPercentageInvertedClamped(value, multiplier) : value;
}

// Linux XP2 RVA 0x2be3980
int GameSpeedScalingMultiplier(int turns, GameSpeedTypes speed, GameSpeed_ScalingTypes type) {
    const auto* row = Definitions::GetGameSpeedDefinitions().At(static_cast<uint>(speed));
    const auto& scalings = row->GetGameSpeedScalingCollection();
    auto scaling = scalings.begin();
    const auto scalingEnd = scalings.end();
    for (; scaling != scalingEnd; ++scaling) {
        if ((*scaling)->GetScalingTypeHash() != static_cast<uint>(type)) continue;
        const auto& durations = (*scaling)->GetGameSpeedDurationCollection();
        auto duration = durations.begin();
        const auto durationEnd = durations.end();
        for (; duration != durationEnd; ++duration) {
            if ((*duration)->GetNumberOfTurnsOnStandard() == turns)
                return (*duration)->GetNumberOfTurnsScaled();
        }
        return Utilities::ScaleByPercentageClamped(turns, (*scaling)->GetDefaultCostMultiplier());
    }
    return 0;
}

// Linux XP2 RVA 0x2be3a70
int Instance::AdjustForGameSpeed(int value, GameSpeed_ScalingTypes type) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const auto& speeds = Definitions::GetGameSpeedDefinitions();
    int multiplier = 100;
    if (speed != GameSpeedTypes::NO_GAMESPEED) {
        if (int scaled = GameSpeedScalingMultiplier(value, speed, type)) return scaled;
        multiplier = speeds.At(static_cast<uint>(speed))->GetCostMultiplier();
    }
    return Utilities::ScaleByPercentageClamped(value, multiplier);
}

// Linux XP2 RVA 0x2be3af0
FixedPoint Instance::AdjustForGameSpeedInverted(FixedPoint value) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const int multiplier = Definitions::GetGameSpeedDefinitions().At(static_cast<uint>(speed))->GetCostMultiplier();
    if (multiplier > 0) return value.ScaleByPercentageInvertedClamped(FixedPoint(multiplier), nullptr);
    return value;
}

} // namespace GameCore::Rules::Economic
