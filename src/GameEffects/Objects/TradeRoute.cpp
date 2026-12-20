#include "GameCore/Map/Instance.hpp"
#include "GameEffects/Objects/RouteNames.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"

#include <bit>

namespace Simulation::Modifiers::Events {

std::string RouteName(const Objects& objects, const GameCore::Player::CityID& origin,
                      const GameCore::Player::CityID& destination, const char* suffix, const char* missing) {
    const auto* map = objects.world.grants.game.map_instance;
    auto lookup = [&](const GameCore::Player::CityID& key) -> const GameCore::City::Instance* {
        if (map) return GameCore::City::CManager::GetCity(key, map->build);
        return key.IsValid() && objects.FindPlayer(int(key.GetOwner())) ? objects.FindCity(key) : nullptr;
    };
    const auto* from = lookup(origin);
    const auto* to = lookup(destination);
    if (!from || !to) return missing;
    std::string name = from->GetName();
    name += ", ";
    name += to->GetName();
    name += suffix;
    return name;
}

} // namespace Simulation::Modifiers::Events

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
GameCore::Game::Instance* TradeRoute::EditGame() { return GameCore::Context::Globals::EditGame(); }

Simulation::Initialization::Initializer* TradeRoute::GetInitializer() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23f07c0
const GameCore::Game::Instance* TradeRoute::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x23f07e0
GameCore::Trade::Route* TradeRoute::EditRoute() {
    return routes.EditRoute(origin, destination);
}

// Linux XP2 RVA 0x23f0850
const GameCore::Trade::Route* TradeRoute::GetRoute() const {
    return routes.GetRoute(origin, destination);
}

// Linux XP2 RVA 0x23f08c0
const GameCore::Player::CityID TradeRoute::GetOriginCity() const {
    return {GameCore::PlayerTypes(origin.owner), origin.id};
}

// Linux XP2 RVA 0x23f0900
const GameCore::Player::CityID TradeRoute::GetDestinationCity() const {
    return {GameCore::PlayerTypes(destination.owner), destination.id};
}

// Linux XP2 RVA 0x23f0940
Simulation::Modifiers::Events::Player* TradeRoute::EditPlayer() { return GetInitializer()->EditPlayer(origin.owner); }

// Linux XP2 RVA 0x23f0980
const Simulation::Modifiers::Events::Player* TradeRoute::GetPlayer() const { return GetInitializer()->GameGetPlayer(origin.owner); }

// Linux XP2 RVA 0x23f09c0
GameCore::PlayerTypes TradeRoute::GetPlayerId() const { return GameCore::PlayerTypes(origin.owner); }

// Linux XP2 RVA 0x23f0370
Simulation::Modifiers::Events::ObjectInterface* TradeRoute::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::ITradeRouteInterface::GetInterfaceTypeId()) return static_cast<GameEffects::ITradeRouteInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<GameEffects::IGameInterface*>(this);
    if (type == GameEffects::IPlayerInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlayerInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23f0190
std::string TradeRoute::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_TRADEROUTE";
}

// Linux XP2 RVA 0x23f01d0
std::string TradeRoute::GetName() const {
    return Simulation::Modifiers::Events::RouteName(objects, GetOriginCity(), GetDestinationCity(),
                                                     " TradeRoute", "Unknown Trade Route");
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

// Linux XP2 RVA 0x23f0650
bool TradeRoute::operator<(const GameEffects::IModifierObject& rhs) const {
    if (rhs.GetTypeId() != GetTypeId()) return rhs.GetTypeId() < GetTypeId();
    const auto& other = static_cast<const TradeRoute&>(rhs);
    const auto from = GetOriginCity();
    const auto otherFrom = other.GetOriginCity();
    return from < otherFrom || (from == otherFrom && GetDestinationCity() < other.GetDestinationCity());
}

} // namespace GameEffects::Objects
