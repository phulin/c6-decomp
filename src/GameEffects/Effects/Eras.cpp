#include "GameEffects/Effects/Eras.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace Simulation::Eras {
namespace {
Int subtract(Int a, Int b) { return static_cast<Int>(static_cast<std::uint32_t>(a) - b); }
}
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a7270
bool AdjustPlayerEraScorePerTechBoost::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a72f0
bool AdjustPlayerEraScorePerTechBoost::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerTechBoost(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a7330
bool AdjustPlayerEraScorePerTechBoost::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerTechBoost(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6300
bool AdjustPlayerEraScorePerCivicBoost::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a6380
bool AdjustPlayerEraScorePerCivicBoost::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerCivicBoost(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a63c0
bool AdjustPlayerEraScorePerCivicBoost::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerCivicBoost(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a68f0
bool AdjustPlayerEraScorePerCurrentTech::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a6970
bool AdjustPlayerEraScorePerCurrentTech::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerCurrentTech(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a69b0
bool AdjustPlayerEraScorePerCurrentTech::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerCurrentTech(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a67c0
bool AdjustPlayerEraScorePerCurrentCivic::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a6840
bool AdjustPlayerEraScorePerCurrentCivic::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerCurrentCivic(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a6880
bool AdjustPlayerEraScorePerCurrentCivic::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerCurrentCivic(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a61d0
bool AdjustPlayerEraScorePerCityReligionConversion::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a6250
bool AdjustPlayerEraScorePerCityReligionConversion::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerCityReligionConversion(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a6290
bool AdjustPlayerEraScorePerCityReligionConversion::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerCityReligionConversion(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6a20
bool AdjustPlayerEraScorePerDistrictConstructed::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a6aa0
bool AdjustPlayerEraScorePerDistrictConstructed::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerDistrictConstructed(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a6ae0
bool AdjustPlayerEraScorePerDistrictConstructed::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerDistrictConstructed(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6560
bool AdjustPlayerEraScorePerCorpsKilled::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a65e0
bool AdjustPlayerEraScorePerCorpsKilled::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerCorpsKilled(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a6620
bool AdjustPlayerEraScorePerCorpsKilled::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerCorpsKilled(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5f70
bool AdjustPlayerEraScorePerArmyKilled::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a5ff0
bool AdjustPlayerEraScorePerArmyKilled::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerArmyKilled(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a6030
bool AdjustPlayerEraScorePerArmyKilled::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerArmyKilled(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a73a0
bool AdjustPlayerEraScorePerTradeRouteCompleted::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a7420
bool AdjustPlayerEraScorePerTradeRouteCompleted::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerTradeRouteCompleted(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a7460
bool AdjustPlayerEraScorePerTradeRouteCompleted::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerTradeRouteCompleted(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6430
bool AdjustPlayerEraScorePerContinentDiscovered::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a64b0
bool AdjustPlayerEraScorePerContinentDiscovered::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerContinentDiscovered(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a64f0
bool AdjustPlayerEraScorePerContinentDiscovered::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerContinentDiscovered(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6db0
bool AdjustPlayerEraScorePerNaturalWonderDiscovered::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a6e30
bool AdjustPlayerEraScorePerNaturalWonderDiscovered::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerNaturalWonderDiscovered(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a6e70
bool AdjustPlayerEraScorePerNaturalWonderDiscovered::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerNaturalWonderDiscovered(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6ee0
bool AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a6f60
bool AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerNonBarbarianUnitSeaKilled(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a6fa0
bool AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerNonBarbarianUnitSeaKilled(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a7010
bool AdjustPlayerEraScorePerScienceBuildingConstructed::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a7090
bool AdjustPlayerEraScorePerScienceBuildingConstructed::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerScienceBuildingConstructed(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a70d0
bool AdjustPlayerEraScorePerScienceBuildingConstructed::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerScienceBuildingConstructed(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6690
bool AdjustPlayerEraScorePerCultureBuildingConstructed::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a6710
bool AdjustPlayerEraScorePerCultureBuildingConstructed::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerCultureBuildingConstructed(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a6750
bool AdjustPlayerEraScorePerCultureBuildingConstructed::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerCultureBuildingConstructed(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5e40
bool AdjustPlayerEraScorePerAerodromeBuildingConstructed::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a5ec0
bool AdjustPlayerEraScorePerAerodromeBuildingConstructed::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerAerodromeBuildingConstructed(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a5f00
bool AdjustPlayerEraScorePerAerodromeBuildingConstructed::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerAerodromeBuildingConstructed(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6c80
bool AdjustPlayerEraScorePerIndustrialBuildingConstructed::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a6d00
bool AdjustPlayerEraScorePerIndustrialBuildingConstructed::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerIndustrialBuildingConstructed(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a6d40
bool AdjustPlayerEraScorePerIndustrialBuildingConstructed::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerIndustrialBuildingConstructed(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a60a0
bool AdjustPlayerEraScorePerArtifactExtracted::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a6120
bool AdjustPlayerEraScorePerArtifactExtracted::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerArtifactExtracted(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a6160
bool AdjustPlayerEraScorePerArtifactExtracted::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerArtifactExtracted(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6b50
bool AdjustPlayerEraScorePerGreatPersonEarned::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a6bd0
bool AdjustPlayerEraScorePerGreatPersonEarned::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerGreatPersonEarned(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a6c10
bool AdjustPlayerEraScorePerGreatPersonEarned::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerGreatPersonEarned(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d3600
bool AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d3680
bool AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d36c0
bool AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a74d0
bool AdjustPlayerEraScorePerUnitPromotionEarned::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a7550
bool AdjustPlayerEraScorePerUnitPromotionEarned::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerUnitPromotionEarned(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a7590
bool AdjustPlayerEraScorePerUnitPromotionEarned::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerUnitPromotionEarned(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a7140
bool AdjustPlayerEraScorePerSpySuccessfulMission::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a71c0
bool AdjustPlayerEraScorePerSpySuccessfulMission::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerSpySuccessfulMission(id, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a7200
bool AdjustPlayerEraScorePerSpySuccessfulMission::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    auto& eras = GameCore::Game::Eras::Edit();
    const auto id = player->GetID();
    eras.ChangePlayerEraScorePerSpySuccessfulMission(id, Simulation::Eras::subtract(0, m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5e20
const char* AdjustPlayerEraScorePerAerodromeBuildingConstructed::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_AERODROME_BUILDING_CONSTRUCTED"; }

// Linux XP2 RVA 0x23a5e30
void AdjustPlayerEraScorePerAerodromeBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a5f50
const char* AdjustPlayerEraScorePerArmyKilled::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_ARMY_KILLED"; }

// Linux XP2 RVA 0x23a5f60
void AdjustPlayerEraScorePerArmyKilled::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a6080
const char* AdjustPlayerEraScorePerArtifactExtracted::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_ARTIFACT_EXTRACTED"; }

// Linux XP2 RVA 0x23a6090
void AdjustPlayerEraScorePerArtifactExtracted::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a61b0
const char* AdjustPlayerEraScorePerCityReligionConversion::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CITY_RELIGION_CONVERSION"; }

// Linux XP2 RVA 0x23a61c0
void AdjustPlayerEraScorePerCityReligionConversion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a62e0
const char* AdjustPlayerEraScorePerCivicBoost::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CIVIC_BOOST"; }

// Linux XP2 RVA 0x23a62f0
void AdjustPlayerEraScorePerCivicBoost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a6410
const char* AdjustPlayerEraScorePerContinentDiscovered::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CONTINENT_DISCOVERED"; }

// Linux XP2 RVA 0x23a6420
void AdjustPlayerEraScorePerContinentDiscovered::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a6540
const char* AdjustPlayerEraScorePerCorpsKilled::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CORPS_KILLED"; }

// Linux XP2 RVA 0x23a6550
void AdjustPlayerEraScorePerCorpsKilled::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a6670
const char* AdjustPlayerEraScorePerCultureBuildingConstructed::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CULTURE_BUILDING_CONSTRUCTED"; }

// Linux XP2 RVA 0x23a6680
void AdjustPlayerEraScorePerCultureBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a67a0
const char* AdjustPlayerEraScorePerCurrentCivic::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CURRENT_CIVIC"; }

// Linux XP2 RVA 0x23a67b0
void AdjustPlayerEraScorePerCurrentCivic::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a68d0
const char* AdjustPlayerEraScorePerCurrentTech::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CURRENT_TECH"; }

// Linux XP2 RVA 0x23a68e0
void AdjustPlayerEraScorePerCurrentTech::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a6a00
const char* AdjustPlayerEraScorePerDistrictConstructed::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_DISTRICT_CONSTRUCTED"; }

// Linux XP2 RVA 0x23a6a10
void AdjustPlayerEraScorePerDistrictConstructed::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a6b30
const char* AdjustPlayerEraScorePerGreatPersonEarned::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_GREAT_PERSON_EARNED"; }

// Linux XP2 RVA 0x23a6b40
void AdjustPlayerEraScorePerGreatPersonEarned::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a6c60
const char* AdjustPlayerEraScorePerIndustrialBuildingConstructed::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_INDUSTRIAL_BUILDING_CONSTRUCTED"; }

// Linux XP2 RVA 0x23a6c70
void AdjustPlayerEraScorePerIndustrialBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a6d90
const char* AdjustPlayerEraScorePerNaturalWonderDiscovered::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_NATURAL_WONDER_DISCOVERED"; }

// Linux XP2 RVA 0x23a6da0
void AdjustPlayerEraScorePerNaturalWonderDiscovered::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d35e0
const char* AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_NON_BARBARIAN_UNIT_KILLED_BY_GDR"; }

// Linux XP2 RVA 0x23d35f0
void AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a6ec0
const char* AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_NON_BARBARIAN_UNIT_SEA_KILLED"; }

// Linux XP2 RVA 0x23a6ed0
void AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a6ff0
const char* AdjustPlayerEraScorePerScienceBuildingConstructed::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_SCIENCE_BUILDING_CONSTRUCTED"; }

// Linux XP2 RVA 0x23a7000
void AdjustPlayerEraScorePerScienceBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a7120
const char* AdjustPlayerEraScorePerSpySuccessfulMission::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_SPY_SUCCESSFUL_MISSION"; }

// Linux XP2 RVA 0x23a7130
void AdjustPlayerEraScorePerSpySuccessfulMission::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a7250
const char* AdjustPlayerEraScorePerTechBoost::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_TECH_BOOST"; }

// Linux XP2 RVA 0x23a7260
void AdjustPlayerEraScorePerTechBoost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a7380
const char* AdjustPlayerEraScorePerTradeRouteCompleted::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_TRADE_ROUTE_COMPLETED"; }

// Linux XP2 RVA 0x23a7390
void AdjustPlayerEraScorePerTradeRouteCompleted::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a74b0
const char* AdjustPlayerEraScorePerUnitPromotionEarned::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_UNIT_PROMOTION_EARNED"; }

// Linux XP2 RVA 0x23a74c0
void AdjustPlayerEraScorePerUnitPromotionEarned::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
