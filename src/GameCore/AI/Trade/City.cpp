#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/Trade/City.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Quests/Upkeep.hpp"

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x1ff1df0
City& City::operator=(const City&) = default;

// Linux XP2 RVA 0x20f3740
City::const_iterator City::begin() const { return m_tradeConnectedCities.begin(); }

// Linux XP2 RVA 0x20f3750
City::const_iterator City::end() const { return m_tradeConnectedCities.end(); }

// XP2 pending 0x21b48e0
AutoVariableString City::toString() const {
    /* XP2 assembly
    0x21b48e0: push   r15
    0x21b48e2: push   r14
    0x21b48e4: push   rbx
    0x21b48e5: sub    rsp,0x20
    0x21b48e9: mov    rbx,rsi
    0x21b48ec: mov    r14,rdi
    0x21b48ef: mov    r15,rsp
    0x21b48f2: mov    rdi,r15
    0x21b48f5: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x21b48fa: mov    esi,0x100
    0x21b48ff: mov    rdi,r15
    0x21b4902: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x21b4907: mov    edx,DWORD PTR [rbx+0x8]
    0x21b490a: lea    rsi,[rip+0xc7d71b]        # 2e3202c <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*)>+0x3c>
    0x21b4911: mov    rdi,rsp
    0x21b4914: xor    eax,eax
    0x21b4916: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x21b491b: lea    rsi,[rip+0xc48430]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x21b4922: mov    rdi,r14
    0x21b4925: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21b492a: mov    rdi,rsp
    0x21b492d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b4932: mov    rax,r14
    0x21b4935: add    rsp,0x20
    0x21b4939: pop    rbx
    0x21b493a: pop    r14
    0x21b493c: pop    r15
    0x21b493e: ret
    0x21b493f: mov    rbx,rax
    0x21b4942: mov    rdi,rsp
    0x21b4945: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b494a: mov    rdi,rbx
    0x21b494d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21b48e0);
}

// Linux XP2 RVA 0x21b49d0
City::City() : m_city(nullptr), m_curTradeRoutes(0), m_curTradeUnits(0) {}

// Linux XP2 RVA 0x21b4a10
City::~City() = default;

// Linux XP2 RVA 0x21b4a30
void City::Initialize(GameCore::City::Instance * city) { this->m_city = city; }

// Linux XP2 RVA 0x21b4a40
void City::Update(const Simulation::Initialization::Initializer& game) {
    // Each predicate owns its observation until its algorithm finishes.
    struct FindConnection {
        CityKnowledge known;
        // Linux XP2 RVA 0x21b5ec0
        bool operator()(const CityTradeConnection& item) const { return item.TradeCity == known.GetId(); }
        // Linux XP2 RVA 0x21b4e80
        ~FindConnection() = default;
    };
    struct RemoveConnection {
        CityKnowledge known;
        // Linux XP2 RVA 0x21b5ef0
        bool operator()(const CityTradeConnection& item) const { return item.TradeCity == known.GetId(); }
        // Linux XP2 RVA 0x21b4f20
        ~RemoveConnection() = default;
    };
    const auto* player = game.GetPlayer(m_city->GetOwner());
    if (!player || !player->external_targets || !game.visibility) return;
    const auto* active = player->active_upkeep();
    if (!active || !active->trade) return;
    auto& manager = active->trade->manager;
    const auto& cities = player->GetTargets().GetKnowledgeBase().GetKnownCities();
    const auto& visibility = game.visibility->GetVisibility(player->GetID());
    const auto& origin = m_city->GetLocation();
    const bool limited = m_tradeConnectedCities.size() != 0;
    int checks = 0;
    for (const auto& known : cities) {
        auto connection = m_tradeConnectedCities.begin();
        {
            const FindConnection matches{known};
            connection = std::find_if(connection, m_tradeConnectedCities.end(), std::cref(matches));
        }
        const auto id = known.GetId();
        if (std::find(m_knownFailedConnections.begin(), m_knownFailedConnections.end(), id)
            != m_knownFailedConnections.end()) continue;
        const Simulation::Trade::CityID key{int(id.GetOwner()), id.GetID()};
        if (connection != m_tradeConnectedCities.end()) {
            if (int(known.GetOwner()) == m_city->GetOwner() && key != m_city->key && !connection->RailConnection) {
                if (manager.BestPathConnectingValue(m_city->key, key) >= 5) {
                    connection->RailConnection = true;
                    connection->RailValue = 0;
                } else {
                    const auto population = std::max(m_city->city.GetPopulation(), known.GetPopulation());
                    connection->RailValue = int(unsigned(population) * 100);
                }
            }
            continue;
        }
        const auto* destination = player->roster->player.world.Find(key);
        if (!destination) {
            const RemoveConnection missing{known};
            auto tail = std::remove_if(m_tradeConnectedCities.begin(), m_tradeConnectedCities.end(), std::cref(missing));
            while (tail != m_tradeConnectedCities.end()) m_tradeConnectedCities.erase(m_tradeConnectedCities.end() - 1);
            continue;
        }
        if (destination == m_city || !visibility.IsRevealed(destination->GetLocation())) continue;
        // The first pass is unlimited. Later passes count both successes and failures.
        if (limited && checks++ >= PATH_CHECKS_PER_TURN) continue;
        if (manager.PathFinders().TestPath(manager, player->GetID(), origin, destination->GetLocation(), 1, nullptr))
            m_tradeConnectedCities.emplace_back(id);
        else
            m_knownFailedConnections.push_back(id);
    }
    if (!checks) m_knownFailedConnections.clear();
}

// XP2 pending 0x21b4f30
bool City::HasAvailableTradeRoute() const {
    /* XP2 assembly
    0x21b4f30: push   r15
    0x21b4f32: push   r14
    0x21b4f34: push   rbx
    0x21b4f35: mov    rbx,rdi
    0x21b4f38: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x21b4f3d: mov    r14,rax
    0x21b4f40: mov    rdi,QWORD PTR [rbx]
    0x21b4f43: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21b4f48: mov    edi,eax
    0x21b4f4a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21b4f4f: mov    r15,rax
    0x21b4f52: add    rbx,0x10
    0x21b4f56: mov    rdi,rbx
    0x21b4f59: call   1f7c150 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b4f5e: cmp    eax,0x2
    0x21b4f61: jb     21b4f8e
    0x21b4f63: mov    rdi,r15
    0x21b4f66: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21b4f6b: mov    rdi,r14
    0x21b4f6e: mov    esi,eax
    0x21b4f70: call   1e665a0 <GameCore::Trade::Manager::CountOutgoingRoutes(GameCore::PlayerTypes) const@plt>
    0x21b4f75: mov    ebx,eax
    0x21b4f77: mov    rdi,r15
    0x21b4f7a: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x21b4f7f: mov    rdi,rax
    0x21b4f82: call   1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x21b4f87: cmp    ebx,eax
    0x21b4f89: setl   al
    0x21b4f8c: jmp    21b4f90
    0x21b4f8e: xor    eax,eax
    0x21b4f90: pop    rbx
    0x21b4f91: pop    r14
    0x21b4f93: pop    r15
    0x21b4f95: ret
    */
    xp2::unimplemented(0x21b4f30);
}

// Linux XP2 RVA 0x21b4fa0
bool City::HasTradePathTo(const GameCore::Player::CityID & city) const {
    return std::any_of(begin(), end(),
        // Linux XP2 RVA 0x21b5f20
        [city](const CityTradeConnection& connection) { return connection.TradeCity == city; });
}

// Linux XP2 RVA 0x21b5020
void City::StartTradeRouteFrom(const GameCore::Player::CityID& origin, const GameCore::Player::CityID&) {
    if (origin == m_city->GetComponentID()) m_curTradeRoutes = int(unsigned(m_curTradeRoutes) + 1);
}

// Linux XP2 RVA 0x21b5060
void City::EndTradeRouteFrom(const GameCore::Player::Instance*, const GameCore::Player::Instance*,
                             GameCore::Player::CityID cityID) {
    if (m_city && m_city->GetComponentID() == cityID) m_curTradeRoutes = int(unsigned(m_curTradeRoutes) - 1);
}

} // namespace GameCore::AI::Trade

namespace Serialization {

// Linux XP2 RVA 0x21b4620
OStream& operator<<(OStream& out, const GameCore::AI::Trade::City& trade) {
    using Simulation::MessageStream::Write;
    if (!trade.m_city) throw std::logic_error("unbound city trade archive");
    Write(out.bytes, 3);
    Write(out.bytes, trade.m_city->GetComponentID());
    Write(out.bytes, trade.m_curTradeRoutes);
    Write(out.bytes, trade.m_curTradeUnits);
    Write(out.bytes, trade.m_tradeConnectedCities.size());
    for (const auto& connection : trade.m_tradeConnectedCities) out << connection;
    Write(out.bytes, trade.m_knownFailedConnections.size());
    for (const auto& id : trade.m_knownFailedConnections) Write(out.bytes, id);
    return out;
}

// Linux XP2 RVA 0x21b46a0
IStream& operator>>(IStream& in, GameCore::AI::Trade::City& trade) {
    using Simulation::MessageStream::Read;
    if (!in.cities) throw std::logic_error("missing city roster for trade archive");
    int version;
    Read(in.bytes, version);
    if (version != 3) throw std::runtime_error("unsupported AI city trade version");
    GameCore::Player::CityID id;
    Read(in.bytes, id);
    trade.m_city = id.IsValid() ? in.cities->Find({int(id.GetOwner()), id.GetID()}) : nullptr;
    Read(in.bytes, trade.m_curTradeRoutes);
    Read(in.bytes, trade.m_curTradeUnits);
    unsigned count;
    trade.m_tradeConnectedCities.clear();
    Read(in.bytes, count);
    trade.m_tradeConnectedCities.reserve(count);
    for (unsigned i = 0; i < count; ++i) in >> trade.m_tradeConnectedCities.emplace_back();
    trade.m_knownFailedConnections.clear();
    Read(in.bytes, count);
    trade.m_knownFailedConnections.reserve(count);
    for (unsigned i = 0; i < count; ++i) Read(in.bytes, trade.m_knownFailedConnections.emplace_back());
    return in;
}

} // namespace Serialization

namespace GameCore::AI::Trade {

int City::currentRoutes() const { return m_curTradeRoutes; }

} // namespace GameCore::AI::Trade
