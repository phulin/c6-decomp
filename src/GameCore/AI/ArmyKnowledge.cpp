#include "GameCore/AI/ArmyKnowledge.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::AI {

// XP2 pending 0x1ffd7c0
AutoVariableString ArmyKnowledge::toString() const {
    /* XP2 assembly
    0x1ffd7c0: push   rbp
    0x1ffd7c1: push   r15
    0x1ffd7c3: push   r14
    0x1ffd7c5: push   r13
    0x1ffd7c7: push   r12
    0x1ffd7c9: push   rbx
    0x1ffd7ca: sub    rsp,0x18
    0x1ffd7ce: mov    rbp,rsi
    0x1ffd7d1: mov    r13,rdi
    0x1ffd7d4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1ffd7d9: mov    rdi,rbp
    0x1ffd7dc: call   1e85270 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffd7e1: mov    r14,rax
    0x1ffd7e4: mov    rdi,rbp
    0x1ffd7e7: call   1e2cf50 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffd7ec: mov    QWORD PTR [rsp+0x10],rax
    0x1ffd7f1: cmp    r14,rax
    0x1ffd7f4: je     1ffd8ad
    0x1ffd7fa: lea    rbx,[rip+0xe004bb]        # 2dfdcbc <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x18c>
    0x1ffd801: xor    ebp,ebp
    0x1ffd803: mov    rdi,r14
    0x1ffd806: call   1f6db70 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1ffd80b: mov    ecx,eax
    0x1ffd80d: xor    eax,eax
    0x1ffd80f: mov    rdi,r13
    0x1ffd812: mov    rsi,rbx
    0x1ffd815: mov    edx,ebp
    0x1ffd817: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x1ffd81c: mov    DWORD PTR [rsp+0xc],ebp
    0x1ffd820: mov    rdi,r14
    0x1ffd823: call   1e55300 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffd828: mov    r12,rax
    0x1ffd82b: mov    rdi,r14
    0x1ffd82e: call   1e047d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffd833: mov    r15,rax
    0x1ffd836: cmp    r12,r15
    0x1ffd839: jne    1ffd849
    0x1ffd83b: jmp    1ffd890
    0x1ffd83d: nop    DWORD PTR [rax]
    0x1ffd840: add    r12,0x20
    0x1ffd844: cmp    r12,r15
    0x1ffd847: je     1ffd890
    0x1ffd849: mov    ecx,DWORD PTR [r12+0xc]
    0x1ffd84e: mov    r8d,DWORD PTR [r12+0x10]
    0x1ffd853: mov    r9d,DWORD PTR [r12+0x14]
    0x1ffd858: mov    edx,DWORD PTR [r12]
    0x1ffd85c: mov    r10d,DWORD PTR [r12+0x4]
    0x1ffd861: mov    r11d,DWORD PTR [r12+0x8]
    0x1ffd866: mov    ebp,DWORD PTR [r12+0x1c]
    0x1ffd86b: mov    ebx,DWORD PTR [r12+0x18]
    0x1ffd870: mov    eax,0x0
    0x1ffd875: mov    rdi,r13
    0x1ffd878: lea    rsi,[rip+0xe0044c]        # 2dfdccb <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x19b>
    0x1ffd87f: push   rbx
    0x1ffd880: push   rbp
    0x1ffd881: push   r11
    0x1ffd883: push   r10
    0x1ffd885: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x1ffd88a: add    rsp,0x20
    0x1ffd88e: jmp    1ffd840
    0x1ffd890: mov    ebp,DWORD PTR [rsp+0xc]
    0x1ffd894: add    ebp,0x1
    0x1ffd897: add    r14,0x18
    0x1ffd89b: cmp    r14,QWORD PTR [rsp+0x10]
    0x1ffd8a0: lea    rbx,[rip+0xe00415]        # 2dfdcbc <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x18c>
    0x1ffd8a7: jne    1ffd803
    0x1ffd8ad: mov    rax,r13
    0x1ffd8b0: add    rsp,0x18
    0x1ffd8b4: pop    rbx
    0x1ffd8b5: pop    r12
    0x1ffd8b7: pop    r13
    0x1ffd8b9: pop    r14
    0x1ffd8bb: pop    r15
    0x1ffd8bd: pop    rbp
    0x1ffd8be: ret
    0x1ffd8bf: jmp    1ffd8c1
    0x1ffd8c1: mov    rbp,rax
    0x1ffd8c4: mov    rdi,r13
    0x1ffd8c7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1ffd8cc: mov    rdi,rbp
    0x1ffd8cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1ffd7c0);
}

// Linux XP2 RVA 0x1ffec30
ArmyKnowledge::ArmyKnowledge() = default;

// Linux XP2 RVA 0x1ffec40
ArmyKnowledge::~ArmyKnowledge() = default;

// Linux XP2 RVA 0x1ffec50
void ArmyKnowledge::Initialize() {
    m_armySize.resize(Definitions::GetUnitDefinitions().GetCount());
}

// Linux XP2 RVA 0x1ffec70
void ArmyKnowledge::Uninitialize() {
    m_armySize = ArmyInfoList{};
}

// Linux XP2 RVA 0x1ffec80
void ArmyKnowledge::IncrementTurn() {
    for (auto& units : m_armySize) {
        for (auto it = units.begin(); it != units.end();) {
            if (it->TurnsSinceObservation++ >= 21) it = units.erase(it);
            else ++it;
        }
    }
}

// Linux XP2 RVA 0x1ffed10
void ArmyKnowledge::AddUnit(GameCore::UnitTypes unit, const GameCore::PlotCoord & location, unsigned int damage, GameCore::MilitaryFormationTypes formation, unsigned int unitId) {
    if (int(unit) < 0 || int(unit) >= int(m_armySize.size())) return;
    const auto* map = Context::Globals::GetMap();
    const auto* tile = map ? map->grid.GetPlot(location) : nullptr;
    if (!tile) throw std::logic_error("army observation requires a mapped location");
    const Map::Plot::Instance plot{map->terrain, *tile, map->regions.owners};
    const unsigned area = plot.GetAreaID();
    const auto* region = plot.GetRegion();
    const unsigned regionId = region ? region->GetID() : UINT32_MAX;
    auto& units = m_armySize[unsigned(unit)];
    for (auto& existing : units) {
        if (existing.UnitId != unitId) continue;
        existing.TurnsSinceObservation = 0;
        existing.Location = location;
        existing.AreaId = area;
        existing.RegionId = regionId;
        existing.KnownDamage = int(damage);
        existing.MilitaryFormation = formation;
        return;
    }
    UnitInfo sighting;
    sighting.UnitId = unitId;
    sighting.Location = location;
    sighting.AreaId = area;
    sighting.RegionId = regionId;
    sighting.KnownDamage = int(damage);
    sighting.MilitaryFormation = formation;
    sighting.TurnsSinceObservation = 0;
    units.push_back(sighting);
}

// Linux XP2 RVA 0x1ffeee0
int ArmyKnowledge::operator[](unsigned int index) const {
    return index < m_armySize.size() ? int(m_armySize[index].size()) : 0;
}

// Linux XP2 RVA 0x1ffef20
unsigned int ArmyKnowledge::GetUnit(unsigned int unitType, unsigned int index) const {
    if (unitType >= m_armySize.size() || index >= m_armySize[unitType].size()) return UINT32_MAX;
    return m_armySize[unitType][index].UnitId;
}

// Linux XP2 RVA 0x1ffef80
int ArmyKnowledge::At(unsigned int index, const GameCore::PlotCoord & loc, unsigned int range, unsigned int numTurns) const {
    if (index >= m_armySize.size()) return 0;
    const auto* map = Context::Globals::GetMap();
    unsigned count = 0;
    for (const auto& unit : m_armySize[index]) {
        if (unit.TurnsSinceObservation <= numTurns &&
            unsigned(map->grid.GetPlotDistance(loc, unit.Location)) <= range) ++count;
    }
    return int(count);
}

// Linux XP2 RVA 0x1fff030
int ArmyKnowledge::UnitsAt(unsigned index, const Simulation::PlotCoord& loc, unsigned range, std::vector<UnitInfo>& info, unsigned numTurns, const GameCore::Map::IInstance& map) const {
    if (index >= m_armySize.size()) return 0;
    info.clear();
    for (const auto& unit : m_armySize[index]) {
        if (int(numTurns) >= 0 && unit.TurnsSinceObservation > numTurns) continue;
        if (unsigned(map.GetPlotDistance(loc, unit.Location)) <= range) info.push_back(unit);
    }
    return int(info.size());
}

// Linux XP2 RVA 0x1fff100
int ArmyKnowledge::UnitsIn(unsigned int index, unsigned int area, unsigned int region, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const {
    if (index >= m_armySize.size()) return 0;
    Context::Globals::GetMap();
    info.clear();
    for (const auto& unit : m_armySize[index])
        if (unit.AreaId == area || unit.RegionId == region) info.push_back(unit);
    return int(info.size());
}

// Linux XP2 RVA 0x1fff1a0
int ArmyKnowledge::Units(unsigned int index, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const {
    if (index >= m_armySize.size()) return 0;
    Context::Globals::GetMap();
    info.clear();
    for (const auto& unit : m_armySize[index]) info.push_back(unit);
    return int(info.size());
}

// Linux XP2 RVA 0x1fff230
void ArmyKnowledge::Reset() {
    for (auto& units : m_armySize) units.clear();
}

// XP2 pending 0x1fff270
void ArmyKnowledge::LogArmyKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
    /* XP2 assembly
    0x1fff270: push   rbp
    0x1fff271: push   r15
    0x1fff273: push   r14
    0x1fff275: push   r13
    0x1fff277: push   r12
    0x1fff279: push   rbx
    0x1fff27a: sub    rsp,0x28
    0x1fff27e: mov    rbp,rcx
    0x1fff281: mov    r14d,edx
    0x1fff284: mov    ebx,esi
    0x1fff286: mov    r13,rdi
    0x1fff289: test   rbp,rbp
    0x1fff28c: je     1fff431
    0x1fff292: mov    rdi,r13
    0x1fff295: call   1f8aaa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fff29a: test   eax,eax
    0x1fff29c: je     1fff431
    0x1fff2a2: mov    DWORD PTR [rsp+0x10],ebx
    0x1fff2a6: mov    QWORD PTR [rsp+0x20],rbp
    0x1fff2ab: mov    DWORD PTR [rsp+0x14],r14d
    0x1fff2b0: lea    rsi,[rip+0xdfda9b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x1fff2b7: lea    rdi,[rsp+0x8]
    0x1fff2bc: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x1fff2c1: mov    rdi,rsp
    0x1fff2c4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x1fff2c9: xor    r15d,r15d
    0x1fff2cc: mov    QWORD PTR [rsp+0x18],r13
    0x1fff2d1: jmp    1fff2e4
    0x1fff2d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fff2e0: add    r15,0x1
    0x1fff2e4: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fff2e9: mov    rdi,rax
    0x1fff2ec: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x1fff2f1: mov    eax,eax
    0x1fff2f3: cmp    r15,rax
    0x1fff2f6: jae    1fff3ec
    0x1fff2fc: mov    rdi,r13
    0x1fff2ff: mov    rsi,r15
    0x1fff302: call   1f01720 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x1fff307: mov    r14,rax
    0x1fff30a: mov    rdi,r14
    0x1fff30d: call   1f6db70 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fff312: test   eax,eax
    0x1fff314: je     1fff2e0
    0x1fff316: mov    rdi,r14
    0x1fff319: call   1e55300 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fff31e: mov    rbx,rax
    0x1fff321: mov    rdi,r14
    0x1fff324: call   1e047d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fff329: mov    r12,rax
    0x1fff32c: cmp    rbx,r12
    0x1fff32f: je     1fff370
    0x1fff331: mov    rbp,rbx
    0x1fff334: add    rbp,0x20
    0x1fff338: cmp    rbp,r12
    0x1fff33b: je     1fff370
    0x1fff33d: nop    DWORD PTR [rax]
    0x1fff340: mov    rdi,rbx
    0x1fff343: mov    rsi,rbp
    0x1fff346: call   2002370 <GameCore::AI::ArmyKnowledge::LogArmyKnowledge(int, GameCore::PlayerTypes, GameCore::Interfaces::ILogFile1*) const::$_0::operator()(GameCore::AI::UnitInfo const&, GameCore::AI::UnitInfo const&) const>
    0x1fff34b: mov    r13,rbp
    0x1fff34e: test   al,al
    0x1fff350: jne    1fff355
    0x1fff352: mov    r13,rbx
    0x1fff355: add    rbp,0x20
    0x1fff359: mov    rbx,r13
    0x1fff35c: cmp    r12,rbp
    0x1fff35f: jne    1fff340
    0x1fff361: jmp    1fff373
    0x1fff363: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fff370: mov    r13,rbx
    0x1fff373: mov    rdi,r14
    0x1fff376: call   1e047d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fff37b: cmp    r13,rax
    0x1fff37e: je     1fff390
    0x1fff380: mov    r12d,DWORD PTR [r13+0xc]
    0x1fff384: jmp    1fff396
    0x1fff386: cs nop WORD PTR [rax+rax*1+0x0]
    0x1fff390: mov    r12d,0xffffffff
    0x1fff396: mov    r13,QWORD PTR [rsp+0x18]
    0x1fff39b: mov    rbp,rsp
    0x1fff39e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fff3a3: mov    rdi,rax
    0x1fff3a6: mov    esi,r15d
    0x1fff3a9: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x1fff3ae: mov    rdi,rax
    0x1fff3b1: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x1fff3b6: mov    rbx,rax
    0x1fff3b9: mov    rdi,r14
    0x1fff3bc: call   1f6db70 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fff3c1: mov    ecx,eax
    0x1fff3c3: xor    eax,eax
    0x1fff3c5: mov    rdi,rbp
    0x1fff3c8: lea    rsi,[rip+0xdfe94d]        # 2dfdd1c <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x1ec>
    0x1fff3cf: mov    rdx,rbx
    0x1fff3d2: mov    r8d,r12d
    0x1fff3d5: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x1fff3da: lea    rdi,[rsp+0x8]
    0x1fff3df: mov    rsi,rbp
    0x1fff3e2: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x1fff3e7: jmp    1fff2e0
    0x1fff3ec: mov    rbx,QWORD PTR [rsp+0x20]
    0x1fff3f1: mov    rax,QWORD PTR [rbx]
    0x1fff3f4: mov    r14,QWORD PTR [rax+0x10]
    0x1fff3f8: lea    rdi,[rsp+0x8]
    0x1fff3fd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x1fff402: mov    rbp,rax
    0x1fff405: lea    rsi,[rip+0xdfe91a]        # 2dfdd26 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x1f6>
    0x1fff40c: xor    eax,eax
    0x1fff40e: mov    rdi,rbx
    0x1fff411: mov    edx,DWORD PTR [rsp+0x10]
    0x1fff415: mov    ecx,DWORD PTR [rsp+0x14]
    0x1fff419: mov    r8,rbp
    0x1fff41c: call   r14
    0x1fff41f: mov    rdi,rsp
    0x1fff422: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fff427: lea    rdi,[rsp+0x8]
    0x1fff42c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fff431: add    rsp,0x28
    0x1fff435: pop    rbx
    0x1fff436: pop    r12
    0x1fff438: pop    r13
    0x1fff43a: pop    r14
    0x1fff43c: pop    r15
    0x1fff43e: pop    rbp
    0x1fff43f: ret
    0x1fff440: jmp    1fff449
    0x1fff442: mov    rbx,rax
    0x1fff445: jmp    1fff454
    0x1fff447: jmp    1fff449
    0x1fff449: mov    rbx,rax
    0x1fff44c: mov    rdi,rsp
    0x1fff44f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fff454: lea    rdi,[rsp+0x8]
    0x1fff459: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fff45e: mov    rdi,rbx
    0x1fff461: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fff270);
}

// Linux XP2 RVA 0x20bcfb0
unsigned int ArmyKnowledge::size() const {
    return m_armySize.size();
}

// Linux XP2 RVA 0x20f3390
GameCore::AI::ArmyKnowledge::const_iterator ArmyKnowledge::begin() const {
    return m_armySize.begin();
}

// Linux XP2 RVA 0x20f33a0
GameCore::AI::ArmyKnowledge::const_iterator ArmyKnowledge::end() const {
    return m_armySize.end();
}

// Linux XP2 RVA 0x21b1010
GameCore::AI::ArmyKnowledge & ArmyKnowledge::operator=(const GameCore::AI::ArmyKnowledge &) = default;

} // namespace GameCore::AI
