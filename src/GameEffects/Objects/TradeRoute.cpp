#include "GameEffects/Objects/TradeRoute.hpp"

#include <bit>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23effa0
TradeRoute::TradeRoute(Simulation::Modifiers::Events::Objects& objects, GameCore::Trade::Manager& routes, const GameCore::Trade::Route& route)
    : ModifierObject(0), objects(objects), routes(routes),
      origin(route.GetOriginCity()), destination(route.GetDestinationCity()) {}

// Linux XP2 RVA 0x23f0080
TradeRoute::TradeRoute(Simulation::Modifiers::Events::Objects& objects, GameCore::Trade::Manager& routes,
                     Simulation::Trade::CityID origin, Simulation::Trade::CityID destination)
    : ModifierObject(0), objects(objects), routes(routes), origin(origin), destination(destination) {}

// Linux XP2 RVA 0x23f0170
Simulation::Modifiers::ObjectTypeId TradeRoute::GetTypeId() const {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x4d1cf52e47106d84ULL, 0xd6f8a74e1fb9e8a8ULL});
}

// Linux XP2 RVA 0x23f0720
bool TradeRoute::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const TradeRoute*>(&other);
    return rhs && origin == rhs->origin && destination == rhs->destination;
}

// Linux XP2 RVA 0x23f0640
bool TradeRoute::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23f07a0
Simulation::Modifiers::Events::Game* TradeRoute::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23f07c0
const Simulation::Modifiers::Events::Game* TradeRoute::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23f07e0
GameCore::Trade::Route* TradeRoute::EditRoute() {
    return routes.EditRoute(origin, destination);
}

// Linux XP2 RVA 0x23f0850
const GameCore::Trade::Route* TradeRoute::GetRoute() const {
    return routes.GetRoute(origin, destination);
}

// Linux XP2 RVA 0x23f08c0
Simulation::Trade::CityID TradeRoute::GetOriginCity() const { return origin; }

// Linux XP2 RVA 0x23f0900
Simulation::Trade::CityID TradeRoute::GetDestinationCity() const { return destination; }

// Linux XP2 RVA 0x23f0940
Simulation::Modifiers::Events::Player* TradeRoute::EditPlayer() { return EditGame()->EditPlayer(origin.owner); }

// Linux XP2 RVA 0x23f0980
const Simulation::Modifiers::Events::Player* TradeRoute::GetPlayer() const { return GetGame()->GameGetPlayer(origin.owner); }

// Linux XP2 RVA 0x23f09c0
GameCore::PlayerTypes TradeRoute::GetPlayerId() const { return GameCore::PlayerTypes(origin.owner); }

// Linux XP2 RVA 0x23f0370
Simulation::Modifiers::Events::ObjectInterface* TradeRoute::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::ITradeRouteInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::TradeRouteInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::GameInterface*>(this);
    if (type == GameEffects::IPlayerInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlayerInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// XP2 pending 0x23f0150
void TradeRoute::Destruct() {
    /* XP2 assembly
    0x23f0150: push   rbx
    0x23f0151: mov    rbx,rdi
    0x23f0154: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23f0159: mov    rdi,rbx
    0x23f015c: pop    rbx
    0x23f015d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23f0150);
}

// XP2 pending 0x23f0190
std::string TradeRoute::GetTypeName() const {
    /* XP2 assembly
    0x23f0190: push   r14
    0x23f0192: push   rbx
    0x23f0193: push   rax
    0x23f0194: mov    rbx,rdi
    0x23f0197: xorps  xmm0,xmm0
    0x23f019a: movups XMMWORD PTR [rbx],xmm0
    0x23f019d: mov    QWORD PTR [rbx+0x10],0x0
    0x23f01a5: lea    r14,[rip+0xab50f7]        # 2ea52a3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfb73>
    0x23f01ac: mov    rdi,r14
    0x23f01af: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23f01b4: mov    rdi,rbx
    0x23f01b7: mov    rsi,r14
    0x23f01ba: mov    rdx,rax
    0x23f01bd: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23f01c2: mov    rax,rbx
    0x23f01c5: add    rsp,0x8
    0x23f01c9: pop    rbx
    0x23f01ca: pop    r14
    0x23f01cc: ret
    */
    ::xp2::unimplemented(0x23f0190);
}

// XP2 pending 0x23f01d0
std::string TradeRoute::GetName() const {
    /* XP2 assembly
    0x23f01d0: push   r15
    0x23f01d2: push   r14
    0x23f01d4: push   r12
    0x23f01d6: push   rbx
    0x23f01d7: sub    rsp,0x58
    0x23f01db: mov    rbx,rsi
    0x23f01de: mov    r14,rdi
    0x23f01e1: lea    rdi,[rbx+0x110]
    0x23f01e8: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x23f01ed: mov    r12,rax
    0x23f01f0: lea    rdi,[rbx+0x118]
    0x23f01f7: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x23f01fc: mov    r15,rax
    0x23f01ff: test   r12,r12
    0x23f0202: je     23f02f6
    0x23f0208: test   r15,r15
    0x23f020b: je     23f02f6
    0x23f0211: mov    rax,QWORD PTR [r12]
    0x23f0215: mov    rdi,r12
    0x23f0218: call   QWORD PTR [rax+0x30]
    0x23f021b: mov    rbx,rax
    0x23f021e: xorps  xmm0,xmm0
    0x23f0221: movaps XMMWORD PTR [rsp],xmm0
    0x23f0225: mov    QWORD PTR [rsp+0x10],0x0
    0x23f022e: mov    rdi,rbx
    0x23f0231: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23f0236: mov    r12,rsp
    0x23f0239: mov    rdi,r12
    0x23f023c: mov    rsi,rbx
    0x23f023f: mov    rdx,rax
    0x23f0242: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23f0247: lea    rsi,[rip+0xa3c516]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x23f024e: mov    rdi,r12
    0x23f0251: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x23f0256: mov    rcx,QWORD PTR [rax+0x10]
    0x23f025a: mov    QWORD PTR [rsp+0x30],rcx
    0x23f025f: movups xmm0,XMMWORD PTR [rax]
    0x23f0262: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f0267: xorps  xmm0,xmm0
    0x23f026a: movups XMMWORD PTR [rax],xmm0
    0x23f026d: mov    QWORD PTR [rax+0x10],0x0
    0x23f0275: mov    rax,QWORD PTR [r15]
    0x23f0278: mov    rdi,r15
    0x23f027b: call   QWORD PTR [rax+0x30]
    0x23f027e: lea    rdi,[rsp+0x20]
    0x23f0283: mov    rsi,rax
    0x23f0286: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x23f028b: mov    rcx,QWORD PTR [rax+0x10]
    0x23f028f: mov    QWORD PTR [rsp+0x50],rcx
    0x23f0294: movups xmm0,XMMWORD PTR [rax]
    0x23f0297: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x23f029c: xorps  xmm0,xmm0
    0x23f029f: movups XMMWORD PTR [rax],xmm0
    0x23f02a2: mov    QWORD PTR [rax+0x10],0x0
    0x23f02aa: lea    rsi,[rip+0xab4f55]        # 2ea5206 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfad6>
    0x23f02b1: lea    rdi,[rsp+0x40]
    0x23f02b6: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x23f02bb: mov    rcx,QWORD PTR [rax+0x10]
    0x23f02bf: mov    QWORD PTR [r14+0x10],rcx
    0x23f02c3: movups xmm0,XMMWORD PTR [rax]
    0x23f02c6: movups XMMWORD PTR [r14],xmm0
    0x23f02ca: xorps  xmm0,xmm0
    0x23f02cd: movups XMMWORD PTR [rax],xmm0
    0x23f02d0: mov    QWORD PTR [rax+0x10],0x0
    0x23f02d8: lea    rdi,[rsp+0x40]
    0x23f02dd: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f02e2: lea    rdi,[rsp+0x20]
    0x23f02e7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f02ec: mov    rdi,rsp
    0x23f02ef: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f02f4: jmp    23f0322
    0x23f02f6: xorps  xmm0,xmm0
    0x23f02f9: movups XMMWORD PTR [r14],xmm0
    0x23f02fd: mov    QWORD PTR [r14+0x10],0x0
    0x23f0305: lea    rbx,[rip+0xab4fb6]        # 2ea52c2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfb92>
    0x23f030c: mov    rdi,rbx
    0x23f030f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23f0314: mov    rdi,r14
    0x23f0317: mov    rsi,rbx
    0x23f031a: mov    rdx,rax
    0x23f031d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23f0322: mov    rax,r14
    0x23f0325: add    rsp,0x58
    0x23f0329: pop    rbx
    0x23f032a: pop    r12
    0x23f032c: pop    r14
    0x23f032e: pop    r15
    0x23f0330: ret
    0x23f0331: mov    rbx,rax
    0x23f0334: lea    rdi,[rsp+0x40]
    0x23f0339: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f033e: jmp    23f0348
    0x23f0340: mov    rbx,rax
    0x23f0343: jmp    23f0352
    0x23f0345: mov    rbx,rax
    0x23f0348: lea    rdi,[rsp+0x20]
    0x23f034d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f0352: mov    rdi,rsp
    0x23f0355: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f035a: mov    rdi,rbx
    0x23f035d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23f01d0);
}

// XP2 pending 0x23f0460
std::string TradeRoute::ToString() const {
    /* XP2 assembly
    0x23f0460: push   rbp
    0x23f0461: push   r15
    0x23f0463: push   r14
    0x23f0465: push   r13
    0x23f0467: push   r12
    0x23f0469: push   rbx
    0x23f046a: sub    rsp,0x118
    0x23f0471: mov    rbx,rsi
    0x23f0474: mov    r15,rdi
    0x23f0477: lea    rdi,[rbx+0x110]
    0x23f047e: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x23f0483: mov    rbp,rax
    0x23f0486: lea    rdi,[rbx+0x118]
    0x23f048d: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x23f0492: mov    r12,rax
    0x23f0495: test   rbp,rbp
    0x23f0498: je     23f05b3
    0x23f049e: test   r12,r12
    0x23f04a1: je     23f05b3
    0x23f04a7: lea    rdi,[rsp+0x80]
    0x23f04af: mov    r13,QWORD PTR [rip+0x172ce02]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23f04b6: lea    rbx,[r13+0x40]
    0x23f04ba: mov    QWORD PTR [rsp+0x10],rbx
    0x23f04bf: lea    r14,[rsp+0x18]
    0x23f04c4: mov    rax,QWORD PTR [rip+0x1727d7d]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23f04cb: lea    rcx,[rax+0x18]
    0x23f04cf: mov    QWORD PTR [rsp],rcx
    0x23f04d3: add    rax,0x40
    0x23f04d7: mov    QWORD PTR [rsp+0x80],rax
    0x23f04df: mov    QWORD PTR [rsp+0x8],0x0
    0x23f04e8: mov    rsi,r14
    0x23f04eb: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23f04f0: mov    QWORD PTR [rsp+0x108],0x0
    0x23f04fc: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23f0501: mov    DWORD PTR [rsp+0x110],eax
    0x23f0508: lea    rax,[r13+0x18]
    0x23f050c: mov    QWORD PTR [rsp],rax
    0x23f0510: add    r13,0x68
    0x23f0514: mov    QWORD PTR [rsp+0x80],r13
    0x23f051c: mov    QWORD PTR [rsp+0x10],rbx
    0x23f0521: mov    rdi,r14
    0x23f0524: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23f0529: mov    rax,QWORD PTR [rip+0x171c7a8]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23f0530: add    rax,0x10
    0x23f0534: mov    QWORD PTR [rsp+0x18],rax
    0x23f0539: xorps  xmm0,xmm0
    0x23f053c: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23f0541: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23f0546: mov    DWORD PTR [rsp+0x78],0x18
    0x23f054e: lea    rdi,[rsp+0x10]
    0x23f0553: lea    rsi,[rip+0xab4ce0]        # 2ea523a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfb0a>
    0x23f055a: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f055f: mov    r13,rax
    0x23f0562: mov    rax,QWORD PTR [rbp+0x0]
    0x23f0566: mov    rdi,rbp
    0x23f0569: call   QWORD PTR [rax+0x30]
    0x23f056c: mov    rdi,r13
    0x23f056f: mov    rsi,rax
    0x23f0572: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f0577: lea    rsi,[rip+0xab4a26]        # 2ea4fa4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf874>
    0x23f057e: mov    rdi,rax
    0x23f0581: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f0586: mov    rbx,rax
    0x23f0589: mov    rax,QWORD PTR [r12]
    0x23f058d: mov    rdi,r12
    0x23f0590: call   QWORD PTR [rax+0x30]
    0x23f0593: mov    rdi,rbx
    0x23f0596: mov    rsi,rax
    0x23f0599: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f059e: mov    rdi,r15
    0x23f05a1: mov    rsi,r14
    0x23f05a4: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23f05a9: mov    rdi,rsp
    0x23f05ac: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23f05b1: jmp    23f05df
    0x23f05b3: xorps  xmm0,xmm0
    0x23f05b6: movups XMMWORD PTR [r15],xmm0
    0x23f05ba: mov    QWORD PTR [r15+0x10],0x0
    0x23f05c2: lea    rbx,[rip+0xab4cf9]        # 2ea52c2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfb92>
    0x23f05c9: mov    rdi,rbx
    0x23f05cc: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23f05d1: mov    rdi,r15
    0x23f05d4: mov    rsi,rbx
    0x23f05d7: mov    rdx,rax
    0x23f05da: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23f05df: mov    rax,r15
    0x23f05e2: add    rsp,0x118
    0x23f05e9: pop    rbx
    0x23f05ea: pop    r12
    0x23f05ec: pop    r13
    0x23f05ee: pop    r14
    0x23f05f0: pop    r15
    0x23f05f2: pop    rbp
    0x23f05f3: ret
    0x23f05f4: mov    rbx,rax
    0x23f05f7: mov    rsi,QWORD PTR [rip+0x171ea3a]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23f05fe: add    rsi,0x8
    0x23f0602: mov    rdi,rsp
    0x23f0605: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23f060a: jmp    23f060f
    0x23f060c: mov    rbx,rax
    0x23f060f: lea    rdi,[rsp+0x80]
    0x23f0617: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23f061c: mov    rdi,rbx
    0x23f061f: call   1f76d40 <_Unwind_Resume@plt>
    0x23f0624: mov    rbx,rax
    0x23f0627: mov    rdi,rsp
    0x23f062a: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23f062f: mov    rdi,rbx
    0x23f0632: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23f0460);
}

// XP2 pending 0x23f0650
bool TradeRoute::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23f0650: push   r15
    0x23f0652: push   r14
    0x23f0654: push   r12
    0x23f0656: push   rbx
    0x23f0657: push   rax
    0x23f0658: mov    rbx,rsi
    0x23f065b: mov    r14,rdi
    0x23f065e: movabs r15,0xd6f8a74e1fb9e8a8
    0x23f0668: movabs r12,0x4d1cf52e47106d84
    0x23f0672: mov    rax,QWORD PTR [rbx]
    0x23f0675: mov    rdi,rbx
    0x23f0678: call   QWORD PTR [rax+0x10]
    0x23f067b: mov    rdi,rax
    0x23f067e: mov    rsi,rdx
    0x23f0681: mov    rdx,r12
    0x23f0684: mov    rcx,r15
    0x23f0687: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f068c: test   al,al
    0x23f068e: je     23f06e4
    0x23f0690: lea    r15,[r14+0x110]
    0x23f0697: lea    r12,[rbx+0x110]
    0x23f069e: mov    rdi,r15
    0x23f06a1: mov    rsi,r12
    0x23f06a4: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23f06a9: mov    ecx,eax
    0x23f06ab: mov    al,0x1
    0x23f06ad: test   cl,cl
    0x23f06af: jne    23f070b
    0x23f06b1: mov    rdi,r15
    0x23f06b4: mov    rsi,r12
    0x23f06b7: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x23f06bc: test   al,al
    0x23f06be: je     23f0709
    0x23f06c0: add    r14,0x118
    0x23f06c7: add    rbx,0x118
    0x23f06ce: mov    rdi,r14
    0x23f06d1: mov    rsi,rbx
    0x23f06d4: add    rsp,0x8
    0x23f06d8: pop    rbx
    0x23f06d9: pop    r12
    0x23f06db: pop    r14
    0x23f06dd: pop    r15
    0x23f06df: jmp    1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23f06e4: mov    rax,QWORD PTR [rbx]
    0x23f06e7: mov    rdi,rbx
    0x23f06ea: call   QWORD PTR [rax+0x10]
    0x23f06ed: mov    rdi,rax
    0x23f06f0: mov    rsi,rdx
    0x23f06f3: mov    rdx,r12
    0x23f06f6: mov    rcx,r15
    0x23f06f9: add    rsp,0x8
    0x23f06fd: pop    rbx
    0x23f06fe: pop    r12
    0x23f0700: pop    r14
    0x23f0702: pop    r15
    0x23f0704: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    0x23f0709: xor    eax,eax
    0x23f070b: add    rsp,0x8
    0x23f070f: pop    rbx
    0x23f0710: pop    r12
    0x23f0712: pop    r14
    0x23f0714: pop    r15
    0x23f0716: ret
    */
    ::xp2::unimplemented(0x23f0650);
}

} // namespace GameEffects::Objects
