#include "GameEffects/Effects/DiplomacyAgendaSimonBolivar.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d9a00
const char* DiplomacyAgendaSimonBolivar::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_SIMON_BOLIVAR"; }

// Linux XP2 RVA 0x23d9a10
void DiplomacyAgendaSimonBolivar::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d9a20
bool DiplomacyAgendaSimonBolivar::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_MinPromotedUnits = GameCore::FixedPoint::AsInt(args.GetNumericValue("MinPromotedUnits", 5 * 256));
    m_PercentageDiffPerStep = GameCore::FixedPoint::AsInt(args.GetNumericValue("PercentageDifferencePerStep", 10 * 256)) * 0.01f;
    m_NumSteps = GameCore::FixedPoint::AsInt(args.GetNumericValue("NumSteps", 4 * 256));
    m_ScorePerStep = GameCore::FixedPoint::AsInt(args.GetNumericValue("ScorePerStep", 3 * 256));
    return true;
}

// Linux XP2 RVA 0x23d9ba0
bool DiplomacyAgendaSimonBolivar::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    if (object->game->GetPlayerManager().IsMajor(object->GetID())) {
        const auto promoted = [](const GameCore::Player::Instance* player) {
            unsigned count = 0;
            const auto& units = *player->GetUnits();
            for (auto it = units.Begin(); it != units.End(); ++it)
                count += it->second.GetExperience().GetLevel() > 1;
            return count;
        };
        const auto ours = promoted(GetOwner());
        if (ours >= m_MinPromotedUnits) {
            const auto theirs = promoted(object);
            const int step = (m_PercentageDiffPerStep * GameCore::FixedPoint(int(ours))).Round();
            if (step > 0) {
                const int delta = int(theirs - ours) / step;
                const int steps = std::min(int(m_NumSteps), std::max(int(0u - m_NumSteps), delta));
                value = int(unsigned(steps) * m_ScorePerStep);
            }
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23d9da0
bool DiplomacyAgendaSimonBolivar::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x23d9db0
bool DiplomacyAgendaSimonBolivar::SupportsRemove() const { return false; }

// XP2 pending 0x23d9dc0
void DiplomacyAgendaSimonBolivar::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23d9dc0: push   rbx
    0x23d9dc1: sub    rsp,0x10
    0x23d9dc5: mov    rax,QWORD PTR [rcx]
    0x23d9dc8: mov    QWORD PTR [rsp],rax
    0x23d9dcc: mov    rax,QWORD PTR [rcx+0x8]
    0x23d9dd0: mov    QWORD PTR [rsp+0x8],rax
    0x23d9dd5: test   rax,rax
    0x23d9dd8: je     23d9de3
    0x23d9dda: lock add QWORD PTR [rax+0x8],0x1
    0x23d9de3: mov    rcx,rsp
    0x23d9de6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23d9deb: mov    rdi,rsp
    0x23d9dee: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23d9df3: add    rsp,0x10
    0x23d9df7: pop    rbx
    0x23d9df8: ret
    0x23d9df9: mov    rbx,rax
    0x23d9dfc: mov    rdi,rsp
    0x23d9dff: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23d9e04: mov    rdi,rbx
    0x23d9e07: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23d9dc0);
}

// Linux XP2 RVA 0x2438890
const char * DiplomacyAgendaSimonBolivar::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_SIMON_BOLIVAR";
}

} // namespace GameEffects::Effects
