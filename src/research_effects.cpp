#include "c6/research_effects.hpp"
#include "c6/player_effects.hpp"
#include "c6/great_people.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCivicBoost
// XP2 pending 0x247f840
c6::research_effects::AdjustCivicBoost::AdjustCivicBoost() {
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
    throw "TODO: reconstruct 0x247f840";
}
// XP2 pending 0x2431790
c6::research_effects::AdjustCivicBoost::~AdjustCivicBoost() {
    /* XP2 assembly
    0x2431790: mov    rax,QWORD PTR [rip+0x16d6001]        # 3b07798 <vtable for GameEffects::Effects::AdjustCivicBoost+0xcb480>
    0x2431797: add    rax,0x10
    0x243179b: mov    QWORD PTR [rdi],rax
    0x243179e: add    rdi,0x8
    0x24317a2: jmp    1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    */
    throw "TODO: reconstruct 0x2431790";
}
// XP2 pending 0x24317b0
c6::research_effects::AdjustCivicBoost::~AdjustCivicBoost() {
    /* XP2 assembly
    0x24317b0: push   rbx
    0x24317b1: mov    rbx,rdi
    0x24317b4: call   1fb64e0 <GameEffects::Effects::AdjustCivicBoost::~AdjustCivicBoost()@plt>
    0x24317b9: mov    rdi,rbx
    0x24317bc: pop    rbx
    0x24317bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24317b0";
}
// XP2 pending 0x23499d0
const char * c6::research_effects::AdjustCivicBoost::GetTypeName() {
    /* XP2 assembly
    0x23499d0: lea    rax,[rip+0xac8928]        # 2e122ff <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x84f>
    0x23499d7: ret
    */
    throw "TODO: reconstruct 0x23499d0";
}
// XP2 pending 0x23499e0
void c6::research_effects::AdjustCivicBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23499e0: ret
    */
    throw "TODO: reconstruct 0x23499e0";
}
// XP2 pending 0x2349b80
void c6::research_effects::AdjustCivicBoost::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2349b80: ret
    */
    throw "TODO: reconstruct 0x2349b80";
}
// XP2 pending 0x2349b90
bool c6::research_effects::AdjustCivicBoost::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x2349b90: xor    eax,eax
    0x2349b92: ret
    */
    throw "TODO: reconstruct 0x2349b90";
}
// XP2 pending 0x2349ba0
bool c6::research_effects::AdjustCivicBoost::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    /* XP2 assembly
    0x2349ba0: xor    eax,eax
    0x2349ba2: ret
    */
    throw "TODO: reconstruct 0x2349ba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFreeCivicBoostWonderEra
// XP2 pending 0x2431ce0
c6::research_effects::AdjustFreeCivicBoostWonderEra::~AdjustFreeCivicBoostWonderEra() {
    /* XP2 assembly
    0x2431ce0: push   rbx
    0x2431ce1: mov    rbx,rdi
    0x2431ce4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ce9: mov    rdi,rbx
    0x2431cec: pop    rbx
    0x2431ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431ce0";
}
// XP2 pending 0x248b520
c6::research_effects::AdjustFreeCivicBoostWonderEra::AdjustFreeCivicBoostWonderEra() {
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
    throw "TODO: reconstruct 0x248b520";
}
// XP2 pending 0x234c6e0
const char * c6::research_effects::AdjustFreeCivicBoostWonderEra::GetTypeName() {
    /* XP2 assembly
    0x234c6e0: lea    rax,[rip+0xb4b54f]        # 2e97c36 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2506>
    0x234c6e7: ret
    */
    throw "TODO: reconstruct 0x234c6e0";
}
// XP2 pending 0x234c6f0
void c6::research_effects::AdjustFreeCivicBoostWonderEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c6f0: ret
    */
    throw "TODO: reconstruct 0x234c6f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFreeTechBoostWonderEra
// XP2 pending 0x2431d20
c6::research_effects::AdjustFreeTechBoostWonderEra::~AdjustFreeTechBoostWonderEra() {
    /* XP2 assembly
    0x2431d20: push   rbx
    0x2431d21: mov    rbx,rdi
    0x2431d24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431d29: mov    rdi,rbx
    0x2431d2c: pop    rbx
    0x2431d2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431d20";
}
// XP2 pending 0x248bfe0
c6::research_effects::AdjustFreeTechBoostWonderEra::AdjustFreeTechBoostWonderEra() {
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
    throw "TODO: reconstruct 0x248bfe0";
}
// XP2 pending 0x234c8c0
const char * c6::research_effects::AdjustFreeTechBoostWonderEra::GetTypeName() {
    /* XP2 assembly
    0x234c8c0: lea    rax,[rip+0xb4b3d3]        # 2e97c9a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x256a>
    0x234c8c7: ret
    */
    throw "TODO: reconstruct 0x234c8c0";
}
// XP2 pending 0x234c8d0
void c6::research_effects::AdjustFreeTechBoostWonderEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c8d0: ret
    */
    throw "TODO: reconstruct 0x234c8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTechnologyBoost
// XP2 pending 0x24acf60
c6::research_effects::AdjustTechnologyBoost::AdjustTechnologyBoost() {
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
    throw "TODO: reconstruct 0x24acf60";
}
// XP2 pending 0x2432a30
c6::research_effects::AdjustTechnologyBoost::~AdjustTechnologyBoost() {
    /* XP2 assembly
    0x2432a30: mov    rax,QWORD PTR [rip+0x16e04b9]        # 3b12ef0 <vtable for GameEffects::Effects::AdjustTechnologyBoost+0xd18e8>
    0x2432a37: add    rax,0x10
    0x2432a3b: mov    QWORD PTR [rdi],rax
    0x2432a3e: add    rdi,0x8
    0x2432a42: jmp    1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    */
    throw "TODO: reconstruct 0x2432a30";
}
// XP2 pending 0x2432a50
c6::research_effects::AdjustTechnologyBoost::~AdjustTechnologyBoost() {
    /* XP2 assembly
    0x2432a50: push   rbx
    0x2432a51: mov    rbx,rdi
    0x2432a54: call   1e48420 <GameEffects::Effects::AdjustTechnologyBoost::~AdjustTechnologyBoost()@plt>
    0x2432a59: mov    rdi,rbx
    0x2432a5c: pop    rbx
    0x2432a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432a50";
}
// XP2 pending 0x23545e0
const char * c6::research_effects::AdjustTechnologyBoost::GetTypeName() {
    /* XP2 assembly
    0x23545e0: lea    rax,[rip+0xabdd32]        # 2e12319 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x869>
    0x23545e7: ret
    */
    throw "TODO: reconstruct 0x23545e0";
}
// XP2 pending 0x23545f0
void c6::research_effects::AdjustTechnologyBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23545f0: ret
    */
    throw "TODO: reconstruct 0x23545f0";
}
// XP2 pending 0x23547a0
void c6::research_effects::AdjustTechnologyBoost::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23547a0: ret
    */
    throw "TODO: reconstruct 0x23547a0";
}
// XP2 pending 0x23547b0
bool c6::research_effects::AdjustTechnologyBoost::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x23547b0: xor    eax,eax
    0x23547b2: ret
    */
    throw "TODO: reconstruct 0x23547b0";
}
// XP2 pending 0x23547c0
bool c6::research_effects::AdjustTechnologyBoost::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    /* XP2 assembly
    0x23547c0: xor    eax,eax
    0x23547c2: ret
    */
    throw "TODO: reconstruct 0x23547c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantAllTechnologyBoostByEra
// XP2 pending 0x2434370
c6::research_effects::GrantAllTechnologyBoostByEra::~GrantAllTechnologyBoostByEra() {
    /* XP2 assembly
    0x2434370: push   rbx
    0x2434371: mov    rbx,rdi
    0x2434374: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434379: mov    rdi,rbx
    0x243437c: pop    rbx
    0x243437d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434370";
}
// XP2 pending 0x24e2460
c6::research_effects::GrantAllTechnologyBoostByEra::GrantAllTechnologyBoostByEra() {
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
    throw "TODO: reconstruct 0x24e2460";
}
// XP2 pending 0x2369ac0
const char * c6::research_effects::GrantAllTechnologyBoostByEra::GetTypeName() {
    /* XP2 assembly
    0x2369ac0: lea    rax,[rip+0xaa9e1a]        # 2e138e1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e31>
    0x2369ac7: ret
    */
    throw "TODO: reconstruct 0x2369ac0";
}
// XP2 pending 0x2369ad0
void c6::research_effects::GrantAllTechnologyBoostByEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369ad0: ret
    */
    throw "TODO: reconstruct 0x2369ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantBoostWithGreatPerson
// XP2 pending 0x2436d10
c6::research_effects::GrantBoostWithGreatPerson::~GrantBoostWithGreatPerson() {
    /* XP2 assembly
    0x2436d10: push   rbx
    0x2436d11: mov    rbx,rdi
    0x2436d14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436d19: mov    rdi,rbx
    0x2436d1c: pop    rbx
    0x2436d1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436d10";
}
// XP2 pending 0x25a09b0
c6::research_effects::GrantBoostWithGreatPerson::GrantBoostWithGreatPerson() {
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
    throw "TODO: reconstruct 0x25a09b0";
}
// XP2 pending 0x23adf90
const char * c6::research_effects::GrantBoostWithGreatPerson::GetTypeName() {
    /* XP2 assembly
    0x23adf90: lea    rax,[rip+0xaf14fd]        # 2e9f494 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9d64>
    0x23adf97: ret
    */
    throw "TODO: reconstruct 0x23adf90";
}
// XP2 pending 0x23adfa0
void c6::research_effects::GrantBoostWithGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23adfa0: ret
    */
    throw "TODO: reconstruct 0x23adfa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerRandomCivic
// XP2 pending 0x24346b0
c6::research_effects::GrantPlayerRandomCivic::~GrantPlayerRandomCivic() {
    /* XP2 assembly
    0x24346b0: push   rbx
    0x24346b1: mov    rbx,rdi
    0x24346b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24346b9: mov    rdi,rbx
    0x24346bc: pop    rbx
    0x24346bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24346b0";
}
// XP2 pending 0x24ea1d0
c6::research_effects::GrantPlayerRandomCivic::GrantPlayerRandomCivic() {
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
    throw "TODO: reconstruct 0x24ea1d0";
}
// XP2 pending 0x236bcd0
const char * c6::research_effects::GrantPlayerRandomCivic::GetTypeName() {
    /* XP2 assembly
    0x236bcd0: lea    rax,[rip+0xb2f32e]        # 2e9b005 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x58d5>
    0x236bcd7: ret
    */
    throw "TODO: reconstruct 0x236bcd0";
}
// XP2 pending 0x236bce0
void c6::research_effects::GrantPlayerRandomCivic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236bce0: ret
    */
    throw "TODO: reconstruct 0x236bce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerRandomTechnology
// XP2 pending 0x24346d0
c6::research_effects::GrantPlayerRandomTechnology::~GrantPlayerRandomTechnology() {
    /* XP2 assembly
    0x24346d0: push   rbx
    0x24346d1: mov    rbx,rdi
    0x24346d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24346d9: mov    rdi,rbx
    0x24346dc: pop    rbx
    0x24346dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24346d0";
}
// XP2 pending 0x24ea730
c6::research_effects::GrantPlayerRandomTechnology::GrantPlayerRandomTechnology() {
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
    throw "TODO: reconstruct 0x24ea730";
}
// XP2 pending 0x236bdc0
const char * c6::research_effects::GrantPlayerRandomTechnology::GetTypeName() {
    /* XP2 assembly
    0x236bdc0: lea    rax,[rip+0xb2f25f]        # 2e9b026 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x58f6>
    0x236bdc7: ret
    */
    throw "TODO: reconstruct 0x236bdc0";
}
// XP2 pending 0x236bdd0
void c6::research_effects::GrantPlayerRandomTechnology::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236bdd0: ret
    */
    throw "TODO: reconstruct 0x236bdd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson
// XP2 pending 0x24eb1f0
c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson::GrantPlayerSpecificTechBoostGreatPerson() {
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
    throw "TODO: reconstruct 0x24eb1f0";
}
// XP2 pending 0x24eb240
c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson::~GrantPlayerSpecificTechBoostGreatPerson() {
    /* XP2 assembly
    0x24eb240: mov    rax,QWORD PTR [rip+0x16261c1]        # 3b11408 <vtable for GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson+0xc87c0>
    0x24eb247: add    rax,0x10
    0x24eb24b: mov    QWORD PTR [rdi],rax
    0x24eb24e: add    rdi,0x8
    0x24eb252: jmp    1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    */
    throw "TODO: reconstruct 0x24eb240";
}
// XP2 pending 0x236bf90
const char * c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson::GetTypeName() {
    /* XP2 assembly
    0x236bf90: lea    rax,[rip+0xb2f0f3]        # 2e9b08a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x595a>
    0x236bf97: ret
    */
    throw "TODO: reconstruct 0x236bf90";
}
// XP2 pending 0x236bfa0
void c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236bfa0: ret
    */
    throw "TODO: reconstruct 0x236bfa0";
}
// XP2 pending 0x236c1c0
void c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x236c1c0: ret
    */
    throw "TODO: reconstruct 0x236c1c0";
}
// XP2 pending 0x236c1d0
bool c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x236c1d0: xor    eax,eax
    0x236c1d2: ret
    */
    throw "TODO: reconstruct 0x236c1d0";
}
// XP2 pending 0x236c1e0
bool c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    /* XP2 assembly
    0x236c1e0: xor    eax,eax
    0x236c1e2: ret
    */
    throw "TODO: reconstruct 0x236c1e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerSpecificTechnology
// XP2 pending 0x2434710
c6::research_effects::GrantPlayerSpecificTechnology::~GrantPlayerSpecificTechnology() {
    /* XP2 assembly
    0x2434710: push   rbx
    0x2434711: mov    rbx,rdi
    0x2434714: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434719: mov    rdi,rbx
    0x243471c: pop    rbx
    0x243471d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434710";
}
// XP2 pending 0x24eb770
c6::research_effects::GrantPlayerSpecificTechnology::GrantPlayerSpecificTechnology() {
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
    throw "TODO: reconstruct 0x24eb770";
}
// XP2 pending 0x236c1f0
const char * c6::research_effects::GrantPlayerSpecificTechnology::GetTypeName() {
    /* XP2 assembly
    0x236c1f0: lea    rax,[rip+0xb2eedb]        # 2e9b0d2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x59a2>
    0x236c1f7: ret
    */
    throw "TODO: reconstruct 0x236c1f0";
}
// XP2 pending 0x236c200
void c6::research_effects::GrantPlayerSpecificTechnology::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236c200: ret
    */
    throw "TODO: reconstruct 0x236c200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRandomCivicBoostByEra
// XP2 pending 0x24347e0
c6::research_effects::GrantRandomCivicBoostByEra::~GrantRandomCivicBoostByEra() {
    /* XP2 assembly
    0x24347e0: push   rbx
    0x24347e1: mov    rbx,rdi
    0x24347e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24347e9: mov    rdi,rbx
    0x24347ec: pop    rbx
    0x24347ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24347e0";
}
// XP2 pending 0x24ed460
c6::research_effects::GrantRandomCivicBoostByEra::GrantRandomCivicBoostByEra() {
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
    throw "TODO: reconstruct 0x24ed460";
}
// XP2 pending 0x236c920
const char * c6::research_effects::GrantRandomCivicBoostByEra::GetTypeName() {
    /* XP2 assembly
    0x236c920: lea    rax,[rip+0xaa7191]        # 2e13ab8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2008>
    0x236c927: ret
    */
    throw "TODO: reconstruct 0x236c920";
}
// XP2 pending 0x236c930
void c6::research_effects::GrantRandomCivicBoostByEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236c930: push   r15
    0x236c932: push   r14
    0x236c934: push   rbx
    0x236c935: mov    rbx,rdi
    0x236c938: lea    rsi,[rip+0xb2c277]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x236c93f: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236c944: lea    rsi,[rip+0xc13ba1]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x236c94b: mov    rdi,rax
    0x236c94e: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236c953: mov    rdi,rax
    0x236c956: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x236c95b: lea    rsi,[rip+0xa9e603]        # 2e0af65 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1c5>
    0x236c962: mov    rdi,rbx
    0x236c965: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236c96a: lea    r14,[rip+0xb2bd6c]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x236c971: mov    rdi,rax
    0x236c974: mov    rsi,r14
    0x236c977: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236c97c: lea    r15,[rip+0xb2e81c]        # 2e9b19f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a6f>
    0x236c983: mov    rdi,rax
    0x236c986: mov    rsi,r15
    0x236c989: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236c98e: mov    rdi,rax
    0x236c991: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x236c996: lea    rsi,[rip+0xa9e5d5]        # 2e0af72 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1d2>
    0x236c99d: mov    rdi,rbx
    0x236c9a0: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236c9a5: mov    rdi,rax
    0x236c9a8: mov    rsi,r14
    0x236c9ab: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236c9b0: mov    rdi,rax
    0x236c9b3: mov    rsi,r15
    0x236c9b6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236c9bb: mov    rdi,rax
    0x236c9be: pop    rbx
    0x236c9bf: pop    r14
    0x236c9c1: pop    r15
    0x236c9c3: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x236c930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRandomCivicBoostsOnNewEra
// XP2 pending 0x2434800
c6::research_effects::GrantRandomCivicBoostsOnNewEra::~GrantRandomCivicBoostsOnNewEra() {
    /* XP2 assembly
    0x2434800: push   rbx
    0x2434801: mov    rbx,rdi
    0x2434804: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434809: mov    rdi,rbx
    0x243480c: pop    rbx
    0x243480d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434800";
}
// XP2 pending 0x24ed9c0
c6::research_effects::GrantRandomCivicBoostsOnNewEra::GrantRandomCivicBoostsOnNewEra() {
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
    throw "TODO: reconstruct 0x24ed9c0";
}
// XP2 pending 0x236cb10
const char * c6::research_effects::GrantRandomCivicBoostsOnNewEra::GetTypeName() {
    /* XP2 assembly
    0x236cb10: lea    rax,[rip+0xb2e691]        # 2e9b1a8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a78>
    0x236cb17: ret
    */
    throw "TODO: reconstruct 0x236cb10";
}
// XP2 pending 0x236cb20
void c6::research_effects::GrantRandomCivicBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236cb20: ret
    */
    throw "TODO: reconstruct 0x236cb20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRandomTechnologyBoostByEra
// XP2 pending 0x2434820
c6::research_effects::GrantRandomTechnologyBoostByEra::~GrantRandomTechnologyBoostByEra() {
    /* XP2 assembly
    0x2434820: push   rbx
    0x2434821: mov    rbx,rdi
    0x2434824: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434829: mov    rdi,rbx
    0x243482c: pop    rbx
    0x243482d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434820";
}
// XP2 pending 0x24edf20
c6::research_effects::GrantRandomTechnologyBoostByEra::GrantRandomTechnologyBoostByEra() {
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
    throw "TODO: reconstruct 0x24edf20";
}
// XP2 pending 0x236cc20
const char * c6::research_effects::GrantRandomTechnologyBoostByEra::GetTypeName() {
    /* XP2 assembly
    0x236cc20: lea    rax,[rip+0xaa6e65]        # 2e13a8c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1fdc>
    0x236cc27: ret
    */
    throw "TODO: reconstruct 0x236cc20";
}
// XP2 pending 0x236cc30
void c6::research_effects::GrantRandomTechnologyBoostByEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236cc30: push   r15
    0x236cc32: push   r14
    0x236cc34: push   rbx
    0x236cc35: mov    rbx,rdi
    0x236cc38: lea    rsi,[rip+0xb2bf77]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x236cc3f: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236cc44: lea    rsi,[rip+0xc138a1]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x236cc4b: mov    rdi,rax
    0x236cc4e: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236cc53: mov    rdi,rax
    0x236cc56: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x236cc5b: lea    rsi,[rip+0xa9e303]        # 2e0af65 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1c5>
    0x236cc62: mov    rdi,rbx
    0x236cc65: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236cc6a: lea    r14,[rip+0xb2ba6c]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x236cc71: mov    rdi,rax
    0x236cc74: mov    rsi,r14
    0x236cc77: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236cc7c: lea    r15,[rip+0xb2e51c]        # 2e9b19f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a6f>
    0x236cc83: mov    rdi,rax
    0x236cc86: mov    rsi,r15
    0x236cc89: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236cc8e: mov    rdi,rax
    0x236cc91: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x236cc96: lea    rsi,[rip+0xa9e2d5]        # 2e0af72 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1d2>
    0x236cc9d: mov    rdi,rbx
    0x236cca0: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236cca5: mov    rdi,rax
    0x236cca8: mov    rsi,r14
    0x236ccab: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236ccb0: mov    rdi,rax
    0x236ccb3: mov    rsi,r15
    0x236ccb6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236ccbb: mov    rdi,rax
    0x236ccbe: pop    rbx
    0x236ccbf: pop    r14
    0x236ccc1: pop    r15
    0x236ccc3: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x236cc30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra
// XP2 pending 0x2434840
c6::research_effects::GrantRandomTechnologyBoostsOnNewEra::~GrantRandomTechnologyBoostsOnNewEra() {
    /* XP2 assembly
    0x2434840: push   rbx
    0x2434841: mov    rbx,rdi
    0x2434844: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434849: mov    rdi,rbx
    0x243484c: pop    rbx
    0x243484d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434840";
}
// XP2 pending 0x24ee480
c6::research_effects::GrantRandomTechnologyBoostsOnNewEra::GrantRandomTechnologyBoostsOnNewEra() {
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
    throw "TODO: reconstruct 0x24ee480";
}
// XP2 pending 0x236ce10
const char * c6::research_effects::GrantRandomTechnologyBoostsOnNewEra::GetTypeName() {
    /* XP2 assembly
    0x236ce10: lea    rax,[rip+0xb2e3cd]        # 2e9b1e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ab4>
    0x236ce17: ret
    */
    throw "TODO: reconstruct 0x236ce10";
}
// XP2 pending 0x236ce20
void c6::research_effects::GrantRandomTechnologyBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236ce20: ret
    */
    throw "TODO: reconstruct 0x236ce20";
}
#endif // XP2 scaffold
