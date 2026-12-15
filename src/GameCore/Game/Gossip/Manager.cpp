#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"

#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x2756a20
TurnVisibility::TurnVisibility() noexcept
    : turn(0), viewing(-1), viewed(-1), visibility(-1), source(-1), name(-1) {}

// Linux XP2 RVA 0x2756c90
TurnVisibility::TurnVisibility(const TurnVisibility&) noexcept = default;

// Linux XP2 RVA 0x29b3160
void TurnVisibility::SetTurn(Simulation::Gossip::Int value) noexcept { turn = static_cast<std::uint16_t>(value); }

// Linux XP2 RVA 0x29b3170
void TurnVisibility::SetViewingPlayer(Simulation::Gossip::Int value) noexcept { viewing = static_cast<std::int8_t>(value); }

// Linux XP2 RVA 0x29b3180
void TurnVisibility::SetViewedPlayer(Simulation::Gossip::Int value) noexcept { viewed = static_cast<std::int8_t>(value); }

// Linux XP2 RVA 0x29b3190
void TurnVisibility::SetVisibility(Simulation::Gossip::Int value) noexcept { visibility = static_cast<std::int8_t>(value); }

// Linux XP2 RVA 0x29b31a0
void TurnVisibility::SetSource(Simulation::Gossip::Int value) noexcept { source = static_cast<std::int8_t>(value); }

// Linux XP2 RVA 0x29b31b0
void TurnVisibility::SetSourceNameIndex(Simulation::Gossip::Int value) noexcept { name = value; }

// Linux XP2 RVA 0x2756fb0
Simulation::Gossip::Int TurnVisibility::GetTurn() const noexcept { return turn; }

// Linux XP2 RVA 0x2756fc0
Simulation::Gossip::Int TurnVisibility::GetViewingPlayer() const noexcept { return viewing; }

// Linux XP2 RVA 0x2756fd0
Simulation::Gossip::Int TurnVisibility::GetViewedPlayer() const noexcept { return viewed; }

// Linux XP2 RVA 0x2756e20
Simulation::Gossip::Int TurnVisibility::GetVisibility() const noexcept { return visibility; }

// Linux XP2 RVA 0x29b3130
Simulation::Gossip::Int TurnVisibility::GetSource() const noexcept { return source; }

// Linux XP2 RVA 0x29b3140
Simulation::Gossip::Int TurnVisibility::GetSourceNameIndex() const noexcept { return name; }

// Linux XP2 RVA 0x29b1e10
const TurnVisibility& Manager::GetMostRecent(Simulation::Gossip::Int viewing, Simulation::Gossip::Int viewed) const {
    if (viewing != viewed) {
        for (auto it = history.rbegin(); it != history.rend(); ++it) {
            if (it->GetViewingPlayer() == viewing && it->GetViewedPlayer() == viewed) return *it;
        }
    }
    return fallback;
}

// Linux XP2 RVA 0x29b1ef0
Simulation::Gossip::Int Manager::ChooseNewSource(Simulation::Gossip::Int viewing, Simulation::Gossip::Int origin) {
    auto* grants = contacts.game.grants;
    if (!grants) throw std::logic_error("Gossip requires the player's citizen name manager");
    return grants->GetNextCitizenNameIndex(viewing, origin);
}

// Linux XP2 RVA 0x29b1bb0
void Manager::AddTurnVisibility(TurnVisibility row) {
    const Simulation::Gossip::Int viewer = row.GetViewingPlayer(), target = row.GetViewedPlayer();
    const auto& previous = GetMostRecent(viewer, target);
    const Simulation::Gossip::Int source = row.GetSource();
    if (previous.GetSource() == source && previous.GetVisibility() == row.GetVisibility()) return;

    const Simulation::Contact::VisibilitySource* definition = nullptr;
    if (source != -1) {
        const auto& sources = contacts.sources;
        const auto it = std::ranges::find(sources, source, &Simulation::Contact::VisibilitySource::index);
        if (it == sources.end()) throw std::logic_error("Missing diplomatic visibility source");
        definition = &*it;
    }
    Simulation::Gossip::Int name;
    if (definition && definition->spy) {
        if (!spies) throw std::logic_error("Gossip requires the listening post roster");
        name = spies->GetSpyNameIndex(viewer, target);
        row.SetSourceNameIndex(name);
    } else {
        Simulation::Gossip::Int origin = 0;
        if (definition && (definition->tech || definition->trait)) {
            const auto& player = contacts.relations.player(viewer);
            for (const auto& addition : player.GetDynamicVisibility(source)) origin = addition.origin;
        }
        // Selection consumes a name even if the level will hide it.
        name = ChooseNewSource(viewer, origin);
    }
    if (row.GetVisibility() > 0) row.SetSourceNameIndex(name);
    history.push_back(row);
    if (changed || !contacts.game.GetSignals().diplomatic_visibility_changed.Empty()) {
        auto& game = contacts.game;
        const auto* first = game.GetPlayer(viewer);
        const auto* second = game.GetPlayer(target);
        game.GetSignals().diplomatic_visibility_changed.Emit(first, second);
        if (changed) changed(first, second);
    }
}

} // namespace GameCore::Game::Gossip

namespace GameCore::Player {

// Linux XP2 RVA 0x2aad880
void Diplomacy::RecordVisibilityLevels(GameCore::Game::Gossip::Manager& manager) const {
    const auto& game = manager.contacts.game;
    const auto& majors = game.GetAliveMajors();
    const auto end = majors.size();
    for (std::size_t i = 0; i < end; ++i) {
        const Simulation::Diplomacy::Int other = majors.at(i);
        if (player == other || !HasMet(other, manager.contacts.relations)) continue;
        GameCore::Game::Gossip::TurnVisibility row;
        row.SetViewingPlayer(player);
        row.SetViewedPlayer(other);
        row.SetTurn(game.GetCurrentGameTurn());
        row.SetVisibility(GetVisibilityOn(other));
        row.SetSource(GetVisibilitySource(other));
        manager.AddTurnVisibility(row);
    }
}

} // namespace GameCore::Player

namespace GameCore::Game::Gossip {

// XP2 pending 0x29b13d0
const GameCore::Game::Gossip::Manager & Manager::Get() {
    /* XP2 assembly
    0x29b13d0: push   rax
    0x29b13d1: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29b13d6: lea    rdi,[rax+0x8]
    0x29b13da: mov    rax,QWORD PTR [rip+0x11660cf]        # 3b174b0 <GameCore::Game::Gossip::Manager::ms_uiComponentIndex-0xe8fa0>
    0x29b13e1: mov    esi,DWORD PTR [rax]
    0x29b13e3: call   1f74b70 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x29b13e8: pop    rcx
    0x29b13e9: ret
    */
    ::xp2::unimplemented(0x29b13d0);
}

// XP2 pending 0x29b13f0
GameCore::Game::Gossip::Manager & Manager::Edit() {
    /* XP2 assembly
    0x29b13f0: push   rax
    0x29b13f1: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29b13f6: lea    rdi,[rax+0x8]
    0x29b13fa: mov    rax,QWORD PTR [rip+0x11660af]        # 3b174b0 <GameCore::Game::Gossip::Manager::ms_uiComponentIndex-0xe8fa0>
    0x29b1401: mov    esi,DWORD PTR [rax]
    0x29b1403: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x29b1408: pop    rcx
    0x29b1409: ret
    */
    ::xp2::unimplemented(0x29b13f0);
}

// XP2 pending 0x29b1410
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x29b1410: push   r15
    0x29b1412: push   r14
    0x29b1414: push   r12
    0x29b1416: push   rbx
    0x29b1417: sub    rsp,0x38
    0x29b141b: mov    rbx,rsi
    0x29b141e: mov    r14,rdi
    0x29b1421: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29b1426: mov    r15,rax
    0x29b1429: mov    r12,rsp
    0x29b142c: mov    rdi,r12
    0x29b142f: mov    rsi,rbx
    0x29b1432: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x29b1437: mov    rdi,r15
    0x29b143a: mov    rsi,r14
    0x29b143d: mov    rdx,r12
    0x29b1440: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x29b1445: mov    rcx,QWORD PTR [rip+0x1166064]        # 3b174b0 <GameCore::Game::Gossip::Manager::ms_uiComponentIndex-0xe8fa0>
    0x29b144c: mov    DWORD PTR [rcx],eax
    0x29b144e: mov    rdi,rsp
    0x29b1451: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x29b1456: mov    rdi,r14
    0x29b1459: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x29b145e: mov    rcx,QWORD PTR [rip+0x1167b83]        # 3b18fe8 <GameCore::Game::Gossip::Manager::ms_uiComponentID-0xec550>
    0x29b1465: mov    DWORD PTR [rcx],eax
    0x29b1467: add    rsp,0x38
    0x29b146b: pop    rbx
    0x29b146c: pop    r12
    0x29b146e: pop    r14
    0x29b1470: pop    r15
    0x29b1472: ret
    0x29b1473: mov    rbx,rax
    0x29b1476: mov    rdi,rsp
    0x29b1479: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x29b147e: mov    rdi,rbx
    0x29b1481: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29b1410);
}

// XP2 pending 0x29b1490
GameCore::Game::Gossip::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x29b1490: push   rbp
    0x29b1491: push   r14
    0x29b1493: push   rbx
    0x29b1494: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x29b1499: mov    ebp,eax
    0x29b149b: lea    rdx,[rip+0x58df89]        # 2f3f42b <typeinfo name for GameCore::Game::Gossip::Manager::SubscribeToSignals()::$_1+0x3b>
    0x29b14a2: mov    edi,0x158
    0x29b14a7: mov    ecx,0x7e
    0x29b14ac: mov    r8d,0x33
    0x29b14b2: xor    r9d,r9d
    0x29b14b5: mov    esi,ebp
    0x29b14b7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x29b14bc: mov    rbx,rax
    0x29b14bf: mov    rdi,rbx
    0x29b14c2: call   1f54de0 <GameCore::Game::Gossip::Manager::Manager()@plt>
    0x29b14c7: mov    rax,rbx
    0x29b14ca: pop    rbx
    0x29b14cb: pop    r14
    0x29b14cd: pop    rbp
    0x29b14ce: ret
    0x29b14cf: mov    r14,rax
    0x29b14d2: lea    rdx,[rip+0x58df52]        # 2f3f42b <typeinfo name for GameCore::Game::Gossip::Manager::SubscribeToSignals()::$_1+0x3b>
    0x29b14d9: mov    ecx,0x7e
    0x29b14de: mov    r8d,0x33
    0x29b14e4: xor    r9d,r9d
    0x29b14e7: mov    rdi,rbx
    0x29b14ea: mov    esi,ebp
    0x29b14ec: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x29b14f1: mov    rdi,r14
    0x29b14f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29b1490);
}

// XP2 pending 0x29b1500
void Manager::Construct() {
    /* XP2 assembly
    0x29b1500: push   rbp
    0x29b1501: push   r15
    0x29b1503: push   r14
    0x29b1505: push   r13
    0x29b1507: push   r12
    0x29b1509: push   rbx
    0x29b150a: sub    rsp,0x38
    0x29b150e: mov    rbx,rdi
    0x29b1511: call   1f9d0c0 <GameCore::Game::Component::IInstance::IInstance()@plt>
    0x29b1516: mov    rax,QWORD PTR [rip+0x116f1f3]        # 3b20710 <vtable for GameCore::Game::Gossip::Manager+0x559b0>
    0x29b151d: add    rax,0x10
    0x29b1521: mov    QWORD PTR [rbx],rax
    0x29b1524: lea    rsi,[rip+0x55bdd9]        # 2f0d304 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x4b4>
    0x29b152b: lea    rdi,[rsp+0x10]
    0x29b1530: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x29b1535: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x29b153a: lea    r14,[rbx+0x18]
    0x29b153e: lea    rdx,[rsp+0x10]
    0x29b1543: mov    rdi,r14
    0x29b1546: mov    rsi,rbx
    0x29b1549: mov    rcx,rax
    0x29b154c: call   1f916a0 <FAutoArchiveClassContainer<GameCore::Game::Gossip::Manager>::FAutoArchiveClassContainer(GameCore::Game::Gossip::Manager&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x29b1551: lea    rdi,[rsp+0x10]
    0x29b1556: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29b155b: lea    r15,[rbx+0xb0]
    0x29b1562: lea    rsi,[rip+0x44971b]        # 2dfac84 <_fini+0xcb0>
    0x29b1569: lea    rbp,[rsp+0x10]
    0x29b156e: mov    rdi,rbp
    0x29b1571: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x29b1576: mov    rdi,r15
    0x29b1579: mov    rsi,rbp
    0x29b157c: call   1eb7e80 <eastl::hash_map<GameCore::GossipTypes, GameCore::Game::Gossip::RegistrationEntry, eastl::hash<GameCore::GossipTypes>, eastl::equal_to<GameCore::GossipTypes>, eastl::allocator, false>::hash_map(eastl::allocator const&)@plt>
    0x29b1581: lea    r12,[rbx+0xd8]
    0x29b1588: mov    rdi,r12
    0x29b158b: mov    QWORD PTR [rsp+0x30],r15
    0x29b1590: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x29b1595: lea    r13,[rbx+0xe8]
    0x29b159c: mov    rdi,r13
    0x29b159f: call   1e265c0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::list()@plt>
    0x29b15a4: lea    rdi,[rbx+0x100]
    0x29b15ab: call   1ec2080 <GameCore::Game::Gossip::TurnVisibility::TurnVisibility()@plt>
    0x29b15b0: lea    rbp,[rbx+0x110]
    0x29b15b7: mov    rdi,rbp
    0x29b15ba: call   1e265c0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::list()@plt>
    0x29b15bf: lea    rsi,[rip+0x58deb3]        # 2f3f479 <typeinfo name for GameCore::Game::Gossip::Manager::SubscribeToSignals()::$_1+0x89>
    0x29b15c6: lea    rdi,[rsp+0x10]
    0x29b15cb: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x29b15d0: lea    r15,[rbx+0x128]
    0x29b15d7: lea    rsi,[rsp+0x10]
    0x29b15dc: mov    rdi,r15
    0x29b15df: mov    rdx,r14
    0x29b15e2: call   1e3ca00 <FAutoVariable<eastl::vector<GameCore::Game::Gossip::TurnVisibility, eastl::allocator>, GameCore::Game::Gossip::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x29b15e7: lea    rdi,[rsp+0x10]
    0x29b15ec: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29b15f1: mov    rdi,rbx
    0x29b15f4: call   1ef1530 <GameCore::Game::Gossip::AgendaKudos::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b15f9: mov    rdi,rbx
    0x29b15fc: call   1eef5a0 <GameCore::Game::Gossip::AgendaWarning::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1601: mov    rdi,rbx
    0x29b1604: call   1f7e1b0 <GameCore::Game::Gossip::Allied::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1609: mov    rdi,rbx
    0x29b160c: call   1f637c0 <GameCore::Game::Gossip::AnarchyBegins::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1611: mov    rdi,rbx
    0x29b1614: call   1e79350 <GameCore::Game::Gossip::ArtifactExtracted::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1619: mov    rdi,rbx
    0x29b161c: call   1e6eae0 <GameCore::Game::Gossip::BarbarianInvasionStarted::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1621: mov    rdi,rbx
    0x29b1624: call   1e17020 <GameCore::Game::Gossip::BarbarianRaidStarted::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1629: mov    rdi,rbx
    0x29b162c: call   1f64c20 <GameCore::Game::Gossip::BeachResortCreated::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1631: mov    rdi,rbx
    0x29b1634: call   1e51400 <GameCore::Game::Gossip::BuildingConstructed::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1639: mov    rdi,rbx
    0x29b163c: call   1e167f0 <GameCore::Game::Gossip::CampDestroyed::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1641: mov    rdi,rbx
    0x29b1644: call   1f95d00 <GameCore::Game::Gossip::CityBesieged::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1649: mov    rdi,rbx
    0x29b164c: call   1e0dd70 <GameCore::Game::Gossip::CityFounded::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1651: mov    rdi,rbx
    0x29b1654: call   1ebf350 <GameCore::Game::Gossip::CityLiberated::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1659: mov    rdi,rbx
    0x29b165c: call   1e6c1a0 <GameCore::Game::Gossip::CityRazed::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1661: mov    rdi,rbx
    0x29b1664: call   1f845f0 <GameCore::Game::Gossip::CityStateInfluence::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1669: mov    rdi,rbx
    0x29b166c: call   1f76360 <GameCore::Game::Gossip::ConquerCity::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1671: mov    rdi,rbx
    0x29b1674: call   1e05db0 <GameCore::Game::Gossip::CulturevateCivic::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1679: mov    rdi,rbx
    0x29b167c: call   1e85620 <GameCore::Game::Gossip::DeclaredFriendship::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1681: mov    rdi,rbx
    0x29b1684: call   1f111a0 <GameCore::Game::Gossip::Delegation::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1689: mov    rdi,rbx
    0x29b168c: call   1f9ea20 <GameCore::Game::Gossip::Denounced::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1691: mov    rdi,rbx
    0x29b1694: call   1e5ad20 <GameCore::Game::Gossip::DistrictConstructed::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1699: mov    rdi,rbx
    0x29b169c: call   1ea3950 <GameCore::Game::Gossip::DOWMade::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b16a1: mov    rdi,rbx
    0x29b16a4: call   1ef08f0 <GameCore::Game::Gossip::DOWReceived::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b16a9: mov    rdi,rbx
    0x29b16ac: call   1ee6090 <GameCore::Game::Gossip::Embassy::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b16b1: mov    rdi,rbx
    0x29b16b4: call   1f95ec0 <GameCore::Game::Gossip::EraChanged::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b16b9: mov    rdi,rbx
    0x29b16bc: call   1e8f6a0 <GameCore::Game::Gossip::GovernmentChanged::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b16c1: mov    rdi,rbx
    0x29b16c4: call   1e8ccc0 <GameCore::Game::Gossip::GreatPersonCreated::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b16c9: mov    rdi,rbx
    0x29b16cc: call   1edbe70 <GameCore::Game::Gossip::InquisitionLaunched::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b16d1: mov    rdi,rbx
    0x29b16d4: call   1e1afb0 <GameCore::Game::Gossip::LandUnitPromoted::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b16d9: mov    rdi,rbx
    0x29b16dc: call   1eff9a0 <GameCore::Game::Gossip::LaunchingAttack::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b16e1: mov    rdi,rbx
    0x29b16e4: call   1e73e10 <GameCore::Game::Gossip::NationalParkCreated::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b16e9: mov    rdi,rbx
    0x29b16ec: call   1f206f0 <GameCore::Game::Gossip::NaturalWonderFound::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b16f1: mov    rdi,rbx
    0x29b16f4: call   1e51600 <GameCore::Game::Gossip::NavalUnitPromoted::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b16f9: mov    rdi,rbx
    0x29b16fc: call   1edcab0 <GameCore::Game::Gossip::NewReligiousMajority::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1701: mov    rdi,rbx
    0x29b1704: call   1f774e0 <GameCore::Game::Gossip::PantheonCreated::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1709: mov    rdi,rbx
    0x29b170c: call   1efad80 <GameCore::Game::Gossip::Pillage::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1711: mov    rdi,rbx
    0x29b1714: call   1e16820 <GameCore::Game::Gossip::PolicyEnacted::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1719: mov    rdi,rbx
    0x29b171c: call   1e15ec0 <GameCore::Game::Gossip::PoweredCity::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1721: mov    rdi,rbx
    0x29b1724: call   1f2f080 <GameCore::Game::Gossip::ProjectStarted::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1729: mov    rdi,rbx
    0x29b172c: call   1e7b340 <GameCore::Game::Gossip::RandomEvent::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1731: mov    rdi,rbx
    0x29b1734: call   1e55000 <GameCore::Game::Gossip::RelicReceived::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1739: mov    rdi,rbx
    0x29b173c: call   1f61500 <GameCore::Game::Gossip::ReligionFounded::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1741: mov    rdi,rbx
    0x29b1744: call   1eae8e0 <GameCore::Game::Gossip::ResearchAgreement::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1749: mov    rdi,rbx
    0x29b174c: call   1ed73b0 <GameCore::Game::Gossip::ResearchedTech::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1751: mov    rdi,rbx
    0x29b1754: call   1e80610 <GameCore::Game::Gossip::RockConcert::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1759: mov    rdi,rbx
    0x29b175c: call   1eac140 <GameCore::Game::Gossip::SpaceRaceProjectCompleted::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1761: mov    rdi,rbx
    0x29b1764: call   1f56e30 <GameCore::Game::Gossip::SpyBreachDam::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1769: mov    rdi,rbx
    0x29b176c: call   1f86360 <GameCore::Game::Gossip::SpyDisruptRocketry::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1771: mov    rdi,rbx
    0x29b1774: call   1e8e4b0 <GameCore::Game::Gossip::SpyGreatWorkHeist::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1779: mov    rdi,rbx
    0x29b177c: call   1e1e9c0 <GameCore::Game::Gossip::SpyRecruitPartisans::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1781: mov    rdi,rbx
    0x29b1784: call   1f3e1d0 <GameCore::Game::Gossip::SpySabotageProduction::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1789: mov    rdi,rbx
    0x29b178c: call   1ecc790 <GameCore::Game::Gossip::SpySiphonFunds::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1791: mov    rdi,rbx
    0x29b1794: call   1eefa90 <GameCore::Game::Gossip::SpyStealTechBoost::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b1799: mov    rdi,rbx
    0x29b179c: call   1ebcec0 <GameCore::Game::Gossip::TradeDeal::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b17a1: mov    rdi,rbx
    0x29b17a4: call   1e6f020 <GameCore::Game::Gossip::TradeRenege::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b17a9: mov    rdi,rbx
    0x29b17ac: call   1ed9810 <GameCore::Game::Gossip::SettlerCreated::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b17b1: mov    rdi,rbx
    0x29b17b4: call   1e7e4d0 <GameCore::Game::Gossip::UnitCreated::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b17b9: mov    rdi,rbx
    0x29b17bc: call   1e78d60 <GameCore::Game::Gossip::VictoryStrategyChanged::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b17c1: mov    rdi,rbx
    0x29b17c4: call   1ee4510 <GameCore::Game::Gossip::WarPreparation::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b17c9: mov    rdi,rbx
    0x29b17cc: call   1e83900 <GameCore::Game::Gossip::WMDCityStrike::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b17d1: mov    rdi,rbx
    0x29b17d4: call   1dfe3f0 <GameCore::Game::Gossip::WMDStrike::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b17d9: mov    rdi,rbx
    0x29b17dc: call   1ed07d0 <GameCore::Game::Gossip::WonderStarted::Register(GameCore::Game::Gossip::Manager&)@plt>
    0x29b17e1: add    rsp,0x38
    0x29b17e5: pop    rbx
    0x29b17e6: pop    r12
    0x29b17e8: pop    r13
    0x29b17ea: pop    r14
    0x29b17ec: pop    r15
    0x29b17ee: pop    rbp
    0x29b17ef: ret
    0x29b17f0: mov    QWORD PTR [rsp+0x8],rax
    0x29b17f5: lea    rdi,[rsp+0x10]
    0x29b17fa: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29b17ff: jmp    29b1849
    0x29b1801: mov    QWORD PTR [rsp+0x8],rax
    0x29b1806: jmp    29b1849
    0x29b1808: mov    QWORD PTR [rsp+0x8],rax
    0x29b180d: jmp    29b1851
    0x29b180f: mov    QWORD PTR [rsp+0x8],rax
    0x29b1814: jmp    29b1859
    0x29b1816: mov    QWORD PTR [rsp+0x8],rax
    0x29b181b: jmp    29b1861
    0x29b181d: mov    QWORD PTR [rsp+0x8],rax
    0x29b1822: jmp    29b186b
    0x29b1824: mov    QWORD PTR [rsp+0x8],rax
    0x29b1829: jmp    29b1873
    0x29b182b: mov    QWORD PTR [rsp+0x8],rax
    0x29b1830: lea    rdi,[rsp+0x10]
    0x29b1835: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29b183a: jmp    29b1873
    0x29b183c: mov    QWORD PTR [rsp+0x8],rax
    0x29b1841: mov    rdi,r15
    0x29b1844: call   1e5e6b0 <FAutoVariable<eastl::vector<GameCore::Game::Gossip::TurnVisibility, eastl::allocator>, GameCore::Game::Gossip::Manager>::~FAutoVariable()@plt>
    0x29b1849: mov    rdi,rbp
    0x29b184c: call   1e0b6d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::~ListBase()@plt>
    0x29b1851: mov    rdi,r13
    0x29b1854: call   1e0b6d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::~ListBase()@plt>
    0x29b1859: mov    rdi,r12
    0x29b185c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29b1861: mov    rdi,QWORD PTR [rsp+0x30]
    0x29b1866: call   1e034a0 <eastl::hashtable<GameCore::GossipTypes, eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry> >, eastl::equal_to<GameCore::GossipTypes>, eastl::hash<GameCore::GossipTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    0x29b186b: mov    rdi,r14
    0x29b186e: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x29b1873: mov    rdi,rbx
    0x29b1876: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x29b187b: mov    rdi,QWORD PTR [rsp+0x8]
    0x29b1880: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29b1500);
}

// XP2 pending 0x29b1890
// XP2 pending 0x29b18f0
void Manager::Destruct() {
    /* XP2 assembly
    0x29b1890: push   rbx
    0x29b1891: mov    rbx,rdi
    0x29b1894: mov    rax,QWORD PTR [rip+0x116ee75]        # 3b20710 <vtable for GameCore::Game::Gossip::Manager+0x559b0>
    0x29b189b: add    rax,0x10
    0x29b189f: mov    QWORD PTR [rbx],rax
    0x29b18a2: lea    rdi,[rbx+0x128]
    0x29b18a9: call   1e5e6b0 <FAutoVariable<eastl::vector<GameCore::Game::Gossip::TurnVisibility, eastl::allocator>, GameCore::Game::Gossip::Manager>::~FAutoVariable()@plt>
    0x29b18ae: lea    rdi,[rbx+0x110]
    0x29b18b5: call   1e0b6d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::~ListBase()@plt>
    0x29b18ba: lea    rdi,[rbx+0xe8]
    0x29b18c1: call   1e0b6d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::~ListBase()@plt>
    0x29b18c6: lea    rdi,[rbx+0xd8]
    0x29b18cd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29b18d2: lea    rdi,[rbx+0xb0]
    0x29b18d9: call   1e034a0 <eastl::hashtable<GameCore::GossipTypes, eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry> >, eastl::equal_to<GameCore::GossipTypes>, eastl::hash<GameCore::GossipTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    0x29b18de: lea    rdi,[rbx+0x18]
    0x29b18e2: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x29b18e7: mov    rdi,rbx
    0x29b18ea: pop    rbx
    0x29b18eb: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x29b18f0: push   rbx
    0x29b18f1: mov    rbx,rdi
    0x29b18f4: call   1e9c8d0 <GameCore::Game::Gossip::Manager::~Manager()@plt>
    0x29b18f9: mov    rdi,rbx
    0x29b18fc: pop    rbx
    0x29b18fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29b1890);
}

// XP2 pending 0x29b1910
void Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    /* XP2 assembly
    0x29b1910: push   r15
    0x29b1912: push   r14
    0x29b1914: push   rbx
    0x29b1915: sub    rsp,0x10
    0x29b1919: mov    rbx,rdi
    0x29b191c: mov    QWORD PTR [rbx+0x8],rsi
    0x29b1920: lea    r14,[rbx+0x18]
    0x29b1924: lea    r15,[rsp+0x8]
    0x29b1929: mov    esi,0xffffffff
    0x29b192e: xor    edx,edx
    0x29b1930: mov    ecx,0xe
    0x29b1935: mov    rdi,r15
    0x29b1938: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x29b193d: mov    rdi,r15
    0x29b1940: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x29b1945: mov    rdi,r14
    0x29b1948: mov    rsi,rax
    0x29b194b: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x29b1950: lea    rdi,[rbx+0x110]
    0x29b1957: call   1e6f780 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::clear()@plt>
    0x29b195c: lea    rdi,[rbx+0xe8]
    0x29b1963: call   1e6f780 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::clear()@plt>
    0x29b1968: lea    rdi,[rbx+0x128]
    0x29b196f: call   1e32c70 <FAutoVariable<eastl::vector<GameCore::Game::Gossip::TurnVisibility, eastl::allocator>, GameCore::Game::Gossip::Manager>::edit()@plt>
    0x29b1974: mov    rdi,rax
    0x29b1977: call   1f07530 <eastl::vector<GameCore::Game::Gossip::TurnVisibility, eastl::allocator>::clear()@plt>
    0x29b197c: mov    rdi,rbx
    0x29b197f: call   1efd210 <GameCore::Game::Gossip::Manager::SubscribeToSignals()@plt>
    0x29b1984: add    rsp,0x10
    0x29b1988: pop    rbx
    0x29b1989: pop    r14
    0x29b198b: pop    r15
    0x29b198d: ret
    */
    ::xp2::unimplemented(0x29b1910);
}

// XP2 pending 0x29b1990
void Manager::SubscribeToSignals() {
    /* XP2 assembly
    0x29b1990: push   r15
    0x29b1992: push   r14
    0x29b1994: push   r12
    0x29b1996: push   rbx
    0x29b1997: sub    rsp,0x58
    0x29b199b: mov    r14,rdi
    0x29b199e: lea    r15,[r14+0xb0]
    0x29b19a5: mov    r12,rsp
    0x29b19a8: mov    rdi,r12
    0x29b19ab: mov    rsi,r15
    0x29b19ae: call   1f4f430 <eastl::hashtable<GameCore::GossipTypes, eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry> >, eastl::equal_to<GameCore::GossipTypes>, eastl::hash<GameCore::GossipTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::begin()@plt>
    0x29b19b3: lea    rbx,[rsp+0x10]
    0x29b19b8: mov    rdi,rbx
    0x29b19bb: mov    rsi,r15
    0x29b19be: call   1ec24a0 <eastl::hashtable<GameCore::GossipTypes, eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry> >, eastl::equal_to<GameCore::GossipTypes>, eastl::hash<GameCore::GossipTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x29b19c3: mov    rdi,r12
    0x29b19c6: mov    rsi,rbx
    0x29b19c9: call   1e22b30 <bool eastl::operator!=<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false>(eastl::hashtable_iterator_base<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false> const&, eastl::hashtable_iterator_base<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false> const&)@plt>
    0x29b19ce: test   al,al
    0x29b19d0: je     29b1a0d
    0x29b19d2: mov    rbx,rsp
    0x29b19d5: lea    r12,[rsp+0x10]
    0x29b19da: nop    WORD PTR [rax+rax*1+0x0]
    0x29b19e0: mov    rdi,rbx
    0x29b19e3: call   1ecd9e0 <eastl::hashtable_iterator<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false, false>::operator*() const@plt>
    0x29b19e8: call   QWORD PTR [rax+0x10]
    0x29b19eb: mov    rdi,rbx
    0x29b19ee: call   1f9cd20 <eastl::hashtable_iterator<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false, false>::operator++()@plt>
    0x29b19f3: mov    rdi,r12
    0x29b19f6: mov    rsi,r15
    0x29b19f9: call   1ec24a0 <eastl::hashtable<GameCore::GossipTypes, eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry> >, eastl::equal_to<GameCore::GossipTypes>, eastl::hash<GameCore::GossipTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x29b19fe: mov    rdi,rbx
    0x29b1a01: mov    rsi,r12
    0x29b1a04: call   1e22b30 <bool eastl::operator!=<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false>(eastl::hashtable_iterator_base<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false> const&, eastl::hashtable_iterator_base<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false> const&)@plt>
    0x29b1a09: test   al,al
    0x29b1a0b: jne    29b19e0
    0x29b1a0d: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29b1a12: mov    rdi,rax
    0x29b1a15: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x29b1a1a: lea    rbx,[rax+0x990]
    0x29b1a21: lea    r15,[rsp+0x20]
    0x29b1a26: mov    rdi,r15
    0x29b1a29: mov    rsi,r14
    0x29b1a2c: call   29b1f40 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameCore::Game::Gossip::Manager::SubscribeToSignals()::$_1, void>(GameCore::Game::Gossip::Manager::SubscribeToSignals()::$_1)>
    0x29b1a31: mov    rdi,rsp
    0x29b1a34: mov    rsi,rbx
    0x29b1a37: mov    rdx,r15
    0x29b1a3a: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x29b1a3f: add    r14,0xd8
    0x29b1a46: mov    rsi,rsp
    0x29b1a49: mov    rdi,r14
    0x29b1a4c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x29b1a51: mov    rdi,rsp
    0x29b1a54: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29b1a59: lea    rdi,[rsp+0x20]
    0x29b1a5e: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x29b1a63: add    rsp,0x58
    0x29b1a67: pop    rbx
    0x29b1a68: pop    r12
    0x29b1a6a: pop    r14
    0x29b1a6c: pop    r15
    0x29b1a6e: ret
    0x29b1a6f: mov    rbx,rax
    0x29b1a72: mov    rdi,rsp
    0x29b1a75: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29b1a7a: jmp    29b1a7f
    0x29b1a7c: mov    rbx,rax
    0x29b1a7f: lea    rdi,[rsp+0x20]
    0x29b1a84: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x29b1a89: mov    rdi,rbx
    0x29b1a8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29b1990);
}

// XP2 pending 0x29b1aa0
void Manager::Uninitialize() {
    /* XP2 assembly
    0x29b1aa0: push   rbx
    0x29b1aa1: mov    rbx,rdi
    0x29b1aa4: lea    rdi,[rbx+0x18]
    0x29b1aa8: mov    esi,0xffffffff
    0x29b1aad: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x29b1ab2: mov    rdi,rbx
    0x29b1ab5: pop    rbx
    0x29b1ab6: jmp    1f62850 <GameCore::Game::Gossip::Manager::UnsubscribeToSignals()@plt>
    */
    ::xp2::unimplemented(0x29b1aa0);
}

// XP2 pending 0x29b1ac0
void Manager::UnsubscribeToSignals() {
    /* XP2 assembly
    0x29b1ac0: push   r15
    0x29b1ac2: push   r14
    0x29b1ac4: push   r12
    0x29b1ac6: push   rbx
    0x29b1ac7: sub    rsp,0x28
    0x29b1acb: mov    r14,rdi
    0x29b1ace: lea    r15,[r14+0xb0]
    0x29b1ad5: lea    r12,[rsp+0x18]
    0x29b1ada: mov    rdi,r12
    0x29b1add: mov    rsi,r15
    0x29b1ae0: call   1f4f430 <eastl::hashtable<GameCore::GossipTypes, eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry> >, eastl::equal_to<GameCore::GossipTypes>, eastl::hash<GameCore::GossipTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::begin()@plt>
    0x29b1ae5: lea    rbx,[rsp+0x8]
    0x29b1aea: mov    rdi,rbx
    0x29b1aed: mov    rsi,r15
    0x29b1af0: call   1ec24a0 <eastl::hashtable<GameCore::GossipTypes, eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry> >, eastl::equal_to<GameCore::GossipTypes>, eastl::hash<GameCore::GossipTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x29b1af5: mov    rdi,r12
    0x29b1af8: mov    rsi,rbx
    0x29b1afb: call   1e22b30 <bool eastl::operator!=<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false>(eastl::hashtable_iterator_base<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false> const&, eastl::hashtable_iterator_base<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false> const&)@plt>
    0x29b1b00: test   al,al
    0x29b1b02: je     29b1b3d
    0x29b1b04: lea    rbx,[rsp+0x18]
    0x29b1b09: lea    r12,[rsp+0x8]
    0x29b1b0e: xchg   ax,ax
    0x29b1b10: mov    rdi,rbx
    0x29b1b13: call   1ecd9e0 <eastl::hashtable_iterator<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false, false>::operator*() const@plt>
    0x29b1b18: call   QWORD PTR [rax+0x18]
    0x29b1b1b: mov    rdi,rbx
    0x29b1b1e: call   1f9cd20 <eastl::hashtable_iterator<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false, false>::operator++()@plt>
    0x29b1b23: mov    rdi,r12
    0x29b1b26: mov    rsi,r15
    0x29b1b29: call   1ec24a0 <eastl::hashtable<GameCore::GossipTypes, eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry> >, eastl::equal_to<GameCore::GossipTypes>, eastl::hash<GameCore::GossipTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x29b1b2e: mov    rdi,rbx
    0x29b1b31: mov    rsi,r12
    0x29b1b34: call   1e22b30 <bool eastl::operator!=<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false>(eastl::hashtable_iterator_base<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false> const&, eastl::hashtable_iterator_base<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false> const&)@plt>
    0x29b1b39: test   al,al
    0x29b1b3b: jne    29b1b10
    0x29b1b3d: call   1eebae0 <GameCore::Game::IsInstanced()@plt>
    0x29b1b42: test   al,al
    0x29b1b44: je     29b1b69
    0x29b1b46: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29b1b4b: mov    rdi,rax
    0x29b1b4e: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x29b1b53: lea    rdi,[rax+0x990]
    0x29b1b5a: add    r14,0xd8
    0x29b1b61: mov    rsi,r14
    0x29b1b64: call   1f0cb50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x29b1b69: add    rsp,0x28
    0x29b1b6d: pop    rbx
    0x29b1b6e: pop    r12
    0x29b1b70: pop    r14
    0x29b1b72: pop    r15
    0x29b1b74: ret
    */
    ::xp2::unimplemented(0x29b1ac0);
}

// XP2 pending 0x29b1b80
void Manager::Reset() {
    /* XP2 assembly
    0x29b1b80: push   r14
    0x29b1b82: push   rbx
    0x29b1b83: push   rax
    0x29b1b84: mov    rbx,rdi
    0x29b1b87: mov    rax,QWORD PTR [rbx]
    0x29b1b8a: mov    r14,QWORD PTR [rbx+0x8]
    0x29b1b8e: call   QWORD PTR [rax+0x18]
    0x29b1b91: mov    rax,QWORD PTR [rbx]
    0x29b1b94: mov    rax,QWORD PTR [rax+0x10]
    0x29b1b98: mov    rdi,rbx
    0x29b1b9b: mov    rsi,r14
    0x29b1b9e: add    rsp,0x8
    0x29b1ba2: pop    rbx
    0x29b1ba3: pop    r14
    0x29b1ba5: jmp    rax
    */
    ::xp2::unimplemented(0x29b1b80);
}

// XP2 pending 0x29b1f60
void Manager::OnTurnStart(const GameCore::Player::Instance *) {
    /* XP2 assembly
    0x29b1f60: push   rbp
    0x29b1f61: push   r15
    0x29b1f63: push   r14
    0x29b1f65: push   r13
    0x29b1f67: push   r12
    0x29b1f69: push   rbx
    0x29b1f6a: sub    rsp,0x78
    0x29b1f6e: mov    rbp,rdi
    0x29b1f71: call   1e5e4d0 <GameCore::Definitions::GetGossipDefinitions()@plt>
    0x29b1f76: mov    rbx,rax
    0x29b1f79: mov    QWORD PTR [rsp+0x40],rbp
    0x29b1f7e: lea    r12,[rbp+0xe8]
    0x29b1f85: mov    rdi,r12
    0x29b1f88: call   1e925c0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::size() const@plt>
    0x29b1f8d: test   eax,eax
    0x29b1f8f: je     29b220d
    0x29b1f95: mov    QWORD PTR [rsp+0x30],rbx
    0x29b1f9a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29b1f9f: mov    rdi,rax
    0x29b1fa2: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x29b1fa7: mov    rbp,rax
    0x29b1faa: mov    rdi,rbp
    0x29b1fad: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x29b1fb2: mov    r14,rax
    0x29b1fb5: mov    rdi,rbp
    0x29b1fb8: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x29b1fbd: mov    QWORD PTR [rsp+0x38],rax
    0x29b1fc2: cmp    r14,rax
    0x29b1fc5: je     29b2205
    0x29b1fcb: lea    rbp,[rsp+0x58]
    0x29b1fd0: lea    r15,[rsp+0x70]
    0x29b1fd5: lea    rbx,[rsp+0x10]
    0x29b1fda: mov    QWORD PTR [rsp+0x28],r12
    0x29b1fdf: mov    rdi,rbp
    0x29b1fe2: call   1e265c0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::list()@plt>
    0x29b1fe7: mov    rdi,r15
    0x29b1fea: mov    rsi,r12
    0x29b1fed: call   1f1fa50 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::begin()@plt>
    0x29b1ff2: mov    rdi,rbx
    0x29b1ff5: mov    rsi,r12
    0x29b1ff8: call   1fa14c0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::end()@plt>
    0x29b1ffd: mov    rdi,r15
    0x29b2000: mov    rsi,rbx
    0x29b2003: call   1e25810 <bool eastl::operator!=<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>&>(eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>&> const&, eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>&> const&)@plt>
    0x29b2008: test   al,al
    0x29b200a: mov    rbx,QWORD PTR [rsp+0x40]
    0x29b200f: je     29b2180
    0x29b2015: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x29b2020: mov    rdi,r15
    0x29b2023: call   1ead970 <eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>&>::operator*() const@plt>
    0x29b2028: mov    rcx,QWORD PTR [rax]
    0x29b202b: mov    QWORD PTR [rsp],rcx
    0x29b202f: mov    rax,QWORD PTR [rax+0x8]
    0x29b2033: mov    QWORD PTR [rsp+0x8],rax
    0x29b2038: test   rax,rax
    0x29b203b: je     29b2046
    0x29b203d: lock add QWORD PTR [rax+0x8],0x1
    0x29b2046: mov    rdi,QWORD PTR [rsp]
    0x29b204a: mov    rax,QWORD PTR [rdi]
    0x29b204d: call   QWORD PTR [rax+0x10]
    0x29b2050: mov    r13d,eax
    0x29b2053: mov    rax,QWORD PTR [rsp]
    0x29b2057: mov    ebp,DWORD PTR [rax+0x10]
    0x29b205a: mov    rdi,QWORD PTR [r14]
    0x29b205d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29b2062: cmp    ebp,eax
    0x29b2064: je     29b2152
    0x29b206a: mov    rdi,QWORD PTR [r14]
    0x29b206d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29b2072: cmp    r13d,eax
    0x29b2075: je     29b2152
    0x29b207b: mov    rdi,QWORD PTR [r14]
    0x29b207e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29b2083: mov    rcx,QWORD PTR [rsp]
    0x29b2087: mov    edx,DWORD PTR [rcx+0x10]
    0x29b208a: mov    rdi,rbx
    0x29b208d: mov    esi,eax
    0x29b208f: call   1f269e0 <GameCore::Game::Gossip::Manager::GetMostRecent(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x29b2094: mov    r12,rbx
    0x29b2097: lea    rbx,[rsp+0x18]
    0x29b209c: mov    rdi,rbx
    0x29b209f: mov    rsi,rax
    0x29b20a2: call   1fb4b10 <GameCore::Game::Gossip::TurnVisibility::TurnVisibility(GameCore::Game::Gossip::TurnVisibility const&)@plt>
    0x29b20a7: cmp    r13d,0xffffffff
    0x29b20ab: je     29b20f2
    0x29b20ad: mov    rdi,QWORD PTR [r14]
    0x29b20b0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29b20b5: mov    rdi,r12
    0x29b20b8: mov    esi,eax
    0x29b20ba: mov    edx,r13d
    0x29b20bd: call   1f269e0 <GameCore::Game::Gossip::Manager::GetMostRecent(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x29b20c2: mov    rbp,rax
    0x29b20c5: mov    rdi,rbp
    0x29b20c8: call   1dfe2a0 <GameCore::Game::Gossip::TurnVisibility::GetVisibility() const@plt>
    0x29b20cd: mov    r13d,eax
    0x29b20d0: lea    rbx,[rsp+0x18]
    0x29b20d5: mov    rdi,rbx
    0x29b20d8: call   1dfe2a0 <GameCore::Game::Gossip::TurnVisibility::GetVisibility() const@plt>
    0x29b20dd: cmp    r13d,eax
    0x29b20e0: jle    29b20f2
    0x29b20e2: mov    eax,DWORD PTR [rbp+0x8]
    0x29b20e5: mov    DWORD PTR [rsp+0x20],eax
    0x29b20e9: mov    rax,QWORD PTR [rbp+0x0]
    0x29b20ed: mov    QWORD PTR [rsp+0x18],rax
    0x29b20f2: mov    rdi,rbx
    0x29b20f5: call   1dfe2a0 <GameCore::Game::Gossip::TurnVisibility::GetVisibility() const@plt>
    0x29b20fa: cmp    eax,0xffffffff
    0x29b20fd: je     29b214a
    0x29b20ff: mov    rax,QWORD PTR [rsp]
    0x29b2103: mov    esi,DWORD PTR [rax+0x8]
    0x29b2106: mov    rdi,QWORD PTR [rsp+0x30]
    0x29b210b: call   1e7c5b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::Find(unsigned int) const@plt>
    0x29b2110: mov    rbp,rax
    0x29b2113: test   rbp,rbp
    0x29b2116: je     29b214a
    0x29b2118: mov    rdi,rbx
    0x29b211b: call   1dfe2a0 <GameCore::Game::Gossip::TurnVisibility::GetVisibility() const@plt>
    0x29b2120: mov    r13d,eax
    0x29b2123: mov    rdi,rbp
    0x29b2126: call   1f15f40 <GameCore::Definition::Gossip::GetVisibilityLevel() const@plt>
    0x29b212b: cmp    r13d,eax
    0x29b212e: jl     29b214a
    0x29b2130: lea    rdi,[rsp+0x58]
    0x29b2135: mov    rsi,rsp
    0x29b2138: call   1f54fb0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::push_back(std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&)@plt>
    0x29b213d: mov    rdi,QWORD PTR [rsp]
    0x29b2141: mov    rax,QWORD PTR [rdi]
    0x29b2144: mov    rsi,QWORD PTR [r14]
    0x29b2147: call   QWORD PTR [rax+0x8]
    0x29b214a: mov    rbx,r12
    0x29b214d: mov    r12,QWORD PTR [rsp+0x28]
    0x29b2152: mov    rdi,rsp
    0x29b2155: call   1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    0x29b215a: mov    rdi,r15
    0x29b215d: call   1f53150 <eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>&>::operator++()@plt>
    0x29b2162: mov    rdi,r15
    0x29b2165: lea    rsi,[rsp+0x10]
    0x29b216a: call   1e25810 <bool eastl::operator!=<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>&>(eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>&> const&, eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>&> const&)@plt>
    0x29b216f: test   al,al
    0x29b2171: jne    29b2020
    0x29b2177: nop    WORD PTR [rax+rax*1+0x0]
    0x29b2180: lea    rbp,[rsp+0x58]
    0x29b2185: mov    rdi,rbp
    0x29b2188: call   1e925c0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::size() const@plt>
    0x29b218d: test   eax,eax
    0x29b218f: je     29b21e9
    0x29b2191: mov    rsi,QWORD PTR [r14]
    0x29b2194: mov    rdi,rbp
    0x29b2197: call   29b2260 <void eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::sort<GameCore::Game::Gossip::Manager::OnTurnStart(GameCore::Player::Instance const*)::$_2>(GameCore::Game::Gossip::Manager::OnTurnStart(GameCore::Player::Instance const*)::$_2)>
    0x29b219c: mov    rdi,QWORD PTR [r14]
    0x29b219f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29b21a4: mov    r13d,eax
    0x29b21a7: mov    rdi,rbp
    0x29b21aa: call   1eb86a0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::front()@plt>
    0x29b21af: mov    rcx,QWORD PTR [rax]
    0x29b21b2: mov    QWORD PTR [rsp+0x48],rcx
    0x29b21b7: mov    rax,QWORD PTR [rax+0x8]
    0x29b21bb: mov    QWORD PTR [rsp+0x50],rax
    0x29b21c0: test   rax,rax
    0x29b21c3: je     29b21ce
    0x29b21c5: lock add QWORD PTR [rax+0x8],0x1
    0x29b21ce: mov    rdi,rbx
    0x29b21d1: mov    esi,r13d
    0x29b21d4: lea    rbx,[rsp+0x48]
    0x29b21d9: mov    rdx,rbx
    0x29b21dc: call   1e67010 <GameCore::Game::Gossip::Manager::SendGossip(GameCore::PlayerTypes, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>)@plt>
    0x29b21e1: mov    rdi,rbx
    0x29b21e4: call   1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    0x29b21e9: mov    rdi,rbp
    0x29b21ec: call   1e0b6d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::~ListBase()@plt>
    0x29b21f1: add    r14,0x8
    0x29b21f5: cmp    r14,QWORD PTR [rsp+0x38]
    0x29b21fa: lea    rbx,[rsp+0x10]
    0x29b21ff: jne    29b1fdf
    0x29b2205: mov    rdi,r12
    0x29b2208: call   1e6f780 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::clear()@plt>
    0x29b220d: add    rsp,0x78
    0x29b2211: pop    rbx
    0x29b2212: pop    r12
    0x29b2214: pop    r13
    0x29b2216: pop    r14
    0x29b2218: pop    r15
    0x29b221a: pop    rbp
    0x29b221b: ret
    0x29b221c: mov    rbx,rax
    0x29b221f: lea    rdi,[rsp+0x48]
    0x29b2224: jmp    29b223b
    0x29b2226: jmp    29b2235
    0x29b2228: jmp    29b2235
    0x29b222a: jmp    29b222e
    0x29b222c: jmp    29b222e
    0x29b222e: mov    rbx,rax
    0x29b2231: jmp    29b2240
    0x29b2233: jmp    29b2235
    0x29b2235: mov    rbx,rax
    0x29b2238: mov    rdi,rsp
    0x29b223b: call   1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    0x29b2240: lea    rdi,[rsp+0x58]
    0x29b2245: call   1e0b6d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::~ListBase()@plt>
    0x29b224a: mov    rdi,rbx
    0x29b224d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29b1f60);
}

// XP2 pending 0x29b2420
void Manager::SendGossip(GameCore::PlayerTypes ePlayer, const GameCore::Game::Gossip::OccurrenceRef pkItem) {
    /* XP2 assembly
    0x29b2420: push   rbp
    0x29b2421: push   r15
    0x29b2423: push   r14
    0x29b2425: push   rbx
    0x29b2426: sub    rsp,0xa8
    0x29b242d: mov    r15,rdx
    0x29b2430: mov    r14d,esi
    0x29b2433: mov    rbp,rdi
    0x29b2436: mov    rax,QWORD PTR [r15]
    0x29b2439: mov    edx,DWORD PTR [rax+0x10]
    0x29b243c: call   1f269e0 <GameCore::Game::Gossip::Manager::GetMostRecent(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x29b2441: lea    rbx,[rsp+0x8]
    0x29b2446: mov    rdi,rbx
    0x29b2449: mov    rsi,rax
    0x29b244c: call   1fb4b10 <GameCore::Game::Gossip::TurnVisibility::TurnVisibility(GameCore::Game::Gossip::TurnVisibility const&)@plt>
    0x29b2451: mov    rdi,rbx
    0x29b2454: call   1f3ae60 <GameCore::Game::Gossip::TurnVisibility::GetViewedPlayer() const@plt>
    0x29b2459: cmp    eax,0xffffffff
    0x29b245c: jne    29b24a1
    0x29b245e: mov    rdi,QWORD PTR [r15]
    0x29b2461: mov    rax,QWORD PTR [rdi]
    0x29b2464: call   QWORD PTR [rax+0x10]
    0x29b2467: cmp    eax,0xffffffff
    0x29b246a: je     29b24a1
    0x29b246c: mov    rdi,QWORD PTR [r15]
    0x29b246f: mov    rax,QWORD PTR [rdi]
    0x29b2472: call   QWORD PTR [rax+0x10]
    0x29b2475: mov    rdi,rbp
    0x29b2478: mov    esi,r14d
    0x29b247b: mov    edx,eax
    0x29b247d: call   1f269e0 <GameCore::Game::Gossip::Manager::GetMostRecent(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x29b2482: mov    ecx,DWORD PTR [rax+0x8]
    0x29b2485: mov    DWORD PTR [rsp+0x10],ecx
    0x29b2489: mov    rax,QWORD PTR [rax]
    0x29b248c: mov    QWORD PTR [rsp+0x8],rax
    0x29b2491: mov    rax,QWORD PTR [r15]
    0x29b2494: mov    esi,DWORD PTR [rax+0x10]
    0x29b2497: lea    rdi,[rsp+0x8]
    0x29b249c: call   1e5a570 <GameCore::Game::Gossip::TurnVisibility::SetViewedPlayer(GameCore::PlayerTypes)@plt>
    0x29b24a1: mov    edi,r14d
    0x29b24a4: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x29b24a9: mov    rdi,rax
    0x29b24ac: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x29b24b1: mov    rbp,rax
    0x29b24b4: mov    rax,QWORD PTR [r15]
    0x29b24b7: mov    esi,DWORD PTR [rax+0x10]
    0x29b24ba: mov    rdi,rbp
    0x29b24bd: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x29b24c2: test   al,al
    0x29b24c4: je     29b24d7
    0x29b24c6: mov    rax,QWORD PTR [r15]
    0x29b24c9: mov    edx,DWORD PTR [rax+0x8]
    0x29b24cc: mov    esi,DWORD PTR [rax+0x10]
    0x29b24cf: mov    rdi,rbp
    0x29b24d2: call   1e74090 <GameCore::Player::Diplomacy::IncrementGossipReports(GameCore::PlayerTypes, GameCore::GossipTypes)@plt>
    0x29b24d7: mov    rdi,QWORD PTR [r15]
    0x29b24da: mov    rax,QWORD PTR [rdi]
    0x29b24dd: call   QWORD PTR [rax+0x10]
    0x29b24e0: mov    rdi,rbp
    0x29b24e3: mov    esi,eax
    0x29b24e5: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x29b24ea: test   al,al
    0x29b24ec: je     29b2507
    0x29b24ee: mov    rdi,QWORD PTR [r15]
    0x29b24f1: mov    rax,QWORD PTR [rdi]
    0x29b24f4: call   QWORD PTR [rax+0x10]
    0x29b24f7: mov    rcx,QWORD PTR [r15]
    0x29b24fa: mov    edx,DWORD PTR [rcx+0x8]
    0x29b24fd: mov    rdi,rbp
    0x29b2500: mov    esi,eax
    0x29b2502: call   1e74090 <GameCore::Player::Diplomacy::IncrementGossipReports(GameCore::PlayerTypes, GameCore::GossipTypes)@plt>
    0x29b2507: lea    rdi,[rsp+0x28]
    0x29b250c: call   1eeb740 <Localization::String::String()@plt>
    0x29b2511: mov    rax,QWORD PTR [r15]
    0x29b2514: mov    QWORD PTR [rsp+0x18],rax
    0x29b2519: mov    rax,QWORD PTR [r15+0x8]
    0x29b251d: mov    QWORD PTR [rsp+0x20],rax
    0x29b2522: test   rax,rax
    0x29b2525: je     29b2530
    0x29b2527: lock add QWORD PTR [rax+0x8],0x1
    0x29b2530: lea    rsi,[rsp+0x28]
    0x29b2535: lea    rdx,[rsp+0x18]
    0x29b253a: lea    rcx,[rsp+0x8]
    0x29b253f: call   1e1e600 <GameCore::Game::Gossip::Manager::FormatGossip(Localization::String&, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, GameCore::Game::Gossip::TurnVisibility const&) const@plt>
    0x29b2544: mov    ebx,eax
    0x29b2546: lea    rdi,[rsp+0x18]
    0x29b254b: call   1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    0x29b2550: test   bl,bl
    0x29b2552: je     29b2585
    0x29b2554: call   1e5e4d0 <GameCore::Definitions::GetGossipDefinitions()@plt>
    0x29b2559: mov    rcx,QWORD PTR [r15]
    0x29b255c: mov    esi,DWORD PTR [rcx+0x8]
    0x29b255f: mov    rdi,rax
    0x29b2562: call   1e7c5b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::Find(unsigned int) const@plt>
    0x29b2567: mov    rdi,rax
    0x29b256a: call   1e7bfc0 <GameCore::Definition::Gossip::GetGossipTypeHash() const@plt>
    0x29b256f: lea    r8,[rsp+0x28]
    0x29b2574: mov    edi,0xdf126abf
    0x29b2579: xor    esi,esi
    0x29b257b: mov    edx,r14d
    0x29b257e: mov    ecx,eax
    0x29b2580: call   1e3fab0 <GameCore::Reporting::Status::Send(GameCore::Reporting::Status::StatusTypes, unsigned int, GameCore::PlayerTypes, GameCore::GossipTypes, Localization::String&)@plt>
    0x29b2585: lea    rdi,[rsp+0x28]
    0x29b258a: call   1e2f960 <Localization::String::~String()@plt>
    0x29b258f: add    rsp,0xa8
    0x29b2596: pop    rbx
    0x29b2597: pop    r14
    0x29b2599: pop    r15
    0x29b259b: pop    rbp
    0x29b259c: ret
    0x29b259d: mov    rbx,rax
    0x29b25a0: jmp    29b25b4
    0x29b25a2: mov    rbx,rax
    0x29b25a5: jmp    29b25b4
    0x29b25a7: mov    rbx,rax
    0x29b25aa: lea    rdi,[rsp+0x18]
    0x29b25af: call   1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    0x29b25b4: lea    rdi,[rsp+0x28]
    0x29b25b9: call   1e2f960 <Localization::String::~String()@plt>
    0x29b25be: mov    rdi,rbx
    0x29b25c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29b2420);
}

// XP2 pending 0x29b25d0
void Manager::AddGossipItem(GameCore::Game::Gossip::OccurrenceRef pkItem) {
    /* XP2 assembly
    0x29b25d0: push   r14
    0x29b25d2: push   rbx
    0x29b25d3: sub    rsp,0x18
    0x29b25d7: mov    rbx,rsi
    0x29b25da: mov    r14,rdi
    0x29b25dd: lea    rdi,[r14+0x138]
    0x29b25e4: call   1e21400 <eastl::vector<GameCore::Game::Gossip::TurnVisibility, eastl::allocator>::size() const@plt>
    0x29b25e9: test   eax,eax
    0x29b25eb: je     29b2645
    0x29b25ed: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29b25f2: mov    rdi,rax
    0x29b25f5: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x29b25fa: mov    rcx,QWORD PTR [rbx]
    0x29b25fd: mov    DWORD PTR [rcx+0xc],eax
    0x29b2600: lea    rdi,[r14+0x110]
    0x29b2607: mov    rsi,rbx
    0x29b260a: call   1f54fb0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::push_back(std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&)@plt>
    0x29b260f: mov    rax,QWORD PTR [rbx]
    0x29b2612: mov    QWORD PTR [rsp+0x8],rax
    0x29b2617: mov    rax,QWORD PTR [rbx+0x8]
    0x29b261b: mov    QWORD PTR [rsp+0x10],rax
    0x29b2620: test   rax,rax
    0x29b2623: je     29b262e
    0x29b2625: lock add QWORD PTR [rax+0x8],0x1
    0x29b262e: lea    rsi,[rsp+0x8]
    0x29b2633: mov    rdi,r14
    0x29b2636: call   1e4e990 <GameCore::Game::Gossip::Manager::ReportGossip(std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>)@plt>
    0x29b263b: lea    rdi,[rsp+0x8]
    0x29b2640: call   1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    0x29b2645: add    rsp,0x18
    0x29b2649: pop    rbx
    0x29b264a: pop    r14
    0x29b264c: ret
    0x29b264d: mov    rbx,rax
    0x29b2650: lea    rdi,[rsp+0x8]
    0x29b2655: call   1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    0x29b265a: mov    rdi,rbx
    0x29b265d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29b25d0);
}

// XP2 pending 0x29b2670
void Manager::ReportGossip(GameCore::Game::Gossip::OccurrenceRef pkItem) {
    /* XP2 assembly
    0x29b2670: push   rbp
    0x29b2671: push   r15
    0x29b2673: push   r14
    0x29b2675: push   r13
    0x29b2677: push   r12
    0x29b2679: push   rbx
    0x29b267a: sub    rsp,0x38
    0x29b267e: mov    r15,rsi
    0x29b2681: mov    r14,rdi
    0x29b2684: call   1e5e4d0 <GameCore::Definitions::GetGossipDefinitions()@plt>
    0x29b2689: mov    QWORD PTR [rsp+0x20],rax
    0x29b268e: mov    rdi,QWORD PTR [r15]
    0x29b2691: mov    rax,QWORD PTR [rdi]
    0x29b2694: call   QWORD PTR [rax+0x10]
    0x29b2697: mov    r12d,eax
    0x29b269a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29b269f: mov    rdi,rax
    0x29b26a2: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x29b26a7: mov    rbx,rax
    0x29b26aa: mov    rdi,rbx
    0x29b26ad: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x29b26b2: mov    rbp,rax
    0x29b26b5: mov    rdi,rbx
    0x29b26b8: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x29b26bd: mov    QWORD PTR [rsp+0x18],rax
    0x29b26c2: cmp    rbp,rax
    0x29b26c5: je     29b27ff
    0x29b26cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x29b26d0: mov    rdi,QWORD PTR [rbp+0x0]
    0x29b26d4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29b26d9: mov    rcx,QWORD PTR [r15]
    0x29b26dc: mov    edx,DWORD PTR [rcx+0x10]
    0x29b26df: mov    rdi,r14
    0x29b26e2: mov    esi,eax
    0x29b26e4: call   1f269e0 <GameCore::Game::Gossip::Manager::GetMostRecent(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x29b26e9: lea    rdi,[rsp+0x8]
    0x29b26ee: mov    rsi,rax
    0x29b26f1: call   1fb4b10 <GameCore::Game::Gossip::TurnVisibility::TurnVisibility(GameCore::Game::Gossip::TurnVisibility const&)@plt>
    0x29b26f6: cmp    r12d,0xffffffff
    0x29b26fa: je     29b273e
    0x29b26fc: mov    rdi,QWORD PTR [rbp+0x0]
    0x29b2700: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29b2705: mov    rdi,r14
    0x29b2708: mov    esi,eax
    0x29b270a: mov    edx,r12d
    0x29b270d: call   1f269e0 <GameCore::Game::Gossip::Manager::GetMostRecent(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x29b2712: mov    rbx,rax
    0x29b2715: mov    rdi,rbx
    0x29b2718: call   1dfe2a0 <GameCore::Game::Gossip::TurnVisibility::GetVisibility() const@plt>
    0x29b271d: mov    r13d,eax
    0x29b2720: lea    rdi,[rsp+0x8]
    0x29b2725: call   1dfe2a0 <GameCore::Game::Gossip::TurnVisibility::GetVisibility() const@plt>
    0x29b272a: cmp    r13d,eax
    0x29b272d: jle    29b273e
    0x29b272f: mov    eax,DWORD PTR [rbx+0x8]
    0x29b2732: mov    DWORD PTR [rsp+0x10],eax
    0x29b2736: mov    rax,QWORD PTR [rbx]
    0x29b2739: mov    QWORD PTR [rsp+0x8],rax
    0x29b273e: mov    rax,QWORD PTR [r15]
    0x29b2741: mov    esi,DWORD PTR [rax+0x8]
    0x29b2744: mov    rdi,QWORD PTR [rsp+0x20]
    0x29b2749: call   1e7c5b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::Find(unsigned int) const@plt>
    0x29b274e: mov    r13,rax
    0x29b2751: test   r13,r13
    0x29b2754: je     29b27f0
    0x29b275a: lea    rdi,[rsp+0x8]
    0x29b275f: call   1dfe2a0 <GameCore::Game::Gossip::TurnVisibility::GetVisibility() const@plt>
    0x29b2764: mov    ebx,eax
    0x29b2766: mov    rdi,r13
    0x29b2769: call   1f15f40 <GameCore::Definition::Gossip::GetVisibilityLevel() const@plt>
    0x29b276e: cmp    ebx,eax
    0x29b2770: jl     29b27f0
    0x29b2776: mov    rax,QWORD PTR [r15]
    0x29b2779: mov    ebx,DWORD PTR [rax+0x10]
    0x29b277c: mov    rdi,QWORD PTR [rbp+0x0]
    0x29b2780: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29b2785: cmp    ebx,eax
    0x29b2787: je     29b27f0
    0x29b2789: mov    rdi,QWORD PTR [r15]
    0x29b278c: mov    rax,QWORD PTR [rdi]
    0x29b278f: call   QWORD PTR [rax+0x10]
    0x29b2792: mov    ebx,eax
    0x29b2794: mov    rdi,QWORD PTR [rbp+0x0]
    0x29b2798: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29b279d: cmp    ebx,eax
    0x29b279f: je     29b27f0
    0x29b27a1: mov    rdi,r13
    0x29b27a4: call   1e9c8f0 <GameCore::Definition::Gossip::IsFilter() const@plt>
    0x29b27a9: test   al,al
    0x29b27ab: jne    29b280e
    0x29b27ad: mov    rdi,QWORD PTR [rbp+0x0]
    0x29b27b1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29b27b6: mov    rcx,QWORD PTR [r15]
    0x29b27b9: mov    QWORD PTR [rsp+0x28],rcx
    0x29b27be: mov    rcx,QWORD PTR [r15+0x8]
    0x29b27c2: mov    QWORD PTR [rsp+0x30],rcx
    0x29b27c7: test   rcx,rcx
    0x29b27ca: je     29b27d5
    0x29b27cc: lock add QWORD PTR [rcx+0x8],0x1
    0x29b27d5: mov    rdi,r14
    0x29b27d8: mov    esi,eax
    0x29b27da: lea    rbx,[rsp+0x28]
    0x29b27df: mov    rdx,rbx
    0x29b27e2: call   1e67010 <GameCore::Game::Gossip::Manager::SendGossip(GameCore::PlayerTypes, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>)@plt>
    0x29b27e7: mov    rdi,rbx
    0x29b27ea: call   1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    0x29b27ef: nop
    0x29b27f0: add    rbp,0x8
    0x29b27f4: cmp    QWORD PTR [rsp+0x18],rbp
    0x29b27f9: jne    29b26d0
    0x29b27ff: add    rsp,0x38
    0x29b2803: pop    rbx
    0x29b2804: pop    r12
    0x29b2806: pop    r13
    0x29b2808: pop    r14
    0x29b280a: pop    r15
    0x29b280c: pop    rbp
    0x29b280d: ret
    0x29b280e: add    r14,0xe8
    0x29b2815: mov    rdi,r14
    0x29b2818: mov    rsi,r15
    0x29b281b: call   1f54fb0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::push_back(std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&)@plt>
    0x29b2820: jmp    29b27ff
    0x29b2822: mov    rbx,rax
    0x29b2825: lea    rdi,[rsp+0x28]
    0x29b282a: call   1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    0x29b282f: mov    rdi,rbx
    0x29b2832: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29b2670);
}

// XP2 pending 0x29b2840
bool Manager::FormatGossip(Localization::String & result, const GameCore::Game::Gossip::OccurrenceRef pkItem, const GameCore::Game::Gossip::TurnVisibility & kVis) const {
    /* XP2 assembly
    0x29b2840: push   rbp
    0x29b2841: push   r15
    0x29b2843: push   r14
    0x29b2845: push   r13
    0x29b2847: push   r12
    0x29b2849: push   rbx
    0x29b284a: sub    rsp,0x308
    0x29b2851: mov    rbx,rcx
    0x29b2854: mov    r15,rdx
    0x29b2857: mov    r14,rsi
    0x29b285a: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x29b285f: mov    rdi,rax
    0x29b2862: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x29b2867: mov    r13,rax
    0x29b286a: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x29b286f: mov    r12,rax
    0x29b2872: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29b2877: mov    rbp,rax
    0x29b287a: mov    rdi,rbx
    0x29b287d: call   1f0e650 <GameCore::Game::Gossip::TurnVisibility::GetViewingPlayer() const@plt>
    0x29b2882: mov    rdi,rbp
    0x29b2885: mov    esi,eax
    0x29b2887: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x29b288c: test   al,al
    0x29b288e: je     29b29c2
    0x29b2894: mov    rdi,rbx
    0x29b2897: call   1f0e650 <GameCore::Game::Gossip::TurnVisibility::GetViewingPlayer() const@plt>
    0x29b289c: mov    rdi,r13
    0x29b289f: mov    esi,eax
    0x29b28a1: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x29b28a6: mov    rdi,rax
    0x29b28a9: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x29b28ae: mov    rdi,r12
    0x29b28b1: mov    esi,eax
    0x29b28b3: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x29b28b8: test   rax,rax
    0x29b28bb: je     29b29c2
    0x29b28c1: mov    rdi,rax
    0x29b28c4: call   1f6bee0 <GameCore::Definition::Civilization::GetCitizenNameCollection() const@plt>
    0x29b28c9: mov    QWORD PTR [rsp],rax
    0x29b28cd: call   1e72d30 <GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions()@plt>
    0x29b28d2: mov    rbp,rax
    0x29b28d5: lea    rdi,[rsp+0x88]
    0x29b28dd: call   1eeb740 <Localization::String::String()@plt>
    0x29b28e2: mov    rdi,rbx
    0x29b28e5: call   1e92520 <GameCore::Game::Gossip::TurnVisibility::GetSource() const@plt>
    0x29b28ea: cmp    eax,0xffffffff
    0x29b28ed: je     29b29c9
    0x29b28f3: mov    rdi,rbx
    0x29b28f6: call   1e92520 <GameCore::Game::Gossip::TurnVisibility::GetSource() const@plt>
    0x29b28fb: mov    rdi,rbp
    0x29b28fe: mov    esi,eax
    0x29b2900: call   1eaa3e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::Find(unsigned int) const@plt>
    0x29b2905: test   rax,rax
    0x29b2908: je     29b29f6
    0x29b290e: mov    rdi,rax
    0x29b2911: call   1e51290 <GameCore::Definition::DiplomaticVisibilitySource::GetGossipString() const@plt>
    0x29b2916: test   rax,rax
    0x29b2919: je     29b29f6
    0x29b291f: lea    rdi,[rsp+0x8]
    0x29b2924: mov    rsi,rax
    0x29b2927: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b292c: lea    rdi,[rsp+0x88]
    0x29b2934: lea    rsi,[rsp+0x8]
    0x29b2939: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b293e: lea    rdi,[rsp+0x8]
    0x29b2943: call   1e2f960 <Localization::String::~String()@plt>
    0x29b2948: mov    rdi,rbx
    0x29b294b: call   1e92520 <GameCore::Game::Gossip::TurnVisibility::GetSource() const@plt>
    0x29b2950: mov    rdi,rbp
    0x29b2953: mov    esi,eax
    0x29b2955: call   1f48540 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::At(unsigned int) const@plt>
    0x29b295a: mov    rdi,rax
    0x29b295d: call   1ee2070 <GameCore::Definition::DiplomaticVisibilitySource::IsFromCitizen() const@plt>
    0x29b2962: test   al,al
    0x29b2964: je     29b29f6
    0x29b296a: mov    rdi,rbx
    0x29b296d: call   1eb5180 <GameCore::Game::Gossip::TurnVisibility::GetSourceNameIndex() const@plt>
    0x29b2972: test   eax,eax
    0x29b2974: js     29b2b3c
    0x29b297a: mov    rdi,rbx
    0x29b297d: call   1eb5180 <GameCore::Game::Gossip::TurnVisibility::GetSourceNameIndex() const@plt>
    0x29b2982: mov    ebp,eax
    0x29b2984: mov    rdi,QWORD PTR [rsp]
    0x29b2988: call   1f86a50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>::GetCount() const@plt>
    0x29b298d: cmp    ebp,eax
    0x29b298f: jae    29b2b3c
    0x29b2995: mov    rdi,rbx
    0x29b2998: call   1eb5180 <GameCore::Game::Gossip::TurnVisibility::GetSourceNameIndex() const@plt>
    0x29b299d: mov    rdi,QWORD PTR [rsp]
    0x29b29a1: mov    esi,eax
    0x29b29a3: call   1f0faa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>::At(unsigned int) const@plt>
    0x29b29a8: mov    rdi,rax
    0x29b29ab: call   1f144f0 <GameCore::Definition::CivilizationCitizenName::GetCitizenName() const@plt>
    0x29b29b0: lea    rdi,[rsp+0x88]
    0x29b29b8: mov    rsi,rax
    0x29b29bb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b29c0: jmp    29b29f6
    0x29b29c2: xor    ebx,ebx
    0x29b29c4: jmp    29b2b6a
    0x29b29c9: lea    rsi,[rip+0x58cabc]        # 2f3f48c <typeinfo name for GameCore::Game::Gossip::Manager::SubscribeToSignals()::$_1+0x9c>
    0x29b29d0: lea    rdi,[rsp+0x8]
    0x29b29d5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b29da: lea    rdi,[rsp+0x88]
    0x29b29e2: lea    rsi,[rsp+0x8]
    0x29b29e7: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b29ec: lea    rdi,[rsp+0x8]
    0x29b29f1: call   1e2f960 <Localization::String::~String()@plt>
    0x29b29f6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29b29fb: mov    rbp,rax
    0x29b29fe: mov    rdi,rbx
    0x29b2a01: call   1f3ae60 <GameCore::Game::Gossip::TurnVisibility::GetViewedPlayer() const@plt>
    0x29b2a06: mov    rdi,rbp
    0x29b2a09: mov    esi,eax
    0x29b2a0b: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x29b2a10: test   al,al
    0x29b2a12: je     29b2b3c
    0x29b2a18: lea    rdi,[rsp+0x8]
    0x29b2a1d: call   1eeb740 <Localization::String::String()@plt>
    0x29b2a22: mov    rdi,rbx
    0x29b2a25: call   1f3ae60 <GameCore::Game::Gossip::TurnVisibility::GetViewedPlayer() const@plt>
    0x29b2a2a: mov    rdi,r13
    0x29b2a2d: mov    esi,eax
    0x29b2a2f: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x29b2a34: mov    rdi,rax
    0x29b2a37: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x29b2a3c: mov    rdi,r12
    0x29b2a3f: mov    esi,eax
    0x29b2a41: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x29b2a46: test   rax,rax
    0x29b2a49: je     29b2b40
    0x29b2a4f: mov    rdi,rax
    0x29b2a52: call   1ed8ff0 <GameCore::Definition::Civilization::GetName() const@plt>
    0x29b2a57: lea    rdi,[rsp+0x8]
    0x29b2a5c: mov    rsi,rax
    0x29b2a5f: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x29b2a64: mov    rdi,rbx
    0x29b2a67: call   1f3ae60 <GameCore::Game::Gossip::TurnVisibility::GetViewedPlayer() const@plt>
    0x29b2a6c: mov    edi,eax
    0x29b2a6e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29b2a73: mov    rbx,rax
    0x29b2a76: lea    rdi,[rsp+0x108]
    0x29b2a7e: call   1eeb740 <Localization::String::String()@plt>
    0x29b2a83: mov    rdi,QWORD PTR [r15]
    0x29b2a86: mov    rax,QWORD PTR [rdi]
    0x29b2a89: lea    rsi,[rsp+0x108]
    0x29b2a91: lea    rcx,[rsp+0x8]
    0x29b2a96: mov    rdx,rbx
    0x29b2a99: call   QWORD PTR [rax]
    0x29b2a9b: test   al,al
    0x29b2a9d: je     29b2b44
    0x29b2aa3: lea    rsi,[rip+0x58c9fa]        # 2f3f4a4 <typeinfo name for GameCore::Game::Gossip::Manager::SubscribeToSignals()::$_1+0xb4>
    0x29b2aaa: lea    rdi,[rsp+0x288]
    0x29b2ab2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b2ab7: lea    rsi,[rsp+0x288]
    0x29b2abf: mov    rdi,r14
    0x29b2ac2: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b2ac7: lea    rdi,[rsp+0x288]
    0x29b2acf: call   1e2f960 <Localization::String::~String()@plt>
    0x29b2ad4: lea    rdi,[rsp+0x208]
    0x29b2adc: lea    rsi,[rsp+0x88]
    0x29b2ae4: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b2ae9: lea    rsi,[rsp+0x208]
    0x29b2af1: mov    rdi,r14
    0x29b2af4: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b2af9: lea    rdi,[rsp+0x208]
    0x29b2b01: call   1e2f960 <Localization::String::~String()@plt>
    0x29b2b06: lea    rdi,[rsp+0x188]
    0x29b2b0e: lea    rsi,[rsp+0x108]
    0x29b2b16: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b2b1b: lea    rsi,[rsp+0x188]
    0x29b2b23: mov    rdi,r14
    0x29b2b26: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b2b2b: lea    rdi,[rsp+0x188]
    0x29b2b33: call   1e2f960 <Localization::String::~String()@plt>
    0x29b2b38: mov    bl,0x1
    0x29b2b3a: jmp    29b2b46
    0x29b2b3c: xor    ebx,ebx
    0x29b2b3e: jmp    29b2b5d
    0x29b2b40: xor    ebx,ebx
    0x29b2b42: jmp    29b2b53
    0x29b2b44: xor    ebx,ebx
    0x29b2b46: lea    rdi,[rsp+0x108]
    0x29b2b4e: call   1e2f960 <Localization::String::~String()@plt>
    0x29b2b53: lea    rdi,[rsp+0x8]
    0x29b2b58: call   1e2f960 <Localization::String::~String()@plt>
    0x29b2b5d: lea    rdi,[rsp+0x88]
    0x29b2b65: call   1e2f960 <Localization::String::~String()@plt>
    0x29b2b6a: mov    eax,ebx
    0x29b2b6c: add    rsp,0x308
    0x29b2b73: pop    rbx
    0x29b2b74: pop    r12
    0x29b2b76: pop    r13
    0x29b2b78: pop    r14
    0x29b2b7a: pop    r15
    0x29b2b7c: pop    rbp
    0x29b2b7d: ret
    0x29b2b7e: mov    rbx,rax
    0x29b2b81: lea    rdi,[rsp+0x188]
    0x29b2b89: call   1e2f960 <Localization::String::~String()@plt>
    0x29b2b8e: jmp    29b2bc7
    0x29b2b90: mov    rbx,rax
    0x29b2b93: lea    rdi,[rsp+0x208]
    0x29b2b9b: call   1e2f960 <Localization::String::~String()@plt>
    0x29b2ba0: jmp    29b2bc7
    0x29b2ba2: mov    rbx,rax
    0x29b2ba5: lea    rdi,[rsp+0x288]
    0x29b2bad: call   1e2f960 <Localization::String::~String()@plt>
    0x29b2bb2: jmp    29b2bc7
    0x29b2bb4: jmp    29b2bc4
    0x29b2bb6: jmp    29b2bd8
    0x29b2bb8: jmp    29b2be9
    0x29b2bba: jmp    29b2bd8
    0x29b2bbc: jmp    29b2bd8
    0x29b2bbe: jmp    29b2bd8
    0x29b2bc0: jmp    29b2be9
    0x29b2bc2: jmp    29b2be9
    0x29b2bc4: mov    rbx,rax
    0x29b2bc7: lea    rdi,[rsp+0x108]
    0x29b2bcf: call   1e2f960 <Localization::String::~String()@plt>
    0x29b2bd4: jmp    29b2bdb
    0x29b2bd6: jmp    29b2bd8
    0x29b2bd8: mov    rbx,rax
    0x29b2bdb: lea    rdi,[rsp+0x8]
    0x29b2be0: call   1e2f960 <Localization::String::~String()@plt>
    0x29b2be5: jmp    29b2bec
    0x29b2be7: jmp    29b2be9
    0x29b2be9: mov    rbx,rax
    0x29b2bec: lea    rdi,[rsp+0x88]
    0x29b2bf4: call   1e2f960 <Localization::String::~String()@plt>
    0x29b2bf9: mov    rdi,rbx
    0x29b2bfc: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29b2840);
}

// XP2 pending 0x29b2c10
void Manager::RegisterType(GameCore::GossipTypes eType, GameCore::Game::Gossip::CreateFunc * pCreate, GameCore::Game::Gossip::SubscribeToSignalsFunc * pSubscribe, GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * pUnsubscribe) {
    /* XP2 assembly
    0x29b2c10: push   rbx
    0x29b2c11: sub    rsp,0x20
    0x29b2c15: mov    rbx,rdi
    0x29b2c18: mov    DWORD PTR [rsp+0x4],esi
    0x29b2c1c: lea    rdi,[rsp+0x8]
    0x29b2c21: mov    rsi,rdx
    0x29b2c24: mov    rdx,rcx
    0x29b2c27: mov    rcx,r8
    0x29b2c2a: call   1ebde70 <GameCore::Game::Gossip::RegistrationEntry::RegistrationEntry(GameCore::Game::Gossip::Occurrence* (*)(), void (*)(), void (*)())@plt>
    0x29b2c2f: add    rbx,0xb0
    0x29b2c36: lea    rsi,[rsp+0x4]
    0x29b2c3b: mov    rdi,rbx
    0x29b2c3e: call   1f42b50 <eastl::hash_map<GameCore::GossipTypes, GameCore::Game::Gossip::RegistrationEntry, eastl::hash<GameCore::GossipTypes>, eastl::equal_to<GameCore::GossipTypes>, eastl::allocator, false>::operator[](GameCore::GossipTypes const&)@plt>
    0x29b2c43: movups xmm0,XMMWORD PTR [rsp+0x8]
    0x29b2c48: movups XMMWORD PTR [rax],xmm0
    0x29b2c4b: mov    rcx,QWORD PTR [rsp+0x18]
    0x29b2c50: mov    QWORD PTR [rax+0x10],rcx
    0x29b2c54: add    rsp,0x20
    0x29b2c58: pop    rbx
    0x29b2c59: ret
    */
    ::xp2::unimplemented(0x29b2c10);
}

// XP2 pending 0x29b2c60
GameCore::Game::Gossip::Occurrence * Manager::CreateOccurrence(GameCore::GossipTypes eType) {
    /* XP2 assembly
    0x29b2c60: push   r15
    0x29b2c62: push   r14
    0x29b2c64: push   rbx
    0x29b2c65: sub    rsp,0x30
    0x29b2c69: mov    rbx,rdi
    0x29b2c6c: mov    DWORD PTR [rsp+0xc],esi
    0x29b2c70: add    rbx,0xb0
    0x29b2c77: lea    r14,[rsp+0x10]
    0x29b2c7c: lea    rdx,[rsp+0xc]
    0x29b2c81: mov    rdi,r14
    0x29b2c84: mov    rsi,rbx
    0x29b2c87: call   1ebf740 <eastl::hashtable<GameCore::GossipTypes, eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry> >, eastl::equal_to<GameCore::GossipTypes>, eastl::hash<GameCore::GossipTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(GameCore::GossipTypes const&)@plt>
    0x29b2c8c: lea    r15,[rsp+0x20]
    0x29b2c91: mov    rdi,r15
    0x29b2c94: mov    rsi,rbx
    0x29b2c97: call   1ec24a0 <eastl::hashtable<GameCore::GossipTypes, eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry> >, eastl::equal_to<GameCore::GossipTypes>, eastl::hash<GameCore::GossipTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x29b2c9c: mov    rdi,r14
    0x29b2c9f: mov    rsi,r15
    0x29b2ca2: call   1e22b30 <bool eastl::operator!=<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false>(eastl::hashtable_iterator_base<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false> const&, eastl::hashtable_iterator_base<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false> const&)@plt>
    0x29b2ca7: test   al,al
    0x29b2ca9: je     29b2cba
    0x29b2cab: lea    rdi,[rsp+0x10]
    0x29b2cb0: call   1ecd9e0 <eastl::hashtable_iterator<eastl::pair<GameCore::GossipTypes const, GameCore::Game::Gossip::RegistrationEntry>, false, false>::operator*() const@plt>
    0x29b2cb5: call   QWORD PTR [rax+0x8]
    0x29b2cb8: jmp    29b2cbc
    0x29b2cba: xor    eax,eax
    0x29b2cbc: add    rsp,0x30
    0x29b2cc0: pop    rbx
    0x29b2cc1: pop    r14
    0x29b2cc3: pop    r15
    0x29b2cc5: ret
    */
    ::xp2::unimplemented(0x29b2c60);
}

// XP2 pending 0x29b38b0
AutoVariableString TurnVisibility::toString() const {
    /* XP2 assembly
    0x29b38b0: push   rbp
    0x29b38b1: push   r15
    0x29b38b3: push   r14
    0x29b38b5: push   r13
    0x29b38b7: push   r12
    0x29b38b9: push   rbx
    0x29b38ba: push   rax
    0x29b38bb: mov    rbx,rsi
    0x29b38be: mov    r14,rdi
    0x29b38c1: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29b38c6: mov    esi,0x100
    0x29b38cb: mov    rdi,r14
    0x29b38ce: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29b38d3: mov    rdi,rbx
    0x29b38d6: call   1fadf70 <GameCore::Game::Gossip::TurnVisibility::GetTurn() const@plt>
    0x29b38db: mov    DWORD PTR [rsp+0x4],eax
    0x29b38df: mov    rdi,rbx
    0x29b38e2: call   1f0e650 <GameCore::Game::Gossip::TurnVisibility::GetViewingPlayer() const@plt>
    0x29b38e7: mov    r12d,eax
    0x29b38ea: mov    rdi,rbx
    0x29b38ed: call   1f3ae60 <GameCore::Game::Gossip::TurnVisibility::GetViewedPlayer() const@plt>
    0x29b38f2: mov    r13d,eax
    0x29b38f5: mov    rdi,rbx
    0x29b38f8: call   1dfe2a0 <GameCore::Game::Gossip::TurnVisibility::GetVisibility() const@plt>
    0x29b38fd: mov    ebp,eax
    0x29b38ff: mov    rdi,rbx
    0x29b3902: call   1e92520 <GameCore::Game::Gossip::TurnVisibility::GetSource() const@plt>
    0x29b3907: mov    r15d,eax
    0x29b390a: mov    rdi,rbx
    0x29b390d: call   1eb5180 <GameCore::Game::Gossip::TurnVisibility::GetSourceNameIndex() const@plt>
    0x29b3912: mov    ebx,eax
    0x29b3914: lea    rsi,[rip+0x58bbd5]        # 2f3f4f0 <typeinfo name for GameCore::Game::Gossip::Manager::SubscribeToSignals()::$_1+0x100>
    0x29b391b: mov    eax,0x0
    0x29b3920: mov    rdi,r14
    0x29b3923: mov    edx,DWORD PTR [rsp+0x4]
    0x29b3927: mov    ecx,r12d
    0x29b392a: mov    r8d,r13d
    0x29b392d: mov    r9d,ebp
    0x29b3930: push   rbx
    0x29b3931: push   r15
    0x29b3933: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x29b3938: add    rsp,0x10
    0x29b393c: mov    rax,r14
    0x29b393f: add    rsp,0x8
    0x29b3943: pop    rbx
    0x29b3944: pop    r12
    0x29b3946: pop    r13
    0x29b3948: pop    r14
    0x29b394a: pop    r15
    0x29b394c: pop    rbp
    0x29b394d: ret
    0x29b394e: mov    rbx,rax
    0x29b3951: mov    rdi,r14
    0x29b3954: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29b3959: mov    rdi,rbx
    0x29b395c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29b38b0);
}

} // namespace GameCore::Game::Gossip
