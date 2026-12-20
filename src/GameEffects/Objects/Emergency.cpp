#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Objects/Emergency.hpp"

#include <bit>

namespace GameEffects::Objects {

const Simulation::Congress::EmergencyStore& Emergency::emergencies() const {
    return store;
}

// Linux XP2 RVA 0x23eaba0
Emergency::Emergency(Simulation::Modifiers::Events::Objects& objects, const Simulation::Congress::EmergencyStore& store,
                    GameCore::City::CManager cities, Simulation::Congress::EmergencyStore::Key key)
    : ModifierObject(0), objects(objects), store(store), cities(cities), key(key) {}

// Linux XP2 RVA 0x23eac80
Simulation::Modifiers::ObjectTypeId Emergency::GetTypeId() const {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x45187211a832001bULL, 0x45d5b4a0d8bd9389ULL});
}

// Linux XP2 RVA 0x23eb1e0
bool Emergency::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const Emergency*>(&other);
    return rhs && key == rhs->key;
}

// Linux XP2 RVA 0x23eb110
bool Emergency::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23eb280
GameCore::Game::Instance* Emergency::EditGame() { return GameCore::Context::Globals::EditGame(); }

Simulation::Initialization::Initializer* Emergency::GetInitializer() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23eb2a0
const GameCore::Game::Instance* Emergency::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x23eb260
const GameEffects::EmergencyReference Emergency::GetEmergency() const {
    const auto [target, type, start] = key;
    return {GameCore::PlayerTypes(target), GameCore::EmergencyTypes(type), start};
}

// Linux XP2 RVA 0x23eb2c0
Simulation::Modifiers::Events::Player* Emergency::EditPlayer() {
    return GetInitializer()->GetPlayerManager().EditValidPlayer(std::get<0>(key));
}

// Linux XP2 RVA 0x23eb2f0
const Simulation::Modifiers::Events::Player* Emergency::GetPlayer() const {
    const auto& manager = GetInitializer()->GetPlayerManager();
    const auto target = std::get<0>(key);
    if (static_cast<Simulation::Modifiers::Events::Hash>(target) > Simulation::Modifiers::Events::Game::scratch_id || manager.GetPlayerToIndex()[target] == -1) return nullptr;
    return manager.GetPlayer(target);
}

// Linux XP2 RVA 0x23eb320
GameCore::PlayerTypes Emergency::GetPlayerId() const { return GameCore::PlayerTypes(std::get<0>(key)); }

// Linux XP2 RVA 0x23eb340
Simulation::Modifiers::Events::City* Emergency::EditCity() {
    const auto* event = store.GetEmergency(key);
    if (!event || event->GetData(0).empty()) return nullptr;
    return cities.EditCityAt(event->GetData(0).front());
}

// Linux XP2 RVA 0x23eb3c0
const Simulation::Modifiers::Events::City* Emergency::GetCity() const {
    const auto* event = store.GetEmergency(key);
    if (!event || event->GetData(0).empty()) return nullptr;
    return cities.GetCityAt(event->GetData(0).front());
}

// Linux XP2 RVA 0x23eb440
Simulation::Modifiers::Events::Component Emergency::GetCityComponentId() const {
    const auto* city = GetCity();
    return city ? city->GetComponentID() : Simulation::Modifiers::Events::Component{};
}

// Linux XP2 RVA 0x23eae80
Simulation::Modifiers::Events::ObjectInterface* Emergency::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::IEmergencyInterface::GetInterfaceTypeId()) return static_cast<GameEffects::IEmergencyInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<GameEffects::IGameInterface*>(this);
    if (type == GameEffects::IPlayerInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlayerInterface*>(this);
    if (type == GameEffects::ICityInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::CityInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23eaca0
std::string Emergency::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_EMERGENCY";
}

// Linux XP2 RVA 0x23eace0
std::string Emergency::GetName() const {
    const auto* target = objects.FindPlayer(std::get<0>(key));
    if (!target) return "Unknown Emergency";
    return std::string("Emergency Targeting ") + target->GetName();
}

// XP2 pending 0x23eafa0
std::string Emergency::ToString() const {
    /* XP2 assembly
    0x23eafa0: push   rbp
    0x23eafa1: push   r15
    0x23eafa3: push   r14
    0x23eafa5: push   r13
    0x23eafa7: push   r12
    0x23eafa9: push   rbx
    0x23eafaa: sub    rsp,0x118
    0x23eafb1: mov    r13,rsi
    0x23eafb4: mov    r15,rdi
    0x23eafb7: lea    r12,[rsp+0x80]
    0x23eafbf: mov    rbp,QWORD PTR [rip+0x17322f2]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23eafc6: lea    rbx,[rbp+0x40]
    0x23eafca: mov    QWORD PTR [rsp+0x10],rbx
    0x23eafcf: lea    r14,[rsp+0x18]
    0x23eafd4: mov    rax,QWORD PTR [rip+0x172d26d]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23eafdb: lea    rcx,[rax+0x18]
    0x23eafdf: mov    QWORD PTR [rsp],rcx
    0x23eafe3: add    rax,0x40
    0x23eafe7: mov    QWORD PTR [rsp+0x80],rax
    0x23eafef: mov    QWORD PTR [rsp+0x8],0x0
    0x23eaff8: mov    rdi,r12
    0x23eaffb: mov    rsi,r14
    0x23eaffe: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23eb003: mov    QWORD PTR [rsp+0x108],0x0
    0x23eb00f: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23eb014: mov    DWORD PTR [rsp+0x110],eax
    0x23eb01b: lea    rax,[rbp+0x18]
    0x23eb01f: mov    QWORD PTR [rsp],rax
    0x23eb023: add    rbp,0x68
    0x23eb027: mov    QWORD PTR [rsp+0x80],rbp
    0x23eb02f: mov    QWORD PTR [rsp+0x10],rbx
    0x23eb034: mov    rdi,r14
    0x23eb037: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23eb03c: mov    rax,QWORD PTR [rip+0x1721c95]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23eb043: add    rax,0x10
    0x23eb047: mov    QWORD PTR [rsp+0x18],rax
    0x23eb04c: xorps  xmm0,xmm0
    0x23eb04f: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23eb054: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23eb059: mov    DWORD PTR [rsp+0x78],0x18
    0x23eb061: lea    rdi,[rsp+0x10]
    0x23eb066: lea    rsi,[rip+0xaba057]        # 2ea50c4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf994>
    0x23eb06d: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23eb072: mov    esi,DWORD PTR [r13+0x118]
    0x23eb079: mov    rdi,rax
    0x23eb07c: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23eb081: lea    rsi,[rip+0xaba063]        # 2ea50eb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf9bb>
    0x23eb088: mov    rdi,rax
    0x23eb08b: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23eb090: mov    esi,DWORD PTR [r13+0x11c]
    0x23eb097: mov    rdi,rax
    0x23eb09a: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23eb09f: mov    rdi,r15
    0x23eb0a2: mov    rsi,r14
    0x23eb0a5: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23eb0aa: mov    rdi,rsp
    0x23eb0ad: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23eb0b2: mov    rax,r15
    0x23eb0b5: add    rsp,0x118
    0x23eb0bc: pop    rbx
    0x23eb0bd: pop    r12
    0x23eb0bf: pop    r13
    0x23eb0c1: pop    r14
    0x23eb0c3: pop    r15
    0x23eb0c5: pop    rbp
    0x23eb0c6: ret
    0x23eb0c7: mov    rbx,rax
    0x23eb0ca: mov    rsi,QWORD PTR [rip+0x1723f67]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23eb0d1: add    rsi,0x8
    0x23eb0d5: mov    rdi,rsp
    0x23eb0d8: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23eb0dd: jmp    23eb0e2
    0x23eb0df: mov    rbx,rax
    0x23eb0e2: mov    rdi,r12
    0x23eb0e5: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23eb0ea: mov    rdi,rbx
    0x23eb0ed: call   1f76d40 <_Unwind_Resume@plt>
    0x23eb0f2: mov    rbx,rax
    0x23eb0f5: mov    rdi,rsp
    0x23eb0f8: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23eb0fd: mov    rdi,rbx
    0x23eb100: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23eafa0);
}

// Linux XP2 RVA 0x23eb120
bool Emergency::operator<(const GameEffects::IModifierObject& rhs) const {
    if (rhs.GetTypeId() != GetTypeId()) return rhs.GetTypeId() < GetTypeId();
    const auto& other = static_cast<const Emergency&>(rhs);
    return key < other.key;
}

} // namespace GameEffects::Objects
