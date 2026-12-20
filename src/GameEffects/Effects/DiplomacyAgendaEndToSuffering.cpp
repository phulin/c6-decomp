#include "GameCore/City/Founding.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameEffects/Effects/DiplomacyAgendaEndToSuffering.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23615e0
const char* DiplomacyAgendaEndToSuffering::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_END_TO_SUFFERING"; }

// Linux XP2 RVA 0x23615f0
void DiplomacyAgendaEndToSuffering::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2361600
bool DiplomacyAgendaEndToSuffering::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_fTargetHolySitePercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TargetHolySitePercentage", 50 * 256)) * 0.01f;
    m_fDisappointingHolySitePercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("DisappointingHolySitePercentage", 25 * 256)) * 0.01f;
    m_fTargetLargeCityPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TargetLargeCityPercentage", 65 * 256)) * 0.01f;
    m_fDisappointingLargeCityPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("DisappointingLargeCityPercentage", 35 * 256)) * 0.01f;
    m_iMaxPositiveModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxPositiveModifier", 8 * 256));
    m_iMaxNegativeModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxNegativeModifier", -8 * 256));
    return true;
}

// Linux XP2 RVA 0x2361840
bool DiplomacyAgendaEndToSuffering::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    const auto& stats = *object->GetStats()->score;
    const int count = stats.GetNumCities();
    if (object->game->GetPlayerManager().IsMajor(object->GetID()) && count > 0) {
        const auto& rows = GameCore::Definitions::GetDistrictDefinitions();
        if (const auto* holy = rows.Find(GameCore::Utilities::MakeHash("DISTRICT_HOLY_SITE"))) {
            const int sites = stats.GetNumDistrictsOfType(holy->GetCollectionIndex(), false, true, true);
            const int average = object->roster->player.world.cities.GetGameAverageCitySize();
            int large = 0;
            const auto& cities = *object->GetCities();
            for (auto it = cities.Begin(); it != cities.End(); ++it)
                large += it->second.city.GetPopulation() > average;
            const float siteShare = float(sites) / count;
            const float largeShare = float(large) / count;
            const bool lowSites = siteShare < m_fDisappointingHolySitePercentage;
            const bool lowLarge = largeShare < m_fDisappointingLargeCityPercentage;
            const bool highSites = siteShare > m_fTargetHolySitePercentage;
            const bool highLarge = largeShare > m_fTargetLargeCityPercentage;
            if (lowSites && lowLarge) value = m_iMaxNegativeModifier;
            else if (highSites && highLarge) value = m_iMaxPositiveModifier;
            else if ((lowSites && !highLarge) || (lowLarge && !highSites)) value = m_iMaxNegativeModifier / 2;
            else if ((highLarge && !lowSites) || (highSites && !lowLarge)) value = m_iMaxPositiveModifier / 2;
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2361a90
bool DiplomacyAgendaEndToSuffering::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2361aa0
bool DiplomacyAgendaEndToSuffering::SupportsRemove() const { return false; }

// XP2 pending 0x2361ab0
void DiplomacyAgendaEndToSuffering::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2361ab0: push   rbx
    0x2361ab1: sub    rsp,0x10
    0x2361ab5: mov    rax,QWORD PTR [rcx]
    0x2361ab8: mov    QWORD PTR [rsp],rax
    0x2361abc: mov    rax,QWORD PTR [rcx+0x8]
    0x2361ac0: mov    QWORD PTR [rsp+0x8],rax
    0x2361ac5: test   rax,rax
    0x2361ac8: je     2361ad3
    0x2361aca: lock add QWORD PTR [rax+0x8],0x1
    0x2361ad3: mov    rcx,rsp
    0x2361ad6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2361adb: mov    rdi,rsp
    0x2361ade: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2361ae3: add    rsp,0x10
    0x2361ae7: pop    rbx
    0x2361ae8: ret
    0x2361ae9: mov    rbx,rax
    0x2361aec: mov    rdi,rsp
    0x2361aef: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2361af4: mov    rdi,rbx
    0x2361af7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2361ab0);
}

// Linux XP2 RVA 0x2433d60
const char * DiplomacyAgendaEndToSuffering::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_END_TO_SUFFERING";
}

} // namespace GameEffects::Effects
