#include "GameCore/Player/Trade.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/EventManager.hpp"

#include <algorithm>

namespace GameCore::City {

// Linux XP2 RVA 0x28c79d0
Trade::Trade() { m_vbConstructedTradingPosts.resize(64); }

// Linux XP2 RVA 0x20e0370
Trade::Trade(const Trade&) = default;

// Linux XP2 RVA 0x28b3840
Trade& Trade::operator=(const Trade&) = default;

// Linux XP2 RVA 0x28c7c20
Trade::~Trade() = default;

Trade::Trade(Simulation::Trade::CityID id, int location, int yields) : Trade() {
    key = id;
    plot = location;
    InitializeLists(yields);
}

// Linux XP2 RVA 0x28c77e0
void Trade::InitializeLists(int yields) {
    m_axFlatYieldBonusToOthersForDomestic.resize(yields);
    m_axFlatYieldBonusToOthers.resize(yields);
    m_axFlatYieldBonusFromOthers.resize(yields);
    m_axFlatYieldBonusForDomestic.resize(yields);
    m_axFlatYieldBonusForInternational.resize(yields);
    m_axYieldPerLocalBonusResourceForDomestic.resize(yields);
    m_axYieldPerLocalBonusResourceForInternational.resize(yields);
    m_axYieldPerDestinationLuxuryResourceForInternational.resize(yields);
    m_axYieldPerDestinationStrategicResourceForDomestic.resize(yields);
    m_axYieldPerDestinationStrategicResourceForInternational.resize(yields);
    m_axYieldFromForeignRoutesPassingThrough.resize(yields);
    m_axYieldPerLocalLuxuryResourceForInternational.resize(yields);
    m_axYieldPerLocalStrategicResourceForInternational.resize(yields);
    m_axYieldPerMajorTradePartner.resize(yields);
}

// Linux XP2 RVA 0x28c7ce0
void Trade::Initialize(Instance* parent, int yields) {
    m_pCity = parent;
    key = parent->key;
    InitializeLists(yields);
}

// Linux XP2 RVA 0x28c8b10
const Instance& Trade::GetCity() const { return *m_pCity; }

Simulation::Trade::CityID Trade::CityKey() const {
    return m_pCity.IsNULL() ? key : GetCity().key;
}

bool Trade::IsDelayedDeath() const {
    return m_pCity.IsNULL() ? delayed_death : GetCity().IsDelayedDeath();
}

// Linux XP2 RVA 0x28c8770
FixedPoint Trade::GetYieldFromForeignRoutesPassingThrough(YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    if (index >= m_axYieldFromForeignRoutesPassingThrough.size()) return {};
    auto amount = m_axYieldFromForeignRoutesPassingThrough[index];
    amount *= FixedPoint{GetNumForeignRoutesPassingThrough()};
    return amount;
}

// Linux XP2 RVA 0x28c7d80
void Trade::IterateIncomingRoutes(const GameCore::Trade::Manager* game, const std::function<void(const GameCore::Trade::Route&)>& visit) const {
    if (game) game->IterateIncomingRoutes(CityKey(), visit);
}

// Linux XP2 RVA 0x28c7de0
int Trade::CountOutgoingRoutes(const GameCore::Trade::Manager* game) const {
    return game ? game->CountOutgoingRoutes(CityKey()) : 0;
}

// Linux XP2 RVA 0x28c7e30
int Trade::CountIncomingRoutes(const GameCore::Trade::Manager* game) const {
    return game ? game->CountIncomingRoutes(CityKey()) : 0;
}

// Linux XP2 RVA 0x28c7e80
FixedPoint Trade::GetFlatYieldBonusToOthersForDomestic(YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_axFlatYieldBonusToOthersForDomestic.size() ? m_axFlatYieldBonusToOthersForDomestic[index] : FixedPoint{};
}

// Linux XP2 RVA 0x28c7ed0
void Trade::ChangeFlatYieldBonusToOthersForDomestic(YieldTypes yield, FixedPoint delta) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axFlatYieldBonusToOthersForDomestic.size())
        m_axFlatYieldBonusToOthersForDomestic[index] += delta;
}

// Linux XP2 RVA 0x28c7f10
FixedPoint Trade::GetFlatYieldBonusToOthers(YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_axFlatYieldBonusToOthers.size() ? m_axFlatYieldBonusToOthers[index] : FixedPoint{};
}

// Linux XP2 RVA 0x28c7f60
void Trade::ChangeFlatYieldBonusToOthers(YieldTypes yield, FixedPoint delta) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axFlatYieldBonusToOthers.size())
        m_axFlatYieldBonusToOthers[index] += delta;
}

// Linux XP2 RVA 0x28c7fa0
FixedPoint Trade::GetFlatYieldBonusFromOthers(YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_axFlatYieldBonusFromOthers.size() ? m_axFlatYieldBonusFromOthers[index] : FixedPoint{};
}

// Linux XP2 RVA 0x28c7ff0
void Trade::ChangeFlatYieldBonusFromOthers(YieldTypes yield, FixedPoint delta) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axFlatYieldBonusFromOthers.size())
        m_axFlatYieldBonusFromOthers[index] += delta;
}

// Linux XP2 RVA 0x28c8030
FixedPoint Trade::GetFlatYieldBonusForDomestic(YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_axFlatYieldBonusForDomestic.size() ? m_axFlatYieldBonusForDomestic[index] : FixedPoint{};
}

// Linux XP2 RVA 0x28c8080
void Trade::ChangeFlatYieldBonusForDomestic(YieldTypes yield, FixedPoint delta) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axFlatYieldBonusForDomestic.size())
        m_axFlatYieldBonusForDomestic[index] += delta;
}

// Linux XP2 RVA 0x28c80c0
FixedPoint Trade::GetFlatYieldBonusForInternational(YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_axFlatYieldBonusForInternational.size() ? m_axFlatYieldBonusForInternational[index] : FixedPoint{};
}

// Linux XP2 RVA 0x28c8110
void Trade::ChangeFlatYieldBonusForInternational(YieldTypes yield, FixedPoint delta) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axFlatYieldBonusForInternational.size())
        m_axFlatYieldBonusForInternational[index] += delta;
}

// Linux XP2 RVA 0x28c8150
FixedPoint Trade::GetYieldPerLocalBonusResourceForDomestic(YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_axYieldPerLocalBonusResourceForDomestic.size() ? m_axYieldPerLocalBonusResourceForDomestic[index] : FixedPoint{};
}

// Linux XP2 RVA 0x28c81a0
void Trade::ChangeYieldPerLocalBonusResourceForDomestic(YieldTypes yield, FixedPoint delta) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axYieldPerLocalBonusResourceForDomestic.size())
        m_axYieldPerLocalBonusResourceForDomestic[index] += delta;
}

// Linux XP2 RVA 0x28c81e0
FixedPoint Trade::GetYieldPerLocalBonusResourceForInternational(YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_axYieldPerLocalBonusResourceForInternational.size() ? m_axYieldPerLocalBonusResourceForInternational[index] : FixedPoint{};
}

// Linux XP2 RVA 0x28c8230
void Trade::ChangeYieldPerLocalBonusResourceForInternational(YieldTypes yield, FixedPoint delta) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axYieldPerLocalBonusResourceForInternational.size())
        m_axYieldPerLocalBonusResourceForInternational[index] += delta;
}

// Linux XP2 RVA 0x28c8270
FixedPoint Trade::GetYieldPerDestinationLuxuryResourceForInternational(YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_axYieldPerDestinationLuxuryResourceForInternational.size() ? m_axYieldPerDestinationLuxuryResourceForInternational[index] : FixedPoint{};
}

// Linux XP2 RVA 0x28c82c0
void Trade::ChangeYieldPerDestinationLuxuryResourceForInternational(YieldTypes yield, FixedPoint delta) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axYieldPerDestinationLuxuryResourceForInternational.size())
        m_axYieldPerDestinationLuxuryResourceForInternational[index] += delta;
}

// Linux XP2 RVA 0x28c8300
FixedPoint Trade::GetYieldPerLocalLuxuryResourceForInternational(YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_axYieldPerLocalLuxuryResourceForInternational.size() ? m_axYieldPerLocalLuxuryResourceForInternational[index] : FixedPoint{};
}

// Linux XP2 RVA 0x28c8350
void Trade::ChangeYieldPerLocalLuxuryResourceForInternational(YieldTypes yield, FixedPoint delta) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axYieldPerLocalLuxuryResourceForInternational.size())
        m_axYieldPerLocalLuxuryResourceForInternational[index] += delta;
}

// Linux XP2 RVA 0x28c8390
FixedPoint Trade::GetYieldPerDestinationStrategicResourceForDomestic(YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_axYieldPerDestinationStrategicResourceForDomestic.size() ? m_axYieldPerDestinationStrategicResourceForDomestic[index] : FixedPoint{};
}

// Linux XP2 RVA 0x28c83e0
void Trade::ChangeYieldPerDestinationStrategicResourceForDomestic(YieldTypes yield, FixedPoint delta) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axYieldPerDestinationStrategicResourceForDomestic.size())
        m_axYieldPerDestinationStrategicResourceForDomestic[index] += delta;
}

// Linux XP2 RVA 0x28c8420
FixedPoint Trade::GetYieldPerDestinationStrategicResourceForInternational(YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_axYieldPerDestinationStrategicResourceForInternational.size() ? m_axYieldPerDestinationStrategicResourceForInternational[index] : FixedPoint{};
}

// Linux XP2 RVA 0x28c8470
void Trade::ChangeYieldPerDestinationStrategicResourceForInternational(YieldTypes yield, FixedPoint delta) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axYieldPerDestinationStrategicResourceForInternational.size())
        m_axYieldPerDestinationStrategicResourceForInternational[index] += delta;
}

// Linux XP2 RVA 0x28c84b0
FixedPoint Trade::GetYieldPerLocalStrategicResourceForInternational(YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_axYieldPerLocalStrategicResourceForInternational.size() ? m_axYieldPerLocalStrategicResourceForInternational[index] : FixedPoint{};
}

// Linux XP2 RVA 0x28c8500
void Trade::ChangeYieldPerLocalStrategicResourceForInternational(YieldTypes yield, FixedPoint delta) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axYieldPerLocalStrategicResourceForInternational.size())
        m_axYieldPerLocalStrategicResourceForInternational[index] += delta;
}

// Linux XP2 RVA 0x28c8540
FixedPoint Trade::GetYieldPerMajorTradePartner(YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_axYieldPerMajorTradePartner.size() ? m_axYieldPerMajorTradePartner[index] : FixedPoint{};
}

// Linux XP2 RVA 0x28c8590
void Trade::ChangeYieldPerMajorTradePartner(YieldTypes yield, FixedPoint delta) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axYieldPerMajorTradePartner.size())
        m_axYieldPerMajorTradePartner[index] += delta;
}

// Linux XP2 RVA 0x28c87e0
int Trade::GetNumForeignRoutesPassingThrough() const { return m_iNumForeignRoutesPassingThrough; }

// Linux XP2 RVA 0x28c87f0
void Trade::ChangeYieldFromForeignRoutesPassingThrough(YieldTypes yield, FixedPoint delta) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axYieldFromForeignRoutesPassingThrough.size())
        m_axYieldFromForeignRoutesPassingThrough[index] += delta;
}

// Linux XP2 RVA 0x28c7d20
void Trade::IterateOutgoingRoutes(const GameCore::Trade::Manager* game, const std::function<void(const GameCore::Trade::Route&)>& visit) const {
    if (game) game->IterateOutgoingRoutes(CityKey(), visit);
}

// Linux XP2 RVA 0x28c85d0
bool Trade::HasActiveTradingPost(int owner, const GameCore::Trade::Manager& game) const {
    return static_cast<unsigned>(owner) < m_vbConstructedTradingPosts.size() && game.players.contains(CityKey().owner) &&
        !game.players.at(CityKey().owner).war.contains(owner) && m_vbConstructedTradingPosts[owner];
}

// Linux XP2 RVA 0x28c8680
bool Trade::HasInactiveTradingPost(int owner, const GameCore::Trade::Manager& game) const {
    return static_cast<unsigned>(owner) < m_vbConstructedTradingPosts.size() && !HasActiveTradingPost(owner, game) && m_vbConstructedTradingPosts[owner];
}

// Linux XP2 RVA 0x28c86d0
void Trade::SetHasConstructedTradingPost(int owner, bool value, GameCore::Trade::Manager* game) {
    if (static_cast<unsigned>(owner) >= m_vbConstructedTradingPosts.size() || m_vbConstructedTradingPosts[owner] == value) return;
    m_vbConstructedTradingPosts[owner] = value;
    if (game && game->game_signals) game->game_signals->trading_post_changed.Emit(CityKey(), owner, value);
    if (game && game->effects.post_changed) game->effects.post_changed(CityKey(), owner, value);
}

// Linux XP2 RVA 0x28c8830
void Trade::ChangeNumForeignRoutesPassingThrough(int delta) {
    m_iNumForeignRoutesPassingThrough = std::max(0, static_cast<int>(static_cast<unsigned>(m_iNumForeignRoutesPassingThrough) + delta));
}

// XP2 pending 0x28c8850
AutoVariableString Trade::toString() const {
    /* XP2 assembly
    0x28c8850: push   r14
    0x28c8852: push   rbx
    0x28c8853: push   rax
    0x28c8854: mov    r14,rsi
    0x28c8857: mov    rbx,rdi
    0x28c885a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c885f: mov    esi,0x200
    0x28c8864: mov    rdi,rbx
    0x28c8867: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28c886c: mov    edx,DWORD PTR [r14+0x230]
    0x28c8873: lea    rsi,[rip+0x65c152]        # 2f249cc <Serialization::CurrentVersion+0x4>
    0x28c887a: xor    eax,eax
    0x28c887c: mov    rdi,rbx
    0x28c887f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28c8884: add    r14,0x1c8
    0x28c888b: mov    rdi,rbx
    0x28c888e: mov    rsi,r14
    0x28c8891: call   1f4b440 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> > >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> > const&)@plt>
    0x28c8896: mov    rax,rbx
    0x28c8899: add    rsp,0x8
    0x28c889d: pop    rbx
    0x28c889e: pop    r14
    0x28c88a0: ret
    0x28c88a1: mov    r14,rax
    0x28c88a4: mov    rdi,rbx
    0x28c88a7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c88ac: mov    rdi,r14
    0x28c88af: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x28c8850);
}

} // namespace GameCore::City
