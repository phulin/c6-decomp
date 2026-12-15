#include "GameCore/Definition/Happiness.hpp"
#include "GameEffects/Effects/GreatPeople.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/GreatPeople/Grants.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace Simulation::GreatPeople {
namespace {

Int negate(Int amount) {
    return Int(0u - std::uint32_t(amount));
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24a60d0
AdjustPlayerYieldModifierPerEarnedGreatPerson::AdjustPlayerYieldModifierPerEarnedGreatPerson() = default;

// Linux XP2 RVA 0x2352b10
bool AdjustPlayerYieldModifierPerEarnedGreatPerson::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2352bd0
bool AdjustPlayerYieldModifierPerEarnedGreatPerson::Apply(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points) return false;
    points->ChangeYieldModifierPerEarnedGreatPerson(int(m_Yield), GameCore::FixedPoint(m_Amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x2352c20
bool AdjustPlayerYieldModifierPerEarnedGreatPerson::Remove(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points) return false;
    points->ChangeYieldModifierPerEarnedGreatPerson(int(m_Yield), GameCore::FixedPoint(Simulation::GreatPeople::negate(m_Amount)).GetRaw());
    return true;
}

// Linux XP2 RVA 0x248e5a0
AdjustGreatPersonPatronageDiscountPercent::AdjustGreatPersonPatronageDiscountPercent() = default;

// Linux XP2 RVA 0x234d0c0
bool AdjustGreatPersonPatronageDiscountPercent::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234d180
bool AdjustGreatPersonPatronageDiscountPercent::Apply(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points) return false;
    points->ChangePatronageDiscountPercent(int(m_YieldType), m_Amount);
    return false;
}

// Linux XP2 RVA 0x234d1a0
bool AdjustGreatPersonPatronageDiscountPercent::Remove(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points) return false;
    points->ChangePatronageDiscountPercent(int(m_YieldType), Simulation::GreatPeople::negate(m_Amount));
    return false;
}

// Linux XP2 RVA 0x248eb00
AdjustGreatPersonPointPercent::AdjustGreatPersonPointPercent() = default;

// Linux XP2 RVA 0x234d1e0
bool AdjustGreatPersonPointPercent::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_GreatPersonClass = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234d2a0
bool AdjustGreatPersonPointPercent::Apply(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points) return false;
    points->ChangeBonusPointsPerTurnPercent(int(m_GreatPersonClass), m_Amount);
    return false;
}

// Linux XP2 RVA 0x234d2c0
bool AdjustGreatPersonPointPercent::Remove(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points) return false;
    points->ChangeBonusPointsPerTurnPercent(int(m_GreatPersonClass), Simulation::GreatPeople::negate(m_Amount));
    return false;
}

// Linux XP2 RVA 0x248f090
AdjustGreatPersonPoints::AdjustGreatPersonPoints() = default;

// Linux XP2 RVA 0x234d300
bool AdjustGreatPersonPoints::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_GreatPersonClass = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234d3c0
bool AdjustGreatPersonPoints::Apply(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points) return false;
    points->ChangeBonusPointsPerTurn(int(m_GreatPersonClass), m_Amount.GetRaw());
    return false;
}

// Linux XP2 RVA 0x234d410
bool AdjustGreatPersonPoints::Remove(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points) return false;
    points->ChangeBonusPointsPerTurn(int(m_GreatPersonClass), (-m_Amount).GetRaw());
    return false;
}

// Linux XP2 RVA 0x248f600
AdjustGreatPersonPointsRefundPercent::AdjustGreatPersonPointsRefundPercent() = default;

// Linux XP2 RVA 0x234d480
bool AdjustGreatPersonPointsRefundPercent::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234d500
bool AdjustGreatPersonPointsRefundPercent::Apply(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points) return false;
    points->ChangePointsRefundPercent(m_Amount);
    return false;
}

// Linux XP2 RVA 0x234d520
bool AdjustGreatPersonPointsRefundPercent::Remove(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points) return false;
    points->ChangePointsRefundPercent(Simulation::GreatPeople::negate(m_Amount));
    return false;
}

// Linux XP2 RVA 0x234e7c0
bool AdjustPlayerFreeGreatPersonPoints::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234e840
bool AdjustPlayerFreeGreatPersonPoints::Apply(PlayerReference player) {
    player->EditGreatPeoplePoints()->ChangeFreeGreatPersonPoints(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234e860
bool AdjustPlayerFreeGreatPersonPoints::Remove(PlayerReference player) {
    player->EditGreatPeoplePoints()->ChangeFreeGreatPersonPoints(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x25f9410
AdjustNoGreatPersonPoints::AdjustNoGreatPersonPoints() = default;

// Linux XP2 RVA 0x23d22b0
bool AdjustNoGreatPersonPoints::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_GreatPersonClass = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d2320
bool AdjustNoGreatPersonPoints::Apply(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points) return false;
    points->SetGreatPersonClassNoPoints(int(m_GreatPersonClass), true);
    return true;
}

// Linux XP2 RVA 0x23d2340
bool AdjustNoGreatPersonPoints::Remove(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points) return false;
    points->SetGreatPersonClassNoPoints(int(m_GreatPersonClass), false);
    return true;
}

// Linux XP2 RVA 0x248e040
AdjustGreatPersonGuarantee::AdjustGreatPersonGuarantee() = default;

// Linux XP2 RVA 0x234cf90
bool AdjustGreatPersonGuarantee::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_GreatPersonClass = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    m_Era = GameCore::EraTypes(args.GetDefinitionIndex("EraType", GameCore::Definitions::GetEraDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234d040
bool AdjustGreatPersonGuarantee::Apply(PlayerReference player) {
    auto& people = GameCore::Game::GreatPeople::Edit();
    people.AddGuarantee(player->GetID(), int(m_GreatPersonClass), int(m_Era));
    return true;
}

// Linux XP2 RVA 0x234d080
bool AdjustGreatPersonGuarantee::Remove(PlayerReference) {
    return false;
}

// Linux XP2 RVA 0x234d090
bool AdjustGreatPersonGuarantee::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24e6030
GrantFreeGreatPersonClassInCity::GrantFreeGreatPersonClassInCity() = default;

// Linux XP2 RVA 0x236ab60
bool GrantFreeGreatPersonClassInCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_GreatPersonClassType = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x236ac20
bool GrantFreeGreatPersonClassInCity::Apply(CityReference city) {
    auto& people = GameCore::Game::GreatPeople::Edit();
    for (int i = 0; i < m_Amount; ++i)
        people.AwardFreePersonByClass(city->GetOwner(), int(m_GreatPersonClassType));
    return true;
}

// Linux XP2 RVA 0x236ac80
bool GrantFreeGreatPersonClassInCity::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x236ac90
bool GrantFreeGreatPersonClassInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2579cf0
AdjustCityGreatPersonPointsModifier::AdjustCityGreatPersonPointsModifier() = default;

// Linux XP2 RVA 0x23a2e50
bool AdjustCityGreatPersonPointsModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a2ed0
bool AdjustCityGreatPersonPointsModifier::Apply(CityReference city) {
    city->ChangeGreatPersonPointBonusPercent(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2ef0
bool AdjustCityGreatPersonPointsModifier::Remove(CityReference city) {
    city->ChangeGreatPersonPointBonusPercent(Simulation::GreatPeople::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2473d10
AdjustCityHappinessGreatPerson::AdjustCityHappinessGreatPerson() = default;

// Linux XP2 RVA 0x2346cf0
bool AdjustCityHappinessGreatPerson::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eHappiness = GameCore::HappinessTypes(
        args.GetDefinitionIndex("HappinessType", GameCore::Definitions::GetHappinessDefinitions(), -1));
    m_eGreatPersonClassType = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2346de0
bool AdjustCityHappinessGreatPerson::Apply(CityReference city) {
    if (!city->yields) return false;
    city->yields->AddCityHappinessModifier(Simulation::Happiness(m_eHappiness), -1,
        int(m_eGreatPersonClassType), 0, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2346e10
bool AdjustCityHappinessGreatPerson::Remove(CityReference city) {
    if (!city->yields) return false;
    city->yields->RemoveCityHappinessModifier(Simulation::Happiness(m_eHappiness), -1,
        int(m_eGreatPersonClassType), 0, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2581ed0
AdjustDistrictGreatPersonPoints::AdjustDistrictGreatPersonPoints() = default;

// Linux XP2 RVA 0x23a4a30
bool AdjustDistrictGreatPersonPoints::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Type = args.GetBooleanValue("Multiplicative", false);
    m_Amount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 0));
    m_GreatPersonClassType = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23a4b20
bool AdjustDistrictGreatPersonPoints::Apply(DistrictReference district) {
    if (m_GreatPersonClassType != GameCore::GreatPersonClassTypes(-1))
        district->ChangeGreatPersonPointChange(m_GreatPersonClassType, m_Amount);
    else if (m_Type)
        district->ChangeGreatPersonPointMultiplier(m_Amount);
    else
        district->ChangeGreatPersonPointAdjuster(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a4ba0
bool AdjustDistrictGreatPersonPoints::Remove(DistrictReference district) {
    if (m_GreatPersonClassType != GameCore::GreatPersonClassTypes(-1))
        district->ChangeGreatPersonPointChange(m_GreatPersonClassType, -m_Amount);
    else if (m_Type)
        district->ChangeGreatPersonPointMultiplier(-m_Amount);
    else
        district->ChangeGreatPersonPointAdjuster(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x2357fa0
bool AdjustUnitGreatPersonCharges::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2358020
bool AdjustUnitGreatPersonCharges::Apply(UnitReference unit) {
    unit->EditGreatPerson().ChangeActionCharges(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2358040
bool AdjustUnitGreatPersonCharges::Remove(UnitReference unit) {
    unit->EditGreatPerson().ChangeActionCharges(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x24bb2b0
AdjustUnitGreatPeoplePointsPerKill::AdjustUnitGreatPeoplePointsPerKill() = default;

// Linux XP2 RVA 0x2357d60
bool AdjustUnitGreatPeoplePointsPerKill::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_GreatPersonClassType = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return int(m_GreatPersonClassType) != -1;
}

// Linux XP2 RVA 0x2357e20
bool AdjustUnitGreatPeoplePointsPerKill::Apply(UnitReference unit) {
    if (unit) unit->ChangeBonusPointsPerKill(m_GreatPersonClassType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2357e40
bool AdjustUnitGreatPeoplePointsPerKill::Remove(UnitReference unit) {
    if (unit) unit->ChangeBonusPointsPerKill(m_GreatPersonClassType, Simulation::GreatPeople::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x24bb810
AdjustUnitGreatPeoplePointsPerKillStrength::AdjustUnitGreatPeoplePointsPerKillStrength() = default;

// Linux XP2 RVA 0x2357e80
bool AdjustUnitGreatPeoplePointsPerKillStrength::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_GreatPersonClassType = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return int(m_GreatPersonClassType) != -1;
}

// Linux XP2 RVA 0x2357f40
bool AdjustUnitGreatPeoplePointsPerKillStrength::Apply(UnitReference unit) {
    if (unit) unit->ChangeBonusPointsPerKillStrength(m_GreatPersonClassType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2357f60
bool AdjustUnitGreatPeoplePointsPerKillStrength::Remove(UnitReference unit) {
    if (unit) unit->ChangeBonusPointsPerKillStrength(m_GreatPersonClassType, Simulation::GreatPeople::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a2e30
const char* AdjustCityGreatPersonPointsModifier::GetTypeName() { return "EFFECT_ADJUST_CITY_GREAT_PERSON_POINTS_MODIFIER"; }

// Linux XP2 RVA 0x23a2e40
void AdjustCityGreatPersonPointsModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2346cd0
const char* AdjustCityHappinessGreatPerson::GetTypeName() { return "EFFECT_ADJUST_CITY_HAPPINESS_GREAT_PERSON"; }

// Linux XP2 RVA 0x2346ce0
void AdjustCityHappinessGreatPerson::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a4a10
const char* AdjustDistrictGreatPersonPoints::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_GREAT_PERSON_POINTS"; }

// Linux XP2 RVA 0x23a4a20
void AdjustDistrictGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234cf70
const char* AdjustGreatPersonGuarantee::GetTypeName() { return "EFFECT_ADJUST_GREAT_PERSON_GUARANTEE"; }

// Linux XP2 RVA 0x234cf80
void AdjustGreatPersonGuarantee::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234d0a0
const char* AdjustGreatPersonPatronageDiscountPercent::GetTypeName() { return "EFFECT_ADJUST_GREAT_PERSON_PATRONAGE_DISCOUNT_PERCENT"; }

// Linux XP2 RVA 0x234d0b0
void AdjustGreatPersonPatronageDiscountPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234d1c0
const char* AdjustGreatPersonPointPercent::GetTypeName() { return "EFFECT_ADJUST_GREAT_PERSON_POINTS_PERCENT"; }

// Linux XP2 RVA 0x234d1d0
void AdjustGreatPersonPointPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234d2e0
const char* AdjustGreatPersonPoints::GetTypeName() { return "EFFECT_ADJUST_GREAT_PERSON_POINTS"; }

// Linux XP2 RVA 0x234d2f0
void AdjustGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234d460
const char* AdjustGreatPersonPointsRefundPercent::GetTypeName() { return "EFFECT_ADJUST_GREAT_PERSON_POINTS_REFUND_PERCENT"; }

// Linux XP2 RVA 0x234d470
void AdjustGreatPersonPointsRefundPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d2290
const char* AdjustNoGreatPersonPoints::GetTypeName() { return "EFFECT_ADJUST_NO_GREAT_PERSON_POINTS"; }

// Linux XP2 RVA 0x23d22a0
void AdjustNoGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234e770
const char* AdjustPlayerFreeGreatPersonPoints::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_GREAT_PERSON_POINTS"; }

// Linux XP2 RVA 0x234e780
void AdjustPlayerFreeGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Adjust the number of free great person points.");
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x2352af0
const char* AdjustPlayerYieldModifierPerEarnedGreatPerson::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_MODIFIER_PER_EARNED_GREAT_PERSON"; }

// Linux XP2 RVA 0x2352b00
void AdjustPlayerYieldModifierPerEarnedGreatPerson::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2357cf0
const char* AdjustUnitGreatPeoplePointsPerKill::GetTypeName() { return "EFFECT_ADJUST_GREAT_PEOPLE_POINTS_PER_KILL"; }

// Linux XP2 RVA 0x2357d00
void AdjustUnitGreatPeoplePointsPerKill::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("Amount")
        .ArgumentType("int");
    info.Argument("GreatPersonClassType")
        .ArgumentType("database")
        .DatabaseKind("KIND_GREAT_PERSON_CLASS")
        .IsRequired();
}

// Linux XP2 RVA 0x2357e60
const char* AdjustUnitGreatPeoplePointsPerKillStrength::GetTypeName() { return "EFFECT_ADJUST_GREAT_PEOPLE_POINTS_PER_KILL_BY_DEFEATED_STRENGTH"; }

// Linux XP2 RVA 0x2357e70
void AdjustUnitGreatPeoplePointsPerKillStrength::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2357f80
const char* AdjustUnitGreatPersonCharges::GetTypeName() { return "EFFECT_ADJUST_UNIT_GREAT_PERSON_CHARGES"; }

// Linux XP2 RVA 0x2357f90
void AdjustUnitGreatPersonCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236ab40
const char* GrantFreeGreatPersonClassInCity::GetTypeName() { return "EFFECT_GRANT_GREAT_PERSON_CLASS_IN_CITY"; }

// Linux XP2 RVA 0x236ab50
void GrantFreeGreatPersonClassInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
