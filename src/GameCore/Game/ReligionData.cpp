#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/City/Religion.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Simulation/Religion/Statistics.hpp"
#include "Simulation/Religion/Types.hpp"
#include "Simulation/Religion/Signals.hpp"
#include "Simulation/Religion/Store.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"

#include <algorithm>
#include <limits>
#include <map>
#include <stdexcept>



namespace Simulation::Religion {
namespace {
using I32 = std::int32_t;
using I64 = std::int64_t;
I32 add(I32 a, I32 b) { return I32(I64{a} + b); }
}
}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a15870
ReligionData ReligionData::Default() { return {}; }
// Linux XP2 RVA 0x2a15920
ReligionData ReligionData::Founded(Simulation::Religion::Id type, Simulation::Religion::Id founder, bool, Simulation::Religion::Id turn) {
    return {.type = type, .founder = founder, .founded_turn = turn};
}
// Linux XP2 RVA 0x28c55e0
ReligionData ReligionData::Copy(const ReligionData& source) { return source; }
// Linux XP2 RVA 0x2a19a20
ReligionData ReligionData::Move(ReligionData&& source) { return std::move(source); }
// Linux XP2 RVA 0x2428e70
void ReligionData::SetAwardsEnvoyReligiousPressure(Simulation::Religion::Id delta) {
    envoy_pressure = Simulation::Religion::add(envoy_pressure, delta);
}
// Linux XP2 RVA 0x2b25b20
Simulation::Religion::Id ReligionData::GetAwardsEnvoyReligiousPressure() const { return envoy_pressure; }
// Linux XP2 RVA 0x2422200
void ReligionData::SetAwardsEnvoy(bool value) { awards_envoy = value; }
// Linux XP2 RVA 0x28c5460
bool ReligionData::IsAwardsEnvoy() const { return awards_envoy; }
// Linux XP2 RVA 0x2422250
void ReligionData::SetAutoSpreadsToNewCities(bool value) { auto_spreads = value; }
// Linux XP2 RVA 0x2d9e7b0
bool ReligionData::IsAutoSpreadsToNewCities() const { return auto_spreads; }
// XP2 pending 0x28c56a0
void ReligionData::Destruct() {
    /* XP2 assembly
    0x28c56a0: push   rbx
    0x28c56a1: mov    rbx,rdi
    0x28c56a4: lea    rdi,[rbx+0x60]
    0x28c56a8: call   1ec90f0 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::~vector()@plt>
    0x28c56ad: lea    rdi,[rbx+0x40]
    0x28c56b1: call   1ee1000 <eastl::vector<GameCore::BuildingTypes, eastl::allocator>::~vector()@plt>
    0x28c56b6: lea    rdi,[rbx+0x20]
    0x28c56ba: call   1f364a0 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::~vector()@plt>
    0x28c56bf: add    rbx,0x18
    0x28c56c3: mov    rdi,rbx
    0x28c56c6: pop    rbx
    0x28c56c7: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    ::xp2::unimplemented(0x28c56a0);
}
// XP2 pending 0x2a159f0
String::Basic ReligionData::GetName() const {
    /* XP2 assembly
    0x2a159f0: push   rbp
    0x2a159f1: push   r15
    0x2a159f3: push   r14
    0x2a159f5: push   rbx
    0x2a159f6: push   rax
    0x2a159f7: mov    rbx,rsi
    0x2a159fa: mov    r14,rdi
    0x2a159fd: lea    rsi,[rip+0x53d2c6]        # 2f52cca <typeinfo name for GameCore::Game::Religion+0x1a>
    0x2a15a04: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2a15a09: mov    ebp,DWORD PTR [rbx]
    0x2a15a0b: cmp    ebp,0xffffffff
    0x2a15a0e: je     2a15a63
    0x2a15a10: call   1f69a30 <GameCore::Definitions::GetReligionDefinitions()@plt>
    0x2a15a15: mov    rdi,rax
    0x2a15a18: call   1ef8770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::GetCount() const@plt>
    0x2a15a1d: cmp    ebp,eax
    0x2a15a1f: jge    2a15a63
    0x2a15a21: call   1f69a30 <GameCore::Definitions::GetReligionDefinitions()@plt>
    0x2a15a26: mov    esi,DWORD PTR [rbx]
    0x2a15a28: mov    rdi,rax
    0x2a15a2b: call   1e82290 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::At(unsigned int) const@plt>
    0x2a15a30: mov    r15,rax
    0x2a15a33: mov    rdi,r15
    0x2a15a36: call   1e83a90 <GameCore::Definition::Religion::IsRequiresCustomName() const@plt>
    0x2a15a3b: test   al,al
    0x2a15a3d: je     2a15a50
    0x2a15a3f: add    rbx,0x18
    0x2a15a43: mov    rdi,r14
    0x2a15a46: mov    rsi,rbx
    0x2a15a49: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2a15a4e: jmp    2a15a63
    0x2a15a50: mov    rdi,r15
    0x2a15a53: call   1eb21f0 <GameCore::Definition::Religion::GetName() const@plt>
    0x2a15a58: mov    rdi,r14
    0x2a15a5b: mov    rsi,rax
    0x2a15a5e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2a15a63: mov    rax,r14
    0x2a15a66: add    rsp,0x8
    0x2a15a6a: pop    rbx
    0x2a15a6b: pop    r14
    0x2a15a6d: pop    r15
    0x2a15a6f: pop    rbp
    0x2a15a70: ret
    0x2a15a71: jmp    2a15a75
    0x2a15a73: jmp    2a15a75
    0x2a15a75: mov    rbx,rax
    0x2a15a78: mov    rdi,r14
    0x2a15a7b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a15a80: mov    rdi,rbx
    0x2a15a83: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a159f0);
}
// XP2 pending 0x2a15b00
AutoVariableString ReligionData::toString() const {
    /* XP2 assembly
    0x2a15b00: push   rbp
    0x2a15b01: push   r15
    0x2a15b03: push   r14
    0x2a15b05: push   r13
    0x2a15b07: push   r12
    0x2a15b09: push   rbx
    0x2a15b0a: push   rax
    0x2a15b0b: mov    r15,rsi
    0x2a15b0e: mov    r14,rdi
    0x2a15b11: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a15b16: mov    esi,0x200
    0x2a15b1b: mov    rdi,r14
    0x2a15b1e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a15b23: mov    eax,DWORD PTR [r15]
    0x2a15b26: mov    DWORD PTR [rsp+0x4],eax
    0x2a15b2a: mov    eax,DWORD PTR [r15+0x4]
    0x2a15b2e: mov    DWORD PTR [rsp],eax
    0x2a15b31: mov    r12d,DWORD PTR [r15+0x8]
    0x2a15b35: lea    rdi,[r15+0x18]
    0x2a15b39: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a15b3e: mov    r9,rax
    0x2a15b41: movzx  r10d,BYTE PTR [r15+0x84]
    0x2a15b49: movzx  ebx,BYTE PTR [r15+0x85]
    0x2a15b51: movzx  ebp,BYTE PTR [r15+0x86]
    0x2a15b59: mov    r11d,DWORD PTR [r15+0x80]
    0x2a15b60: mov    r13d,DWORD PTR [r15+0x88]
    0x2a15b67: sub    rsp,0x8
    0x2a15b6b: lea    rsi,[rip+0x53d164]        # 2f52cd6 <typeinfo name for GameCore::Game::Religion+0x26>
    0x2a15b72: mov    eax,0x0
    0x2a15b77: mov    rdi,r14
    0x2a15b7a: mov    edx,DWORD PTR [rsp+0xc]
    0x2a15b7e: mov    ecx,DWORD PTR [rsp+0x8]
    0x2a15b82: mov    r8d,r12d
    0x2a15b85: push   r13
    0x2a15b87: push   rbp
    0x2a15b88: push   rbx
    0x2a15b89: push   r10
    0x2a15b8b: push   r11
    0x2a15b8d: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a15b92: add    rsp,0x30
    0x2a15b96: add    r15,0x20
    0x2a15b9a: mov    rdi,r15
    0x2a15b9d: call   1fa3350 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::begin() const@plt>
    0x2a15ba2: mov    rbx,rax
    0x2a15ba5: mov    rdi,r15
    0x2a15ba8: call   1eafc00 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::end() const@plt>
    0x2a15bad: cmp    rbx,rax
    0x2a15bb0: je     2a15bf8
    0x2a15bb2: lea    r12,[rip+0x4d72f5]        # 2eeceae <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x64e>
    0x2a15bb9: lea    r13,[rip+0x416ba4]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x2a15bc0: mov    rdi,r15
    0x2a15bc3: call   1fa3350 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::begin() const@plt>
    0x2a15bc8: cmp    rbx,rax
    0x2a15bcb: je     2a15bd8
    0x2a15bcd: mov    rdi,r14
    0x2a15bd0: mov    rsi,r13
    0x2a15bd3: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2a15bd8: mov    edx,DWORD PTR [rbx]
    0x2a15bda: xor    eax,eax
    0x2a15bdc: mov    rdi,r14
    0x2a15bdf: mov    rsi,r12
    0x2a15be2: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2a15be7: add    rbx,0x4
    0x2a15beb: mov    rdi,r15
    0x2a15bee: call   1eafc00 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::end() const@plt>
    0x2a15bf3: cmp    rbx,rax
    0x2a15bf6: jne    2a15bc0
    0x2a15bf8: lea    rsi,[rip+0x4801bb]        # 2e95dba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x68a>
    0x2a15bff: mov    rdi,r14
    0x2a15c02: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2a15c07: mov    rax,r14
    0x2a15c0a: add    rsp,0x8
    0x2a15c0e: pop    rbx
    0x2a15c0f: pop    r12
    0x2a15c11: pop    r13
    0x2a15c13: pop    r14
    0x2a15c15: pop    r15
    0x2a15c17: pop    rbp
    0x2a15c18: ret
    0x2a15c19: jmp    2a15c1b
    0x2a15c1b: mov    rbx,rax
    0x2a15c1e: mov    rdi,r14
    0x2a15c21: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a15c26: mov    rdi,rbx
    0x2a15c29: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a15b00);
}
// XP2 pending 0x2a19de0
GameCore::Game::ReligionData & ReligionData::Assign(GameCore::Game::ReligionData &&) {
    /* XP2 assembly
    0x2a19de0: push   r14
    0x2a19de2: push   rbx
    0x2a19de3: push   rax
    0x2a19de4: mov    r14,rsi
    0x2a19de7: mov    rbx,rdi
    0x2a19dea: mov    eax,DWORD PTR [r14+0x8]
    0x2a19dee: mov    DWORD PTR [rbx+0x8],eax
    0x2a19df1: mov    rax,QWORD PTR [r14]
    0x2a19df4: mov    QWORD PTR [rbx],rax
    0x2a19df7: mov    rax,QWORD PTR [r14+0xc]
    0x2a19dfb: mov    QWORD PTR [rbx+0xc],rax
    0x2a19dff: lea    rdi,[rbx+0x18]
    0x2a19e03: lea    rsi,[r14+0x18]
    0x2a19e07: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2a19e0c: lea    rdi,[rbx+0x20]
    0x2a19e10: lea    rsi,[r14+0x20]
    0x2a19e14: call   1f40be0 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::operator=(eastl::vector<GameCore::BeliefTypes, eastl::allocator>&&)@plt>
    0x2a19e19: lea    rdi,[rbx+0x40]
    0x2a19e1d: lea    rsi,[r14+0x40]
    0x2a19e21: call   1e69d20 <eastl::vector<GameCore::BuildingTypes, eastl::allocator>::operator=(eastl::vector<GameCore::BuildingTypes, eastl::allocator>&&)@plt>
    0x2a19e26: lea    rdi,[rbx+0x60]
    0x2a19e2a: lea    rsi,[r14+0x60]
    0x2a19e2e: call   1f58700 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::operator=(eastl::vector<GameCore::UnitTypes, eastl::allocator>&&)@plt>
    0x2a19e33: mov    rax,QWORD PTR [r14+0x80]
    0x2a19e3a: mov    QWORD PTR [rbx+0x80],rax
    0x2a19e41: mov    eax,DWORD PTR [r14+0x88]
    0x2a19e48: mov    DWORD PTR [rbx+0x88],eax
    0x2a19e4e: mov    rax,rbx
    0x2a19e51: add    rsp,0x8
    0x2a19e55: pop    rbx
    0x2a19e56: pop    r14
    0x2a19e58: ret
    */
    ::xp2::unimplemented(0x2a19de0);
}
// XP2 pending 0x2a1b070
GameCore::Game::ReligionData & ReligionData::Assign(const GameCore::Game::ReligionData &) {
    /* XP2 assembly
    0x2a1b070: push   r14
    0x2a1b072: push   rbx
    0x2a1b073: push   rax
    0x2a1b074: mov    r14,rsi
    0x2a1b077: mov    rbx,rdi
    0x2a1b07a: mov    eax,DWORD PTR [r14+0x10]
    0x2a1b07e: mov    DWORD PTR [rbx+0x10],eax
    0x2a1b081: movups xmm0,XMMWORD PTR [r14]
    0x2a1b085: movups XMMWORD PTR [rbx],xmm0
    0x2a1b088: lea    rdi,[rbx+0x18]
    0x2a1b08c: lea    rsi,[r14+0x18]
    0x2a1b090: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2a1b095: lea    rdi,[rbx+0x20]
    0x2a1b099: lea    rsi,[r14+0x20]
    0x2a1b09d: call   1e4a0a0 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::operator=(eastl::vector<GameCore::BeliefTypes, eastl::allocator> const&)@plt>
    0x2a1b0a2: lea    rdi,[rbx+0x40]
    0x2a1b0a6: lea    rsi,[r14+0x40]
    0x2a1b0aa: call   1ebd6a0 <eastl::vector<GameCore::BuildingTypes, eastl::allocator>::operator=(eastl::vector<GameCore::BuildingTypes, eastl::allocator> const&)@plt>
    0x2a1b0af: lea    rdi,[rbx+0x60]
    0x2a1b0b3: lea    rsi,[r14+0x60]
    0x2a1b0b7: call   1e7a540 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::operator=(eastl::vector<GameCore::UnitTypes, eastl::allocator> const&)@plt>
    0x2a1b0bc: mov    rax,QWORD PTR [r14+0x80]
    0x2a1b0c3: mov    QWORD PTR [rbx+0x80],rax
    0x2a1b0ca: mov    eax,DWORD PTR [r14+0x88]
    0x2a1b0d1: mov    DWORD PTR [rbx+0x88],eax
    0x2a1b0d7: mov    rax,rbx
    0x2a1b0da: add    rsp,0x8
    0x2a1b0de: pop    rbx
    0x2a1b0df: pop    r14
    0x2a1b0e1: ret
    */
    ::xp2::unimplemented(0x2a1b070);
}

} // namespace GameCore::Game
