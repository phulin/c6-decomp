#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Combat/Manager.hpp"

namespace Simulation::Combat {

// Linux XP2 RVA 0x242ab40
PostCombatYield::PostCombatYield(std::int32_t type, std::int32_t percent, std::int32_t earlier, std::int32_t religion)
    : yield(type), percent_defeated_strength(percent), earlier_era_only(earlier), religious(religion) {}

} // namespace Simulation::Combat

namespace GameEffects {

// Linux XP2 RVA 0x2428f00
void ProposedCombat::SetCaptureCombatUnits(bool value) { can_capture = value; }

// Linux XP2 RVA 0x28e0600
bool ProposedCombat::CanCaptureCombatUnits() const { return can_capture; }

// Linux XP2 RVA 0x2428f10
void ProposedCombat::SetCaptureUnitType(std::int32_t value) { capture_type = value; }

// Linux XP2 RVA 0x28e0990
std::int32_t ProposedCombat::GetCaptureUnitType() const { return capture_type; }

bool CombatProposals::ComponentOrder::operator()(GameCore::Player::ComponentID a, GameCore::Player::ComponentID b) const {
    return a.GetBits() < b.GetBits();
}

// Linux XP2 RVA 0x23ca3a0
CombatProposals::~CombatProposals() {
    m_PlayerCombatProposedRouterHandle.Unsubscribe();
    m_UnitCombatProposedRouterHandle.Unsubscribe();
    by_player_.clear();
    by_unit_.clear();
}

} // namespace GameEffects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357770
bool AdjustUnitFlankingBonusModifier::Initialize(std::optional<std::int32_t> percent_q8)
{
    amount = percent_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23577f0
bool AdjustUnitFlankingBonusModifier::Apply(Simulation::Combat::MeleeUnit& unit) const
{
    unit.ChangeFlankingBonusModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2357810
bool AdjustUnitFlankingBonusModifier::Remove(Simulation::Combat::MeleeUnit& unit) const
{
    // XP2 uses sete after comparing the stored amount with zero.
    unit.ChangeFlankingBonusModifier(amount == 0);
    return true;
}

// Linux XP2 RVA 0x235b870
bool AdjustUnitSupportBonusModifier::Initialize(std::optional<std::int32_t> percent_q8)
{
    amount = percent_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x235b8f0
bool AdjustUnitSupportBonusModifier::Apply(Simulation::Combat::MeleeUnit& unit) const
{
    unit.ChangeSupportBonusModifier(amount);
    return true;
}

// Linux XP2 RVA 0x235b910
bool AdjustUnitSupportBonusModifier::Remove(Simulation::Combat::MeleeUnit& unit) const
{
    // XP2 uses sete after comparing the stored amount with zero.
    unit.ChangeSupportBonusModifier(amount == 0);
    return true;
}

// Linux XP2 RVA 0x2357750
const char* AdjustUnitFlankingBonusModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_FLANKING_BONUS_MODIFIER"; }

// Linux XP2 RVA 0x2357760
void AdjustUnitFlankingBonusModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b9270
void AdjustUnitFlankingBonusModifier::Construct() {
    /* XP2 assembly
    0x24b9270: push   rbx
    0x24b9271: mov    rbx,rdi
    0x24b9274: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b9279: mov    rax,QWORD PTR [rip+0x165b0e0]        # 3b14360 <vtable for GameEffects::Effects::AdjustUnitFlankingBonusModifier+0xd16e8>
    0x24b9280: add    rax,0x10
    0x24b9284: mov    QWORD PTR [rbx],rax
    0x24b9287: pop    rbx
    0x24b9288: ret
    */
    ::xp2::unimplemented(0x24b9270);
}

// Linux XP2 RVA 0x235b850
const char* AdjustUnitSupportBonusModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_SUPPORT_BONUS_MODIFIER"; }

// Linux XP2 RVA 0x235b860
void AdjustUnitSupportBonusModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24ca070
void AdjustUnitSupportBonusModifier::Construct() {
    /* XP2 assembly
    0x24ca070: push   rbx
    0x24ca071: mov    rbx,rdi
    0x24ca074: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ca079: mov    rax,QWORD PTR [rip+0x1640588]        # 3b0a608 <vtable for GameEffects::Effects::AdjustUnitSupportBonusModifier+0xc5a60>
    0x24ca080: add    rax,0x10
    0x24ca084: mov    QWORD PTR [rbx],rax
    0x24ca087: pop    rbx
    0x24ca088: ret
    */
    ::xp2::unimplemented(0x24ca070);
}

} // namespace GameEffects::Effects

namespace GameEffects::Objects {

const Simulation::Modifiers::Events::Objects* ProposedCombat::Objects() const { return objects_; }

// Linux XP2 RVA 0x23ef200
// Linux XP2 RVA 0x23ef250
ProposedCombat::~ProposedCombat() = default;

// XP2 pending 0x23ef400
std::string ProposedCombat::ToString() const {
    /* XP2 assembly
    0x23ef400: push   r15
    0x23ef402: push   r14
    0x23ef404: push   r13
    0x23ef406: push   r12
    0x23ef408: push   rbx
    0x23ef409: sub    rsp,0x120
    0x23ef410: mov    r12,rdi
    0x23ef413: lea    r14,[rsp+0x88]
    0x23ef41b: mov    rbx,QWORD PTR [rip+0x172de96]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23ef422: lea    r13,[rbx+0x40]
    0x23ef426: mov    QWORD PTR [rsp+0x18],r13
    0x23ef42b: lea    r15,[rsp+0x20]
    0x23ef430: mov    rax,QWORD PTR [rip+0x1728e11]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23ef437: lea    rcx,[rax+0x18]
    0x23ef43b: mov    QWORD PTR [rsp+0x8],rcx
    0x23ef440: add    rax,0x40
    0x23ef444: mov    QWORD PTR [rsp+0x88],rax
    0x23ef44c: mov    QWORD PTR [rsp+0x10],0x0
    0x23ef455: mov    rdi,r14
    0x23ef458: mov    rsi,r15
    0x23ef45b: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23ef460: mov    QWORD PTR [rsp+0x110],0x0
    0x23ef46c: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23ef471: mov    DWORD PTR [rsp+0x118],eax
    0x23ef478: lea    rax,[rbx+0x18]
    0x23ef47c: mov    QWORD PTR [rsp+0x8],rax
    0x23ef481: add    rbx,0x68
    0x23ef485: mov    QWORD PTR [rsp+0x88],rbx
    0x23ef48d: mov    QWORD PTR [rsp+0x18],r13
    0x23ef492: mov    rdi,r15
    0x23ef495: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23ef49a: mov    rax,QWORD PTR [rip+0x171d837]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23ef4a1: add    rax,0x10
    0x23ef4a5: mov    QWORD PTR [rsp+0x20],rax
    0x23ef4aa: xorps  xmm0,xmm0
    0x23ef4ad: movups XMMWORD PTR [rsp+0x70],xmm0
    0x23ef4b2: movups XMMWORD PTR [rsp+0x60],xmm0
    0x23ef4b7: mov    DWORD PTR [rsp+0x80],0x18
    0x23ef4c2: lea    rdi,[rsp+0x18]
    0x23ef4c7: lea    rsi,[rip+0xab5da6]        # 2ea5274 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfb44>
    0x23ef4ce: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ef4d3: mov    rdi,r12
    0x23ef4d6: mov    rsi,r15
    0x23ef4d9: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23ef4de: lea    rdi,[rsp+0x8]
    0x23ef4e3: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ef4e8: mov    rax,r12
    0x23ef4eb: add    rsp,0x120
    0x23ef4f2: pop    rbx
    0x23ef4f3: pop    r12
    0x23ef4f5: pop    r13
    0x23ef4f7: pop    r14
    0x23ef4f9: pop    r15
    0x23ef4fb: ret
    0x23ef4fc: mov    rbx,rax
    0x23ef4ff: mov    rsi,QWORD PTR [rip+0x171fb32]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23ef506: add    rsi,0x8
    0x23ef50a: lea    rdi,[rsp+0x8]
    0x23ef50f: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23ef514: jmp    23ef519
    0x23ef516: mov    rbx,rax
    0x23ef519: mov    rdi,r14
    0x23ef51c: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23ef521: mov    rdi,rbx
    0x23ef524: call   1f76d40 <_Unwind_Resume@plt>
    0x23ef529: mov    rbx,rax
    0x23ef52c: lea    rdi,[rsp+0x8]
    0x23ef531: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ef536: mov    rdi,rbx
    0x23ef539: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23ef400);
}

} // namespace GameEffects::Objects

namespace GameEffects {

// Linux XP2 RVA 0x242ffd0
ProposedCombat::~ProposedCombat() = default;

} // namespace GameEffects
