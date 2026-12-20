#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameEffects/Effects/DiplomacyAgendaPerpetuallyOnGuard.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23646e0
const char* DiplomacyAgendaPerpetuallyOnGuard::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_PERPETUALLY_ON_GUARD"; }

// Linux XP2 RVA 0x23646f0
void DiplomacyAgendaPerpetuallyOnGuard::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2364700
bool DiplomacyAgendaPerpetuallyOnGuard::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_PenaltyPerOccupiedCity = GameCore::FixedPoint::FromRaw(args.GetNumericValue("PenaltyPerOccupiedCity", -2 * 256)).AsFloat();
    return true;
}

// Linux XP2 RVA 0x2364790
bool DiplomacyAgendaPerpetuallyOnGuard::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int count = 0;
    if (object->game->GetPlayerManager().IsMajor(object->GetID()) && object->GetCities()) {
        const auto& world = object->roster->player.world;
        const auto* owner = GetOwner();
        for (const auto& [slot, city] : object->GetCities()->GetList()) {
            if (!world.IsOccupied(city, true)) continue;
            const int previous = Simulation::CityTransfer::GetOwnerBeforeOccupation(city);
            if (!Context().relations.valid(previous)) continue;
            if (owner->game->turn_state(previous).IsAlive() &&
                Context().relations.IsAtWar(owner->GetID(), previous)) continue;
            if (owner->GetDiplomacy()->HasDenounced(previous)) continue;
            if (!owner->game->GetPlayer(previous)->GetDiplomacy()->HasDenounced(owner->GetID())) ++count;
        }
    }
    const int value = static_cast<int>(count * m_PenaltyPerOccupiedCity);
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2364900
bool DiplomacyAgendaPerpetuallyOnGuard::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2364910
bool DiplomacyAgendaPerpetuallyOnGuard::SupportsRemove() const { return false; }

// XP2 pending 0x2364920
void DiplomacyAgendaPerpetuallyOnGuard::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2364920: push   rbx
    0x2364921: sub    rsp,0x10
    0x2364925: mov    rax,QWORD PTR [rcx]
    0x2364928: mov    QWORD PTR [rsp],rax
    0x236492c: mov    rax,QWORD PTR [rcx+0x8]
    0x2364930: mov    QWORD PTR [rsp+0x8],rax
    0x2364935: test   rax,rax
    0x2364938: je     2364943
    0x236493a: lock add QWORD PTR [rax+0x8],0x1
    0x2364943: mov    rcx,rsp
    0x2364946: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236494b: mov    rdi,rsp
    0x236494e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2364953: add    rsp,0x10
    0x2364957: pop    rbx
    0x2364958: ret
    0x2364959: mov    rbx,rax
    0x236495c: mov    rdi,rsp
    0x236495f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2364964: mov    rdi,rbx
    0x2364967: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2364920);
}

// Linux XP2 RVA 0x2433f70
const char * DiplomacyAgendaPerpetuallyOnGuard::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_DIPLO_MODIFIER_ON_GUARD_OCCUPY";
}

} // namespace GameEffects::Effects
