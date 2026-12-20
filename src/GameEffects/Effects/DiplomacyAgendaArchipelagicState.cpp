#include "GameEffects/Effects/DiplomacyAgendaArchipelagicState.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2360100
const char* DiplomacyAgendaArchipelagicState::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ARCHIPELAGIC_STATE"; }

// Linux XP2 RVA 0x2360110
void DiplomacyAgendaArchipelagicState::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2360120
bool DiplomacyAgendaArchipelagicState::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_fAcceptableIslandPercentage = GameCore::FixedPoint::FromRaw(args.GetNumericValue("AcceptableIslandPercentage", 20 * 256)).AsFloat() * 0.01f;
    m_iMaxTilesSmallIsland = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxTilesSmallIsland", 7 * 256));
    m_iMaxTilesMediumIsland = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxTilesMediumIsland", 19 * 256));
    m_iMaxTilesLargeIsland = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxTilesLargeIsland", 37 * 256));
    m_iMaxPositiveModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxPositiveModifier", 8 * 256));
    m_iMaxNegativeModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxNegativeModifier", -8 * 256));
    m_fAcceptableIslandPercentage = std::max(m_fAcceptableIslandPercentage, GameCore::FixedPoint(0.01f));
    return true;
}

// Linux XP2 RVA 0x23603a0
bool DiplomacyAgendaArchipelagicState::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID()) && object->GetCities()->Size()) {
        const auto share = GetIslandPercentage(object);
        if (share < m_fAcceptableIslandPercentage) {
            const auto remaining = (m_fAcceptableIslandPercentage - share) / m_fAcceptableIslandPercentage;
            value = (remaining * GameCore::FixedPoint(m_iMaxPositiveModifier)).AsInt();
        } else {
            int rank = 1, count = 1;
            for (const int id : manager.GetAliveMajors()) {
                if (id == object->GetID() || !manager.IsMajor(id)) continue;
                ++count;
                rank += GetIslandPercentage(manager.GetPlayer(id)) > share;
            }
            if (share == GameCore::FixedPoint(0)) rank = count;
            if (rank <= count / 2) value = int(unsigned(count + 1 - rank) * m_iMaxNegativeModifier) / count;
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23605b0
GameCore::FixedPoint DiplomacyAgendaArchipelagicState::GetIslandPercentage(const GameEffects::PlayerReference & object) {
    const int cities = object->GetCities()->Size();
    if (!cities) return 0;
    const auto& stats = *object->GetStats();
    GameCore::FixedPoint weighted(3 * stats.GetNumCitiesOnLandmassOfSize(1, m_iMaxTilesSmallIsland));
    weighted += GameCore::FixedPoint(2 * stats.GetNumCitiesOnLandmassOfSize(m_iMaxTilesSmallIsland + 1, m_iMaxTilesMediumIsland));
    weighted += GameCore::FixedPoint(stats.GetNumCitiesOnLandmassOfSize(m_iMaxTilesMediumIsland + 1, m_iMaxTilesLargeIsland));
    return weighted / GameCore::FixedPoint(3 * cities);
}

// Linux XP2 RVA 0x23606e0
bool DiplomacyAgendaArchipelagicState::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x23606f0
bool DiplomacyAgendaArchipelagicState::SupportsRemove() const { return false; }

// XP2 pending 0x2360700
void DiplomacyAgendaArchipelagicState::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2360700: push   rbx
    0x2360701: sub    rsp,0x10
    0x2360705: mov    rax,QWORD PTR [rcx]
    0x2360708: mov    QWORD PTR [rsp],rax
    0x236070c: mov    rax,QWORD PTR [rcx+0x8]
    0x2360710: mov    QWORD PTR [rsp+0x8],rax
    0x2360715: test   rax,rax
    0x2360718: je     2360723
    0x236071a: lock add QWORD PTR [rax+0x8],0x1
    0x2360723: mov    rcx,rsp
    0x2360726: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236072b: mov    rdi,rsp
    0x236072e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2360733: add    rsp,0x10
    0x2360737: pop    rbx
    0x2360738: ret
    0x2360739: mov    rbx,rax
    0x236073c: mov    rdi,rsp
    0x236073f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2360744: mov    rdi,rbx
    0x2360747: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2360700);
}

// Linux XP2 RVA 0x2433ca0
const char * DiplomacyAgendaArchipelagicState::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ARCHIPELAGIC_STATE";
}

} // namespace GameEffects::Effects
