#include "c6/game_effects_objects_combat_results.hpp"
#include "c6/combat_requirements.hpp"

#include <bit>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x2372b80
CombatResultsObject::CombatResultsObject(Objects& objects, const ranged_operations::Results* results)
    : ModifierObject(0), objects(objects), results(results) {
    temporary = IsTemporary();
    for (auto& value : rolls) value = objects.world.grants.game.GetRandNum(100);
}

// Linux XP2 RVA 0x2372c60
ObjectTypeId CombatResultsObject::GetTypeId() const {
    return std::bit_cast<ObjectTypeId>(std::array{0x459982db00a1ee72ULL, 0xde2e959e0b491889ULL});
}

// Linux XP2 RVA 0x2372d00
ObjectInterface* CombatResultsObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == ICombatResultsInterface::GetInterfaceTypeId()) return static_cast<CombatResultsInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId()) return static_cast<PlotInterface*>(this);
    if (type == IRandomInterface::GetInterfaceTypeId()) return static_cast<RandomInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x2373020
bool CombatResultsObject::IsTemporary() const { return true; }

// Linux XP2 RVA 0x2372f30
bool CombatResultsObject::Less(const ModifierObject& other) const {
    if (other.GetTypeId() != GetTypeId()) return other.GetTypeId() < GetTypeId();
    return GetInstanceId() < other.GetInstanceId();
}

// Linux XP2 RVA 0x2372fc0
bool CombatResultsObject::Equal(const ModifierObject& other) const {
    return other.GetTypeId() == GetTypeId() && GetInstanceId() == other.GetInstanceId();
}

// Linux XP2 RVA 0x2373030
const ranged_operations::Results* CombatResultsObject::GetCombatResults() const { return results; }

// Linux XP2 RVA 0x2373050
const Map::Plot* CombatResultsObject::GetPlot() const {
    return objects.plots.map.GetPlot(results->GetLocation());
}

// Linux XP2 RVA 0x23730a0
Id CombatResultsObject::GetPlotIndex() const {
    return GetPlot() ? GetPlot()->GetIndex(objects.plots.map) : -1;
}

// Linux XP2 RVA 0x23730e0
PlotCoord CombatResultsObject::GetPlotLocation() const { return results->GetLocation(); }

// Linux XP2 RVA 0x2434eb0
bool CombatResultsObject::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x2373120
Id CombatResultsObject::GetRandomValue(Id index) const {
    return std::uint32_t(index) < rolls.size() ? rolls[index] : 100;
}

// Linux XP2 RVA 0x233fc30
Object MakeObject(Objects& objects, const ranged_operations::Results* results) {
    return objects.pool.Share(std::make_shared<CombatResultsObject>(objects, results));
}

void BindCombatResults(Objects& objects, requirements::CombatConditions& conditions) {
    conditions.results = [&objects](const requirements::Object& subject) -> const ranged_operations::Results* {
        if (!subject) return nullptr;
        auto owner = objects.pool.FindObject(subject->instance_id);
        if (owner.get() != subject.get()) return nullptr;
        const auto* view = dynamic_cast<const CombatResultsInterface*>(owner.get());
        return view ? view->GetCombatResults() : nullptr;
    };
}

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::CombatResults
// XP2 pending 0x2372c40
GameEffects::Objects::CombatResults::~CombatResults() {
    /* XP2 assembly
    0x2372c40: push   rbx
    0x2372c41: mov    rbx,rdi
    0x2372c44: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x2372c49: mov    rdi,rbx
    0x2372c4c: pop    rbx
    0x2372c4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2372c40";
}
// XP2 pending 0x2372df0
std::__1::string GameEffects::Objects::CombatResults::ToString() const {
    /* XP2 assembly
    0x2372df0: push   r15
    0x2372df2: push   r14
    0x2372df4: push   r13
    0x2372df6: push   r12
    0x2372df8: push   rbx
    0x2372df9: sub    rsp,0x120
    0x2372e00: mov    r12,rdi
    0x2372e03: lea    r14,[rsp+0x88]
    0x2372e0b: mov    rbx,QWORD PTR [rip+0x17aa4a6]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x2372e12: lea    r13,[rbx+0x40]
    0x2372e16: mov    QWORD PTR [rsp+0x18],r13
    0x2372e1b: lea    r15,[rsp+0x20]
    0x2372e20: mov    rax,QWORD PTR [rip+0x17a5421]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x2372e27: lea    rcx,[rax+0x18]
    0x2372e2b: mov    QWORD PTR [rsp+0x8],rcx
    0x2372e30: add    rax,0x40
    0x2372e34: mov    QWORD PTR [rsp+0x88],rax
    0x2372e3c: mov    QWORD PTR [rsp+0x10],0x0
    0x2372e45: mov    rdi,r14
    0x2372e48: mov    rsi,r15
    0x2372e4b: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x2372e50: mov    QWORD PTR [rsp+0x110],0x0
    0x2372e5c: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x2372e61: mov    DWORD PTR [rsp+0x118],eax
    0x2372e68: lea    rax,[rbx+0x18]
    0x2372e6c: mov    QWORD PTR [rsp+0x8],rax
    0x2372e71: add    rbx,0x68
    0x2372e75: mov    QWORD PTR [rsp+0x88],rbx
    0x2372e7d: mov    QWORD PTR [rsp+0x18],r13
    0x2372e82: mov    rdi,r15
    0x2372e85: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x2372e8a: mov    rax,QWORD PTR [rip+0x1799e47]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x2372e91: add    rax,0x10
    0x2372e95: mov    QWORD PTR [rsp+0x20],rax
    0x2372e9a: xorps  xmm0,xmm0
    0x2372e9d: movups XMMWORD PTR [rsp+0x70],xmm0
    0x2372ea2: movups XMMWORD PTR [rsp+0x60],xmm0
    0x2372ea7: mov    DWORD PTR [rsp+0x80],0x18
    0x2372eb2: lea    rdi,[rsp+0x18]
    0x2372eb7: lea    rsi,[rip+0xc088b0]        # 2f7b76e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x10e>
    0x2372ebe: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x2372ec3: mov    rdi,r12
    0x2372ec6: mov    rsi,r15
    0x2372ec9: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x2372ece: lea    rdi,[rsp+0x8]
    0x2372ed3: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x2372ed8: mov    rax,r12
    0x2372edb: add    rsp,0x120
    0x2372ee2: pop    rbx
    0x2372ee3: pop    r12
    0x2372ee5: pop    r13
    0x2372ee7: pop    r14
    0x2372ee9: pop    r15
    0x2372eeb: ret
    0x2372eec: mov    rbx,rax
    0x2372eef: mov    rsi,QWORD PTR [rip+0x179c142]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x2372ef6: add    rsi,0x8
    0x2372efa: lea    rdi,[rsp+0x8]
    0x2372eff: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x2372f04: jmp    2372f09
    0x2372f06: mov    rbx,rax
    0x2372f09: mov    rdi,r14
    0x2372f0c: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x2372f11: mov    rdi,rbx
    0x2372f14: call   1f76d40 <_Unwind_Resume@plt>
    0x2372f19: mov    rbx,rax
    0x2372f1c: lea    rdi,[rsp+0x8]
    0x2372f21: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x2372f26: mov    rdi,rbx
    0x2372f29: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2372df0";
}
// XP2 pending 0x2372c80
std::__1::string GameEffects::Objects::CombatResults::GetTypeName() const {
    /* XP2 assembly
    0x2372c80: push   r14
    0x2372c82: push   rbx
    0x2372c83: push   rax
    0x2372c84: mov    rbx,rdi
    0x2372c87: xorps  xmm0,xmm0
    0x2372c8a: movups XMMWORD PTR [rbx],xmm0
    0x2372c8d: mov    QWORD PTR [rbx+0x10],0x0
    0x2372c95: lea    r14,[rip+0xb28d81]        # 2e9ba1d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x62ed>
    0x2372c9c: mov    rdi,r14
    0x2372c9f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2372ca4: mov    rdi,rbx
    0x2372ca7: mov    rsi,r14
    0x2372caa: mov    rdx,rax
    0x2372cad: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2372cb2: mov    rax,rbx
    0x2372cb5: add    rsp,0x8
    0x2372cb9: pop    rbx
    0x2372cba: pop    r14
    0x2372cbc: ret
    */
    throw "TODO: reconstruct 0x2372c80";
}
// XP2 pending 0x2372cc0
std::__1::string GameEffects::Objects::CombatResults::GetName() const {
    /* XP2 assembly
    0x2372cc0: push   r14
    0x2372cc2: push   rbx
    0x2372cc3: push   rax
    0x2372cc4: mov    rbx,rdi
    0x2372cc7: xorps  xmm0,xmm0
    0x2372cca: movups XMMWORD PTR [rbx],xmm0
    0x2372ccd: mov    QWORD PTR [rbx+0x10],0x0
    0x2372cd5: lea    r14,[rip+0xc08a92]        # 2f7b76e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x10e>
    0x2372cdc: mov    rdi,r14
    0x2372cdf: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2372ce4: mov    rdi,rbx
    0x2372ce7: mov    rsi,r14
    0x2372cea: mov    rdx,rax
    0x2372ced: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2372cf2: mov    rax,rbx
    0x2372cf5: add    rsp,0x8
    0x2372cf9: pop    rbx
    0x2372cfa: pop    r14
    0x2372cfc: ret
    */
    throw "TODO: reconstruct 0x2372cc0";
}
#endif // XP2 scaffold
