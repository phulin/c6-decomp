#include "c6/research_effects/research_effects.hpp"
#include "GameEffects/type_info.hpp"
#include "c6/player_effects/player_effects.hpp"
#include "c6/great_people/great_people.hpp"

namespace c6::research_effects {
namespace {
using player_effects::AsInt;

Id negate(Id amount) {
    return static_cast<Id>(0u - static_cast<std::uint32_t>(amount));
}
} // namespace

// Linux XP2 RVA 0x23adfb0
bool GrantBoostWithGreatPerson::Initialize(Id type, bool technology, bool others) {
    tech_boost = technology;
    other_players = others;
    person_class = type;
    return true;
}

// Linux XP2 RVA 0x23ae080
bool GrantBoostWithGreatPerson::Apply(great_people::GreatPeoplePoints& player) const {
    player.AddGreatPersonEarnedBoost(person_class, tech_boost, other_players);
    return true;
}

// Linux XP2 RVA 0x23ae0b0
bool GrantBoostWithGreatPerson::Remove(great_people::GreatPeoplePoints& player) const {
    player.RemoveGreatPersonEarnedBoost(person_class, tech_boost, other_players);
    return true;
}

// Linux XP2 RVA 0x2431780
bool AdjustCivicBoost::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x2432a20
bool AdjustTechnologyBoost::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23499f0
bool AdjustCivicBoost::Initialize(const Object& context, const Arguments& args) {
    owner = context;
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x2349ac0
void AdjustCivicBoost::AttachModifier(Id) const {}

// Linux XP2 RVA 0x2349ad0
void AdjustCivicBoost::DetachModifier(Id) const {}

// Linux XP2 RVA 0x2349ae0
void AdjustCivicBoost::BeforeUpdate(Id) const {}

// Linux XP2 RVA 0x2349af0
void AdjustCivicBoost::AfterUpdate(Id) const {}

// Linux XP2 RVA 0x2349b00
bool AdjustCivicBoost::Apply(const Resolve& resolve) const {
    if (auto* player = resolve(owner)) player->culture.ChangeModifiedBoost(amount);
    return true;
}

// Linux XP2 RVA 0x2349b40
bool AdjustCivicBoost::Remove(const Resolve& resolve) const {
    if (auto* player = resolve(owner)) player->culture.ChangeModifiedBoost(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2354600
bool AdjustTechnologyBoost::Initialize(const Object& context, const Arguments& args) {
    owner = context;
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23546e0
void AdjustTechnologyBoost::AttachModifier(Id) const {}

// Linux XP2 RVA 0x23546f0
void AdjustTechnologyBoost::DetachModifier(Id) const {}

// Linux XP2 RVA 0x2354700
void AdjustTechnologyBoost::BeforeUpdate(Id) const {}

// Linux XP2 RVA 0x2354710
void AdjustTechnologyBoost::AfterUpdate(Id) const {}

// Linux XP2 RVA 0x2354720
bool AdjustTechnologyBoost::Apply(const Resolve& resolve) const {
    if (auto* player = resolve(owner)) player->techs.ChangeModifiedBoost(amount);
    return true;
}

// Linux XP2 RVA 0x2354760
bool AdjustTechnologyBoost::Remove(const Resolve& resolve) const {
    if (auto* player = resolve(owner)) player->techs.ChangeModifiedBoost(negate(amount));
    return true;
}

// Linux XP2 RVA 0x234c700
bool AdjustFreeCivicBoostWonderEra::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x234c780
bool AdjustFreeCivicBoostWonderEra::Apply(Player& player) const {
    player.culture.ChangeFreeCivicBoostWonderEra(amount);
    return true;
}

// Linux XP2 RVA 0x234c7a0
bool AdjustFreeCivicBoostWonderEra::Remove(Player& player) const {
    player.culture.ChangeFreeCivicBoostWonderEra(negate(amount));
    return true;
}

// Linux XP2 RVA 0x234c7c0
bool AdjustFreeCivicBoostWonderEra::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234c8e0
bool AdjustFreeTechBoostWonderEra::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x234c960
bool AdjustFreeTechBoostWonderEra::Apply(Player& player) const {
    player.techs.ChangeFreeTechBoostWonderEra(amount);
    return true;
}

// Linux XP2 RVA 0x234c980
bool AdjustFreeTechBoostWonderEra::Remove(Player& player) const {
    player.techs.ChangeFreeTechBoostWonderEra(negate(amount));
    return true;
}

// Linux XP2 RVA 0x234c9a0
bool AdjustFreeTechBoostWonderEra::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x236bcf0
bool GrantPlayerRandomCivic::Initialize(const Arguments& args) {
    count = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x236bd70
bool GrantPlayerRandomCivic::Apply(Player* player) const {
    if (!player) return false;
    player->culture.GrantRandomCivics(player->civics, count, player->gameplay, player->turn);
    return true;
}

// Linux XP2 RVA 0x236bdb0
bool GrantPlayerRandomCivic::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236bde0
bool GrantPlayerRandomTechnology::Initialize(const Arguments& args) {
    count = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x236be60
bool GrantPlayerRandomTechnology::Apply(Player* player) const {
    if (!player) return false;
    player->techs.GrantRandomTechs(player->technologies, count, player->gameplay, player->effects);
    return true;
}

// Linux XP2 RVA 0x236bea0
bool GrantPlayerRandomTechnology::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236bfb0
bool GrantPlayerSpecificTechBoostGreatPerson::Initialize(const Object& context, const Arguments& args) {
    tech = args.tech_type;
    grant_tech_if_boosted = args.grant_tech_if_boosted;
    owner = context;
    return true;
}

// Linux XP2 RVA 0x236c0a0
void GrantPlayerSpecificTechBoostGreatPerson::AttachModifier(Id) const {}

// Linux XP2 RVA 0x236c0b0
void GrantPlayerSpecificTechBoostGreatPerson::DetachModifier(Id) const {}

// Linux XP2 RVA 0x236c0c0
void GrantPlayerSpecificTechBoostGreatPerson::BeforeUpdate(Id) const {}

// Linux XP2 RVA 0x236c0d0
void GrantPlayerSpecificTechBoostGreatPerson::AfterUpdate(Id) const {}

// Linux XP2 RVA 0x236c0e0
bool GrantPlayerSpecificTechBoostGreatPerson::Apply(const Resolve& resolve) const {
    auto* player = resolve(owner);
    if (!player) return false;
    auto& techs = player->techs;
    const auto& game = player->technologies;
    if (grant_tech_if_boosted && techs.HasBoostBeenTriggered(game, tech)) {
        if (!techs.HasTech(game, tech)) {
            const auto cost = static_cast<std::uint32_t>(techs.GetResearchCost(game, tech));
            techs.SetResearchProgress(game, tech, static_cast<Id>(cost << 8), player->effects);
        }
    } else {
        techs.TriggerBoost(game, tech, 3, player->effects);
    }
    return false;
}

// Linux XP2 RVA 0x236c1a0
bool GrantPlayerSpecificTechBoostGreatPerson::Remove(const Resolve&) const { return false; }

// Linux XP2 RVA 0x236c1b0
bool GrantPlayerSpecificTechBoostGreatPerson::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236c210
bool GrantPlayerSpecificTechnology::Initialize(const Arguments& args) {
    tech = args.tech_type;
    return true;
}

// Linux XP2 RVA 0x236c280
bool GrantPlayerSpecificTechnology::Apply(Player& player) const {
    if (!player.techs.HasTech(player.technologies, tech)) {
        player.techs.SetTech(player.technologies, tech, true, player.effects);
    }
    return false;
}

// Linux XP2 RVA 0x236c2d0
bool GrantPlayerSpecificTechnology::Remove(Player&) const { return false; }

// Linux XP2 RVA 0x236c2e0
bool GrantPlayerSpecificTechnology::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2369ae0
bool GrantAllTechnologyBoostByEra::Initialize(const Arguments& args) {
    first = args.start_era_type;
    last = args.end_era_type;
    return true;
}

// Linux XP2 RVA 0x2369b90
bool GrantAllTechnologyBoostByEra::Apply(Player& player) const {
    player.techs.GrantAllBoostsByEra(player.technologies, first, last, player.effects);
    return false;
}

// Linux XP2 RVA 0x2369bb0
bool GrantAllTechnologyBoostByEra::Remove(Player&) const { return false; }

// Linux XP2 RVA 0x2369bc0
bool GrantAllTechnologyBoostByEra::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236c9d0
bool GrantRandomCivicBoostByEra::Initialize(const Arguments& args) {
    count = AsInt(args.amount_q8);
    first = args.start_era_type;
    last = args.end_era_type;
    return true;
}

// Linux XP2 RVA 0x236cac0
bool GrantRandomCivicBoostByEra::Apply(Player& player) const {
    player.culture.GrantRandomBoostsByEra(player.civics, count, first, last, player.gameplay);
    return false;
}

// Linux XP2 RVA 0x236caf0
bool GrantRandomCivicBoostByEra::Remove(Player&) const { return false; }

// Linux XP2 RVA 0x236cb00
bool GrantRandomCivicBoostByEra::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236ccd0
bool GrantRandomTechnologyBoostByEra::Initialize(const Arguments& args) {
    count = AsInt(args.amount_q8);
    first = args.start_era_type;
    last = args.end_era_type;
    return true;
}

// Linux XP2 RVA 0x236cdc0
bool GrantRandomTechnologyBoostByEra::Apply(Player& player) const {
    player.techs.GrantRandomBoostsByEra(player.technologies, count, first, last,
        player.gameplay, player.effects);
    return false;
}

// Linux XP2 RVA 0x236cdf0
bool GrantRandomTechnologyBoostByEra::Remove(Player&) const { return false; }

// Linux XP2 RVA 0x236ce00
bool GrantRandomTechnologyBoostByEra::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236cb30
bool GrantRandomCivicBoostsOnNewEra::Initialize(const Arguments& args) {
    count = AsInt(args.amount_q8);
    immediate = args.apply_immediately;
    return true;
}

// Linux XP2 RVA 0x236cbe0
bool GrantRandomCivicBoostsOnNewEra::Apply(Player& player) const {
    player.culture.SetNumFreeCivicBoostOnNewEra(player.civics, count, immediate,
        player.era, player.gameplay);
    return true;
}

// Linux XP2 RVA 0x236cc00
bool GrantRandomCivicBoostsOnNewEra::Remove(Player& player) const {
    player.culture.SetNumFreeCivicBoostOnNewEra(player.civics, negate(count), false,
        player.era, player.gameplay);
    return true;
}

// Linux XP2 RVA 0x236ce30
bool GrantRandomTechnologyBoostsOnNewEra::Initialize(const Arguments& args) {
    count = AsInt(args.amount_q8);
    immediate = args.apply_immediately;
    return true;
}

// Linux XP2 RVA 0x236cee0
bool GrantRandomTechnologyBoostsOnNewEra::Apply(Player& player) const {
    player.techs.SetNumFreeTechBoostOnNewEra(player.technologies, count, immediate,
        player.era, player.gameplay, player.effects);
    return true;
}

// Linux XP2 RVA 0x236cf00
bool GrantRandomTechnologyBoostsOnNewEra::Remove(Player& player) const {
    player.techs.SetNumFreeTechBoostOnNewEra(player.technologies, negate(count), false,
        player.era, player.gameplay, player.effects);
    return true;
}

} // namespace c6::research_effects

namespace c6::research_effects {

// Linux XP2 RVA 0x23499d0
const char* AdjustCivicBoost::GetTypeName() { return "EFFECT_ADJUST_CIVIC_BOOST"; }

// Linux XP2 RVA 0x23499e0
void AdjustCivicBoost::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2349b80
void AdjustCivicBoost::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2349b80: ret
    */
    ::xp2::unimplemented(0x2349b80);
}

// XP2 pending 0x2349b90
bool AdjustCivicBoost::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x2349b90: xor    eax,eax
    0x2349b92: ret
    */
    ::xp2::unimplemented(0x2349b90);
}

// XP2 pending 0x2349ba0
bool AdjustCivicBoost::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const {
    /* XP2 assembly
    0x2349ba0: xor    eax,eax
    0x2349ba2: ret
    */
    ::xp2::unimplemented(0x2349ba0);
}

// XP2 pending 0x2431790
// XP2 pending 0x24317b0
void AdjustCivicBoost::Destruct() {
    /* XP2 assembly
    0x2431790: mov    rax,QWORD PTR [rip+0x16d6001]        # 3b07798 <vtable for GameEffects::Effects::AdjustCivicBoost+0xcb480>
    0x2431797: add    rax,0x10
    0x243179b: mov    QWORD PTR [rdi],rax
    0x243179e: add    rdi,0x8
    0x24317a2: jmp    1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    */
    /* XP2 assembly
    0x24317b0: push   rbx
    0x24317b1: mov    rbx,rdi
    0x24317b4: call   1fb64e0 <GameEffects::Effects::AdjustCivicBoost::~AdjustCivicBoost()@plt>
    0x24317b9: mov    rdi,rbx
    0x24317bc: pop    rbx
    0x24317bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431790);
}

// XP2 pending 0x247f840
void AdjustCivicBoost::Construct() {
    /* XP2 assembly
    0x247f840: push   rbx
    0x247f841: mov    rbx,rdi
    0x247f844: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x247f849: mov    rax,QWORD PTR [rip+0x1687f48]        # 3b07798 <vtable for GameEffects::Effects::AdjustCivicBoost+0xcb480>
    0x247f850: add    rax,0x10
    0x247f854: mov    QWORD PTR [rbx],rax
    0x247f857: xorps  xmm0,xmm0
    0x247f85a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x247f85e: pop    rbx
    0x247f85f: ret
    */
    ::xp2::unimplemented(0x247f840);
}

} // namespace c6::research_effects

namespace c6::research_effects {

// Linux XP2 RVA 0x234c6e0
const char* AdjustFreeCivicBoostWonderEra::GetTypeName() { return "EFFECT_ADJUST_FREE_CIVIC_BOOST_WONDER_ERA"; }

// Linux XP2 RVA 0x234c6f0
void AdjustFreeCivicBoostWonderEra::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2431ce0
void AdjustFreeCivicBoostWonderEra::Destruct() {
    /* XP2 assembly
    0x2431ce0: push   rbx
    0x2431ce1: mov    rbx,rdi
    0x2431ce4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ce9: mov    rdi,rbx
    0x2431cec: pop    rbx
    0x2431ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431ce0);
}

// XP2 pending 0x248b520
void AdjustFreeCivicBoostWonderEra::Construct() {
    /* XP2 assembly
    0x248b520: push   rbx
    0x248b521: mov    rbx,rdi
    0x248b524: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248b529: mov    rax,QWORD PTR [rip+0x1684bb8]        # 3b100e8 <vtable for GameEffects::Effects::AdjustFreeCivicBoostWonderEra+0xd2800>
    0x248b530: add    rax,0x10
    0x248b534: mov    QWORD PTR [rbx],rax
    0x248b537: pop    rbx
    0x248b538: ret
    */
    ::xp2::unimplemented(0x248b520);
}

} // namespace c6::research_effects

namespace c6::research_effects {

// Linux XP2 RVA 0x234c8c0
const char* AdjustFreeTechBoostWonderEra::GetTypeName() { return "EFFECT_ADJUST_FREE_TECH_BOOST_WONDER_ERA"; }

// Linux XP2 RVA 0x234c8d0
void AdjustFreeTechBoostWonderEra::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2431d20
void AdjustFreeTechBoostWonderEra::Destruct() {
    /* XP2 assembly
    0x2431d20: push   rbx
    0x2431d21: mov    rbx,rdi
    0x2431d24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431d29: mov    rdi,rbx
    0x2431d2c: pop    rbx
    0x2431d2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431d20);
}

// XP2 pending 0x248bfe0
void AdjustFreeTechBoostWonderEra::Construct() {
    /* XP2 assembly
    0x248bfe0: push   rbx
    0x248bfe1: mov    rbx,rdi
    0x248bfe4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248bfe9: mov    rax,QWORD PTR [rip+0x1688780]        # 3b14770 <vtable for GameEffects::Effects::AdjustFreeTechBoostWonderEra+0xd6d48>
    0x248bff0: add    rax,0x10
    0x248bff4: mov    QWORD PTR [rbx],rax
    0x248bff7: pop    rbx
    0x248bff8: ret
    */
    ::xp2::unimplemented(0x248bfe0);
}

} // namespace c6::research_effects

namespace c6::research_effects {

// Linux XP2 RVA 0x23545e0
const char* AdjustTechnologyBoost::GetTypeName() { return "EFFECT_ADJUST_TECHNOLOGY_BOOST"; }

// Linux XP2 RVA 0x23545f0
void AdjustTechnologyBoost::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23547a0
void AdjustTechnologyBoost::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23547a0: ret
    */
    ::xp2::unimplemented(0x23547a0);
}

// XP2 pending 0x23547b0
bool AdjustTechnologyBoost::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x23547b0: xor    eax,eax
    0x23547b2: ret
    */
    ::xp2::unimplemented(0x23547b0);
}

// XP2 pending 0x23547c0
bool AdjustTechnologyBoost::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const {
    /* XP2 assembly
    0x23547c0: xor    eax,eax
    0x23547c2: ret
    */
    ::xp2::unimplemented(0x23547c0);
}

// XP2 pending 0x2432a30
// XP2 pending 0x2432a50
void AdjustTechnologyBoost::Destruct() {
    /* XP2 assembly
    0x2432a30: mov    rax,QWORD PTR [rip+0x16e04b9]        # 3b12ef0 <vtable for GameEffects::Effects::AdjustTechnologyBoost+0xd18e8>
    0x2432a37: add    rax,0x10
    0x2432a3b: mov    QWORD PTR [rdi],rax
    0x2432a3e: add    rdi,0x8
    0x2432a42: jmp    1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    */
    /* XP2 assembly
    0x2432a50: push   rbx
    0x2432a51: mov    rbx,rdi
    0x2432a54: call   1e48420 <GameEffects::Effects::AdjustTechnologyBoost::~AdjustTechnologyBoost()@plt>
    0x2432a59: mov    rdi,rbx
    0x2432a5c: pop    rbx
    0x2432a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432a30);
}

// XP2 pending 0x24acf60
void AdjustTechnologyBoost::Construct() {
    /* XP2 assembly
    0x24acf60: push   rbx
    0x24acf61: mov    rbx,rdi
    0x24acf64: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x24acf69: mov    rax,QWORD PTR [rip+0x1665f80]        # 3b12ef0 <vtable for GameEffects::Effects::AdjustTechnologyBoost+0xd18e8>
    0x24acf70: add    rax,0x10
    0x24acf74: mov    QWORD PTR [rbx],rax
    0x24acf77: xorps  xmm0,xmm0
    0x24acf7a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24acf7e: pop    rbx
    0x24acf7f: ret
    */
    ::xp2::unimplemented(0x24acf60);
}

} // namespace c6::research_effects

namespace c6::research_effects {

// Linux XP2 RVA 0x2369ac0
const char* GrantAllTechnologyBoostByEra::GetTypeName() { return "EFFECT_GRANT_ALL_TECHNOLOGY_BOOST_BY_ERA"; }

// Linux XP2 RVA 0x2369ad0
void GrantAllTechnologyBoostByEra::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2434370
void GrantAllTechnologyBoostByEra::Destruct() {
    /* XP2 assembly
    0x2434370: push   rbx
    0x2434371: mov    rbx,rdi
    0x2434374: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434379: mov    rdi,rbx
    0x243437c: pop    rbx
    0x243437d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2434370);
}

// XP2 pending 0x24e2460
void GrantAllTechnologyBoostByEra::Construct() {
    /* XP2 assembly
    0x24e2460: push   rbx
    0x24e2461: mov    rbx,rdi
    0x24e2464: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e2469: mov    rax,QWORD PTR [rip+0x16397b0]        # 3b1bc20 <vtable for GameEffects::Effects::GrantAllTechnologyBoostByEra+0xd3fe8>
    0x24e2470: add    rax,0x10
    0x24e2474: mov    QWORD PTR [rbx],rax
    0x24e2477: pop    rbx
    0x24e2478: ret
    */
    ::xp2::unimplemented(0x24e2460);
}

} // namespace c6::research_effects

namespace c6::research_effects {

// Linux XP2 RVA 0x23adf90
const char* GrantBoostWithGreatPerson::GetTypeName() { return "EFFECT_GRANT_BOOST_WITH_GREAT_PERSON"; }

// Linux XP2 RVA 0x23adfa0
void GrantBoostWithGreatPerson::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2436d10
void GrantBoostWithGreatPerson::Destruct() {
    /* XP2 assembly
    0x2436d10: push   rbx
    0x2436d11: mov    rbx,rdi
    0x2436d14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436d19: mov    rdi,rbx
    0x2436d1c: pop    rbx
    0x2436d1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436d10);
}

// XP2 pending 0x25a09b0
void GrantBoostWithGreatPerson::Construct() {
    /* XP2 assembly
    0x25a09b0: push   rbx
    0x25a09b1: mov    rbx,rdi
    0x25a09b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25a09b9: mov    rax,QWORD PTR [rip+0x1568818]        # 3b091d8 <vtable for GameEffects::Effects::GrantBoostWithGreatPerson+0xb3f18>
    0x25a09c0: add    rax,0x10
    0x25a09c4: mov    QWORD PTR [rbx],rax
    0x25a09c7: pop    rbx
    0x25a09c8: ret
    */
    ::xp2::unimplemented(0x25a09b0);
}

} // namespace c6::research_effects

namespace c6::research_effects {

// Linux XP2 RVA 0x236bcd0
const char* GrantPlayerRandomCivic::GetTypeName() { return "EFFECT_GRANT_PLAYER_RANDOM_CIVIC"; }

// Linux XP2 RVA 0x236bce0
void GrantPlayerRandomCivic::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24346b0
void GrantPlayerRandomCivic::Destruct() {
    /* XP2 assembly
    0x24346b0: push   rbx
    0x24346b1: mov    rbx,rdi
    0x24346b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24346b9: mov    rdi,rbx
    0x24346bc: pop    rbx
    0x24346bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24346b0);
}

// XP2 pending 0x24ea1d0
void GrantPlayerRandomCivic::Construct() {
    /* XP2 assembly
    0x24ea1d0: push   rbx
    0x24ea1d1: mov    rbx,rdi
    0x24ea1d4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24ea1d9: mov    rax,QWORD PTR [rip+0x162d358]        # 3b17538 <vtable for GameEffects::Effects::GrantPlayerRandomCivic+0xceab0>
    0x24ea1e0: add    rax,0x10
    0x24ea1e4: mov    QWORD PTR [rbx],rax
    0x24ea1e7: pop    rbx
    0x24ea1e8: ret
    */
    ::xp2::unimplemented(0x24ea1d0);
}

} // namespace c6::research_effects

namespace c6::research_effects {

// Linux XP2 RVA 0x236bdc0
const char* GrantPlayerRandomTechnology::GetTypeName() { return "EFFECT_GRANT_PLAYER_RANDOM_TECHNOLOGY"; }

// Linux XP2 RVA 0x236bdd0
void GrantPlayerRandomTechnology::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24346d0
void GrantPlayerRandomTechnology::Destruct() {
    /* XP2 assembly
    0x24346d0: push   rbx
    0x24346d1: mov    rbx,rdi
    0x24346d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24346d9: mov    rdi,rbx
    0x24346dc: pop    rbx
    0x24346dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24346d0);
}

// XP2 pending 0x24ea730
void GrantPlayerRandomTechnology::Construct() {
    /* XP2 assembly
    0x24ea730: push   rbx
    0x24ea731: mov    rbx,rdi
    0x24ea734: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24ea739: mov    rax,QWORD PTR [rip+0x162fe60]        # 3b1a5a0 <vtable for GameEffects::Effects::GrantPlayerRandomTechnology+0xd1a88>
    0x24ea740: add    rax,0x10
    0x24ea744: mov    QWORD PTR [rbx],rax
    0x24ea747: pop    rbx
    0x24ea748: ret
    */
    ::xp2::unimplemented(0x24ea730);
}

} // namespace c6::research_effects

namespace c6::research_effects {

// Linux XP2 RVA 0x236bf90
const char* GrantPlayerSpecificTechBoostGreatPerson::GetTypeName() { return "EFFECT_GRANT_PLAYER_SPECIFIC_TECH_BOOST_GREAT_PERSON"; }

// Linux XP2 RVA 0x236bfa0
void GrantPlayerSpecificTechBoostGreatPerson::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x236c1c0
void GrantPlayerSpecificTechBoostGreatPerson::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x236c1c0: ret
    */
    ::xp2::unimplemented(0x236c1c0);
}

// XP2 pending 0x236c1d0
bool GrantPlayerSpecificTechBoostGreatPerson::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x236c1d0: xor    eax,eax
    0x236c1d2: ret
    */
    ::xp2::unimplemented(0x236c1d0);
}

// XP2 pending 0x236c1e0
bool GrantPlayerSpecificTechBoostGreatPerson::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const {
    /* XP2 assembly
    0x236c1e0: xor    eax,eax
    0x236c1e2: ret
    */
    ::xp2::unimplemented(0x236c1e0);
}

// XP2 pending 0x24eb1f0
void GrantPlayerSpecificTechBoostGreatPerson::Construct() {
    /* XP2 assembly
    0x24eb1f0: push   rbx
    0x24eb1f1: mov    rbx,rdi
    0x24eb1f4: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x24eb1f9: mov    rax,QWORD PTR [rip+0x1626208]        # 3b11408 <vtable for GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson+0xc87c0>
    0x24eb200: add    rax,0x10
    0x24eb204: mov    QWORD PTR [rbx],rax
    0x24eb207: xorps  xmm0,xmm0
    0x24eb20a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24eb20e: pop    rbx
    0x24eb20f: ret
    */
    ::xp2::unimplemented(0x24eb1f0);
}

// XP2 pending 0x24eb240
void GrantPlayerSpecificTechBoostGreatPerson::Destruct() {
    /* XP2 assembly
    0x24eb240: mov    rax,QWORD PTR [rip+0x16261c1]        # 3b11408 <vtable for GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson+0xc87c0>
    0x24eb247: add    rax,0x10
    0x24eb24b: mov    QWORD PTR [rdi],rax
    0x24eb24e: add    rdi,0x8
    0x24eb252: jmp    1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    */
    ::xp2::unimplemented(0x24eb240);
}

} // namespace c6::research_effects

namespace c6::research_effects {

// Linux XP2 RVA 0x236c1f0
const char* GrantPlayerSpecificTechnology::GetTypeName() { return "EFFECT_GRANT_PLAYER_SPECIFIC_TECHNOLOGY"; }

// Linux XP2 RVA 0x236c200
void GrantPlayerSpecificTechnology::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2434710
void GrantPlayerSpecificTechnology::Destruct() {
    /* XP2 assembly
    0x2434710: push   rbx
    0x2434711: mov    rbx,rdi
    0x2434714: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434719: mov    rdi,rbx
    0x243471c: pop    rbx
    0x243471d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2434710);
}

// XP2 pending 0x24eb770
void GrantPlayerSpecificTechnology::Construct() {
    /* XP2 assembly
    0x24eb770: push   rbx
    0x24eb771: mov    rbx,rdi
    0x24eb774: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24eb779: mov    rax,QWORD PTR [rip+0x1633828]        # 3b1efa8 <vtable for GameEffects::Effects::GrantPlayerSpecificTechnology+0xd62e0>
    0x24eb780: add    rax,0x10
    0x24eb784: mov    QWORD PTR [rbx],rax
    0x24eb787: pop    rbx
    0x24eb788: ret
    */
    ::xp2::unimplemented(0x24eb770);
}

} // namespace c6::research_effects

namespace c6::research_effects {

// Linux XP2 RVA 0x236c920
const char* GrantRandomCivicBoostByEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_CIVIC_BOOST_BY_ERA"; }

// Linux XP2 RVA 0x236c930
void GrantRandomCivicBoostByEra::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("StartEraType")
        .ArgumentType("database")
        .DatabaseKind("KIND_ERA")
        .IsRequired();
    info.Argument("EndEraType")
        .ArgumentType("database")
        .DatabaseKind("KIND_ERA")
        .IsRequired();
}

// XP2 pending 0x24347e0
void GrantRandomCivicBoostByEra::Destruct() {
    /* XP2 assembly
    0x24347e0: push   rbx
    0x24347e1: mov    rbx,rdi
    0x24347e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24347e9: mov    rdi,rbx
    0x24347ec: pop    rbx
    0x24347ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24347e0);
}

// XP2 pending 0x24ed460
void GrantRandomCivicBoostByEra::Construct() {
    /* XP2 assembly
    0x24ed460: push   rbx
    0x24ed461: mov    rbx,rdi
    0x24ed464: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ed469: mov    rax,QWORD PTR [rip+0x1633948]        # 3b20db8 <vtable for GameEffects::Effects::GrantRandomCivicBoostByEra+0xd7dd0>
    0x24ed470: add    rax,0x10
    0x24ed474: mov    QWORD PTR [rbx],rax
    0x24ed477: pop    rbx
    0x24ed478: ret
    */
    ::xp2::unimplemented(0x24ed460);
}

} // namespace c6::research_effects

namespace c6::research_effects {

// Linux XP2 RVA 0x236cb10
const char* GrantRandomCivicBoostsOnNewEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_CIVIC_BOOST_ON_NEW_ERA"; }

// Linux XP2 RVA 0x236cb20
void GrantRandomCivicBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2434800
void GrantRandomCivicBoostsOnNewEra::Destruct() {
    /* XP2 assembly
    0x2434800: push   rbx
    0x2434801: mov    rbx,rdi
    0x2434804: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434809: mov    rdi,rbx
    0x243480c: pop    rbx
    0x243480d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2434800);
}

// XP2 pending 0x24ed9c0
void GrantRandomCivicBoostsOnNewEra::Construct() {
    /* XP2 assembly
    0x24ed9c0: push   rbx
    0x24ed9c1: mov    rbx,rdi
    0x24ed9c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ed9c9: mov    rax,QWORD PTR [rip+0x1620250]        # 3b0dc20 <vtable for GameEffects::Effects::GrantRandomCivicBoostsOnNewEra+0xc4b98>
    0x24ed9d0: add    rax,0x10
    0x24ed9d4: mov    QWORD PTR [rbx],rax
    0x24ed9d7: pop    rbx
    0x24ed9d8: ret
    */
    ::xp2::unimplemented(0x24ed9c0);
}

} // namespace c6::research_effects

namespace c6::research_effects {

// Linux XP2 RVA 0x236cc20
const char* GrantRandomTechnologyBoostByEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_TECHNOLOGY_BOOST_BY_ERA"; }

// Linux XP2 RVA 0x236cc30
void GrantRandomTechnologyBoostByEra::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("StartEraType")
        .ArgumentType("database")
        .DatabaseKind("KIND_ERA")
        .IsRequired();
    info.Argument("EndEraType")
        .ArgumentType("database")
        .DatabaseKind("KIND_ERA")
        .IsRequired();
}

// XP2 pending 0x2434820
void GrantRandomTechnologyBoostByEra::Destruct() {
    /* XP2 assembly
    0x2434820: push   rbx
    0x2434821: mov    rbx,rdi
    0x2434824: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434829: mov    rdi,rbx
    0x243482c: pop    rbx
    0x243482d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2434820);
}

// XP2 pending 0x24edf20
void GrantRandomTechnologyBoostByEra::Construct() {
    /* XP2 assembly
    0x24edf20: push   rbx
    0x24edf21: mov    rbx,rdi
    0x24edf24: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24edf29: mov    rax,QWORD PTR [rip+0x162a230]        # 3b18160 <vtable for GameEffects::Effects::GrantRandomTechnologyBoostByEra+0xcf038>
    0x24edf30: add    rax,0x10
    0x24edf34: mov    QWORD PTR [rbx],rax
    0x24edf37: pop    rbx
    0x24edf38: ret
    */
    ::xp2::unimplemented(0x24edf20);
}

} // namespace c6::research_effects

namespace c6::research_effects {

// Linux XP2 RVA 0x236ce10
const char* GrantRandomTechnologyBoostsOnNewEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_TECHNOLOGY_BOOST_ON_NEW_ERA"; }

// Linux XP2 RVA 0x236ce20
void GrantRandomTechnologyBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2434840
void GrantRandomTechnologyBoostsOnNewEra::Destruct() {
    /* XP2 assembly
    0x2434840: push   rbx
    0x2434841: mov    rbx,rdi
    0x2434844: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434849: mov    rdi,rbx
    0x243484c: pop    rbx
    0x243484d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2434840);
}

// XP2 pending 0x24ee480
void GrantRandomTechnologyBoostsOnNewEra::Construct() {
    /* XP2 assembly
    0x24ee480: push   rbx
    0x24ee481: mov    rbx,rdi
    0x24ee484: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ee489: mov    rax,QWORD PTR [rip+0x162d4a0]        # 3b1b930 <vtable for GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra+0xd2768>
    0x24ee490: add    rax,0x10
    0x24ee494: mov    QWORD PTR [rbx],rax
    0x24ee497: pop    rbx
    0x24ee498: ret
    */
    ::xp2::unimplemented(0x24ee480);
}

} // namespace c6::research_effects
