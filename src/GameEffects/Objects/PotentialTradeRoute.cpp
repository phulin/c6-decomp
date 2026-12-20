#include "GameEffects/Objects/RouteNames.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Objects/PotentialTradeRoute.hpp"

#include <bit>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ee650
PotentialTradeRoute::PotentialTradeRoute(Simulation::Modifiers::Events::Objects& objects, GameCore::Trade::Manager& routes,
                     Simulation::Trade::CityID origin, Simulation::Trade::CityID destination)
    : ModifierObject(0), objects(objects), routes(routes), origin(origin), destination(destination) {
    temporary = IsTemporary();
}

// Linux XP2 RVA 0x23ee740
Simulation::Modifiers::ObjectTypeId PotentialTradeRoute::GetTypeId() const {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x4c46d4cc46211e2aULL, 0xbc83b3e4ffd129b9ULL});
}

// Linux XP2 RVA 0x23eecf0
bool PotentialTradeRoute::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const PotentialTradeRoute*>(&other);
    return rhs && origin == rhs->origin && destination == rhs->destination;
}

// Linux XP2 RVA 0x23eec10
bool PotentialTradeRoute::IsTemporary() const { return true; }

// Linux XP2 RVA 0x23eed70
GameCore::Game::Instance* PotentialTradeRoute::EditGame() { return GameCore::Context::Globals::EditGame(); }

Simulation::Initialization::Initializer* PotentialTradeRoute::GetInitializer() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23eed90
const GameCore::Game::Instance* PotentialTradeRoute::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x23eedb0
GameCore::Trade::Route* PotentialTradeRoute::EditRoute() {
    return routes.EditTempRoute(origin, destination);
}

// Linux XP2 RVA 0x23eee20
const GameCore::Trade::Route* PotentialTradeRoute::GetRoute() const {
    return routes.GetTempRoute(origin, destination);
}

// Linux XP2 RVA 0x23eee90
const GameCore::Player::CityID PotentialTradeRoute::GetOriginCity() const {
    return {GameCore::PlayerTypes(origin.owner), origin.id};
}

// Linux XP2 RVA 0x23eeed0
const GameCore::Player::CityID PotentialTradeRoute::GetDestinationCity() const {
    return {GameCore::PlayerTypes(destination.owner), destination.id};
}

// Linux XP2 RVA 0x23eef10
Simulation::Modifiers::Events::Player* PotentialTradeRoute::EditPlayer() { return GetInitializer()->EditPlayer(origin.owner); }

// Linux XP2 RVA 0x23eef50
const Simulation::Modifiers::Events::Player* PotentialTradeRoute::GetPlayer() const { return GetInitializer()->GameGetPlayer(origin.owner); }

// Linux XP2 RVA 0x23eef90
GameCore::PlayerTypes PotentialTradeRoute::GetPlayerId() const { return GameCore::PlayerTypes(origin.owner); }

// Linux XP2 RVA 0x23ee940
Simulation::Modifiers::Events::ObjectInterface* PotentialTradeRoute::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::ITradeRouteInterface::GetInterfaceTypeId()) return static_cast<GameEffects::ITradeRouteInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<GameEffects::IGameInterface*>(this);
    if (type == GameEffects::IPlayerInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlayerInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23ee760
std::string PotentialTradeRoute::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_POTENTIAL_TRADEROUTE";
}

// Linux XP2 RVA 0x23ee7a0
std::string PotentialTradeRoute::GetName() const {
    return Simulation::Modifiers::Events::RouteName(objects, GetOriginCity(), GetDestinationCity(),
                                                     " Potential TradeRoute", "Unknown Potential Trade Route");
}

// XP2 pending 0x23eea30
std::string PotentialTradeRoute::ToString() const {
    /* XP2 assembly
    0x23eea30: push   rbp
    0x23eea31: push   r15
    0x23eea33: push   r14
    0x23eea35: push   r13
    0x23eea37: push   r12
    0x23eea39: push   rbx
    0x23eea3a: sub    rsp,0x118
    0x23eea41: mov    rbx,rsi
    0x23eea44: mov    r15,rdi
    0x23eea47: lea    rdi,[rbx+0x110]
    0x23eea4e: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x23eea53: mov    rbp,rax
    0x23eea56: lea    rdi,[rbx+0x118]
    0x23eea5d: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x23eea62: mov    r12,rax
    0x23eea65: test   rbp,rbp
    0x23eea68: je     23eeb83
    0x23eea6e: test   r12,r12
    0x23eea71: je     23eeb83
    0x23eea77: lea    rdi,[rsp+0x80]
    0x23eea7f: mov    r13,QWORD PTR [rip+0x172e832]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23eea86: lea    rbx,[r13+0x40]
    0x23eea8a: mov    QWORD PTR [rsp+0x10],rbx
    0x23eea8f: lea    r14,[rsp+0x18]
    0x23eea94: mov    rax,QWORD PTR [rip+0x17297ad]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23eea9b: lea    rcx,[rax+0x18]
    0x23eea9f: mov    QWORD PTR [rsp],rcx
    0x23eeaa3: add    rax,0x40
    0x23eeaa7: mov    QWORD PTR [rsp+0x80],rax
    0x23eeaaf: mov    QWORD PTR [rsp+0x8],0x0
    0x23eeab8: mov    rsi,r14
    0x23eeabb: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23eeac0: mov    QWORD PTR [rsp+0x108],0x0
    0x23eeacc: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23eead1: mov    DWORD PTR [rsp+0x110],eax
    0x23eead8: lea    rax,[r13+0x18]
    0x23eeadc: mov    QWORD PTR [rsp],rax
    0x23eeae0: add    r13,0x68
    0x23eeae4: mov    QWORD PTR [rsp+0x80],r13
    0x23eeaec: mov    QWORD PTR [rsp+0x10],rbx
    0x23eeaf1: mov    rdi,r14
    0x23eeaf4: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23eeaf9: mov    rax,QWORD PTR [rip+0x171e1d8]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23eeb00: add    rax,0x10
    0x23eeb04: mov    QWORD PTR [rsp+0x18],rax
    0x23eeb09: xorps  xmm0,xmm0
    0x23eeb0c: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23eeb11: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23eeb16: mov    DWORD PTR [rsp+0x78],0x18
    0x23eeb1e: lea    rdi,[rsp+0x10]
    0x23eeb23: lea    rsi,[rip+0xab6706]        # 2ea5230 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfb00>
    0x23eeb2a: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23eeb2f: mov    r13,rax
    0x23eeb32: mov    rax,QWORD PTR [rbp+0x0]
    0x23eeb36: mov    rdi,rbp
    0x23eeb39: call   QWORD PTR [rax+0x30]
    0x23eeb3c: mov    rdi,r13
    0x23eeb3f: mov    rsi,rax
    0x23eeb42: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23eeb47: lea    rsi,[rip+0xab6456]        # 2ea4fa4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf874>
    0x23eeb4e: mov    rdi,rax
    0x23eeb51: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23eeb56: mov    rbx,rax
    0x23eeb59: mov    rax,QWORD PTR [r12]
    0x23eeb5d: mov    rdi,r12
    0x23eeb60: call   QWORD PTR [rax+0x30]
    0x23eeb63: mov    rdi,rbx
    0x23eeb66: mov    rsi,rax
    0x23eeb69: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23eeb6e: mov    rdi,r15
    0x23eeb71: mov    rsi,r14
    0x23eeb74: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23eeb79: mov    rdi,rsp
    0x23eeb7c: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23eeb81: jmp    23eebaf
    0x23eeb83: xorps  xmm0,xmm0
    0x23eeb86: movups XMMWORD PTR [r15],xmm0
    0x23eeb8a: mov    QWORD PTR [r15+0x10],0x0
    0x23eeb92: lea    rbx,[rip+0xab6679]        # 2ea5212 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfae2>
    0x23eeb99: mov    rdi,rbx
    0x23eeb9c: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23eeba1: mov    rdi,r15
    0x23eeba4: mov    rsi,rbx
    0x23eeba7: mov    rdx,rax
    0x23eebaa: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23eebaf: mov    rax,r15
    0x23eebb2: add    rsp,0x118
    0x23eebb9: pop    rbx
    0x23eebba: pop    r12
    0x23eebbc: pop    r13
    0x23eebbe: pop    r14
    0x23eebc0: pop    r15
    0x23eebc2: pop    rbp
    0x23eebc3: ret
    0x23eebc4: mov    rbx,rax
    0x23eebc7: mov    rsi,QWORD PTR [rip+0x172046a]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23eebce: add    rsi,0x8
    0x23eebd2: mov    rdi,rsp
    0x23eebd5: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23eebda: jmp    23eebdf
    0x23eebdc: mov    rbx,rax
    0x23eebdf: lea    rdi,[rsp+0x80]
    0x23eebe7: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23eebec: mov    rdi,rbx
    0x23eebef: call   1f76d40 <_Unwind_Resume@plt>
    0x23eebf4: mov    rbx,rax
    0x23eebf7: mov    rdi,rsp
    0x23eebfa: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23eebff: mov    rdi,rbx
    0x23eec02: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23eea30);
}

// Linux XP2 RVA 0x23eec20
bool PotentialTradeRoute::operator<(const GameEffects::IModifierObject& rhs) const {
    if (rhs.GetTypeId() != GetTypeId()) return rhs.GetTypeId() < GetTypeId();
    const auto& other = static_cast<const PotentialTradeRoute&>(rhs);
    const auto from = GetOriginCity();
    const auto otherFrom = other.GetOriginCity();
    return from < otherFrom || (from == otherFrom && GetDestinationCity() < other.GetDestinationCity());
}

} // namespace GameEffects::Objects
