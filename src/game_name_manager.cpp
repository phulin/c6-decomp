#include "c6/game_name_manager.hpp"
#include "c6/blocking.hpp"
#include "c6/found_city.hpp"
#include "c6/rules_catalog.hpp"
#include "c6/utilities_weighted_vector.hpp"

#include <algorithm>

namespace c6::components {

// Linux XP2 RVA 0x29ff9a0
NameManager::NameManager(found_city::World& owner, const NameCatalog& rows)
    : archive_id(NotificationTarget{-1, 0x47, 0}.GetBits()), world(owner), catalog(rows) {}

NameCatalog LoadNameCatalog(const rules::Catalog& db) {
    NameCatalog result;
    rules::Query cities(db, "SELECT CivilizationType IS NULL, CivilizationType, LeaderType IS NULL, "
        "LeaderType, ContinentType IS NULL, ContinentType, CityName FROM CityNames ORDER BY SortIndex");
    const auto key = [](const rules::Query& rows, int column) -> NameCatalog::Key {
        if (rows.Boolean(column)) return std::nullopt;
        return rows.Text(column + 1);
    };
    while (cities.Next())
        result.cities.push_back({key(cities, 0), key(cities, 2), key(cities, 4), cities.Text(6)});
    rules::Query capitals(db, "SELECT CivilizationType, LeaderType, COALESCE(CapitalName, '') "
        "FROM CivilizationLeaders ORDER BY rowid");
    while (capitals.Next())
        result.capitals.push_back({capitals.Text(0), capitals.Text(1), capitals.Text(2)});
    rules::Query civs(db, "SELECT CivilizationType, RandomCityNameDepth FROM Civilizations ORDER BY rowid");
    while (civs.Next()) result.civilizations.push_back({civs.Text(0), civs.Integer(1)});
    rules::Query continents(db, "SELECT ContinentType FROM Continents ORDER BY rowid");
    while (continents.Next()) result.continents.push_back(continents.Text(0));
    rules::Query units(db, "SELECT NameType IS NULL, NameType, TextKey IS NULL, TextKey FROM UnitNames ORDER BY ID");
    while (units.Next()) result.unit_names.emplace_back(key(units, 0), key(units, 2));
    return result;
}

// Linux XP2 RVA 0x29ffad0
void NameManager::Initialize() {
    skip_continent_searches = std::ranges::none_of(catalog.cities, [](const auto& row) {
        return row.continent.has_value();
    });
    used.clear();
    for (const auto& [type, key] : catalog.unit_names)
        if (type && key) unit_parts.emplace_back(initialization::MakeHash(type->c_str()), *key);
    std::ranges::stable_sort(unit_parts, {}, &decltype(unit_parts)::value_type::first);
}

// Linux XP2 RVA 0x29ffca0
void NameManager::Uninitialize() {
    used.clear();
    unit_parts.clear();
    skip_continent_searches = false;
}

// Linux XP2 RVA 0x29ffd10
void NameManager::Reset() {
    Uninitialize();
    Initialize();
}

void NameManager::BindFounding() {
    world.mark_name = [this](const std::string& name) { MarkCityNamedAsUsed(name); };
    world.generate_name = [this](Id owner, bool capital, PlotCoord location) {
        std::string name;
        GenerateCityName(owner, capital, location, name);
        return name;
    };
}

// Linux XP2 RVA 0x29ffd40
void NameManager::GenerateCityName(Id owner, bool capital, PlotCoord location, std::string& name) {
    auto& game = world.grants.game;
    const auto& slot = game.GetConfiguration(owner);
    Key continent;
    if (const auto* plot = game.map ? game.map->GetPlot(location) : nullptr) {
        const Id index = world.plots.at(plot->index).continent;
        if (index >= 0 && static_cast<std::size_t>(index) < catalog.continents.size())
            continent = catalog.continents[index];
    }
    Id depth = 10;
    for (const auto& civ : catalog.civilizations) {
        if (initialization::MakeHash(civ.type.c_str()) == slot.civilization) {
            depth = civ.random_depth;
            break;
        }
    }
    if (!GenerateCityName(slot.civilization_name, slot.leader_name, continent, capital, depth, name))
        name = "LOC_CITY_NAME_BLANK";
}

// Linux XP2 RVA 0x29ffe40
bool NameManager::GenerateCityName(const Key& civilization, const Key& leader, const Key& continent,
                                   bool capital, Id depth, std::string& name) {
    if (!FindCapitalCityName(capital, civilization, leader, name)) {
        Names names;
        GetPossibleCityNames(civilization, leader, continent, names);
        RemoveDuplicates(names);
        RemoveCityNamesInUse(names);
        if (!PickWeightedRandomName(names, depth, name) &&
            !GetFirstUnusedCivilizationCityName(continent, name)) return false;
    }
    MarkCityNamedAsUsed(name);
    return true;
}

// Linux XP2 RVA 0x29fff70
bool NameManager::FindCapitalCityName(bool capital, const Key& civilization, const Key& leader,
                                      std::string& name) const {
    if (!capital || !civilization || civilization->empty() || !leader || leader->empty()) return false;
    std::string candidate;
    for (const auto& row : catalog.capitals) {
        if (row.civilization == *civilization && row.leader == *leader) {
            candidate = row.name;
            break;
        }
    }
    if (candidate.empty()) {
        for (const auto& row : catalog.capitals) {
            if (row.civilization == *civilization) {
                candidate = row.name;
                break;
            }
        }
    }
    if (CityNameWasUsed(candidate)) return false;
    name = candidate;
    return true;
}

// Linux XP2 RVA 0x2a00150
void NameManager::MarkCityNamedAsUsed(const std::string& name) {
    if (!CityNameWasUsed(name)) used.push_back(name);
}

// Linux XP2 RVA 0x2a00190
void NameManager::GetPossibleCityNames(const Key& civilization, const Key& leader,
                                       const Key& continent, Names& names) const {
    const auto matches = [&](const auto& row) {
        return civilization && row.civilization == civilization && (!row.leader || row.leader == leader);
    };
    if (!skip_continent_searches) {
        for (const auto& row : catalog.cities)
            if (matches(row) && (!row.continent || row.continent == continent)) names.push_back(row.name);
        for (const auto& row : catalog.cities)
            if (!row.civilization && !row.leader && (!row.continent || row.continent == continent))
                names.push_back(row.name);
    }
    for (const auto& row : catalog.cities)
        if (matches(row)) names.push_back(row.name);
}

// Linux XP2 RVA 0x2a00460
void NameManager::RemoveDuplicates(Names&) const {
    // XP2 UnsortedUnique (0x2a02200) sorts and compares addresses of distinct
    // vector slots (0x2a043e0), so even repeated text survives in input order.
}

// Linux XP2 RVA 0x2a004b0
void NameManager::RemoveCityNamesInUse(Names& names) const {
    std::erase_if(names, [&](const auto& name) { return CityNameWasUsed(name); });
}

// Linux XP2 RVA 0x2a00500
bool NameManager::PickWeightedRandomName(Names& names, Id depth, std::string& name) {
    if (depth <= 0) return false;
    if (names.size() > static_cast<std::size_t>(depth)) names.resize(depth);
    return PickWeightedRandomName(names, name);
}

// Linux XP2 RVA 0x2a00560
bool NameManager::CanUseUnusedCivilizationCityNames() const { return true; }

// Linux XP2 RVA 0x2a00570
bool NameManager::GetFirstUnusedCivilizationCityName(const Key& continent, std::string& name) const {
    const auto first = [&](auto matches) {
        for (const auto& row : catalog.cities) {
            if (matches(row) && !CityNameWasUsed(row.name)) {
                name = row.name;
                return true;
            }
        }
        return false;
    };
    if (!skip_continent_searches && continent &&
        first([&](const auto& row) { return row.continent == continent; })) return true;
    const auto& game = world.grants.game;
    std::vector<Hash> majors;
    for (Id owner : game.GetWasEverAliveMajors()) majors.push_back(game.GetConfiguration(owner).civilization);
    for (const auto& civ : catalog.civilizations) {
        const Hash hash = initialization::MakeHash(civ.type.c_str());
        if (std::ranges::find(majors, hash) != majors.end()) continue;
        if (first([&](const auto& row) { return row.civilization == civ.type; })) return true;
    }
    return first([](const auto&) { return true; });
}

// Linux XP2 RVA 0x2a00980
bool NameManager::CityNameWasUsed(const std::string& name) const {
    return !name.empty() && std::ranges::find(used, name) != used.end();
}

// Linux XP2 RVA 0x2a00aa0
void NameManager::MarkCityNamedAsUnused(const std::string& name) {
    if (name.empty()) return;
    const auto found = std::ranges::find(used, name);
    if (found != used.end()) used.erase(found);
}

// Linux XP2 RVA 0x2a00b40
bool NameManager::PickWeightedRandomName(const Names& names, std::string& name) {
    if (names.empty()) return false;
    weighted::WeightedVector<std::uint32_t, 25> choices;
    const auto count = static_cast<std::uint32_t>(names.size());
    choices.items.reserve(count);
    for (std::uint32_t i = 0; i < count; ++i)
        choices.items.push_back({i, static_cast<std::int32_t>(count - i)});
    const auto index = choices.ChooseByWeight(
        [this](std::uint16_t bound, const char*) { return world.grants.game.GetRandNum(bound); }, nullptr);
    name = names[index];
    return true;
}

} // namespace c6::components

#if 0 // XP2 scaffold
// GameCore::Game::NameManager
// XP2 pending 0x2a02570
GameCore::Game::NameManager::~NameManager() {
    /* XP2 assembly
    0x2a02570: push   rbx
    0x2a02571: mov    rbx,rdi
    0x2a02574: mov    rax,QWORD PTR [rip+0x1116ab5]        # 3b19030 <vtable for GameCore::Game::NameManager+0x45f30>
    0x2a0257b: add    rax,0x10
    0x2a0257f: mov    QWORD PTR [rbx],rax
    0x2a02582: lea    rdi,[rbx+0xe0]
    0x2a02589: call   1f031f0 <std::__1::__vector_base<std::__1::tuple<unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, std::__1::allocator<std::__1::tuple<unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> > > >::~__vector_base()@plt>
    0x2a0258e: lea    rdi,[rbx+0xb8]
    0x2a02595: call   1f5aa20 <FAutoVariable<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::NameManager>::~FAutoVariable()@plt>
    0x2a0259a: lea    rdi,[rbx+0x18]
    0x2a0259e: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a025a3: mov    rdi,rbx
    0x2a025a6: pop    rbx
    0x2a025a7: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x2a02570";
}
// XP2 pending 0x2a025b0
GameCore::Game::NameManager::~NameManager() {
    /* XP2 assembly
    0x2a025b0: push   rbx
    0x2a025b1: mov    rbx,rdi
    0x2a025b4: call   1e4b4a0 <GameCore::Game::NameManager::~NameManager()@plt>
    0x2a025b9: mov    rdi,rbx
    0x2a025bc: pop    rbx
    0x2a025bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2a025b0";
}
// XP2 pending 0x29ff870
const GameCore::Game::NameManager & GameCore::Game::NameManager::Get() {
    /* XP2 assembly
    0x29ff870: push   rax
    0x29ff871: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29ff876: lea    rdi,[rax+0x8]
    0x29ff87a: mov    rax,QWORD PTR [rip+0x1119daf]        # 3b19630 <GameCore::Game::NameManager::ms_uiComponentIndex-0xe6e2c>
    0x29ff881: mov    esi,DWORD PTR [rax]
    0x29ff883: call   1f74b70 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x29ff888: pop    rcx
    0x29ff889: ret
    */
    throw "TODO: reconstruct 0x29ff870";
}
// XP2 pending 0x29ff890
GameCore::Game::NameManager & GameCore::Game::NameManager::Edit() {
    /* XP2 assembly
    0x29ff890: push   rax
    0x29ff891: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29ff896: lea    rdi,[rax+0x8]
    0x29ff89a: mov    rax,QWORD PTR [rip+0x1119d8f]        # 3b19630 <GameCore::Game::NameManager::ms_uiComponentIndex-0xe6e2c>
    0x29ff8a1: mov    esi,DWORD PTR [rax]
    0x29ff8a3: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x29ff8a8: pop    rcx
    0x29ff8a9: ret
    */
    throw "TODO: reconstruct 0x29ff890";
}
// XP2 pending 0x29ff8b0
void GameCore::Game::NameManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x29ff8b0: push   r15
    0x29ff8b2: push   r14
    0x29ff8b4: push   r12
    0x29ff8b6: push   rbx
    0x29ff8b7: sub    rsp,0x38
    0x29ff8bb: mov    rbx,rsi
    0x29ff8be: mov    r14,rdi
    0x29ff8c1: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29ff8c6: mov    r15,rax
    0x29ff8c9: mov    r12,rsp
    0x29ff8cc: mov    rdi,r12
    0x29ff8cf: mov    rsi,rbx
    0x29ff8d2: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x29ff8d7: mov    rdi,r15
    0x29ff8da: mov    rsi,r14
    0x29ff8dd: mov    rdx,r12
    0x29ff8e0: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x29ff8e5: mov    rcx,QWORD PTR [rip+0x1119d44]        # 3b19630 <GameCore::Game::NameManager::ms_uiComponentIndex-0xe6e2c>
    0x29ff8ec: mov    DWORD PTR [rcx],eax
    0x29ff8ee: mov    rdi,rsp
    0x29ff8f1: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x29ff8f6: mov    rdi,r14
    0x29ff8f9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x29ff8fe: mov    rcx,QWORD PTR [rip+0x11150fb]        # 3b14a00 <GameCore::Game::NameManager::ms_uiComponentID-0xf1098>
    0x29ff905: mov    DWORD PTR [rcx],eax
    0x29ff907: add    rsp,0x38
    0x29ff90b: pop    rbx
    0x29ff90c: pop    r12
    0x29ff90e: pop    r14
    0x29ff910: pop    r15
    0x29ff912: ret
    0x29ff913: mov    rbx,rax
    0x29ff916: mov    rdi,rsp
    0x29ff919: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x29ff91e: mov    rdi,rbx
    0x29ff921: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ff8b0";
}
// XP2 pending 0x29ff930
GameCore::Game::NameManager * GameCore::Game::NameManager::CreateComponent() {
    /* XP2 assembly
    0x29ff930: push   rbp
    0x29ff931: push   r14
    0x29ff933: push   rbx
    0x29ff934: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x29ff939: mov    ebp,eax
    0x29ff93b: lea    rdx,[rip+0x55254c]        # 2f51e8e <typeinfo name for GameCore::Game::NameManager+0x1e>
    0x29ff942: mov    edi,0xf8
    0x29ff947: mov    ecx,0x59
    0x29ff94c: mov    r8d,0x33
    0x29ff952: xor    r9d,r9d
    0x29ff955: mov    esi,ebp
    0x29ff957: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x29ff95c: mov    rbx,rax
    0x29ff95f: mov    rdi,rbx
    0x29ff962: call   1f8d800 <GameCore::Game::NameManager::NameManager()@plt>
    0x29ff967: mov    rax,rbx
    0x29ff96a: pop    rbx
    0x29ff96b: pop    r14
    0x29ff96d: pop    rbp
    0x29ff96e: ret
    0x29ff96f: mov    r14,rax
    0x29ff972: lea    rdx,[rip+0x552515]        # 2f51e8e <typeinfo name for GameCore::Game::NameManager+0x1e>
    0x29ff979: mov    ecx,0x59
    0x29ff97e: mov    r8d,0x33
    0x29ff984: xor    r9d,r9d
    0x29ff987: mov    rdi,rbx
    0x29ff98a: mov    esi,ebp
    0x29ff98c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x29ff991: mov    rdi,r14
    0x29ff994: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ff930";
}
// XP2 pending 0x2a00c30
bool GameCore::Game::NameManager::GetUnitNamePart(const GameCore::Unit::Instance &, uint uiPart, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn) {
    /* XP2 assembly
    0x2a00c30: push   rbp
    0x2a00c31: push   r15
    0x2a00c33: push   r14
    0x2a00c35: push   r13
    0x2a00c37: push   r12
    0x2a00c39: push   rbx
    0x2a00c3a: sub    rsp,0x18
    0x2a00c3e: mov    r15,r8
    0x2a00c41: mov    r14,rcx
    0x2a00c44: mov    ebp,edx
    0x2a00c46: mov    rbx,rdi
    0x2a00c49: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2a00c4e: test   rax,rax
    0x2a00c51: je     2a00ce4
    0x2a00c57: mov    r13,QWORD PTR [rbx+0xe0]
    0x2a00c5e: mov    r12,QWORD PTR [rbx+0xe8]
    0x2a00c65: mov    rbx,rsp
    0x2a00c68: mov    rdi,rbx
    0x2a00c6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2a00c70: mov    DWORD PTR [rsp+0x8],ebp
    0x2a00c74: lea    rdi,[rsp+0x10]
    0x2a00c79: mov    rsi,rbx
    0x2a00c7c: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2a00c81: lea    rdx,[rsp+0x8]
    0x2a00c86: mov    rdi,r13
    0x2a00c89: mov    rsi,r12
    0x2a00c8c: call   2a01d60 <std::__1::pair<std::__1::__wrap_iter<std::__1::tuple<unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >*>, std::__1::__wrap_iter<std::__1::tuple<unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >*> > std::__1::__equal_range<GameCore::Game::NameManager::GetUnitNamePart(GameCore::Unit::Instance const&, unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>)::$_4&, std::__1::__wrap_iter<std::__1::tuple<unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >*>, std::__1::tuple<unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> > >(std::__1::__wrap_iter<std::__1::tuple<unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >*>, std::__1::__wrap_iter<std::__1::tuple<unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >*>, std::__1::tuple<unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> > const&, GameCore::Game::NameManager::GetUnitNamePart(GameCore::Unit::Instance const&, unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>)::$_4&)>
    0x2a00c91: mov    r12,rax
    0x2a00c94: mov    rbx,rdx
    0x2a00c97: lea    rdi,[rsp+0x8]
    0x2a00c9c: call   1e88190 <std::__1::tuple<unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~tuple()@plt>
    0x2a00ca1: mov    rdi,rsp
    0x2a00ca4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a00ca9: sub    rbx,r12
    0x2a00cac: test   ebx,0xffff0
    0x2a00cb2: je     2a00ce4
    0x2a00cb4: shr    ebx,0x4
    0x2a00cb7: movzx  esi,bx
    0x2a00cba: lea    rdx,[rip+0x55160a]        # 2f522cb <typeinfo name for GameCore::Game::NameManager+0x45b>
    0x2a00cc1: mov    rdi,r15
    0x2a00cc4: call   1e6d460 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::operator()(unsigned short, char const*) const@plt>
    0x2a00cc9: movzx  eax,ax
    0x2a00ccc: shl    rax,0x4
    0x2a00cd0: lea    rsi,[r12+rax*1]
    0x2a00cd4: add    rsi,0x8
    0x2a00cd8: mov    rdi,r14
    0x2a00cdb: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2a00ce0: mov    al,0x1
    0x2a00ce2: jmp    2a00ce6
    0x2a00ce4: xor    eax,eax
    0x2a00ce6: add    rsp,0x18
    0x2a00cea: pop    rbx
    0x2a00ceb: pop    r12
    0x2a00ced: pop    r13
    0x2a00cef: pop    r14
    0x2a00cf1: pop    r15
    0x2a00cf3: pop    rbp
    0x2a00cf4: ret
    0x2a00cf5: mov    rbx,rax
    0x2a00cf8: lea    rdi,[rsp+0x8]
    0x2a00cfd: call   1e88190 <std::__1::tuple<unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~tuple()@plt>
    0x2a00d02: jmp    2a00d07
    0x2a00d04: mov    rbx,rax
    0x2a00d07: mov    rdi,rsp
    0x2a00d0a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a00d0f: mov    rdi,rbx
    0x2a00d12: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a00c30";
}
// XP2 pending 0x2a00d20
uint GameCore::Game::NameManager::GetUnitNamePrefix(const GameCore::Unit::Instance & unit) {
    /* XP2 assembly
    0x2a00d20: push   r14
    0x2a00d22: push   rbx
    0x2a00d23: push   rax
    0x2a00d24: mov    rbx,rsi
    0x2a00d27: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2a00d2c: mov    r14,rax
    0x2a00d2f: mov    rdi,rbx
    0x2a00d32: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2a00d37: mov    rdi,r14
    0x2a00d3a: mov    esi,eax
    0x2a00d3c: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2a00d41: mov    ebx,0x5ec7dee4
    0x2a00d46: test   rax,rax
    0x2a00d49: je     2a00d90
    0x2a00d4b: mov    rdi,rax
    0x2a00d4e: call   1e3a800 <GameCore::Definition::Unit::GetPromotionClassHash() const@plt>
    0x2a00d53: cmp    eax,0xd3ca785
    0x2a00d58: jg     2a00d6f
    0x2a00d5a: cmp    eax,0xf3d8b4e2
    0x2a00d5f: je     2a00d84
    0x2a00d61: cmp    eax,0xf8a352ea
    0x2a00d66: jne    2a00d90
    0x2a00d68: mov    ebx,0x3c911ac4
    0x2a00d6d: jmp    2a00d90
    0x2a00d6f: cmp    eax,0xd3ca786
    0x2a00d74: je     2a00d8b
    0x2a00d76: cmp    eax,0x7c2e488b
    0x2a00d7b: jne    2a00d90
    0x2a00d7d: mov    ebx,0x689c153d
    0x2a00d82: jmp    2a00d90
    0x2a00d84: mov    ebx,0x5bf076e1
    0x2a00d89: jmp    2a00d90
    0x2a00d8b: mov    ebx,0xcf985825
    0x2a00d90: mov    eax,ebx
    0x2a00d92: add    rsp,0x8
    0x2a00d96: pop    rbx
    0x2a00d97: pop    r14
    0x2a00d99: ret
    */
    throw "TODO: reconstruct 0x2a00d20";
}
// XP2 pending 0x2a00da0
uint GameCore::Game::NameManager::GetUnitNameSuffix(const GameCore::Unit::Instance & unit) {
    /* XP2 assembly
    0x2a00da0: push   rbp
    0x2a00da1: push   r14
    0x2a00da3: push   rbx
    0x2a00da4: mov    rbx,rsi
    0x2a00da7: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2a00dac: mov    rbp,rax
    0x2a00daf: mov    rdi,rbx
    0x2a00db2: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2a00db7: mov    rdi,rbp
    0x2a00dba: mov    esi,eax
    0x2a00dbc: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2a00dc1: mov    rbx,rax
    0x2a00dc4: mov    r14d,0x5f1e0fcd
    0x2a00dca: test   rbx,rbx
    0x2a00dcd: je     2a00e36
    0x2a00dcf: mov    rdi,rbx
    0x2a00dd2: call   1f5fe00 <GameCore::Definition::Unit::GetDomainHash() const@plt>
    0x2a00dd7: mov    ebp,eax
    0x2a00dd9: mov    rdi,rbx
    0x2a00ddc: call   1e3a800 <GameCore::Definition::Unit::GetPromotionClassHash() const@plt>
    0x2a00de1: cmp    ebp,0x643eada3
    0x2a00de7: je     2a00e28
    0x2a00de9: cmp    ebp,0x5397d46f
    0x2a00def: je     2a00e30
    0x2a00df1: cmp    ebp,0xb6e1baac
    0x2a00df7: jne    2a00e36
    0x2a00df9: cmp    eax,0xd3ca785
    0x2a00dfe: jle    2a00e3e
    0x2a00e00: cmp    eax,0x1ccacbf8
    0x2a00e05: jle    2a00e55
    0x2a00e07: cmp    eax,0x1ccacbf9
    0x2a00e0c: je     2a00e81
    0x2a00e0e: cmp    eax,0x7c2e488b
    0x2a00e13: je     2a00e99
    0x2a00e19: cmp    eax,0x30fa72c3
    0x2a00e1e: jne    2a00e36
    0x2a00e20: mov    r14d,0x597a3134
    0x2a00e26: jmp    2a00e36
    0x2a00e28: mov    r14d,0x1968f1d9
    0x2a00e2e: jmp    2a00e36
    0x2a00e30: mov    r14d,0xd866c6eb
    0x2a00e36: mov    eax,r14d
    0x2a00e39: pop    rbx
    0x2a00e3a: pop    r14
    0x2a00e3c: pop    rbp
    0x2a00e3d: ret
    0x2a00e3e: cmp    eax,0xf3d8b4e1
    0x2a00e43: jg     2a00e6b
    0x2a00e45: cmp    eax,0x99e11a9f
    0x2a00e4a: je     2a00e81
    0x2a00e4c: cmp    eax,0xf056b486
    0x2a00e51: je     2a00e63
    0x2a00e53: jmp    2a00e36
    0x2a00e55: cmp    eax,0xd3ca786
    0x2a00e5a: je     2a00e89
    0x2a00e5c: cmp    eax,0x15780fde
    0x2a00e61: jne    2a00e36
    0x2a00e63: mov    r14d,0x61ad12f2
    0x2a00e69: jmp    2a00e36
    0x2a00e6b: cmp    eax,0xf3d8b4e2
    0x2a00e70: je     2a00e91
    0x2a00e72: cmp    eax,0xf8a352ea
    0x2a00e77: jne    2a00e36
    0x2a00e79: mov    r14d,0x7e225b79
    0x2a00e7f: jmp    2a00e36
    0x2a00e81: mov    r14d,0xba51fd63
    0x2a00e87: jmp    2a00e36
    0x2a00e89: mov    r14d,0xb914a956
    0x2a00e8f: jmp    2a00e36
    0x2a00e91: mov    r14d,0x9558e8d2
    0x2a00e97: jmp    2a00e36
    0x2a00e99: mov    r14d,0x6945c414
    0x2a00e9f: jmp    2a00e36
    */
    throw "TODO: reconstruct 0x2a00da0";
}
// XP2 pending 0x2a00eb0
bool GameCore::Game::NameManager::GenerateUnitName(const GameCore::Unit::Instance & unit, uint uiUnitNamePrefix, uint uiUnitNameSuffix, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn) {
    /* XP2 assembly
    0x2a00eb0: push   rbp
    0x2a00eb1: push   r15
    0x2a00eb3: push   r14
    0x2a00eb5: push   r13
    0x2a00eb7: push   r12
    0x2a00eb9: push   rbx
    0x2a00eba: sub    rsp,0x58
    0x2a00ebe: mov    rbp,r9
    0x2a00ec1: mov    QWORD PTR [rsp+0x20],r8
    0x2a00ec6: mov    r15d,ecx
    0x2a00ec9: mov    r12d,edx
    0x2a00ecc: mov    rbx,rsi
    0x2a00ecf: mov    r13,rdi
    0x2a00ed2: lea    rsi,[rip+0x55140f]        # 2f522e8 <typeinfo name for GameCore::Game::NameManager+0x478>
    0x2a00ed9: lea    rdi,[rsp+0x18]
    0x2a00ede: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2a00ee3: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2a00ee8: mov    r14,rax
    0x2a00eeb: mov    rdi,rbx
    0x2a00eee: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2a00ef3: mov    rdi,r14
    0x2a00ef6: mov    esi,eax
    0x2a00ef8: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2a00efd: test   rax,rax
    0x2a00f00: je     2a00f22
    0x2a00f02: mov    rdi,rax
    0x2a00f05: call   1e3a800 <GameCore::Definition::Unit::GetPromotionClassHash() const@plt>
    0x2a00f0a: cmp    eax,0xf3d8b4e2
    0x2a00f0f: jne    2a00f22
    0x2a00f11: lea    rsi,[rip+0x5513eb]        # 2f52303 <typeinfo name for GameCore::Game::NameManager+0x493>
    0x2a00f18: lea    rdi,[rsp+0x18]
    0x2a00f1d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2a00f22: lea    rdi,[rsp+0x10]
    0x2a00f27: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2a00f2c: lea    rdi,[rsp+0x8]
    0x2a00f31: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2a00f36: lea    rdi,[rsp+0x40]
    0x2a00f3b: mov    rsi,rbp
    0x2a00f3e: call   1e16b10 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::FastDelegate2(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> const&)@plt>
    0x2a00f43: lea    rcx,[rsp+0x10]
    0x2a00f48: lea    r8,[rsp+0x40]
    0x2a00f4d: mov    rdi,r13
    0x2a00f50: mov    edx,r12d
    0x2a00f53: call   1eaa710 <GameCore::Game::NameManager::GetUnitNamePart(GameCore::Unit::Instance const&, unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>)@plt>
    0x2a00f58: test   al,al
    0x2a00f5a: je     2a00fc9
    0x2a00f5c: lea    rdi,[rsp+0x28]
    0x2a00f61: mov    rsi,rbp
    0x2a00f64: call   1e16b10 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::FastDelegate2(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> const&)@plt>
    0x2a00f69: lea    rcx,[rsp+0x8]
    0x2a00f6e: lea    r8,[rsp+0x28]
    0x2a00f73: mov    rdi,r13
    0x2a00f76: mov    edx,r15d
    0x2a00f79: call   1eaa710 <GameCore::Game::NameManager::GetUnitNamePart(GameCore::Unit::Instance const&, unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>)@plt>
    0x2a00f7e: test   al,al
    0x2a00f80: je     2a00fc9
    0x2a00f82: lea    rdi,[rsp+0x18]
    0x2a00f87: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a00f8c: mov    r14,rax
    0x2a00f8f: lea    rdi,[rsp+0x10]
    0x2a00f94: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a00f99: mov    r15,rax
    0x2a00f9c: lea    rdi,[rsp+0x8]
    0x2a00fa1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a00fa6: mov    rbp,rax
    0x2a00fa9: mov    bl,0x1
    0x2a00fab: lea    rsi,[rip+0x55136c]        # 2f5231e <typeinfo name for GameCore::Game::NameManager+0x4ae>
    0x2a00fb2: xor    eax,eax
    0x2a00fb4: mov    rdi,QWORD PTR [rsp+0x20]
    0x2a00fb9: mov    rdx,r14
    0x2a00fbc: mov    rcx,r15
    0x2a00fbf: mov    r8,rbp
    0x2a00fc2: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2a00fc7: jmp    2a00fcb
    0x2a00fc9: xor    ebx,ebx
    0x2a00fcb: lea    rdi,[rsp+0x8]
    0x2a00fd0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a00fd5: lea    rdi,[rsp+0x10]
    0x2a00fda: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a00fdf: lea    rdi,[rsp+0x18]
    0x2a00fe4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a00fe9: mov    eax,ebx
    0x2a00feb: add    rsp,0x58
    0x2a00fef: pop    rbx
    0x2a00ff0: pop    r12
    0x2a00ff2: pop    r13
    0x2a00ff4: pop    r14
    0x2a00ff6: pop    r15
    0x2a00ff8: pop    rbp
    0x2a00ff9: ret
    0x2a00ffa: mov    rbx,rax
    0x2a00ffd: jmp    2a0102a
    0x2a00fff: mov    rbx,rax
    0x2a01002: jmp    2a01020
    0x2a01004: mov    rbx,rax
    0x2a01007: jmp    2a0102a
    0x2a01009: mov    rbx,rax
    0x2a0100c: jmp    2a0102a
    0x2a0100e: mov    rbx,rax
    0x2a01011: jmp    2a0102a
    0x2a01013: mov    rbx,rax
    0x2a01016: lea    rdi,[rsp+0x8]
    0x2a0101b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a01020: lea    rdi,[rsp+0x10]
    0x2a01025: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a0102a: lea    rdi,[rsp+0x18]
    0x2a0102f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a01034: mov    rdi,rbx
    0x2a01037: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a00eb0";
}
// XP2 pending 0x2a01040
bool GameCore::Game::NameManager::GenerateUnitName(const GameCore::Unit::Instance & unit, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn) {
    /* XP2 assembly
    0x2a01040: push   rbp
    0x2a01041: push   r15
    0x2a01043: push   r14
    0x2a01045: push   r13
    0x2a01047: push   r12
    0x2a01049: push   rbx
    0x2a0104a: sub    rsp,0x28
    0x2a0104e: mov    r15,rcx
    0x2a01051: mov    QWORD PTR [rsp+0x8],rdx
    0x2a01056: mov    rbx,rsi
    0x2a01059: mov    r12,rdi
    0x2a0105c: call   1e288b0 <GameCore::Game::NameManager::GetUnitNamePrefix(GameCore::Unit::Instance const&)@plt>
    0x2a01061: mov    r13d,eax
    0x2a01064: mov    rsi,rbx
    0x2a01067: call   1e0e8e0 <GameCore::Game::NameManager::GetUnitNameSuffix(GameCore::Unit::Instance const&)@plt>
    0x2a0106c: mov    ebp,eax
    0x2a0106e: lea    r14,[rsp+0x10]
    0x2a01073: mov    rdi,r14
    0x2a01076: mov    rsi,r15
    0x2a01079: call   1e16b10 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::FastDelegate2(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> const&)@plt>
    0x2a0107e: mov    rdi,r12
    0x2a01081: mov    rsi,rbx
    0x2a01084: mov    edx,r13d
    0x2a01087: mov    ecx,ebp
    0x2a01089: mov    r8,QWORD PTR [rsp+0x8]
    0x2a0108e: mov    r9,r14
    0x2a01091: call   1e34090 <GameCore::Game::NameManager::GenerateUnitName(GameCore::Unit::Instance const&, unsigned int, unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>)@plt>
    0x2a01096: add    rsp,0x28
    0x2a0109a: pop    rbx
    0x2a0109b: pop    r12
    0x2a0109d: pop    r13
    0x2a0109f: pop    r14
    0x2a010a1: pop    r15
    0x2a010a3: pop    rbp
    0x2a010a4: ret
    */
    throw "TODO: reconstruct 0x2a01040";
}
#endif // XP2 scaffold
