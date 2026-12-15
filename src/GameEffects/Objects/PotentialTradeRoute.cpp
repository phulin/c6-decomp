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
Simulation::Modifiers::Events::Game* PotentialTradeRoute::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23eed90
const Simulation::Modifiers::Events::Game* PotentialTradeRoute::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23eedb0
GameCore::Trade::Route* PotentialTradeRoute::EditRoute() {
    return routes.EditTempRoute(origin, destination);
}

// Linux XP2 RVA 0x23eee20
const GameCore::Trade::Route* PotentialTradeRoute::GetRoute() const {
    return routes.GetTempRoute(origin, destination);
}

// Linux XP2 RVA 0x23eee90
Simulation::Trade::CityID PotentialTradeRoute::GetOriginCity() const { return origin; }

// Linux XP2 RVA 0x23eeed0
Simulation::Trade::CityID PotentialTradeRoute::GetDestinationCity() const { return destination; }

// Linux XP2 RVA 0x23eef10
Simulation::Modifiers::Events::Player* PotentialTradeRoute::EditPlayer() { return EditGame()->EditPlayer(origin.owner); }

// Linux XP2 RVA 0x23eef50
const Simulation::Modifiers::Events::Player* PotentialTradeRoute::GetPlayer() const { return GetGame()->GameGetPlayer(origin.owner); }

// Linux XP2 RVA 0x23eef90
GameCore::PlayerTypes PotentialTradeRoute::GetPlayerId() const { return GameCore::PlayerTypes(origin.owner); }

// Linux XP2 RVA 0x23ee940
Simulation::Modifiers::Events::ObjectInterface* PotentialTradeRoute::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::ITradeRouteInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::TradeRouteInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::GameInterface*>(this);
    if (type == GameEffects::IPlayerInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlayerInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// XP2 pending 0x23ee720
void PotentialTradeRoute::Destruct() {
    /* XP2 assembly
    0x23ee720: push   rbx
    0x23ee721: mov    rbx,rdi
    0x23ee724: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23ee729: mov    rdi,rbx
    0x23ee72c: pop    rbx
    0x23ee72d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23ee720);
}

// XP2 pending 0x23ee760
std::string PotentialTradeRoute::GetTypeName() const {
    /* XP2 assembly
    0x23ee760: push   r14
    0x23ee762: push   rbx
    0x23ee763: push   rax
    0x23ee764: mov    rbx,rdi
    0x23ee767: xorps  xmm0,xmm0
    0x23ee76a: movups XMMWORD PTR [rbx],xmm0
    0x23ee76d: mov    QWORD PTR [rbx+0x10],0x0
    0x23ee775: lea    r14,[rip+0xab6a57]        # 2ea51d3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfaa3>
    0x23ee77c: mov    rdi,r14
    0x23ee77f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ee784: mov    rdi,rbx
    0x23ee787: mov    rsi,r14
    0x23ee78a: mov    rdx,rax
    0x23ee78d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ee792: mov    rax,rbx
    0x23ee795: add    rsp,0x8
    0x23ee799: pop    rbx
    0x23ee79a: pop    r14
    0x23ee79c: ret
    */
    ::xp2::unimplemented(0x23ee760);
}

// XP2 pending 0x23ee7a0
std::string PotentialTradeRoute::GetName() const {
    /* XP2 assembly
    0x23ee7a0: push   r15
    0x23ee7a2: push   r14
    0x23ee7a4: push   r12
    0x23ee7a6: push   rbx
    0x23ee7a7: sub    rsp,0x58
    0x23ee7ab: mov    rbx,rsi
    0x23ee7ae: mov    r14,rdi
    0x23ee7b1: lea    rdi,[rbx+0x110]
    0x23ee7b8: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x23ee7bd: mov    r12,rax
    0x23ee7c0: lea    rdi,[rbx+0x118]
    0x23ee7c7: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x23ee7cc: mov    r15,rax
    0x23ee7cf: test   r12,r12
    0x23ee7d2: je     23ee8c6
    0x23ee7d8: test   r15,r15
    0x23ee7db: je     23ee8c6
    0x23ee7e1: mov    rax,QWORD PTR [r12]
    0x23ee7e5: mov    rdi,r12
    0x23ee7e8: call   QWORD PTR [rax+0x30]
    0x23ee7eb: mov    rbx,rax
    0x23ee7ee: xorps  xmm0,xmm0
    0x23ee7f1: movaps XMMWORD PTR [rsp],xmm0
    0x23ee7f5: mov    QWORD PTR [rsp+0x10],0x0
    0x23ee7fe: mov    rdi,rbx
    0x23ee801: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ee806: mov    r12,rsp
    0x23ee809: mov    rdi,r12
    0x23ee80c: mov    rsi,rbx
    0x23ee80f: mov    rdx,rax
    0x23ee812: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ee817: lea    rsi,[rip+0xa3df46]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x23ee81e: mov    rdi,r12
    0x23ee821: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x23ee826: mov    rcx,QWORD PTR [rax+0x10]
    0x23ee82a: mov    QWORD PTR [rsp+0x30],rcx
    0x23ee82f: movups xmm0,XMMWORD PTR [rax]
    0x23ee832: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23ee837: xorps  xmm0,xmm0
    0x23ee83a: movups XMMWORD PTR [rax],xmm0
    0x23ee83d: mov    QWORD PTR [rax+0x10],0x0
    0x23ee845: mov    rax,QWORD PTR [r15]
    0x23ee848: mov    rdi,r15
    0x23ee84b: call   QWORD PTR [rax+0x30]
    0x23ee84e: lea    rdi,[rsp+0x20]
    0x23ee853: mov    rsi,rax
    0x23ee856: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x23ee85b: mov    rcx,QWORD PTR [rax+0x10]
    0x23ee85f: mov    QWORD PTR [rsp+0x50],rcx
    0x23ee864: movups xmm0,XMMWORD PTR [rax]
    0x23ee867: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x23ee86c: xorps  xmm0,xmm0
    0x23ee86f: movups XMMWORD PTR [rax],xmm0
    0x23ee872: mov    QWORD PTR [rax+0x10],0x0
    0x23ee87a: lea    rsi,[rip+0xab697b]        # 2ea51fc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfacc>
    0x23ee881: lea    rdi,[rsp+0x40]
    0x23ee886: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x23ee88b: mov    rcx,QWORD PTR [rax+0x10]
    0x23ee88f: mov    QWORD PTR [r14+0x10],rcx
    0x23ee893: movups xmm0,XMMWORD PTR [rax]
    0x23ee896: movups XMMWORD PTR [r14],xmm0
    0x23ee89a: xorps  xmm0,xmm0
    0x23ee89d: movups XMMWORD PTR [rax],xmm0
    0x23ee8a0: mov    QWORD PTR [rax+0x10],0x0
    0x23ee8a8: lea    rdi,[rsp+0x40]
    0x23ee8ad: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23ee8b2: lea    rdi,[rsp+0x20]
    0x23ee8b7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23ee8bc: mov    rdi,rsp
    0x23ee8bf: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23ee8c4: jmp    23ee8f2
    0x23ee8c6: xorps  xmm0,xmm0
    0x23ee8c9: movups XMMWORD PTR [r14],xmm0
    0x23ee8cd: mov    QWORD PTR [r14+0x10],0x0
    0x23ee8d5: lea    rbx,[rip+0xab6936]        # 2ea5212 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfae2>
    0x23ee8dc: mov    rdi,rbx
    0x23ee8df: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ee8e4: mov    rdi,r14
    0x23ee8e7: mov    rsi,rbx
    0x23ee8ea: mov    rdx,rax
    0x23ee8ed: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ee8f2: mov    rax,r14
    0x23ee8f5: add    rsp,0x58
    0x23ee8f9: pop    rbx
    0x23ee8fa: pop    r12
    0x23ee8fc: pop    r14
    0x23ee8fe: pop    r15
    0x23ee900: ret
    0x23ee901: mov    rbx,rax
    0x23ee904: lea    rdi,[rsp+0x40]
    0x23ee909: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23ee90e: jmp    23ee918
    0x23ee910: mov    rbx,rax
    0x23ee913: jmp    23ee922
    0x23ee915: mov    rbx,rax
    0x23ee918: lea    rdi,[rsp+0x20]
    0x23ee91d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23ee922: mov    rdi,rsp
    0x23ee925: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23ee92a: mov    rdi,rbx
    0x23ee92d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23ee7a0);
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

// XP2 pending 0x23eec20
bool PotentialTradeRoute::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23eec20: push   r15
    0x23eec22: push   r14
    0x23eec24: push   r12
    0x23eec26: push   rbx
    0x23eec27: push   rax
    0x23eec28: mov    rbx,rsi
    0x23eec2b: mov    r14,rdi
    0x23eec2e: movabs r15,0xbc83b3e4ffd129b9
    0x23eec38: movabs r12,0x4c46d4cc46211e2a
    0x23eec42: mov    rax,QWORD PTR [rbx]
    0x23eec45: mov    rdi,rbx
    0x23eec48: call   QWORD PTR [rax+0x10]
    0x23eec4b: mov    rdi,rax
    0x23eec4e: mov    rsi,rdx
    0x23eec51: mov    rdx,r12
    0x23eec54: mov    rcx,r15
    0x23eec57: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23eec5c: test   al,al
    0x23eec5e: je     23eecb4
    0x23eec60: lea    r15,[r14+0x110]
    0x23eec67: lea    r12,[rbx+0x110]
    0x23eec6e: mov    rdi,r15
    0x23eec71: mov    rsi,r12
    0x23eec74: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23eec79: mov    ecx,eax
    0x23eec7b: mov    al,0x1
    0x23eec7d: test   cl,cl
    0x23eec7f: jne    23eecdb
    0x23eec81: mov    rdi,r15
    0x23eec84: mov    rsi,r12
    0x23eec87: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x23eec8c: test   al,al
    0x23eec8e: je     23eecd9
    0x23eec90: add    r14,0x118
    0x23eec97: add    rbx,0x118
    0x23eec9e: mov    rdi,r14
    0x23eeca1: mov    rsi,rbx
    0x23eeca4: add    rsp,0x8
    0x23eeca8: pop    rbx
    0x23eeca9: pop    r12
    0x23eecab: pop    r14
    0x23eecad: pop    r15
    0x23eecaf: jmp    1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23eecb4: mov    rax,QWORD PTR [rbx]
    0x23eecb7: mov    rdi,rbx
    0x23eecba: call   QWORD PTR [rax+0x10]
    0x23eecbd: mov    rdi,rax
    0x23eecc0: mov    rsi,rdx
    0x23eecc3: mov    rdx,r12
    0x23eecc6: mov    rcx,r15
    0x23eecc9: add    rsp,0x8
    0x23eeccd: pop    rbx
    0x23eecce: pop    r12
    0x23eecd0: pop    r14
    0x23eecd2: pop    r15
    0x23eecd4: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    0x23eecd9: xor    eax,eax
    0x23eecdb: add    rsp,0x8
    0x23eecdf: pop    rbx
    0x23eece0: pop    r12
    0x23eece2: pop    r14
    0x23eece4: pop    r15
    0x23eece6: ret
    */
    ::xp2::unimplemented(0x23eec20);
}

} // namespace GameEffects::Objects
