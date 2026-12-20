#include "GameEffects/Effects/DiplomacyAgendaMagnificences.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2363660
const char* DiplomacyAgendaMagnificences::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_MAGNIFICENCES"; }

// Linux XP2 RVA 0x2363670
void DiplomacyAgendaMagnificences::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2363680
const char * DiplomacyAgendaMagnificences::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    return int(other) != -1 && GetCurrentValue(other) > 0
        ? "LOC_DIPLO_MODIFIER_MAGNIFICENCES_POSITIVE_TRADE"
        : "LOC_DIPLO_MODIFIER_MAGNIFICENCES_NEGATIVE_TRADE";
}

// Linux XP2 RVA 0x23636b0
bool DiplomacyAgendaMagnificences::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_maxNetValue = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxNetValue", 3 * 256));
    m_adjustPerResource = GameCore::FixedPoint::AsInt(args.GetNumericValue("AdjustPerResource", 3 * 256));
    return true;
}

// Linux XP2 RVA 0x2363780
bool DiplomacyAgendaMagnificences::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const auto owner = GetOwner()->GetID();
    const auto& manager = *GetOwner()->GetDiplomacy()->manager->deal_manager;
    bool imported = false;
    int net = 0;
    for (const auto* deal : manager.GetPlayerDeals(owner)) {
        if (deal->GetOtherPlayer(owner) != object->GetID()) continue;
        for (const auto& item : deal->GetItems()) {
            if (item->GetType() != GameCore::Diplomacy::Deal::Item::Resources::type) continue;
            const auto resource = GameCore::ResourceTypes(item->GetValueType().AsUnsigned());
            if (!GameCore::Definition::Utility::IsResourceLuxury(resource)) continue;
            if (item->GetFromPlayer() == owner) --net;
            else {
                ++net;
                imported = true;
            }
        }
    }
    const int floor = int(0u - m_maxNetValue);
    const int balance = imported ? std::max(floor, std::min(net, m_maxNetValue)) : floor;
    const int value = int(unsigned(balance) * m_adjustPerResource);
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2363930
bool DiplomacyAgendaMagnificences::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2363940
bool DiplomacyAgendaMagnificences::SupportsRemove() const { return false; }

// XP2 pending 0x2363950
void DiplomacyAgendaMagnificences::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2363950: push   rbx
    0x2363951: sub    rsp,0x10
    0x2363955: mov    rax,QWORD PTR [rcx]
    0x2363958: mov    QWORD PTR [rsp],rax
    0x236395c: mov    rax,QWORD PTR [rcx+0x8]
    0x2363960: mov    QWORD PTR [rsp+0x8],rax
    0x2363965: test   rax,rax
    0x2363968: je     2363973
    0x236396a: lock add QWORD PTR [rax+0x8],0x1
    0x2363973: mov    rcx,rsp
    0x2363976: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236397b: mov    rdi,rsp
    0x236397e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2363983: add    rsp,0x10
    0x2363987: pop    rbx
    0x2363988: ret
    0x2363989: mov    rbx,rax
    0x236398c: mov    rdi,rsp
    0x236398f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2363994: mov    rdi,rbx
    0x2363997: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2363950);
}

} // namespace GameEffects::Effects
