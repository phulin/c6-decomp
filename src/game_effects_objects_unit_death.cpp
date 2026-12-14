#include "c6/game_effects_objects_unit_death.hpp"
#include "c6/ranged_operations.hpp"

#include <stdexcept>

#include <bit>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x2373150
UnitDeathObject::UnitDeathObject(Objects& objects, const ranged_operations::Results* results, Id unique_id)
    : ModifierObject(0), objects(objects), unique_id(unique_id) {
    using ranged_operations::Slot;
    if (!results) return;
    for (auto& value : rolls) value = objects.world.grants.game.GetRandNum(100);

    auto victim = Slot::attacker;
    auto killer = Slot::defender;
    const auto delayed = [&](Slot slot) {
        const auto* actor = results->GetUnit(slot);
        return actor && actor->orders.operations.IsDelayedDeath();
    };
    if (!delayed(victim)) {
        std::swap(victim, killer);
        if (!delayed(victim)) return;
    }

    if (auto* actor = results->GetUnit(killer)) {
        const auto& unit = actor->xp.state.unit;
        killer_unit = unit.GetType();
        killer_player = unit.GetOwner();
    } else if (auto* site = results->GetDistrict(killer)) {
        const Component key{std::int16_t(site->site.owner), 3, site->damage.id};
        const auto* district = objects.district ? objects.district(key) : nullptr;
        if (!district) throw std::logic_error("unit death requires the killer district");
        killer_district = district->GetType();
        killer_player = district->GetOwner(objects.plots);
    }
    const auto& unit = results->GetUnit(victim)->xp.state.unit;
    victim_unit = unit.GetType();
    victim_player = unit.GetOwner();
    turn = GetGame()->GetCurrentGameTurn();
    location = results->GetLocation();
}

// Linux XP2 RVA 0x2373490
ObjectTypeId UnitDeathObject::GetTypeId() const {
    return std::bit_cast<ObjectTypeId>(std::array{0x4dc038f94692ad40ULL, 0x43d82fc6fcbda890ULL});
}

// Linux XP2 RVA 0x2373530
ObjectInterface* UnitDeathObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == IPlotInterface::GetInterfaceTypeId()) return static_cast<PlotInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (type == IUnitDeathInterface::GetInterfaceTypeId()) return static_cast<UnitDeathInterface*>(this);
    if (type == IRandomInterface::GetInterfaceTypeId()) return static_cast<RandomInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x2373880
bool UnitDeathObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x2373790
bool UnitDeathObject::Less(const ModifierObject& other) const {
    if (other.GetTypeId() != GetTypeId()) return other.GetTypeId() < GetTypeId();
    const auto& rhs = static_cast<const UnitDeathObject&>(other);
    return unique_id < rhs.unique_id;
}

// Linux XP2 RVA 0x2373820
bool UnitDeathObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const UnitDeathObject*>(&other);
    return rhs && unique_id == rhs->unique_id;
}

// Linux XP2 RVA 0x2373890
Game* UnitDeathObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x2373460
const Game* UnitDeathObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23738c0
const Map::Plot* UnitDeathObject::GetPlot() const {
    return objects.plots.map.GetPlot(location);
}

// Linux XP2 RVA 0x23738f0
Id UnitDeathObject::GetPlotIndex() const {
    const auto* plot = GetPlot();
    return plot ? plot->GetIndex(objects.plots.map) : -1;
}

// Linux XP2 RVA 0x2373920
PlotCoord UnitDeathObject::GetPlotLocation() const { return location; }

// Linux XP2 RVA 0x2373960
bool UnitDeathObject::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x2434ed0
Id UnitDeathObject::GetVictimUnitType() const { return victim_unit; }

// Linux XP2 RVA 0x2434ee0
Id UnitDeathObject::GetVictimPlayerType() const { return victim_player; }

// Linux XP2 RVA 0x2434ef0
Id UnitDeathObject::GetKillerUnitType() const { return killer_unit; }

// Linux XP2 RVA 0x2434f00
Id UnitDeathObject::GetKillerDistrictType() const { return killer_district; }

// Linux XP2 RVA 0x2434f10
Id UnitDeathObject::GetKillerPlayerType() const { return killer_player; }

// Linux XP2 RVA 0x2434f20
Id UnitDeathObject::GetTurnOfDeath() const { return turn; }

// Linux XP2 RVA 0x2373980
Id UnitDeathObject::GetRandomValue(Id index) const {
    return std::uint32_t(index) < rolls.size() ? rolls[index] : 100;
}

// Linux XP2 RVA 0x233f260
Object MakeObject(Objects& objects, const ranged_operations::Results* results, Id unique_id) {
    return objects.pool.Share(std::make_shared<UnitDeathObject>(objects, results, unique_id));
}

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::UnitDeath
// XP2 pending 0x2373470
GameEffects::Objects::UnitDeath::~UnitDeath() {
    /* XP2 assembly
    0x2373470: push   rbx
    0x2373471: mov    rbx,rdi
    0x2373474: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x2373479: mov    rdi,rbx
    0x237347c: pop    rbx
    0x237347d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2373470";
}
// XP2 pending 0x2373650
std::__1::string GameEffects::Objects::UnitDeath::ToString() const {
    /* XP2 assembly
    0x2373650: push   r15
    0x2373652: push   r14
    0x2373654: push   r13
    0x2373656: push   r12
    0x2373658: push   rbx
    0x2373659: sub    rsp,0x120
    0x2373660: mov    r12,rdi
    0x2373663: lea    r14,[rsp+0x88]
    0x237366b: mov    rbx,QWORD PTR [rip+0x17a9c46]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x2373672: lea    r13,[rbx+0x40]
    0x2373676: mov    QWORD PTR [rsp+0x18],r13
    0x237367b: lea    r15,[rsp+0x20]
    0x2373680: mov    rax,QWORD PTR [rip+0x17a4bc1]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x2373687: lea    rcx,[rax+0x18]
    0x237368b: mov    QWORD PTR [rsp+0x8],rcx
    0x2373690: add    rax,0x40
    0x2373694: mov    QWORD PTR [rsp+0x88],rax
    0x237369c: mov    QWORD PTR [rsp+0x10],0x0
    0x23736a5: mov    rdi,r14
    0x23736a8: mov    rsi,r15
    0x23736ab: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23736b0: mov    QWORD PTR [rsp+0x110],0x0
    0x23736bc: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23736c1: mov    DWORD PTR [rsp+0x118],eax
    0x23736c8: lea    rax,[rbx+0x18]
    0x23736cc: mov    QWORD PTR [rsp+0x8],rax
    0x23736d1: add    rbx,0x68
    0x23736d5: mov    QWORD PTR [rsp+0x88],rbx
    0x23736dd: mov    QWORD PTR [rsp+0x18],r13
    0x23736e2: mov    rdi,r15
    0x23736e5: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23736ea: mov    rax,QWORD PTR [rip+0x17995e7]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23736f1: add    rax,0x10
    0x23736f5: mov    QWORD PTR [rsp+0x20],rax
    0x23736fa: xorps  xmm0,xmm0
    0x23736fd: movups XMMWORD PTR [rsp+0x70],xmm0
    0x2373702: movups XMMWORD PTR [rsp+0x60],xmm0
    0x2373707: mov    DWORD PTR [rsp+0x80],0x18
    0x2373712: lea    rdi,[rsp+0x18]
    0x2373717: lea    rsi,[rip+0xb28341]        # 2e9ba5f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x632f>
    0x237371e: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x2373723: mov    rdi,r12
    0x2373726: mov    rsi,r15
    0x2373729: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x237372e: lea    rdi,[rsp+0x8]
    0x2373733: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x2373738: mov    rax,r12
    0x237373b: add    rsp,0x120
    0x2373742: pop    rbx
    0x2373743: pop    r12
    0x2373745: pop    r13
    0x2373747: pop    r14
    0x2373749: pop    r15
    0x237374b: ret
    0x237374c: mov    rbx,rax
    0x237374f: mov    rsi,QWORD PTR [rip+0x179b8e2]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x2373756: add    rsi,0x8
    0x237375a: lea    rdi,[rsp+0x8]
    0x237375f: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x2373764: jmp    2373769
    0x2373766: mov    rbx,rax
    0x2373769: mov    rdi,r14
    0x237376c: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x2373771: mov    rdi,rbx
    0x2373774: call   1f76d40 <_Unwind_Resume@plt>
    0x2373779: mov    rbx,rax
    0x237377c: lea    rdi,[rsp+0x8]
    0x2373781: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x2373786: mov    rdi,rbx
    0x2373789: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2373650";
}
// XP2 pending 0x23734b0
std::__1::string GameEffects::Objects::UnitDeath::GetTypeName() const {
    /* XP2 assembly
    0x23734b0: push   r14
    0x23734b2: push   rbx
    0x23734b3: push   rax
    0x23734b4: mov    rbx,rdi
    0x23734b7: xorps  xmm0,xmm0
    0x23734ba: movups XMMWORD PTR [rbx],xmm0
    0x23734bd: mov    QWORD PTR [rbx+0x10],0x0
    0x23734c5: lea    r14,[rip+0xb28574]        # 2e9ba40 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6310>
    0x23734cc: mov    rdi,r14
    0x23734cf: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23734d4: mov    rdi,rbx
    0x23734d7: mov    rsi,r14
    0x23734da: mov    rdx,rax
    0x23734dd: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23734e2: mov    rax,rbx
    0x23734e5: add    rsp,0x8
    0x23734e9: pop    rbx
    0x23734ea: pop    r14
    0x23734ec: ret
    */
    throw "TODO: reconstruct 0x23734b0";
}
// XP2 pending 0x23734f0
std::__1::string GameEffects::Objects::UnitDeath::GetName() const {
    /* XP2 assembly
    0x23734f0: push   r14
    0x23734f2: push   rbx
    0x23734f3: push   rax
    0x23734f4: mov    rbx,rdi
    0x23734f7: xorps  xmm0,xmm0
    0x23734fa: movups XMMWORD PTR [rbx],xmm0
    0x23734fd: mov    QWORD PTR [rbx+0x10],0x0
    0x2373505: lea    r14,[rip+0xb28553]        # 2e9ba5f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x632f>
    0x237350c: mov    rdi,r14
    0x237350f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2373514: mov    rdi,rbx
    0x2373517: mov    rsi,r14
    0x237351a: mov    rdx,rax
    0x237351d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2373522: mov    rax,rbx
    0x2373525: add    rsp,0x8
    0x2373529: pop    rbx
    0x237352a: pop    r14
    0x237352c: ret
    */
    throw "TODO: reconstruct 0x23734f0";
}
#endif // XP2 scaffold
