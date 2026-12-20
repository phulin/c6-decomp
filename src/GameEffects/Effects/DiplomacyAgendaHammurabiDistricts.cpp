#include "GameEffects/Effects/DiplomacyAgendaHammurabiDistricts.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23623a0
const char* DiplomacyAgendaHammurabiDistricts::GetTypeName() { return "EFFECT_PLAYER_DIPLOMACY_AGENDA_DISTRICT_SPREAD"; }

// Linux XP2 RVA 0x23623b0
void DiplomacyAgendaHammurabiDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23623c0
bool DiplomacyAgendaHammurabiDistricts::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_bonusForFullCity = GameCore::FixedPoint::AsInt(args.GetNumericValue("BonusForFullCity", 5 * 256));
    m_penaltyForEmptyCity = GameCore::FixedPoint::AsInt(args.GetNumericValue("PenaltyForEmptyCity", 2 * 256));
    m_bonusForGoodSpread = GameCore::FixedPoint::AsInt(args.GetNumericValue("BonusForGoodSpread", 2 * 256));
    m_penaltyForBadSpread = GameCore::FixedPoint::AsInt(args.GetNumericValue("PenaltyForBadSpread", 8 * 256));
    return true;
}

// Linux XP2 RVA 0x2362530
bool DiplomacyAgendaHammurabiDistricts::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    // XP2 keeps this list alive across Apply but reads counts directly from the player.
    GameCore::IndexList<int, GameCore::Definition::DistrictCollection,
                        &GameCore::Definitions::GetDistrictDefinitions> counts(0);
    const auto& cities = *object->GetCities();
    const auto& sites = *object->GetDistricts()->sites;
    unsigned points = 0;
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        const auto& city = it->second;
        const auto& districts = *city.GetDistricts().production;
        const int built = districts.GetNumDistricts(true, true, true, false, false);
        if (built + 1 >= districts.GetNumAllowedDistricts(city.city, sites.population_per))
            points += m_bonusForFullCity;
        else points -= m_penaltyForEmptyCity;
    }
    const float count = float(cities.Size());
    unsigned common = 0, rare = 0;
    for (const auto& row : GameCore::Definitions::GetDistrictDefinitions()) {
        const int built = sites.GetNumDistrictsOfType(object->GetID(), row->GetCollectionIndex(), true, false);
        if (built <= 0) continue;
        common += built >= count * 0.75f;
        rare += built < count * 0.5f;
    }
    points -= common * m_penaltyForBadSpread;
    if (!common) points += rare * m_bonusForGoodSpread;
    const int value = std::clamp(int(points), -15, 15);
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23627c0
bool DiplomacyAgendaHammurabiDistricts::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x23627d0
bool DiplomacyAgendaHammurabiDistricts::SupportsRemove() const { return false; }

// XP2 pending 0x23627e0
void DiplomacyAgendaHammurabiDistricts::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23627e0: push   rbx
    0x23627e1: sub    rsp,0x10
    0x23627e5: mov    rax,QWORD PTR [rcx]
    0x23627e8: mov    QWORD PTR [rsp],rax
    0x23627ec: mov    rax,QWORD PTR [rcx+0x8]
    0x23627f0: mov    QWORD PTR [rsp+0x8],rax
    0x23627f5: test   rax,rax
    0x23627f8: je     2362803
    0x23627fa: lock add QWORD PTR [rax+0x8],0x1
    0x2362803: mov    rcx,rsp
    0x2362806: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236280b: mov    rdi,rsp
    0x236280e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2362813: add    rsp,0x10
    0x2362817: pop    rbx
    0x2362818: ret
    0x2362819: mov    rbx,rax
    0x236281c: mov    rdi,rsp
    0x236281f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2362824: mov    rdi,rbx
    0x2362827: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23627e0);
}

// Linux XP2 RVA 0x2362830
const char * DiplomacyAgendaHammurabiDistricts::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int value = int(other) == -1 ? 0 : GetCurrentValue(other);
    if (value > 0) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_HAMMURABI_DISTRICT_POSITIVE";
    if (value < 0) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_HAMMURABI_DISTRICT_NEGATIVE";
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_HAMMURABI_DISTRICT";
}

} // namespace GameEffects::Effects
