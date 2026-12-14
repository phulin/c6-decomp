#include "GameCore/AI/Research.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Message/Functions.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include <algorithm>
#include <stdexcept>

namespace GameCore::AI {
namespace {
bool autonomousResearch(const Player::Instance& player) {
    const auto& slot = player.game->config.GetPlayerConfiguration(player.GetID());
    return slot.IsMinor() || slot.level == Simulation::Initialization::barbarian ||
           player.IsFreeCities(player.game->config);
}

bool canQueueResearch(const Player::Instance& player) {
    return autonomousResearch(player) && !player.game->config.GetPlayerConfiguration(player.GetID()).IsHuman();
}

Simulation::PlayerUpkeep& researchUpkeep(const Player::Instance& player) {
    if (auto* upkeep = player.active_upkeep()) return *upkeep;
    throw std::logic_error("missing active research inputs");
}

bool workingResearchContract(Control::Handle& handle) {
    using Simulation::AICities::Progress;
    return handle.get() && (handle->GetProgress() == Progress::active || handle->GetProgress() == Progress::accepted);
}
} // namespace

// Linux XP2 RVA 0x1fe50b0
bool Research::HasAnalyzedTechTree() const {
    return m_treeAnalyzer.IsUpdated() && m_doneOffTurn.m_value;
}

// Linux XP2 RVA 0x210ce40
::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& Research::EditFavoredTechs() {
    return m_favoredTechs.m_value.edit();
}

// XP2 pending 0x2183d20
void Research::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x2183d20: push   rbp
    0x2183d21: push   r14
    0x2183d23: push   rbx
    0x2183d24: sub    rsp,0x10
    0x2183d28: mov    rbx,rsi
    0x2183d2b: mov    r14,rdi
    0x2183d2e: mov    DWORD PTR [rsp+0xc],0x4
    0x2183d36: lea    rsi,[rsp+0xc]
    0x2183d3b: mov    rdi,rbx
    0x2183d3e: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2183d43: mov    rdi,QWORD PTR [r14+0xa0]
    0x2183d4a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2183d4f: mov    DWORD PTR [rsp+0x8],eax
    0x2183d53: lea    rsi,[rsp+0x8]
    0x2183d58: mov    rdi,rbx
    0x2183d5b: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x2183d60: mov    ebp,DWORD PTR [r14+0x258]
    0x2183d67: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2183d6c: mov    rdi,rbx
    0x2183d6f: mov    esi,ebp
    0x2183d71: mov    rdx,rax
    0x2183d74: call   1e4f5c0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2183d79: lea    rdi,[r14+0x230]
    0x2183d80: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x2183d85: mov    rbp,rax
    0x2183d88: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2183d8d: mov    rdi,rbx
    0x2183d90: mov    rsi,rbp
    0x2183d93: mov    rdx,rax
    0x2183d96: call   1ec59d0 <bool Serialization::WriteIndexHashArray<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::OStream&, int const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2183d9b: lea    rsi,[r14+0x260]
    0x2183da2: mov    rdi,rbx
    0x2183da5: call   1f92b20 <Serialization::OStream& operator<< <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>(Serialization::OStream&, FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research> const&)@plt>
    0x2183daa: lea    rdi,[r14+0x208]
    0x2183db1: call   1ede980 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x2183db6: mov    rbp,rax
    0x2183db9: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2183dbe: mov    rdi,rbx
    0x2183dc1: mov    rsi,rbp
    0x2183dc4: mov    rdx,rax
    0x2183dc7: call   1e80560 <bool Serialization::WriteIndexHashArray<GameCore::AI::TechTreeAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::OStream&, GameCore::AI::TechTreeAnalysis const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2183dcc: lea    rsi,[r14+0x130]
    0x2183dd3: mov    rdi,rbx
    0x2183dd6: call   1eaa700 <Serialization::OStream& operator<< <bool, GameCore::AI::Research>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::Research> const&)@plt>
    0x2183ddb: lea    rsi,[r14+0x180]
    0x2183de2: mov    rdi,rbx
    0x2183de5: call   1e160b0 <Serialization::OStream& operator<< <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>(Serialization::OStream&, FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research> const&)@plt>
    0x2183dea: lea    rsi,[r14+0x1a8]
    0x2183df1: mov    rdi,rbx
    0x2183df4: call   1f9ed30 <Serialization::OStream& operator<< <GameCore::AI::BoostManager, GameCore::AI::Research>(Serialization::OStream&, FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research> const&)@plt>
    0x2183df9: lea    rsi,[r14+0x290]
    0x2183e00: mov    rdi,rbx
    0x2183e03: call   1eac8c0 <Serialization::OStream& operator<< <int, GameCore::AI::Research>(Serialization::OStream&, FAutoVariable<int, GameCore::AI::Research> const&)@plt>
    0x2183e08: add    rsp,0x10
    0x2183e0c: pop    rbx
    0x2183e0d: pop    r14
    0x2183e0f: pop    rbp
    0x2183e10: ret
    */
    xp2::unimplemented(0x2183d20);
}

// XP2 pending 0x2183e40
void Research::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2183e40: push   r15
    0x2183e42: push   r14
    0x2183e44: push   r12
    0x2183e46: push   rbx
    0x2183e47: sub    rsp,0x18
    0x2183e4b: mov    r14,rsi
    0x2183e4e: mov    rbx,rdi
    0x2183e51: lea    rsi,[rsp+0x10]
    0x2183e56: mov    rdi,r14
    0x2183e59: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2183e5e: lea    rsi,[rsp+0x14]
    0x2183e63: mov    rdi,r14
    0x2183e66: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2183e6b: mov    edi,DWORD PTR [rsp+0x14]
    0x2183e6f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2183e74: mov    QWORD PTR [rbx+0xa0],rax
    0x2183e7b: mov    rdi,rbx
    0x2183e7e: mov    rsi,rax
    0x2183e81: call   1e3b9b0 <GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)@plt>
    0x2183e86: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2183e8b: mov    rdi,r14
    0x2183e8e: mov    rsi,rax
    0x2183e91: call   1f874b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2183e96: mov    DWORD PTR [rsp+0x8],eax
    0x2183e9a: lea    rdi,[rbx+0x248]
    0x2183ea1: lea    rsi,[rsp+0x8]
    0x2183ea6: call   1e651b0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::operator=(GameCore::TechTypes&&)@plt>
    0x2183eab: lea    r15,[rbx+0x220]
    0x2183eb2: cmp    DWORD PTR [rsp+0x10],0x1
    0x2183eb7: ja     2183f0a
    0x2183eb9: mov    rdi,r14
    0x2183ebc: mov    rsi,r15
    0x2183ebf: call   1f50d10 <Serialization::IStream& operator>><Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>(Serialization::IStream&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>&)@plt>
    0x2183ec4: lea    r12,[rbx+0x260]
    0x2183ecb: mov    rdi,r14
    0x2183ece: mov    rsi,r12
    0x2183ed1: call   1f59240 <Serialization::IStream& operator>><GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>(Serialization::IStream&, FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>&)@plt>
    0x2183ed6: mov    rdi,r15
    0x2183ed9: call   1f138f0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2183ede: mov    r15,rax
    0x2183ee1: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2183ee6: mov    rdi,rax
    0x2183ee9: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2183eee: mov    esi,eax
    0x2183ef0: mov    rdi,r15
    0x2183ef3: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2183ef8: mov    rdi,r12
    0x2183efb: call   1e22b10 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::edit()@plt>
    0x2183f00: mov    rdi,rax
    0x2183f03: call   1e90330 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::Reset()@plt>
    0x2183f08: jmp    2183f3f
    0x2183f0a: mov    rdi,r15
    0x2183f0d: call   1f138f0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2183f12: mov    rdi,rax
    0x2183f15: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2183f1a: mov    r15,rax
    0x2183f1d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2183f22: mov    rdi,r14
    0x2183f25: mov    rsi,r15
    0x2183f28: mov    rdx,rax
    0x2183f2b: call   1f17e80 <bool Serialization::ReadIndexHashArray<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::IStream&, int*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2183f30: lea    rsi,[rbx+0x260]
    0x2183f37: mov    rdi,r14
    0x2183f3a: call   1f59240 <Serialization::IStream& operator>><GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>(Serialization::IStream&, FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>&)@plt>
    0x2183f3f: lea    rdi,[rbx+0x1f8]
    0x2183f46: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2183f4b: mov    rdi,rax
    0x2183f4e: call   1e04120 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2183f53: mov    r15,rax
    0x2183f56: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2183f5b: mov    rdi,r14
    0x2183f5e: mov    rsi,r15
    0x2183f61: mov    rdx,rax
    0x2183f64: call   1f50940 <bool Serialization::ReadIndexHashArray<GameCore::AI::TechTreeAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::IStream&, GameCore::AI::TechTreeAnalysis*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2183f69: lea    rdi,[rbx+0x148]
    0x2183f70: call   1e9c3b0 <GameCore::AI::TechAnalyzer::SetUpdated()@plt>
    0x2183f75: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2183f7c: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2183f81: lea    rdi,[rbx+0x130]
    0x2183f88: call   1e48910 <FAutoVariable<bool, GameCore::AI::Research>::edit()@plt>
    0x2183f8d: mov    edx,DWORD PTR [rsp+0x10]
    0x2183f91: mov    DWORD PTR [rsp+0x8],0x3
    0x2183f99: mov    BYTE PTR [rsp+0xc],0x0
    0x2183f9e: lea    rcx,[rsp+0x8]
    0x2183fa3: lea    r8,[rsp+0xc]
    0x2183fa8: mov    rdi,r14
    0x2183fab: mov    rsi,rax
    0x2183fae: call   1e5ab10 <Serialization::IStream& Serialization::ReadVersioned<bool, bool>(Serialization::IStream&, bool&, int, int&&, bool&&)@plt>
    0x2183fb3: lea    rsi,[rbx+0x180]
    0x2183fba: mov    rdi,r14
    0x2183fbd: call   1e8b4f0 <Serialization::IStream& operator>><Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>(Serialization::IStream&, FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>&)@plt>
    0x2183fc2: lea    rsi,[rbx+0x1a8]
    0x2183fc9: mov    rdi,r14
    0x2183fcc: call   1ee6cf0 <Serialization::IStream& operator>><GameCore::AI::BoostManager, GameCore::AI::Research>(Serialization::IStream&, FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>&)@plt>
    0x2183fd1: lea    rsi,[rbx+0x290]
    0x2183fd8: mov    edx,DWORD PTR [rsp+0x10]
    0x2183fdc: mov    DWORD PTR [rsp+0x8],0x4
    0x2183fe4: mov    DWORD PTR [rsp+0xc],0x0
    0x2183fec: lea    rcx,[rsp+0x8]
    0x2183ff1: lea    r8,[rsp+0xc]
    0x2183ff6: mov    rdi,r14
    0x2183ff9: call   1faf340 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<int, GameCore::AI::Research>, int>(Serialization::IStream&, FAutoVariable<int, GameCore::AI::Research>&, int, int&&, int&&)@plt>
    0x2183ffe: mov    rdi,rbx
    0x2184001: call   1f38750 <GameCore::AI::Research::InitArchive()@plt>
    0x2184006: mov    BYTE PTR [rbx+0x98],0x1
    0x218400d: add    rsp,0x18
    0x2184011: pop    rbx
    0x2184012: pop    r12
    0x2184014: pop    r14
    0x2184016: pop    r15
    0x2184018: ret
    */
    xp2::unimplemented(0x2183e40);
}

// Linux XP2 RVA 0x2184a60
Research::Research() {
    /* XP2 assembly
    0x2184a60: push   rbp
    0x2184a61: push   r15
    0x2184a63: push   r14
    0x2184a65: push   r13
    0x2184a67: push   r12
    0x2184a69: push   rbx
    0x2184a6a: sub    rsp,0x98
    0x2184a71: mov    rbx,rdi
    0x2184a74: lea    rsi,[rip+0xca9e61]        # 2e2e8dc <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x11c>
    0x2184a7b: lea    rdi,[rsp+0x18]
    0x2184a80: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184a85: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2184a8a: lea    rdx,[rsp+0x18]
    0x2184a8f: mov    rdi,rbx
    0x2184a92: mov    rsi,rbx
    0x2184a95: mov    rcx,rax
    0x2184a98: call   1e94460 <FAutoArchiveClassContainer<GameCore::AI::Research>::FAutoArchiveClassContainer(GameCore::AI::Research&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x2184a9d: lea    rdi,[rsp+0x18]
    0x2184aa2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184aa7: mov    BYTE PTR [rbx+0x98],0x0
    0x2184aae: lea    rsi,[rip+0xc77e07]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x2184ab5: lea    rdi,[rsp+0x18]
    0x2184aba: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184abf: lea    r14,[rbx+0xa8]
    0x2184ac6: mov    DWORD PTR [rsp+0x14],0x3
    0x2184ace: lea    rsi,[rsp+0x18]
    0x2184ad3: lea    rcx,[rsp+0x14]
    0x2184ad8: xor    r8d,r8d
    0x2184adb: mov    rdi,r14
    0x2184ade: mov    rdx,rbx
    0x2184ae1: call   1fabe70 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x2184ae6: lea    rdi,[rsp+0x18]
    0x2184aeb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184af0: lea    r15,[rbx+0xc0]
    0x2184af7: mov    rdi,r15
    0x2184afa: mov    QWORD PTR [rsp+0x90],r14
    0x2184b02: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2184b07: lea    r12,[rbx+0xd0]
    0x2184b0e: mov    rdi,r12
    0x2184b11: mov    QWORD PTR [rsp+0x88],r15
    0x2184b19: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2184b1e: lea    rbp,[rbx+0xe0]
    0x2184b25: mov    rdi,rbp
    0x2184b28: mov    QWORD PTR [rsp+0x80],r12
    0x2184b30: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2184b35: lea    r13,[rbx+0xf0]
    0x2184b3c: mov    rdi,r13
    0x2184b3f: mov    QWORD PTR [rsp+0x78],rbp
    0x2184b44: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2184b49: lea    rdi,[rbx+0x100]
    0x2184b50: mov    QWORD PTR [rsp+0x68],rdi
    0x2184b55: mov    QWORD PTR [rsp+0x70],r13
    0x2184b5a: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2184b5f: lea    rdi,[rbx+0x110]
    0x2184b66: mov    QWORD PTR [rsp+0x60],rdi
    0x2184b6b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2184b70: lea    rdi,[rbx+0x120]
    0x2184b77: mov    QWORD PTR [rsp+0x58],rdi
    0x2184b7c: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2184b81: lea    rsi,[rip+0xc77d3f]        # 2dfc8c7 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xf7>
    0x2184b88: lea    rdi,[rsp+0x18]
    0x2184b8d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184b92: lea    rdi,[rbx+0x130]
    0x2184b99: mov    BYTE PTR [rsp+0x14],0x0
    0x2184b9e: lea    rsi,[rsp+0x18]
    0x2184ba3: lea    rcx,[rsp+0x14]
    0x2184ba8: xor    r8d,r8d
    0x2184bab: mov    QWORD PTR [rsp+0x50],rdi
    0x2184bb0: mov    rdx,rbx
    0x2184bb3: call   1ea6480 <FAutoVariable<bool, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2184bb8: lea    rdi,[rsp+0x18]
    0x2184bbd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184bc2: lea    rdi,[rbx+0x148]
    0x2184bc9: mov    QWORD PTR [rsp+0x48],rdi
    0x2184bce: call   1e78ff0 <GameCore::AI::TechAnalyzer::TechAnalyzer()@plt>
    0x2184bd3: lea    rsi,[rip+0xc77ccf]        # 2dfc8a9 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xd9>
    0x2184bda: lea    rdi,[rsp+0x18]
    0x2184bdf: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184be4: lea    rdi,[rbx+0x180]
    0x2184beb: lea    rsi,[rsp+0x18]
    0x2184bf0: mov    QWORD PTR [rsp+0x40],rdi
    0x2184bf5: mov    rdx,rbx
    0x2184bf8: call   1e88b70 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2184bfd: lea    rdi,[rsp+0x18]
    0x2184c02: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184c07: lea    rsi,[rip+0xc7ce02]        # 2e01a10 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x1e0>
    0x2184c0e: lea    rdi,[rsp+0x18]
    0x2184c13: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184c18: lea    rdi,[rbx+0x1a8]
    0x2184c1f: lea    rsi,[rsp+0x18]
    0x2184c24: mov    QWORD PTR [rsp+0x38],rdi
    0x2184c29: mov    rdx,rbx
    0x2184c2c: call   1e05650 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2184c31: lea    rdi,[rsp+0x18]
    0x2184c36: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184c3b: lea    rsi,[rip+0xca9ca7]        # 2e2e8e9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x129>
    0x2184c42: lea    rdi,[rsp+0x18]
    0x2184c47: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184c4c: lea    r12,[rbx+0x1f8]
    0x2184c53: lea    rsi,[rsp+0x18]
    0x2184c58: mov    rdi,r12
    0x2184c5b: mov    rdx,rbx
    0x2184c5e: call   1e040b0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2184c63: lea    rdi,[rsp+0x18]
    0x2184c68: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184c6d: lea    rsi,[rip+0xca9c84]        # 2e2e8f8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x138>
    0x2184c74: lea    rdi,[rsp+0x18]
    0x2184c79: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184c7e: lea    r13,[rbx+0x220]
    0x2184c85: lea    rsi,[rsp+0x18]
    0x2184c8a: mov    rdi,r13
    0x2184c8d: mov    rdx,rbx
    0x2184c90: call   1fad510 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2184c95: lea    rdi,[rsp+0x18]
    0x2184c9a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184c9f: lea    rsi,[rip+0xca9c68]        # 2e2e90e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x14e>
    0x2184ca6: lea    rdi,[rsp+0x18]
    0x2184cab: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184cb0: lea    rbp,[rbx+0x248]
    0x2184cb7: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x2184cbf: lea    rsi,[rsp+0x18]
    0x2184cc4: lea    rcx,[rsp+0x14]
    0x2184cc9: xor    r8d,r8d
    0x2184ccc: mov    rdi,rbp
    0x2184ccf: mov    rdx,rbx
    0x2184cd2: call   1ef1250 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::TechTypes&&, bool)@plt>
    0x2184cd7: lea    rdi,[rsp+0x18]
    0x2184cdc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184ce1: lea    rsi,[rip+0xca9c37]        # 2e2e91f <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x15f>
    0x2184ce8: lea    rdi,[rsp+0x18]
    0x2184ced: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184cf2: lea    r14,[rbx+0x260]
    0x2184cf9: lea    rsi,[rsp+0x18]
    0x2184cfe: mov    rdi,r14
    0x2184d01: mov    rdx,rbx
    0x2184d04: call   1e34aa0 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2184d09: lea    rdi,[rsp+0x18]
    0x2184d0e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184d13: lea    rsi,[rip+0xca9c14]        # 2e2e92e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x16e>
    0x2184d1a: lea    rdi,[rsp+0x18]
    0x2184d1f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184d24: lea    r15,[rbx+0x290]
    0x2184d2b: lea    rsi,[rsp+0x18]
    0x2184d30: mov    rdi,r15
    0x2184d33: mov    rdx,rbx
    0x2184d36: call   1f4a450 <FAutoVariable<int, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2184d3b: lea    rdi,[rsp+0x18]
    0x2184d40: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184d45: lea    rdi,[rbx+0x2a8]
    0x2184d4c: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2184d51: mov    QWORD PTR [rbx+0xa0],0x0
    0x2184d5c: add    rsp,0x98
    0x2184d63: pop    rbx
    0x2184d64: pop    r12
    0x2184d66: pop    r13
    0x2184d68: pop    r14
    0x2184d6a: pop    r15
    0x2184d6c: pop    rbp
    0x2184d6d: ret
    0x2184d6e: mov    QWORD PTR [rsp+0x8],rax
    0x2184d73: mov    rdi,r15
    0x2184d76: call   1ef6840 <FAutoVariable<int, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184d7b: jmp    2184d93
    0x2184d7d: mov    QWORD PTR [rsp+0x8],rax
    0x2184d82: lea    rdi,[rsp+0x18]
    0x2184d87: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184d8c: jmp    2184d93
    0x2184d8e: mov    QWORD PTR [rsp+0x8],rax
    0x2184d93: mov    rdi,r14
    0x2184d96: call   1e2d240 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184d9b: jmp    2184db3
    0x2184d9d: mov    QWORD PTR [rsp+0x8],rax
    0x2184da2: lea    rdi,[rsp+0x18]
    0x2184da7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184dac: jmp    2184db3
    0x2184dae: mov    QWORD PTR [rsp+0x8],rax
    0x2184db3: mov    rdi,rbp
    0x2184db6: call   1f383e0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184dbb: mov    rdi,r13
    0x2184dbe: call   1ea7920 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184dc3: mov    rdi,r12
    0x2184dc6: call   1e67a00 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184dcb: mov    rdi,QWORD PTR [rsp+0x38]
    0x2184dd0: call   1e063b0 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184dd5: mov    rdi,QWORD PTR [rsp+0x40]
    0x2184dda: call   1f42e40 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184ddf: mov    rdi,QWORD PTR [rsp+0x48]
    0x2184de4: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2184de9: mov    rdi,QWORD PTR [rsp+0x50]
    0x2184dee: call   1f7f2b0 <FAutoVariable<bool, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184df3: mov    rdi,QWORD PTR [rsp+0x58]
    0x2184df8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2184dfd: mov    rdi,QWORD PTR [rsp+0x60]
    0x2184e02: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2184e07: mov    rdi,QWORD PTR [rsp+0x68]
    0x2184e0c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2184e11: mov    rdi,QWORD PTR [rsp+0x70]
    0x2184e16: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2184e1b: mov    rdi,QWORD PTR [rsp+0x78]
    0x2184e20: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2184e25: mov    rdi,QWORD PTR [rsp+0x80]
    0x2184e2d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2184e32: mov    rdi,QWORD PTR [rsp+0x88]
    0x2184e3a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2184e3f: mov    rdi,QWORD PTR [rsp+0x90]
    0x2184e47: call   1e079e0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184e4c: mov    rdi,rbx
    0x2184e4f: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2184e54: mov    rdi,QWORD PTR [rsp+0x8]
    0x2184e59: call   1f76d40 <_Unwind_Resume@plt>
    0x2184e5e: mov    QWORD PTR [rsp+0x8],rax
    0x2184e63: lea    rdi,[rsp+0x18]
    0x2184e68: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184e6d: jmp    2184dbb
    0x2184e72: mov    QWORD PTR [rsp+0x8],rax
    0x2184e77: jmp    2184dbb
    0x2184e7c: mov    QWORD PTR [rsp+0x8],rax
    0x2184e81: lea    rdi,[rsp+0x18]
    0x2184e86: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184e8b: jmp    2184dc3
    0x2184e90: mov    QWORD PTR [rsp+0x8],rax
    0x2184e95: jmp    2184dc3
    0x2184e9a: mov    QWORD PTR [rsp+0x8],rax
    0x2184e9f: lea    rdi,[rsp+0x18]
    0x2184ea4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184ea9: jmp    2184dcb
    0x2184eae: mov    QWORD PTR [rsp+0x8],rax
    0x2184eb3: jmp    2184dcb
    0x2184eb8: mov    QWORD PTR [rsp+0x8],rax
    0x2184ebd: lea    rdi,[rsp+0x18]
    0x2184ec2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184ec7: jmp    2184dd5
    0x2184ecc: mov    QWORD PTR [rsp+0x8],rax
    0x2184ed1: jmp    2184dd5
    0x2184ed6: mov    QWORD PTR [rsp+0x8],rax
    0x2184edb: lea    rdi,[rsp+0x18]
    0x2184ee0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184ee5: jmp    2184ddf
    0x2184eea: mov    QWORD PTR [rsp+0x8],rax
    0x2184eef: jmp    2184ddf
    0x2184ef4: mov    QWORD PTR [rsp+0x8],rax
    0x2184ef9: jmp    2184de9
    0x2184efe: mov    QWORD PTR [rsp+0x8],rax
    0x2184f03: lea    rdi,[rsp+0x18]
    0x2184f08: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184f0d: jmp    2184df3
    0x2184f12: mov    QWORD PTR [rsp+0x8],rax
    0x2184f17: jmp    2184df3
    0x2184f1c: mov    QWORD PTR [rsp+0x8],rax
    0x2184f21: jmp    2184dfd
    0x2184f26: mov    QWORD PTR [rsp+0x8],rax
    0x2184f2b: jmp    2184e07
    0x2184f30: mov    QWORD PTR [rsp+0x8],rax
    0x2184f35: jmp    2184e11
    0x2184f3a: mov    QWORD PTR [rsp+0x8],rax
    0x2184f3f: jmp    2184e1b
    0x2184f44: mov    QWORD PTR [rsp+0x8],rax
    0x2184f49: jmp    2184e25
    0x2184f4e: mov    QWORD PTR [rsp+0x8],rax
    0x2184f53: jmp    2184e32
    0x2184f58: mov    QWORD PTR [rsp+0x8],rax
    0x2184f5d: jmp    2184e3f
    0x2184f62: mov    QWORD PTR [rsp+0x8],rax
    0x2184f67: lea    rdi,[rsp+0x18]
    0x2184f6c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184f71: jmp    2184e4c
    0x2184f76: mov    QWORD PTR [rsp+0x8],rax
    0x2184f7b: jmp    2184e4c
    0x2184f80: mov    QWORD PTR [rsp+0x8],rax
    0x2184f85: lea    rdi,[rsp+0x18]
    0x2184f8a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184f8f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2184f94: call   1f76d40 <_Unwind_Resume@plt>
    */
    m_Initialized = false;
    m_pPlayer = nullptr;
    m_priority.m_value = Control::ControlPriority{3};
    m_doneOffTurn.m_value = false;
    m_researchTarget.m_value = TechTypes{-1};
}

// Linux XP2 RVA 0x2184fa0
Research::~Research() {
    /* XP2 assembly
    0x2184fa0: push   rbx
    0x2184fa1: mov    rbx,rdi
    0x2184fa4: lea    rdi,[rbx+0x2a8]
    0x2184fab: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2184fb0: lea    rdi,[rbx+0x290]
    0x2184fb7: call   1ef6840 <FAutoVariable<int, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184fbc: lea    rdi,[rbx+0x260]
    0x2184fc3: call   1e2d240 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184fc8: lea    rdi,[rbx+0x248]
    0x2184fcf: call   1f383e0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184fd4: lea    rdi,[rbx+0x220]
    0x2184fdb: call   1ea7920 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184fe0: lea    rdi,[rbx+0x1f8]
    0x2184fe7: call   1e67a00 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184fec: lea    rdi,[rbx+0x1a8]
    0x2184ff3: call   1e063b0 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184ff8: lea    rdi,[rbx+0x180]
    0x2184fff: call   1f42e40 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2185004: lea    rdi,[rbx+0x148]
    0x218500b: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2185010: lea    rdi,[rbx+0x130]
    0x2185017: call   1f7f2b0 <FAutoVariable<bool, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x218501c: lea    rdi,[rbx+0x120]
    0x2185023: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185028: lea    rdi,[rbx+0x110]
    0x218502f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185034: lea    rdi,[rbx+0x100]
    0x218503b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185040: lea    rdi,[rbx+0xf0]
    0x2185047: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x218504c: lea    rdi,[rbx+0xe0]
    0x2185053: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185058: lea    rdi,[rbx+0xd0]
    0x218505f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185064: lea    rdi,[rbx+0xc0]
    0x218506b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185070: lea    rdi,[rbx+0xa8]
    0x2185077: call   1e079e0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x218507c: mov    rdi,rbx
    0x218507f: pop    rbx
    0x2185080: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
}

// Linux XP2 RVA 0x2185090
bool Research::Initialize(GameCore::Player::Instance * pPlayer) {
    if (!m_Initialized) {
        m_pPlayer = pPlayer;
        InitArchive();
        InitializeLists(m_pPlayer);
        m_researchTarget.m_value = TechTypes{-1};
        m_turnsRemainingOnCurrentResearch.m_value = 0;
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2185100
void Research::InitArchive() {
    /* XP2 assembly
    0x2185100: push   r14
    0x2185102: push   rbx
    0x2185103: push   rax
    0x2185104: mov    rbx,rdi
    0x2185107: mov    rdi,QWORD PTR [rbx+0xa0]
    0x218510e: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x2185113: test   al,al
    0x2185115: je     2185147
    0x2185117: mov    rdi,QWORD PTR [rbx+0xa0]
    0x218511e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2185123: mov    r14,rsp
    0x2185126: xor    edx,edx
    0x2185128: mov    ecx,0x3a
    0x218512d: mov    rdi,r14
    0x2185130: mov    esi,eax
    0x2185132: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2185137: mov    rdi,r14
    0x218513a: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x218513f: mov    rdi,rbx
    0x2185142: mov    rsi,rax
    0x2185145: jmp    218514f
    0x2185147: mov    esi,0xffffffff
    0x218514c: mov    rdi,rbx
    0x218514f: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2185154: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2185159: mov    rbx,QWORD PTR [rax]
    0x218515c: lea    rdx,[rip+0xca9891]        # 2e2e9f4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x234>
    0x2185163: lea    r8,[rip+0xca97e6]        # 2e2e950 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x190>
    0x218516a: mov    esi,0xa461f845
    0x218516f: xor    ecx,ecx
    0x2185171: mov    rdi,rax
    0x2185174: call   QWORD PTR [rbx+0x40]
    0x2185177: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x218517c: mov    rbx,rax
    0x218517f: mov    rax,QWORD PTR [rbx]
    0x2185182: mov    r14,QWORD PTR [rax+0x28]
    0x2185186: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x218518b: mov    rcx,QWORD PTR [rax]
    0x218518e: mov    esi,0x10b39140
    0x2185193: mov    rdi,rax
    0x2185196: call   QWORD PTR [rcx+0x20]
    0x2185199: movzx  edx,al
    0x218519c: mov    esi,0xa461f845
    0x21851a1: mov    rdi,rbx
    0x21851a4: call   r14
    0x21851a7: add    rsp,0x8
    0x21851ab: pop    rbx
    0x21851ac: pop    r14
    0x21851ae: ret
    */
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? Player::ComponentID{static_cast<short>(m_pPlayer->GetID()), 0x3a, 0}.GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x21851b0
void Research::InitializeLists(const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21851b0: push   rbp
    0x21851b1: push   r15
    0x21851b3: push   r14
    0x21851b5: push   r13
    0x21851b7: push   r12
    0x21851b9: push   rbx
    0x21851ba: sub    rsp,0x1c8
    0x21851c1: mov    r14,rsi
    0x21851c4: mov    r15,rdi
    0x21851c7: mov    BYTE PTR [rsp+0x8],0x0
    0x21851cc: lea    rdi,[r15+0x130]
    0x21851d3: lea    rsi,[rsp+0x8]
    0x21851d8: call   1e18ab0 <FAutoVariable<bool, GameCore::AI::Research>::operator=(bool&&)@plt>
    0x21851dd: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x21851e2: mov    rdi,rax
    0x21851e5: call   1e84ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::GetCount() const@plt>
    0x21851ea: mov    ebx,eax
    0x21851ec: lea    r12,[r15+0x1f8]
    0x21851f3: mov    rdi,r12
    0x21851f6: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x21851fb: mov    ebp,ebx
    0x21851fd: mov    rdi,rax
    0x2185200: mov    rsi,rbp
    0x2185203: call   1f27e00 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2185208: test   ebx,ebx
    0x218520a: je     2185239
    0x218520c: xor    ebx,ebx
    0x218520e: xchg   ax,ax
    0x2185210: mov    rdi,r12
    0x2185213: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185218: mov    rdi,rax
    0x218521b: mov    rsi,rbx
    0x218521e: call   1f83140 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2185223: mov    rdi,rax
    0x2185226: mov    esi,ebx
    0x2185228: mov    rdx,r14
    0x218522b: call   1e65600 <GameCore::AI::TechTreeAnalysis::Initialize(GameCore::TechTypes, GameCore::Player::Instance const&)@plt>
    0x2185230: add    rbx,0x1
    0x2185234: cmp    rbp,rbx
    0x2185237: jne    2185210
    0x2185239: lea    rbx,[r15+0x148]
    0x2185240: mov    rdi,r12
    0x2185243: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185248: mov    rdi,rbx
    0x218524b: mov    rsi,rax
    0x218524e: call   1f720f0 <GameCore::AI::TechAnalyzer::Initialize(Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2185253: lea    rdi,[r15+0x1a8]
    0x218525a: call   1fa30e0 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>::edit()@plt>
    0x218525f: mov    rsi,QWORD PTR [r15+0xa0]
    0x2185266: mov    edx,0x3
    0x218526b: mov    rdi,rax
    0x218526e: call   1ede0a0 <GameCore::AI::BoostManager::Initialize(GameCore::Player::Instance*, unsigned int)@plt>
    0x2185273: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2185278: mov    rdi,rax
    0x218527b: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2185280: mov    ebx,eax
    0x2185282: lea    rdi,[r15+0x220]
    0x2185289: call   1f138f0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x218528e: mov    DWORD PTR [rsp+0x8],0x0
    0x2185296: lea    rdx,[rsp+0x8]
    0x218529b: mov    rdi,rax
    0x218529e: mov    esi,ebx
    0x21852a0: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21852a5: mov    rdi,r14
    0x21852a8: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x21852ad: test   al,al
    0x21852af: je     2185352
    0x21852b5: mov    rdi,r14
    0x21852b8: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x21852bd: mov    ebp,eax
    0x21852bf: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21852c4: mov    rdi,rax
    0x21852c7: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21852cc: mov    rdi,rax
    0x21852cf: call   1e43dd0 <GameCore::AI::GlobalAi::GetTechsHandler()@plt>
    0x21852d4: mov    r12,rax
    0x21852d7: cmp    ebp,0xffffffff
    0x21852da: je     2185334
    0x21852dc: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x21852e1: mov    rdi,rax
    0x21852e4: mov    esi,ebp
    0x21852e6: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x21852eb: mov    rdi,rax
    0x21852ee: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x21852f3: mov    r13,rax
    0x21852f6: lea    rdi,[r15+0x260]
    0x21852fd: call   1e22b10 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::edit()@plt>
    0x2185302: mov    rdi,rax
    0x2185305: call   1f76a40 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::edit()@plt>
    0x218530a: mov    rbx,rax
    0x218530d: mov    rdi,r14
    0x2185310: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2185315: mov    ebp,eax
    0x2185317: mov    rdi,r14
    0x218531a: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x218531f: mov    rdi,r12
    0x2185322: mov    rsi,rbx
    0x2185325: mov    rdx,r13
    0x2185328: mov    ecx,ebp
    0x218532a: mov    r8d,eax
    0x218532d: call   1f16000 <GameCore::AI::Lists::Handler<bool>::ExecuteLeaderQuery(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2185332: jmp    2185352
    0x2185334: lea    rdi,[r15+0x260]
    0x218533b: call   1e22b10 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::edit()@plt>
    0x2185340: mov    BYTE PTR [rsp+0x8],0x0
    0x2185345: lea    rsi,[rsp+0x8]
    0x218534a: mov    rdi,rax
    0x218534d: call   1eec8e0 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::Initialize(bool const&)@plt>
    0x2185352: mov    rdi,QWORD PTR [r15+0xa0]
    0x2185359: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x218535e: lea    rbx,[rax+0x18]
    0x2185362: mov    rdx,QWORD PTR [rip+0x1993ea7]        # 3b19210 <GameCore::AI::Research::OnResearchCompleted(GameCore::TechTypes)+0x19926c0>
    0x2185369: lea    rbp,[rsp+0x190]
    0x2185371: xor    ecx,ecx
    0x2185373: mov    rdi,rbp
    0x2185376: mov    rsi,r15
    0x2185379: call   1f917a0 <std::__1::function<void (GameCore::TechTypes)> GameCore::Message::Slot<GameCore::AI::Research, void, GameCore::TechTypes>(GameCore::AI::Research*, void (GameCore::AI::Research::*)(GameCore::TechTypes))@plt>
    0x218537e: lea    rdi,[rsp+0x8]
    0x2185383: mov    rsi,rbx
    0x2185386: mov    rdx,rbp
    0x2185389: call   1f40e60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::TechTypes)>)@plt>
    0x218538e: lea    rdi,[r15+0xc0]
    0x2185395: lea    rsi,[rsp+0x8]
    0x218539a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x218539f: lea    rdi,[rsp+0x8]
    0x21853a4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21853a9: lea    rdi,[rsp+0x190]
    0x21853b1: call   1f26680 <std::__1::function<void (GameCore::TechTypes)>::~function()@plt>
    0x21853b6: mov    rdi,QWORD PTR [r15+0xa0]
    0x21853bd: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21853c2: lea    rbx,[rax+0x1f8]
    0x21853c9: mov    rdx,QWORD PTR [rip+0x199a238]        # 3b1f608 <GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1999b98>
    0x21853d0: lea    rbp,[rsp+0x160]
    0x21853d8: xor    ecx,ecx
    0x21853da: mov    rdi,rbp
    0x21853dd: mov    rsi,r15
    0x21853e0: call   1e46d50 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Research*, void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x21853e5: lea    rdi,[rsp+0x8]
    0x21853ea: mov    rsi,rbx
    0x21853ed: mov    rdx,rbp
    0x21853f0: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x21853f5: lea    rdi,[r15+0xd0]
    0x21853fc: lea    rsi,[rsp+0x8]
    0x2185401: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2185406: lea    rdi,[rsp+0x8]
    0x218540b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185410: lea    rdi,[rsp+0x160]
    0x2185418: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x218541d: mov    rdi,QWORD PTR [r15+0xa0]
    0x2185424: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2185429: lea    rbx,[rax+0x228]
    0x2185430: mov    rdx,QWORD PTR [rip+0x1995cb9]        # 3b1b0f0 <GameCore::AI::Research::DoTurnDeactivate(GameCore::AI::Control::ControlPriority)+0x1994a80>
    0x2185437: lea    rbp,[rsp+0x130]
    0x218543f: xor    ecx,ecx
    0x2185441: mov    rdi,rbp
    0x2185444: mov    rsi,r15
    0x2185447: call   1e608a0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Research*, void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x218544c: lea    rdi,[rsp+0x8]
    0x2185451: mov    rsi,rbx
    0x2185454: mov    rdx,rbp
    0x2185457: call   1e65d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority)>)@plt>
    0x218545c: lea    rdi,[r15+0xe0]
    0x2185463: lea    rsi,[rsp+0x8]
    0x2185468: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x218546d: lea    rdi,[rsp+0x8]
    0x2185472: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185477: lea    rdi,[rsp+0x130]
    0x218547f: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2185484: mov    rdi,QWORD PTR [r15+0xa0]
    0x218548b: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2185490: lea    rbx,[rax+0x1e0]
    0x2185497: lea    rbp,[rsp+0x100]
    0x218549f: mov    rdi,rbp
    0x21854a2: mov    rsi,r15
    0x21854a5: call   2187150 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)::$_4, void>(GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)::$_4)>
    0x21854aa: lea    rdi,[rsp+0x8]
    0x21854af: mov    rsi,rbx
    0x21854b2: mov    rdx,rbp
    0x21854b5: call   1e488c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x21854ba: lea    rdi,[r15+0xf0]
    0x21854c1: lea    rsi,[rsp+0x8]
    0x21854c6: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21854cb: lea    rdi,[rsp+0x8]
    0x21854d0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21854d5: lea    rdi,[rsp+0x100]
    0x21854dd: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21854e2: mov    rdi,QWORD PTR [r15+0xa0]
    0x21854e9: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21854ee: lea    rbx,[rax+0x270]
    0x21854f5: mov    rdx,QWORD PTR [rip+0x1998ef4]        # 3b1e3f0 <GameCore::AI::Research::ReceiveContract(GameCore::AI::Control::Handle&)+0x19974f0>
    0x21854fc: lea    rbp,[rsp+0xd0]
    0x2185504: xor    ecx,ecx
    0x2185506: mov    rdi,rbp
    0x2185509: mov    rsi,r15
    0x218550c: call   1edd080 <std::__1::function<bool (GameCore::AI::Control::Handle&)> GameCore::Message::Slot<GameCore::AI::Research, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Research*, bool (GameCore::AI::Research::*)(GameCore::AI::Control::Handle&))@plt>
    0x2185511: lea    rdi,[rsp+0x8]
    0x2185516: mov    rsi,rbx
    0x2185519: mov    rdx,rbp
    0x218551c: call   1e33b80 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::Handle&)>)@plt>
    0x2185521: lea    rdi,[r15+0x110]
    0x2185528: lea    rsi,[rsp+0x8]
    0x218552d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2185532: lea    rdi,[rsp+0x8]
    0x2185537: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x218553c: lea    rdi,[rsp+0xd0]
    0x2185544: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x2185549: mov    rdi,QWORD PTR [r15+0xa0]
    0x2185550: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2185555: lea    rbx,[rax+0x168]
    0x218555c: lea    rbp,[rsp+0xa0]
    0x2185564: mov    rdi,rbp
    0x2185567: mov    rsi,r15
    0x218556a: call   2187170 <std::__1::function<bool (GameCore::UnitTypes)>::function<GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)::$_5, void>(GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)::$_5)>
    0x218556f: lea    rdi,[rsp+0x8]
    0x2185574: mov    rsi,rbx
    0x2185577: mov    rdx,rbp
    0x218557a: call   1f6c970 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::UnitTypes)>)@plt>
    0x218557f: lea    rdi,[r15+0x120]
    0x2185586: lea    rsi,[rsp+0x8]
    0x218558b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2185590: lea    rdi,[rsp+0x8]
    0x2185595: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x218559a: lea    rdi,[rsp+0xa0]
    0x21855a2: call   1f29330 <std::__1::function<bool (GameCore::UnitTypes)>::~function()@plt>
    0x21855a7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21855ac: mov    rdi,rax
    0x21855af: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21855b4: mov    rdi,rax
    0x21855b7: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x21855bc: mov    r13,rax
    0x21855bf: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21855c4: mov    rdi,rax
    0x21855c7: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x21855cc: mov    rdi,rax
    0x21855cf: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x21855d4: mov    QWORD PTR [rsp+0x38],rax
    0x21855d9: lea    rbx,[r15+0x2a8]
    0x21855e0: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x21855e5: mov    rdi,rax
    0x21855e8: call   1e84ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::GetCount() const@plt>
    0x21855ed: mov    esi,eax
    0x21855ef: mov    rdi,rbx
    0x21855f2: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x21855f7: call   1fa9af0 <GameEffects::DatabaseUtility::GetTechModifiersSql()@plt>
    0x21855fc: mov    QWORD PTR [rsp+0x30],rax
    0x2185601: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2185606: mov    rbp,rax
    0x2185609: mov    rdi,rbp
    0x218560c: call   1f3e7b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin() const@plt>
    0x2185611: mov    r12,rax
    0x2185614: mov    rdi,rbp
    0x2185617: call   1ebbef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end() const@plt>
    0x218561c: mov    QWORD PTR [rsp+0x28],rax
    0x2185621: cmp    r12,rax
    0x2185624: je     21856f8
    0x218562a: lea    rbp,[rsp+0x8]
    0x218562f: mov    QWORD PTR [rsp+0x20],r14
    0x2185634: mov    rdi,QWORD PTR [r12]
    0x2185638: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x218563d: mov    rdi,QWORD PTR [r12]
    0x2185641: call   1fb7a60 <GameCore::Definition::Technology::GetTechnologyType() const@plt>
    0x2185646: mov    rdi,rbp
    0x2185649: mov    rsi,QWORD PTR [rsp+0x38]
    0x218564e: mov    rdx,QWORD PTR [rsp+0x30]
    0x2185653: mov    rcx,rax
    0x2185656: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x218565b: mov    rdi,rbx
    0x218565e: call   1f37070 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x2185663: mov    rdi,rbx
    0x2185666: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x218566b: mov    rcx,QWORD PTR [rsp+0x10]
    0x2185670: sub    rcx,QWORD PTR [rsp+0x8]
    0x2185675: shr    rcx,0x4
    0x2185679: mov    esi,ecx
    0x218567b: mov    rdi,rax
    0x218567e: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2185683: mov    rbp,QWORD PTR [rsp+0x8]
    0x2185688: mov    r14,QWORD PTR [rsp+0x10]
    0x218568d: cmp    rbp,r14
    0x2185690: je     21856d7
    0x2185692: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21856a0: mov    rdi,rbx
    0x21856a3: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21856a8: mov    rdi,rax
    0x21856ab: call   1e02d50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x21856b0: mov    rdi,rbx
    0x21856b3: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21856b8: mov    rdi,rax
    0x21856bb: call   1f2fe20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21856c0: mov    rdi,r13
    0x21856c3: mov    rsi,rbp
    0x21856c6: mov    rdx,rax
    0x21856c9: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x21856ce: add    rbp,0x10
    0x21856d2: cmp    r14,rbp
    0x21856d5: jne    21856a0
    0x21856d7: lea    rbp,[rsp+0x8]
    0x21856dc: mov    rdi,rbp
    0x21856df: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x21856e4: add    r12,0x8
    0x21856e8: cmp    r12,QWORD PTR [rsp+0x28]
    0x21856ed: mov    r14,QWORD PTR [rsp+0x20]
    0x21856f2: jne    2185634
    0x21856f8: mov    rdi,r14
    0x21856fb: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2185700: test   al,al
    0x2185702: je     218575c
    0x2185704: mov    rdi,QWORD PTR [r15+0xa0]
    0x218570b: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2185710: lea    rbx,[rax+0x258]
    0x2185717: lea    rbp,[rsp+0x40]
    0x218571c: mov    rdi,rbp
    0x218571f: mov    rsi,r15
    0x2185722: call   2187190 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::function<GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)::$_6, void>(GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)::$_6)>
    0x2185727: lea    rdi,[rsp+0x8]
    0x218572c: mov    rsi,rbx
    0x218572f: mov    rdx,rbp
    0x2185732: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x2185737: add    r15,0x100
    0x218573e: lea    rsi,[rsp+0x8]
    0x2185743: mov    rdi,r15
    0x2185746: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x218574b: lea    rdi,[rsp+0x8]
    0x2185750: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185755: lea    rdi,[rsp+0x40]
    0x218575a: jmp    21857bb
    0x218575c: mov    rdi,QWORD PTR [r15+0xa0]
    0x2185763: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2185768: lea    rbx,[rax+0x258]
    0x218576f: mov    rdx,QWORD PTR [rip+0x19833c2]        # 3b08b38 <GameCore::AI::Research::DoOffTurn(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)+0x1982098>
    0x2185776: lea    rbp,[rsp+0x70]
    0x218577b: xor    ecx,ecx
    0x218577d: mov    rdi,rbp
    0x2185780: mov    rsi,r15
    0x2185783: call   1eb08a0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))@plt>
    0x2185788: lea    rdi,[rsp+0x8]
    0x218578d: mov    rsi,rbx
    0x2185790: mov    rdx,rbp
    0x2185793: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x2185798: add    r15,0x100
    0x218579f: lea    rsi,[rsp+0x8]
    0x21857a4: mov    rdi,r15
    0x21857a7: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21857ac: lea    rdi,[rsp+0x8]
    0x21857b1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21857b6: lea    rdi,[rsp+0x70]
    0x21857bb: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x21857c0: add    rsp,0x1c8
    0x21857c7: pop    rbx
    0x21857c8: pop    r12
    0x21857ca: pop    r13
    0x21857cc: pop    r14
    0x21857ce: pop    r15
    0x21857d0: pop    rbp
    0x21857d1: ret
    0x21857d2: mov    rbx,rax
    0x21857d5: lea    rdi,[rsp+0x8]
    0x21857da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21857df: lea    rdi,[rsp+0x70]
    0x21857e4: jmp    2185807
    0x21857e6: mov    rbx,rax
    0x21857e9: lea    rdi,[rsp+0x70]
    0x21857ee: jmp    2185807
    0x21857f0: mov    rbx,rax
    0x21857f3: lea    rdi,[rsp+0x8]
    0x21857f8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21857fd: jmp    2185802
    0x21857ff: mov    rbx,rax
    0x2185802: lea    rdi,[rsp+0x40]
    0x2185807: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x218580c: mov    rdi,rbx
    0x218580f: call   1f76d40 <_Unwind_Resume@plt>
    0x2185814: mov    rbx,rax
    0x2185817: lea    rdi,[rsp+0x8]
    0x218581c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185821: jmp    2185826
    0x2185823: mov    rbx,rax
    0x2185826: lea    rdi,[rsp+0xa0]
    0x218582e: call   1f29330 <std::__1::function<bool (GameCore::UnitTypes)>::~function()@plt>
    0x2185833: mov    rdi,rbx
    0x2185836: call   1f76d40 <_Unwind_Resume@plt>
    0x218583b: mov    rbx,rax
    0x218583e: lea    rdi,[rsp+0x8]
    0x2185843: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185848: jmp    218584d
    0x218584a: mov    rbx,rax
    0x218584d: lea    rdi,[rsp+0xd0]
    0x2185855: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x218585a: mov    rdi,rbx
    0x218585d: call   1f76d40 <_Unwind_Resume@plt>
    0x2185862: mov    rbx,rax
    0x2185865: lea    rdi,[rsp+0x8]
    0x218586a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x218586f: jmp    2185874
    0x2185871: mov    rbx,rax
    0x2185874: lea    rdi,[rsp+0x100]
    0x218587c: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2185881: mov    rdi,rbx
    0x2185884: call   1f76d40 <_Unwind_Resume@plt>
    0x2185889: mov    rbx,rax
    0x218588c: lea    rdi,[rsp+0x8]
    0x2185891: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185896: jmp    218589b
    0x2185898: mov    rbx,rax
    0x218589b: lea    rdi,[rsp+0x130]
    0x21858a3: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21858a8: mov    rdi,rbx
    0x21858ab: call   1f76d40 <_Unwind_Resume@plt>
    0x21858b0: mov    rbx,rax
    0x21858b3: lea    rdi,[rsp+0x8]
    0x21858b8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21858bd: jmp    21858c2
    0x21858bf: mov    rbx,rax
    0x21858c2: lea    rdi,[rsp+0x160]
    0x21858ca: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x21858cf: mov    rdi,rbx
    0x21858d2: call   1f76d40 <_Unwind_Resume@plt>
    0x21858d7: mov    rbx,rax
    0x21858da: lea    rdi,[rsp+0x8]
    0x21858df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21858e4: jmp    21858e9
    0x21858e6: mov    rbx,rax
    0x21858e9: lea    rdi,[rsp+0x190]
    0x21858f1: call   1f26680 <std::__1::function<void (GameCore::TechTypes)>::~function()@plt>
    0x21858f6: mov    rdi,rbx
    0x21858f9: call   1f76d40 <_Unwind_Resume@plt>
    0x21858fe: jmp    2185900
    0x2185900: mov    rbx,rax
    0x2185903: lea    rdi,[rsp+0x8]
    0x2185908: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x218590d: mov    rdi,rbx
    0x2185910: call   1f76d40 <_Unwind_Resume@plt>
    */
    m_doneOffTurn.m_value = false;
    const auto& technologies = Definitions::GetTechnologyDefinitions();
    auto& rows = m_treeAnalysis.m_value;
    rows.reserve(technologies.GetCount());
    while (rows.size() < technologies.GetCount()) rows.emplace_back();
    for (unsigned i = 0; i < technologies.GetCount(); ++i)
        rows[i].Initialize(TechTypes{static_cast<int>(i)}, *player);
    m_treeAnalyzer.Initialize(rows);
    m_turnsToResearchUnit.m_value.assign(Definitions::GetUnitDefinitions().GetCount(), 0);
    if (GlobalAi::HasAiPersonality(player)) {
        const auto leader = GlobalAi::GetLeaderType(player);
        auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetTechsHandler();
        if (leader != LeaderTypes{-1}) {
            const auto* name = Definitions::GetLeaderDefinitions().At(static_cast<unsigned>(leader))->GetLeaderType();
            handler.ExecuteLeaderQuery(EditFavoredTechs(), name,
                CivilizationTypes{player->GetCivilizationType(player->game->config)}, HandicapTypes{player->difficulty});
        } else {
            m_favoredTechs.m_value.Initialize(false);
        }
    }
    const bool scheduled = player->research_ai == this && autonomousResearch(*player);
    if (scheduled) {
        if (auto* control = m_pPlayer->ai_control) {
            control->owner = m_pPlayer;
            control->players = player->game->player_view.storage;
        }
        if (!m_pPlayer->player_signals) m_pPlayer->player_signals = std::make_unique<Player::Signals>();
        auto& signals = m_pPlayer->GetSignals();
        m_techAddedSignal = signals.tech_added.SubscribeHandle([this](int tech) {
            OnResearchCompleted(TechTypes{tech});
        });
        m_turnActivatedSignal = signals.turn_activate.SubscribeHandle([this](int priority, bool first) {
            DoTurnActivate(Control::ControlPriority{priority}, first);
        });
        m_turnDeactivatedSignal = signals.turn_deactivate.SubscribeHandle([this](int priority) {
            DoTurnDeactivate(Control::ControlPriority{priority});
        });
        // The wrapper at 0x218915a returns true after resetting both flags.
        m_startNewTurnSignal = signals.start_new_turn.Subscribe([this](Control::ControlPriority) {
            m_treeAnalyzer.ResetTurn();
            m_doneOffTurn.m_value = false;
            return true;
        });
        m_receivedContractSignal = signals.received_new_contract.Subscribe(Message::Slot(this, &Research::ReceiveContract));
        m_getEfficiencySignal = signals.needs_unit_efficiency.Subscribe([this](UnitTypes unit) {
            return m_turnsToResearchUnit.m_value.at(static_cast<unsigned>(unit)) != 0;
        });
    }
    m_techModifiers.reserve(technologies.GetCount());
    const auto* query = GameEffects::DatabaseUtility::GetTechModifiersSql();
    for (const auto& tech : technologies)
        Simulation::AICities::AppendTreeModifiers(m_techModifiers, query, tech->GetTechnologyType());
    if (!scheduled) return;
    auto& offTurn = m_pPlayer->GetSignals().off_turn_processing;
    if (player->GetLevel(player->game->config) == Simulation::Initialization::barbarian) {
        // 0x21893e0 consumes the pass without submitting the analyzer.
        m_offTurnProcessingSignal = offTurn.Subscribe([this](ShouldContinueFunction shouldContinue) {
            if (m_doneOffTurn.m_value) return OffTurnProcessingStatus::NOT_PROCESSED;
            m_doneOffTurn.m_value = true;
            return shouldContinue();
        });
    } else {
        m_offTurnProcessingSignal = offTurn.Subscribe(Message::Slot(this, &Research::DoOffTurn));
    }
}

// Linux XP2 RVA 0x2185920
bool Research::IsInitialized() const { return m_Initialized; }

// Linux XP2 RVA 0x2185930
void Research::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    m_managedContracts.m_value.clear();
    m_boostManager.m_value.Uninitialize();
    if (!m_pPlayer) return;
    m_techAddedSignal.Unsubscribe();
    m_turnActivatedSignal.Unsubscribe();
    m_turnDeactivatedSignal.Unsubscribe();
    m_startNewTurnSignal.Unsubscribe();
    m_offTurnProcessingSignal.Unsubscribe();
    m_receivedContractSignal.Unsubscribe();
    m_getEfficiencySignal.Unsubscribe();
}

// Linux XP2 RVA 0x2185a70
void Research::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x2185a70: push   rbp
    0x2185a71: push   r15
    0x2185a73: push   r14
    0x2185a75: push   r13
    0x2185a77: push   r12
    0x2185a79: push   rbx
    0x2185a7a: sub    rsp,0x58
    0x2185a7e: mov    r12d,edx
    0x2185a81: mov    r13,rdi
    0x2185a84: mov    DWORD PTR [rsp+0x2c],esi
    0x2185a88: mov    rdi,QWORD PTR [r13+0xa0]
    0x2185a8f: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2185a94: lea    rdi,[r13+0xa8]
    0x2185a9b: lea    rsi,[rsp+0x2c]
    0x2185aa0: call   1f9bc70 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Research>::operator==(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x2185aa5: test   al,al
    0x2185aa7: je     21860bb
    0x2185aad: test   r12b,r12b
    0x2185ab0: je     21860bb
    0x2185ab6: mov    rdi,QWORD PTR [r13+0xa0]
    0x2185abd: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2185ac2: mov    rdi,rax
    0x2185ac5: call   1e6ce10 <GameCore::Player::Techs::GetTurnsLeft() const@plt>
    0x2185aca: mov    DWORD PTR [rsp+0x10],eax
    0x2185ace: lea    rdi,[r13+0x290]
    0x2185ad5: lea    rsi,[rsp+0x10]
    0x2185ada: call   1eef510 <FAutoVariable<int, GameCore::AI::Research>::operator=(int&&)@plt>
    0x2185adf: lea    rdi,[r13+0x180]
    0x2185ae6: mov    QWORD PTR [rsp+0x30],rdi
    0x2185aeb: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185af0: mov    rbx,rax
    0x2185af3: mov    rdi,rbx
    0x2185af6: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2185afb: mov    rbp,rax
    0x2185afe: mov    rdi,rbx
    0x2185b01: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2185b06: mov    rbx,rax
    0x2185b09: cmp    rbp,rbx
    0x2185b0c: je     2185bd6
    0x2185b12: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2185b20: mov    rdi,rbp
    0x2185b23: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x2185b28: test   rax,rax
    0x2185b2b: je     2185ba0
    0x2185b2d: mov    rdi,rbp
    0x2185b30: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2185b35: mov    rdi,rax
    0x2185b38: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x2185b3d: cmp    eax,0x5
    0x2185b40: je     2185b57
    0x2185b42: mov    rdi,rbp
    0x2185b45: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2185b4a: mov    rdi,rax
    0x2185b4d: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x2185b52: cmp    eax,0x3
    0x2185b55: jne    2185ba0
    0x2185b57: mov    rdi,rbp
    0x2185b5a: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2185b5f: mov    rcx,QWORD PTR [rax]
    0x2185b62: mov    rdi,rax
    0x2185b65: mov    rsi,r13
    0x2185b68: call   QWORD PTR [rcx+0xa0]
    0x2185b6e: test   al,al
    0x2185b70: je     2185ba0
    0x2185b72: mov    rdi,rbp
    0x2185b75: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2185b7a: mov    rcx,QWORD PTR [rax]
    0x2185b7d: mov    rdi,rax
    0x2185b80: mov    rsi,r13
    0x2185b83: call   QWORD PTR [rcx+0x70]
    0x2185b86: test   al,al
    0x2185b88: je     2185bc9
    0x2185b8a: mov    rdi,rbp
    0x2185b8d: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2185b92: mov    rcx,QWORD PTR [rax]
    0x2185b95: mov    rdi,rax
    0x2185b98: mov    rsi,r13
    0x2185b9b: call   QWORD PTR [rcx+0x40]
    0x2185b9e: jmp    2185bc9
    0x2185ba0: mov    rdi,rbp
    0x2185ba3: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x2185ba8: test   rax,rax
    0x2185bab: je     2185bc1
    0x2185bad: mov    rdi,rbp
    0x2185bb0: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2185bb5: mov    rcx,QWORD PTR [rax]
    0x2185bb8: mov    rdi,rax
    0x2185bbb: mov    rsi,r13
    0x2185bbe: call   QWORD PTR [rcx+0x70]
    0x2185bc1: mov    rdi,rbp
    0x2185bc4: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x2185bc9: add    rbp,0x10
    0x2185bcd: cmp    rbx,rbp
    0x2185bd0: jne    2185b20
    0x2185bd6: lea    rdi,[r13+0x1f8]
    0x2185bdd: mov    QWORD PTR [rsp+0x8],rdi
    0x2185be2: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185be7: mov    rbp,rax
    0x2185bea: mov    rdi,rbp
    0x2185bed: call   1ef55c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2185bf2: mov    rbx,rax
    0x2185bf5: mov    rdi,rbp
    0x2185bf8: call   1f24b90 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2185bfd: mov    r14,rax
    0x2185c00: cmp    rbx,r14
    0x2185c03: je     2185c49
    0x2185c05: lea    r15,[r13+0x208]
    0x2185c0c: lea    rbp,[r13+0x270]
    0x2185c13: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2185c20: mov    rdi,rbx
    0x2185c23: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2185c28: mov    rdi,rbp
    0x2185c2b: mov    esi,eax
    0x2185c2d: call   1f1c9e0 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::operator[](int) const@plt>
    0x2185c32: movzx  edx,BYTE PTR [rax]
    0x2185c35: mov    rdi,rbx
    0x2185c38: mov    rsi,r15
    0x2185c3b: call   1f1c210 <GameCore::AI::TechTreeAnalysis::CalculateFullValue(Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> > const&, bool)@plt>
    0x2185c40: add    rbx,0x50
    0x2185c44: cmp    r14,rbx
    0x2185c47: jne    2185c20
    0x2185c49: mov    rbx,QWORD PTR [rsp+0x30]
    0x2185c4e: mov    rdi,rbx
    0x2185c51: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185c56: mov    r14,rax
    0x2185c59: mov    rdi,rbx
    0x2185c5c: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185c61: mov    rdi,rax
    0x2185c64: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2185c69: mov    rbp,rax
    0x2185c6c: mov    rdi,rbx
    0x2185c6f: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185c74: mov    rdi,rax
    0x2185c77: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2185c7c: mov    QWORD PTR [rsp+0x10],0x0
    0x2185c85: lea    rdx,[rsp+0x10]
    0x2185c8a: mov    rdi,rbp
    0x2185c8d: mov    rsi,rax
    0x2185c90: call   1e27390 <GameCore::AI::Control::Handle* std::__1::remove<GameCore::AI::Control::Handle*, decltype(nullptr)>(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*, decltype(nullptr) const&)@plt>
    0x2185c95: mov    rbp,rax
    0x2185c98: mov    rdi,rbx
    0x2185c9b: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185ca0: mov    rdi,rax
    0x2185ca3: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2185ca8: mov    rdi,r14
    0x2185cab: mov    rsi,rbp
    0x2185cae: mov    rdx,rax
    0x2185cb1: call   1f02870 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*)@plt>
    0x2185cb6: mov    rdi,QWORD PTR [r13+0xa0]
    0x2185cbd: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2185cc2: mov    rdi,rax
    0x2185cc5: call   1fb9360 <GameCore::Player::Techs::GetResearchingTech() const@plt>
    0x2185cca: mov    ebx,eax
    0x2185ccc: cmp    ebx,0xffffffff
    0x2185ccf: je     2185e98
    0x2185cd5: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2185cda: mov    rdi,rax
    0x2185cdd: call   1ecffe0 <GameCore::Game::GlobalParameters::AI_CURRENT_TASK_BIAS() const@plt>
    0x2185ce2: mov    QWORD PTR [rsp+0x38],rax
    0x2185ce7: lea    rdi,[r13+0x248]
    0x2185cee: mov    DWORD PTR [rsp],0xffffffff
    0x2185cf5: mov    rsi,rsp
    0x2185cf8: call   1e2b350 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::operator!=(GameCore::TechTypes const&) const@plt>
    0x2185cfd: lea    r15,[r13+0x208]
    0x2185d04: test   al,al
    0x2185d06: mov    DWORD PTR [rsp+0x28],r12d
    0x2185d0b: mov    DWORD PTR [rsp+0x4],ebx
    0x2185d0f: je     2185d1a
    0x2185d11: movsxd rsi,DWORD PTR [r13+0x258]
    0x2185d18: jmp    2185d1d
    0x2185d1a: movsxd rsi,ebx
    0x2185d1d: mov    rdi,r15
    0x2185d20: call   1efe0a0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2185d25: lea    rdi,[rsp+0x10]
    0x2185d2a: mov    rsi,rax
    0x2185d2d: call   1f0bf10 <GameCore::AI::TechTreeAnalysis::Value() const@plt>
    0x2185d32: mov    rdi,r15
    0x2185d35: call   1ea56c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2185d3a: mov    rbx,rax
    0x2185d3d: mov    rdi,r15
    0x2185d40: call   1f83550 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2185d45: mov    r12,rax
    0x2185d48: cmp    rbx,r12
    0x2185d4b: je     2185d83
    0x2185d4d: mov    rbp,rbx
    0x2185d50: add    rbp,0x50
    0x2185d54: cmp    rbp,r12
    0x2185d57: je     2185d83
    0x2185d59: nop    DWORD PTR [rax+0x0]
    0x2185d60: mov    rdi,rbx
    0x2185d63: mov    rsi,rbp
    0x2185d66: call   2187280 <GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_0::operator()(GameCore::AI::TechTreeAnalysis const&, GameCore::AI::TechTreeAnalysis const&) const>
    0x2185d6b: mov    r14,rbp
    0x2185d6e: test   al,al
    0x2185d70: jne    2185d75
    0x2185d72: mov    r14,rbx
    0x2185d75: add    rbp,0x50
    0x2185d79: mov    rbx,r14
    0x2185d7c: cmp    r12,rbp
    0x2185d7f: jne    2185d60
    0x2185d81: jmp    2185d86
    0x2185d83: mov    r14,rbx
    0x2185d86: mov    rdi,r15
    0x2185d89: call   1f83550 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2185d8e: cmp    r14,rax
    0x2185d91: mov    r12d,DWORD PTR [rsp+0x28]
    0x2185d96: mov    ebx,DWORD PTR [rsp+0x4]
    0x2185d9a: je     2185e93
    0x2185da0: mov    rdi,r14
    0x2185da3: call   1e65bc0 <GameCore::AI::TechTreeAnalysis::NextTech() const@plt>
    0x2185da8: cmp    eax,ebx
    0x2185daa: je     2185e93
    0x2185db0: mov    rax,QWORD PTR [rsp+0x38]
    0x2185db5: add    eax,eax
    0x2185db7: lea    ebx,[rax+rax*4]
    0x2185dba: lea    r15,[rsp+0x50]
    0x2185dbf: mov    rdi,r15
    0x2185dc2: mov    rsi,r14
    0x2185dc5: call   1f0bf10 <GameCore::AI::TechTreeAnalysis::Value() const@plt>
    0x2185dca: lea    rbp,[rsp+0x48]
    0x2185dcf: mov    rdi,rbp
    0x2185dd2: mov    esi,ebx
    0x2185dd4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2185dd9: mov    rbx,rsp
    0x2185ddc: lea    rsi,[rsp+0x10]
    0x2185de1: mov    rdi,rbx
    0x2185de4: mov    rdx,rbp
    0x2185de7: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2185dec: mov    rdi,r15
    0x2185def: mov    rsi,rbx
    0x2185df2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2185df7: test   al,al
    0x2185df9: je     2185e8f
    0x2185dff: mov    rdi,QWORD PTR [r13+0xa0]
    0x2185e06: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2185e0b: mov    rbx,rax
    0x2185e0e: mov    rdi,r14
    0x2185e11: call   1e65bc0 <GameCore::AI::TechTreeAnalysis::NextTech() const@plt>
    0x2185e16: mov    rdi,rbx
    0x2185e19: mov    esi,eax
    0x2185e1b: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x2185e20: test   al,al
    0x2185e22: je     2185e8f
    0x2185e24: mov    rdi,r14
    0x2185e27: call   1e65bc0 <GameCore::AI::TechTreeAnalysis::NextTech() const@plt>
    0x2185e2c: mov    ebx,eax
    0x2185e2e: mov    rdi,r14
    0x2185e31: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2185e36: cmp    ebx,eax
    0x2185e38: mov    ebx,DWORD PTR [rsp+0x4]
    0x2185e3c: jne    2185e93
    0x2185e3e: mov    rdi,QWORD PTR [rsp+0x30]
    0x2185e43: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185e48: mov    rbp,rax
    0x2185e4b: mov    rdi,rbp
    0x2185e4e: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2185e53: mov    rbx,rax
    0x2185e56: mov    rdi,rbp
    0x2185e59: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2185e5e: mov    rbp,rax
    0x2185e61: cmp    rbx,rbp
    0x2185e64: je     2185e98
    0x2185e66: cs nop WORD PTR [rax+rax*1+0x0]
    0x2185e70: mov    rdi,rbx
    0x2185e73: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2185e78: mov    rcx,QWORD PTR [rax]
    0x2185e7b: mov    rdi,rax
    0x2185e7e: mov    rsi,r13
    0x2185e81: call   QWORD PTR [rcx+0x70]
    0x2185e84: add    rbx,0x10
    0x2185e88: cmp    rbp,rbx
    0x2185e8b: jne    2185e70
    0x2185e8d: jmp    2185e98
    0x2185e8f: mov    ebx,DWORD PTR [rsp+0x4]
    0x2185e93: cmp    ebx,0xffffffff
    0x2185e96: jne    2185eb5
    0x2185e98: mov    rdi,QWORD PTR [r13+0xa0]
    0x2185e9f: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2185ea4: test   al,al
    0x2185ea6: jne    2185eb5
    0x2185ea8: mov    esi,0xffffffff
    0x2185ead: mov    rdi,r13
    0x2185eb0: call   1e6cad0 <GameCore::AI::Research::QueueNextTech(GameCore::TechTypes)@plt>
    0x2185eb5: lea    rdi,[rsp+0x40]
    0x2185eba: mov    esi,0x48062f97
    0x2185ebf: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2185ec4: mov    rdi,QWORD PTR [r13+0xa0]
    0x2185ecb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2185ed0: mov    rdi,QWORD PTR [rsp+0x40]
    0x2185ed5: mov    edx,0xffffffff
    0x2185eda: mov    esi,eax
    0x2185edc: call   1e8db60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int)@plt>
    0x2185ee1: mov    rdi,QWORD PTR [r13+0xa0]
    0x2185ee8: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2185eed: test   al,al
    0x2185eef: jne    21860ae
    0x2185ef5: mov    rbx,QWORD PTR [rsp+0x8]
    0x2185efa: mov    rdi,rbx
    0x2185efd: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185f02: mov    rdi,rax
    0x2185f05: call   1ef55c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2185f0a: mov    r14,rax
    0x2185f0d: mov    rdi,rbx
    0x2185f10: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185f15: mov    rdi,rax
    0x2185f18: call   1f24b90 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2185f1d: mov    r15,rax
    0x2185f20: sub    rax,r14
    0x2185f23: mov    rbx,rax
    0x2185f26: sar    rbx,0x4
    0x2185f2a: movabs rcx,0xcccccccccccccccd
    0x2185f34: imul   rbx,rcx
    0x2185f38: test   rax,rax
    0x2185f3b: jle    2185f4d
    0x2185f3d: mov    rdi,rbx
    0x2185f40: call   1e3c200 <std::__1::pair<GameCore::AI::TechTreeAnalysis*, long> std::__1::get_temporary_buffer<GameCore::AI::TechTreeAnalysis>(long)@plt>
    0x2185f45: mov    rbp,rax
    0x2185f48: mov    r9,rdx
    0x2185f4b: jmp    2185f52
    0x2185f4d: xor    ebp,ebp
    0x2185f4f: xor    r9d,r9d
    0x2185f52: lea    rdx,[rsp+0x10]
    0x2185f57: mov    rdi,r14
    0x2185f5a: mov    rsi,r15
    0x2185f5d: mov    rcx,rbx
    0x2185f60: mov    r8,rbp
    0x2185f63: call   2187450 <void std::__1::__stable_sort<GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_2&, GameCore::AI::TechTreeAnalysis*>(GameCore::AI::TechTreeAnalysis*, GameCore::AI::TechTreeAnalysis*, GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_2&, std::__1::iterator_traits<GameCore::AI::TechTreeAnalysis*>::difference_type, std::__1::iterator_traits<GameCore::AI::TechTreeAnalysis*>::value_type*, long)>
    0x2185f68: test   rbp,rbp
    0x2185f6b: je     2185f75
    0x2185f6d: mov    rdi,rbp
    0x2185f70: call   1e79f60 <operator delete(void*)@plt>
    0x2185f75: lea    rdi,[rsp+0x10]
    0x2185f7a: call   1f402c0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2185f7f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2185f84: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185f89: mov    rdi,rax
    0x2185f8c: call   1eaa1f0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2185f91: mov    esi,eax
    0x2185f93: lea    rdi,[rsp+0x10]
    0x2185f98: call   1e270b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2185f9d: mov    rdi,QWORD PTR [rsp+0x8]
    0x2185fa2: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185fa7: mov    rbp,rax
    0x2185faa: mov    rdi,rbp
    0x2185fad: call   1ef55c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2185fb2: mov    rbx,rax
    0x2185fb5: mov    rdi,rbp
    0x2185fb8: call   1f24b90 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2185fbd: mov    rbp,rax
    0x2185fc0: cmp    rbx,rbp
    0x2185fc3: je     2186007
    0x2185fc5: lea    r14,[rsp+0x10]
    0x2185fca: mov    r15,rsp
    0x2185fcd: nop    DWORD PTR [rax]
    0x2185fd0: mov    rdi,rbx
    0x2185fd3: call   1e01590 <GameCore::AI::TechTreeAnalysis::GetNumTurns() const@plt>
    0x2185fd8: test   eax,eax
    0x2185fda: js     2185ffe
    0x2185fdc: mov    rdi,rbx
    0x2185fdf: call   1e648c0 <GameCore::AI::TechTreeAnalysis::HasBoost() const@plt>
    0x2185fe4: test   al,al
    0x2185fe6: jne    2185ffe
    0x2185fe8: mov    rdi,rbx
    0x2185feb: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2185ff0: mov    DWORD PTR [rsp],eax
    0x2185ff3: mov    rdi,r14
    0x2185ff6: mov    rsi,r15
    0x2185ff9: call   1f4aed0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::TechTypes&&)@plt>
    0x2185ffe: add    rbx,0x50
    0x2186002: cmp    rbp,rbx
    0x2186005: jne    2185fd0
    0x2186007: lea    rdi,[r13+0x1a8]
    0x218600e: call   1fa30e0 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>::edit()@plt>
    0x2186013: lea    rdx,[rip+0xca896b]        # 2e2e985 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1c5>
    0x218601a: lea    rsi,[rsp+0x10]
    0x218601f: mov    rdi,rax
    0x2186022: call   1e01b20 <GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)@plt>
    0x2186027: mov    rdi,QWORD PTR [rsp+0x8]
    0x218602c: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2186031: mov    rdi,rax
    0x2186034: call   1ef55c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2186039: mov    r14,rax
    0x218603c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2186041: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2186046: mov    rdi,rax
    0x2186049: call   1f24b90 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x218604e: mov    r15,rax
    0x2186051: sub    rax,r14
    0x2186054: mov    rbx,rax
    0x2186057: sar    rbx,0x4
    0x218605b: movabs rcx,0xcccccccccccccccd
    0x2186065: imul   rbx,rcx
    0x2186069: test   rax,rax
    0x218606c: jle    218607e
    0x218606e: mov    rdi,rbx
    0x2186071: call   1e3c200 <std::__1::pair<GameCore::AI::TechTreeAnalysis*, long> std::__1::get_temporary_buffer<GameCore::AI::TechTreeAnalysis>(long)@plt>
    0x2186076: mov    rbp,rax
    0x2186079: mov    r9,rdx
    0x218607c: jmp    2186083
    0x218607e: xor    ebp,ebp
    0x2186080: xor    r9d,r9d
    0x2186083: mov    rdx,rsp
    0x2186086: mov    rdi,r14
    0x2186089: mov    rsi,r15
    0x218608c: mov    rcx,rbx
    0x218608f: mov    r8,rbp
    0x2186092: call   2188290 <void std::__1::__stable_sort<GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_3&, GameCore::AI::TechTreeAnalysis*>(GameCore::AI::TechTreeAnalysis*, GameCore::AI::TechTreeAnalysis*, GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_3&, std::__1::iterator_traits<GameCore::AI::TechTreeAnalysis*>::difference_type, std::__1::iterator_traits<GameCore::AI::TechTreeAnalysis*>::value_type*, long)>
    0x2186097: test   rbp,rbp
    0x218609a: je     21860a4
    0x218609c: mov    rdi,rbp
    0x218609f: call   1e79f60 <operator delete(void*)@plt>
    0x21860a4: lea    rdi,[rsp+0x10]
    0x21860a9: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21860ae: test   r12b,r12b
    0x21860b1: je     21860bb
    0x21860b3: mov    rdi,r13
    0x21860b6: call   1e20660 <GameCore::AI::Research::LogTechScores()@plt>
    0x21860bb: add    rsp,0x58
    0x21860bf: pop    rbx
    0x21860c0: pop    r12
    0x21860c2: pop    r13
    0x21860c4: pop    r14
    0x21860c6: pop    r15
    0x21860c8: pop    rbp
    0x21860c9: ret
    0x21860ca: mov    rbx,rax
    0x21860cd: test   rbp,rbp
    0x21860d0: je     21860fb
    0x21860d2: mov    rdi,rbp
    0x21860d5: call   1e79f60 <operator delete(void*)@plt>
    0x21860da: jmp    21860fb
    0x21860dc: jmp    21860f8
    0x21860de: mov    rbx,rax
    0x21860e1: test   rbp,rbp
    0x21860e4: je     2186105
    0x21860e6: mov    rdi,rbp
    0x21860e9: call   1e79f60 <operator delete(void*)@plt>
    0x21860ee: mov    rdi,rbx
    0x21860f1: call   1f76d40 <_Unwind_Resume@plt>
    0x21860f6: jmp    21860f8
    0x21860f8: mov    rbx,rax
    0x21860fb: lea    rdi,[rsp+0x10]
    0x2186100: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2186105: mov    rdi,rbx
    0x2186108: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (priority != m_priority.m_value || !firstActivation) return;
    const auto& upkeep = researchUpkeep(*m_pPlayer);
    const auto* techs = m_pPlayer->GetTechs();
    m_turnsRemainingOnCurrentResearch.m_value = techs->GetTurnsLeft(upkeep.tech_rules, upkeep.science);
    auto& contracts = m_managedContracts.m_value;
    for (auto& handle : contracts) {
        if (workingResearchContract(handle) && handle->Validate(*this)) {
            if (handle->Update(*this)) handle->Execute(*this);
        } else {
            if (handle) handle->Update(*this);
            handle.Release();
        }
    }
    auto& rows = m_treeAnalysis.m_value;
    for (auto& row : rows) row.CalculateFullValue(rows, IsFavoredTech(row.GoalTech()));
    auto* tail = std::remove(contracts.begin(), contracts.end(), nullptr);
    while (contracts.end() != tail) contracts.erase(contracts.end() - 1);

    const auto current = GetCurrentResearch();
    bool choose = current == TechTypes{-1};
    if (!choose) {
        const auto* parameters = Context::Globals::GetParameters();
        if (!parameters) throw std::logic_error("missing AI current task bias");
        const auto bias = parameters->AI_CURRENT_TASK_BIAS();
        const auto target = m_researchTarget.m_value == TechTypes{-1} ? current : m_researchTarget.m_value;
        auto threshold = rows[static_cast<unsigned>(target)].Value();
        threshold += FixedPoint{static_cast<int>(10u * bias)};
        // XP2 tests ownership only on the challenger.
        const auto* best = rows.begin();
        for (auto* row = best + 1; row != rows.end(); ++row)
            if (best->Value() < row->Value() && !row->HasTech()) best = row;
        if (best->NextTech() != current && threshold < best->Value() &&
            techs->CanResearch(upkeep.tech_rules, static_cast<int>(best->NextTech())) &&
            best->NextTech() == best->GoalTech()) {
            for (auto& handle : contracts) handle->Update(*this);
            choose = true;
        }
    }
    if (choose && canQueueResearch(*m_pPlayer)) QueueNextTech(TechTypes{-1});
    // Event reporting, the temporary boost ranking and score logging remain pending.
}

// Linux XP2 RVA 0x2186110
void Research::QueueNextTech(GameCore::TechTypes completedTech) {
    if (!canQueueResearch(*m_pPlayer)) return;
    auto& upkeep = researchUpkeep(*m_pPlayer);
    auto* techs = m_pPlayer->EditTechs();
    const auto& rules = upkeep.tech_rules;
    // 0x21872e0 compares challengers in definition order.
    const auto replace = [completedTech](const TechTreeAnalysis& a, const TechTreeAnalysis& b) {
        if (a.NextTech() == b.NextTech()) {
            if (static_cast<int>(static_cast<unsigned>(a.GetNumTurns()) * b.GetNumTurns()) <= 0)
                return a.GetNumTurns() < b.GetNumTurns();
        } else {
            if (a.NextTech() == completedTech) return true;
            if (b.NextTech() == completedTech) return false;
        }
        if (a.HasTech() != b.HasTech()) return a.HasTech();
        if (a.IsLeaf() != b.IsLeaf()) {
            if (a.IsLeaf() && a.NextTech() == a.GoalTech() && b.NextTech() != b.GoalTech()) return false;
            if (b.IsLeaf() && b.NextTech() == b.GoalTech() && a.NextTech() != a.GoalTech()) return true;
        }
        return a.Value() < b.Value();
    };
    const TechTreeAnalysis* best = nullptr;
    for (const auto& row : m_treeAnalysis.m_value)
        if (!best || replace(*best, row)) best = &row;
    if (best && best->GetNumTurns() > 0 && techs->CanResearch(rules, static_cast<int>(best->NextTech()))) {
        m_researchTarget.m_value = best->GoalTech();
        techs->SetResearchingTech(rules, static_cast<int>(best->NextTech()),
                                  Simulation::Research::InsertMode::Replace, upkeep.research_effects.report);
        m_turnsRemainingOnCurrentResearch.m_value = techs->GetTurnsLeft(rules, upkeep.science);
        return;
    }
    if (m_researchTarget.m_value != TechTypes{-1} && !HasTech(m_researchTarget.m_value)) return;
    Utilities::WeightedVector<TechTypes, 10> choices;
    const auto count = Definitions::GetTechnologyDefinitions().GetCount();
    for (unsigned i = 0; i < count; ++i) {
        const int index = static_cast<int>(i);
        if (!techs->HasTech(rules, index) && techs->CanResearch(rules, index)) choices.push_back(TechTypes{index}, 1);
    }
    if (choices.size() <= 0) return;
    m_researchTarget.m_value = choices.ChooseAtRandom([this](std::uint16_t bound, const char*) {
        return m_pPlayer->game->GetRandNum(bound);
    }, "BT Research Choice");
    techs->SetResearchingTech(rules, static_cast<int>(m_researchTarget.m_value),
                              Simulation::Research::InsertMode::Replace, upkeep.research_effects.report);
    m_turnsRemainingOnCurrentResearch.m_value = techs->GetTurnsLeft(rules, upkeep.science);
    m_researchTarget.m_value = TechTypes{-1};
}

// XP2 pending 0x2186410
void Research::LogTechScores() {
    /* XP2 assembly
    0x2186410: push   rbp
    0x2186411: push   r15
    0x2186413: push   r14
    0x2186415: push   r13
    0x2186417: push   r12
    0x2186419: push   rbx
    0x218641a: sub    rsp,0x48
    0x218641e: mov    r14,rdi
    0x2186421: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2186426: mov    rcx,QWORD PTR [rax]
    0x2186429: mov    esi,0xa461f845
    0x218642e: mov    rdi,rax
    0x2186431: call   QWORD PTR [rcx+0x48]
    0x2186434: mov    r15,rax
    0x2186437: test   r15,r15
    0x218643a: je     2186653
    0x2186440: mov    rax,QWORD PTR [r15]
    0x2186443: mov    rdi,r15
    0x2186446: call   QWORD PTR [rax+0x38]
    0x2186449: test   al,al
    0x218644b: je     2186653
    0x2186451: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2186456: mov    QWORD PTR [rsp+0x28],rax
    0x218645b: mov    rdi,QWORD PTR [r14+0xa0]
    0x2186462: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2186467: mov    rdi,rax
    0x218646a: call   1fb9360 <GameCore::Player::Techs::GetResearchingTech() const@plt>
    0x218646f: mov    DWORD PTR [rsp+0x10],eax
    0x2186473: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2186478: mov    rdi,rax
    0x218647b: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2186480: mov    DWORD PTR [rsp+0x14],eax
    0x2186484: lea    rbx,[r14+0x208]
    0x218648b: mov    rdi,rbx
    0x218648e: call   1ea56c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2186493: mov    rbp,rax
    0x2186496: mov    rdi,rbx
    0x2186499: call   1f83550 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x218649e: mov    QWORD PTR [rsp+0x30],rax
    0x21864a3: cmp    rbp,rax
    0x21864a6: je     2186608
    0x21864ac: mov    QWORD PTR [rsp+0x18],r14
    0x21864b1: mov    QWORD PTR [rsp+0x20],r15
    0x21864b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21864c0: mov    rdi,rbp
    0x21864c3: call   1e01590 <GameCore::AI::TechTreeAnalysis::GetNumTurns() const@plt>
    0x21864c8: test   eax,eax
    0x21864ca: jns    21864dc
    0x21864cc: mov    rdi,rbp
    0x21864cf: call   1e98b20 <GameCore::AI::TechTreeAnalysis::HasTech() const@plt>
    0x21864d4: test   al,al
    0x21864d6: je     21865f9
    0x21864dc: mov    rax,QWORD PTR [r15]
    0x21864df: mov    rbx,QWORD PTR [rax+0x10]
    0x21864e3: mov    rdi,QWORD PTR [r14+0xa0]
    0x21864ea: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21864ef: mov    r15d,eax
    0x21864f2: mov    rdi,rbp
    0x21864f5: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x21864fa: mov    rdi,QWORD PTR [rsp+0x28]
    0x21864ff: mov    esi,eax
    0x2186501: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2186506: mov    rdi,rax
    0x2186509: call   1fb7a60 <GameCore::Definition::Technology::GetTechnologyType() const@plt>
    0x218650e: mov    r13,rax
    0x2186511: mov    rdi,rbp
    0x2186514: call   1e98b20 <GameCore::AI::TechTreeAnalysis::HasTech() const@plt>
    0x2186519: test   al,al
    0x218651b: je     2186530
    0x218651d: xorps  xmm0,xmm0
    0x2186520: xor    r14d,r14d
    0x2186523: jmp    2186551
    0x2186525: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2186530: mov    r14,rbx
    0x2186533: lea    rbx,[rsp+0x40]
    0x2186538: mov    rdi,rbx
    0x218653b: mov    rsi,rbp
    0x218653e: call   1f0bf10 <GameCore::AI::TechTreeAnalysis::Value() const@plt>
    0x2186543: mov    rdi,rbx
    0x2186546: mov    rbx,r14
    0x2186549: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x218654e: mov    r14b,0x1
    0x2186551: cvtss2sd xmm0,xmm0
    0x2186555: movsd  QWORD PTR [rsp+0x38],xmm0
    0x218655b: mov    rdi,rbp
    0x218655e: call   1e98b20 <GameCore::AI::TechTreeAnalysis::HasTech() const@plt>
    0x2186563: lea    r12,[rip+0xd19df4]        # 2ea035e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xac2e>
    0x218656a: test   al,al
    0x218656c: jne    21865c0
    0x218656e: mov    rdi,rbp
    0x2186571: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2186576: lea    r12,[rip+0xca844b]        # 2e2e9c8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x208>
    0x218657d: cmp    eax,DWORD PTR [rsp+0x10]
    0x2186581: je     21865c0
    0x2186583: mov    rdi,rbp
    0x2186586: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x218658b: lea    r12,[rip+0xca8442]        # 2e2e9d4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x214>
    0x2186592: mov    rcx,QWORD PTR [rsp+0x18]
    0x2186597: cmp    eax,DWORD PTR [rcx+0x258]
    0x218659d: je     21865c0
    0x218659f: mov    rdi,rbp
    0x21865a2: call   1e648c0 <GameCore::AI::TechTreeAnalysis::HasBoost() const@plt>
    0x21865a7: test   al,al
    0x21865a9: lea    r12,[rip+0xc767a2]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x21865b0: lea    rax,[rip+0xca8422]        # 2e2e9d9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x219>
    0x21865b7: cmovne r12,rax
    0x21865bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21865c0: mov    rdi,rbp
    0x21865c3: call   1e01590 <GameCore::AI::TechTreeAnalysis::GetNumTurns() const@plt>
    0x21865c8: mov    DWORD PTR [rsp],eax
    0x21865cb: mov    al,0x1
    0x21865cd: mov    rdi,QWORD PTR [rsp+0x20]
    0x21865d2: lea    rsi,[rip+0xca83cf]        # 2e2e9a8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1e8>
    0x21865d9: mov    r8,r13
    0x21865dc: mov    edx,DWORD PTR [rsp+0x14]
    0x21865e0: mov    ecx,r15d
    0x21865e3: movsd  xmm0,QWORD PTR [rsp+0x38]
    0x21865e9: mov    r9,r12
    0x21865ec: mov    r15,rdi
    0x21865ef: call   rbx
    0x21865f1: test   r14b,r14b
    0x21865f4: mov    r14,QWORD PTR [rsp+0x18]
    0x21865f9: add    rbp,0x50
    0x21865fd: cmp    QWORD PTR [rsp+0x30],rbp
    0x2186602: jne    21864c0
    0x2186608: lea    rbx,[r14+0x190]
    0x218660f: mov    rdi,rbx
    0x2186612: call   1e9d170 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2186617: mov    rbp,rax
    0x218661a: mov    rdi,rbx
    0x218661d: call   1e36600 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2186622: mov    rbx,rax
    0x2186625: cmp    rbp,rbx
    0x2186628: je     2186653
    0x218662a: nop    WORD PTR [rax+rax*1+0x0]
    0x2186630: mov    rdi,rbp
    0x2186633: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x2186638: mov    rcx,QWORD PTR [rax]
    0x218663b: mov    rdi,rax
    0x218663e: mov    rsi,r15
    0x2186641: mov    rdx,r14
    0x2186644: call   QWORD PTR [rcx+0xb0]
    0x218664a: add    rbp,0x10
    0x218664e: cmp    rbx,rbp
    0x2186651: jne    2186630
    0x2186653: add    rsp,0x48
    0x2186657: pop    rbx
    0x2186658: pop    r12
    0x218665a: pop    r13
    0x218665c: pop    r14
    0x218665e: pop    r15
    0x2186660: pop    rbp
    0x2186661: ret
    */
    xp2::unimplemented(0x2186410);
}

// Linux XP2 RVA 0x2186670
void Research::DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority) {
    UpdateTreeSearchInfo();
    if (GetCurrentResearch() == TechTypes{-1} && canQueueResearch(*m_pPlayer)) QueueNextTech(TechTypes{-1});
}

// Linux XP2 RVA 0x21866c0
void Research::UpdateTreeSearchInfo() {
    const auto count = Definitions::GetTechnologyDefinitions().GetCount();
    auto& durations = m_turnsToResearchUnit.m_value;
    durations.assign(Definitions::GetUnitDefinitions().GetCount(), 0);
    for (unsigned i = 0; i < count; ++i) {
        const auto& row = m_treeAnalysis.m_value[i];
        const int turns = row.GetNumTurns();
        if (turns < 0) continue;
        for (int j = 0; j < row.GetNumUnits(); ++j)
            durations[static_cast<unsigned>(row.GetUnit(j))] = turns;
    }
}

// XP2 pending 0x21867e0
void Research::GetBestTechsToResearch(unsigned int numTechs, GameCore::FixedPoint minScore, std::vector<unsigned int> & techs, std::vector<int> & scores) const {
    /* XP2 assembly
    0x21867e0: push   rbp
    0x21867e1: push   r15
    0x21867e3: push   r14
    0x21867e5: push   r13
    0x21867e7: push   r12
    0x21867e9: push   rbx
    0x21867ea: sub    rsp,0x38
    0x21867ee: mov    r15,r8
    0x21867f1: mov    r12,rdx
    0x21867f4: mov    r14d,esi
    0x21867f7: mov    rbp,rdi
    0x21867fa: mov    QWORD PTR [rsp+0x28],rcx
    0x21867ff: mov    rdi,rcx
    0x2186802: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2186807: mov    rdi,r15
    0x218680a: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x218680f: lea    rdi,[rsp+0x8]
    0x2186814: mov    rsi,r12
    0x2186817: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x218681c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2186821: mov    QWORD PTR [rsp+0x30],rbp
    0x2186826: lea    rbp,[rbp+0x208]
    0x218682d: mov    rdi,rbp
    0x2186830: call   1ea56c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2186835: mov    r13,rax
    0x2186838: mov    rdi,rbp
    0x218683b: call   1f83550 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2186840: mov    rbx,rax
    0x2186843: cmp    r13,rbx
    0x2186846: je     2186a8d
    0x218684c: mov    QWORD PTR [rsp+0x18],r12
    0x2186851: mov    DWORD PTR [rsp+0x4],r14d
    0x2186856: mov    QWORD PTR [rsp+0x10],rbx
    0x218685b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2186860: mov    rdi,r13
    0x2186863: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2186868: cmp    eax,0xffffffff
    0x218686b: je     2186a80
    0x2186871: mov    rax,QWORD PTR [rsp+0x30]
    0x2186876: mov    rdi,QWORD PTR [rax+0xa0]
    0x218687d: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2186882: mov    rbp,rax
    0x2186885: mov    rdi,r13
    0x2186888: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x218688d: mov    rdi,rbp
    0x2186890: mov    esi,eax
    0x2186892: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x2186897: test   al,al
    0x2186899: je     2186a80
    0x218689f: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x21868a4: mov    rbp,rax
    0x21868a7: mov    rdi,r13
    0x21868aa: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x21868af: mov    rdi,rbp
    0x21868b2: mov    esi,eax
    0x21868b4: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x21868b9: mov    rdi,rax
    0x21868bc: call   1e196f0 <GameCore::Definition::Technology::GetTypeHash() const@plt>
    0x21868c1: mov    DWORD PTR [rsp+0xc],eax
    0x21868c5: mov    rbp,rsp
    0x21868c8: mov    rdi,rbp
    0x21868cb: mov    rsi,r13
    0x21868ce: call   1f0bf10 <GameCore::AI::TechTreeAnalysis::Value() const@plt>
    0x21868d3: mov    rdi,rbp
    0x21868d6: mov    rsi,r12
    0x21868d9: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x21868de: test   al,al
    0x21868e0: lea    rbp,[rsp+0x8]
    0x21868e5: jne    2186a8d
    0x21868eb: mov    rdi,r15
    0x21868ee: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21868f3: cmp    eax,r14d
    0x21868f6: jb     218690b
    0x21868f8: mov    rdi,rsp
    0x21868fb: mov    rsi,rbp
    0x21868fe: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2186903: test   al,al
    0x2186905: jne    2186a8d
    0x218690b: mov    rdi,r15
    0x218690e: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2186913: cmp    eax,r14d
    0x2186916: jae    218697e
    0x2186918: mov    rbx,r12
    0x218691b: mov    rdi,r15
    0x218691e: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2186923: mov    r12,rsp
    0x2186926: mov    rsi,r12
    0x2186929: test   eax,eax
    0x218692b: je     2186941
    0x218692d: mov    rdi,r12
    0x2186930: mov    rsi,rbp
    0x2186933: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2186938: test   al,al
    0x218693a: mov    rsi,rbp
    0x218693d: cmovne rsi,r12
    0x2186941: mov    rdi,rbp
    0x2186944: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2186949: mov    rdi,QWORD PTR [rsp+0x28]
    0x218694e: lea    rsi,[rsp+0xc]
    0x2186953: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x2186958: mov    rdi,r12
    0x218695b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2186960: mov    DWORD PTR [rsp+0x24],eax
    0x2186964: mov    rdi,r15
    0x2186967: lea    rsi,[rsp+0x24]
    0x218696c: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x2186971: mov    r12,rbx
    0x2186974: mov    rbx,QWORD PTR [rsp+0x10]
    0x2186979: jmp    2186a80
    0x218697e: mov    rdi,r15
    0x2186981: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2186986: mov    r12,rax
    0x2186989: mov    rdi,r15
    0x218698c: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2186991: cmp    r12,rax
    0x2186994: je     21869cc
    0x2186996: mov    rcx,r12
    0x2186999: add    rcx,0x4
    0x218699d: cmp    rcx,rax
    0x21869a0: je     21869cc
    0x21869a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21869b0: mov    edx,DWORD PTR [rcx]
    0x21869b2: mov    rbx,rcx
    0x21869b5: cmp    edx,DWORD PTR [r12]
    0x21869b9: jl     21869be
    0x21869bb: mov    rbx,r12
    0x21869be: add    rcx,0x4
    0x21869c2: mov    r12,rbx
    0x21869c5: cmp    rax,rcx
    0x21869c8: jne    21869b0
    0x21869ca: jmp    21869cf
    0x21869cc: mov    rbx,r12
    0x21869cf: mov    rdi,r15
    0x21869d2: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21869d7: sub    rbx,rax
    0x21869da: mov    r12d,DWORD PTR [rsp+0xc]
    0x21869df: shr    rbx,0x2
    0x21869e3: movsxd rbp,ebx
    0x21869e6: mov    rdi,QWORD PTR [rsp+0x28]
    0x21869eb: mov    rsi,rbp
    0x21869ee: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21869f3: mov    DWORD PTR [rax],r12d
    0x21869f6: mov    rdi,rsp
    0x21869f9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21869fe: mov    ebx,eax
    0x2186a00: mov    rdi,r15
    0x2186a03: mov    rsi,rbp
    0x2186a06: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2186a0b: mov    DWORD PTR [rax],ebx
    0x2186a0d: mov    rdi,r15
    0x2186a10: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2186a15: mov    rbp,rax
    0x2186a18: mov    rdi,r15
    0x2186a1b: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2186a20: cmp    rbp,rax
    0x2186a23: je     2186a5b
    0x2186a25: mov    rcx,rbp
    0x2186a28: add    rcx,0x4
    0x2186a2c: cmp    rcx,rax
    0x2186a2f: je     2186a5b
    0x2186a31: mov    r12,QWORD PTR [rsp+0x18]
    0x2186a36: mov    r14d,DWORD PTR [rsp+0x4]
    0x2186a3b: mov    rbx,QWORD PTR [rsp+0x10]
    0x2186a40: mov    esi,DWORD PTR [rcx]
    0x2186a42: mov    rdx,rcx
    0x2186a45: cmp    esi,DWORD PTR [rbp+0x0]
    0x2186a48: jl     2186a4d
    0x2186a4a: mov    rdx,rbp
    0x2186a4d: add    rcx,0x4
    0x2186a51: mov    rbp,rdx
    0x2186a54: cmp    rax,rcx
    0x2186a57: jne    2186a40
    0x2186a59: jmp    2186a6d
    0x2186a5b: mov    rdx,rbp
    0x2186a5e: mov    r12,QWORD PTR [rsp+0x18]
    0x2186a63: mov    r14d,DWORD PTR [rsp+0x4]
    0x2186a68: mov    rbx,QWORD PTR [rsp+0x10]
    0x2186a6d: mov    esi,DWORD PTR [rdx]
    0x2186a6f: lea    rdi,[rsp+0x8]
    0x2186a74: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2186a79: nop    DWORD PTR [rax+0x0]
    0x2186a80: add    r13,0x50
    0x2186a84: cmp    r13,rbx
    0x2186a87: jne    2186860
    0x2186a8d: add    rsp,0x38
    0x2186a91: pop    rbx
    0x2186a92: pop    r12
    0x2186a94: pop    r13
    0x2186a96: pop    r14
    0x2186a98: pop    r15
    0x2186a9a: pop    rbp
    0x2186a9b: ret
    */
    xp2::unimplemented(0x21867e0);
}

// Linux XP2 RVA 0x2186aa0
GameCore::AI::OffTurnProcessingStatus Research::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (m_doneOffTurn.m_value) return OffTurnProcessingStatus::NOT_PROCESSED;
    m_doneOffTurn.m_value = true;
    AnalyzeMilitaryTech();
    return shouldContinue();
}

// Linux XP2 RVA 0x2186af0
void Research::AnalyzeMilitaryTech() {
    auto& global = Context::Globals::GetGame()->GetGlobalAi();
    (void)Definitions::GetTechnologyDefinitions().GetCount();
    global.SubmitJob(m_treeAnalyzer, "Tech Tree Analysis");
    global.RunJobs();
}

// Linux XP2 RVA 0x2186b40
GameCore::PlayerTypes Research::GetOwner() const {
    return PlayerTypes{m_pPlayer->GetID()};
}

// Linux XP2 RVA 0x2186b50
void Research::OnResearchCompleted(GameCore::TechTypes completedTech) {
    /* XP2 assembly
    0x2186b50: push   rbp
    0x2186b51: push   r15
    0x2186b53: push   r14
    0x2186b55: push   r13
    0x2186b57: push   r12
    0x2186b59: push   rbx
    0x2186b5a: push   rax
    0x2186b5b: mov    r14d,esi
    0x2186b5e: mov    r15,rdi
    0x2186b61: mov    DWORD PTR [rsp+0x4],0x0
    0x2186b69: lea    rdi,[r15+0x290]
    0x2186b70: lea    rsi,[rsp+0x4]
    0x2186b75: call   1eef510 <FAutoVariable<int, GameCore::AI::Research>::operator=(int&&)@plt>
    0x2186b7a: lea    rdi,[r15+0x1f8]
    0x2186b81: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2186b86: mov    rbp,rax
    0x2186b89: mov    rdi,rbp
    0x2186b8c: call   1ef55c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2186b91: mov    rbx,rax
    0x2186b94: mov    rdi,rbp
    0x2186b97: call   1f24b90 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2186b9c: mov    r12,rax
    0x2186b9f: cmp    rbx,r12
    0x2186ba2: je     2186be9
    0x2186ba4: lea    r13,[r15+0x208]
    0x2186bab: lea    rbp,[r15+0x270]
    0x2186bb2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2186bc0: mov    rdi,rbx
    0x2186bc3: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2186bc8: mov    rdi,rbp
    0x2186bcb: mov    esi,eax
    0x2186bcd: call   1f1c9e0 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::operator[](int) const@plt>
    0x2186bd2: movzx  edx,BYTE PTR [rax]
    0x2186bd5: mov    rdi,rbx
    0x2186bd8: mov    rsi,r13
    0x2186bdb: call   1f1c210 <GameCore::AI::TechTreeAnalysis::CalculateFullValue(Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> > const&, bool)@plt>
    0x2186be0: add    rbx,0x50
    0x2186be4: cmp    r12,rbx
    0x2186be7: jne    2186bc0
    0x2186be9: mov    rdi,QWORD PTR [r15+0xa0]
    0x2186bf0: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2186bf5: lea    rdi,[r15+0x180]
    0x2186bfc: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2186c01: mov    rbx,rax
    0x2186c04: mov    rdi,rbx
    0x2186c07: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2186c0c: mov    rbp,rax
    0x2186c0f: mov    rdi,rbx
    0x2186c12: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2186c17: mov    rbx,rax
    0x2186c1a: cmp    rbp,rbx
    0x2186c1d: je     2186cb5
    0x2186c23: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2186c30: mov    rdi,rbp
    0x2186c33: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x2186c38: test   rax,rax
    0x2186c3b: je     2186ca0
    0x2186c3d: mov    rdi,rbp
    0x2186c40: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2186c45: mov    rdi,rax
    0x2186c48: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x2186c4d: cmp    eax,0x5
    0x2186c50: je     2186c67
    0x2186c52: mov    rdi,rbp
    0x2186c55: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2186c5a: mov    rdi,rax
    0x2186c5d: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x2186c62: cmp    eax,0x3
    0x2186c65: jne    2186ca0
    0x2186c67: mov    rdi,rbp
    0x2186c6a: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2186c6f: mov    rcx,QWORD PTR [rax]
    0x2186c72: mov    rdi,rax
    0x2186c75: mov    rsi,r15
    0x2186c78: call   QWORD PTR [rcx+0x70]
    0x2186c7b: mov    rdi,rbp
    0x2186c7e: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2186c83: mov    rcx,QWORD PTR [rax]
    0x2186c86: mov    rdi,rax
    0x2186c89: mov    rsi,r15
    0x2186c8c: call   QWORD PTR [rcx+0x40]
    0x2186c8f: jmp    2186ca8
    0x2186c91: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2186ca0: mov    rdi,rbp
    0x2186ca3: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x2186ca8: add    rbp,0x10
    0x2186cac: cmp    rbx,rbp
    0x2186caf: jne    2186c30
    0x2186cb5: call   1ef02a0 <GameCore::Definitions::GetRoute_XP2Definitions()@plt>
    0x2186cba: mov    rbp,rax
    0x2186cbd: mov    rdi,rbp
    0x2186cc0: call   1eb68f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::begin() const@plt>
    0x2186cc5: mov    rbx,rax
    0x2186cc8: mov    rdi,rbp
    0x2186ccb: call   1eec8c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::end() const@plt>
    0x2186cd0: mov    r12,rax
    0x2186cd3: cmp    rbx,r12
    0x2186cd6: je     2186d49
    0x2186cd8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2186ce0: mov    rbp,QWORD PTR [rbx]
    0x2186ce3: test   rbp,rbp
    0x2186ce6: je     2186d40
    0x2186ce8: mov    rdi,rbp
    0x2186ceb: call   1f32200 <GameCore::Definition::Route_XP2::GetPrereqTechReference() const@plt>
    0x2186cf0: test   rax,rax
    0x2186cf3: je     2186d40
    0x2186cf5: mov    rdi,rbp
    0x2186cf8: call   1f228c0 <GameCore::Definition::Route_XP2::GetCollectionIndex() const@plt>
    0x2186cfd: mov    r13d,eax
    0x2186d00: mov    rdi,rbp
    0x2186d03: call   1f32200 <GameCore::Definition::Route_XP2::GetPrereqTechReference() const@plt>
    0x2186d08: mov    rdi,rax
    0x2186d0b: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x2186d10: cmp    eax,r14d
    0x2186d13: jne    2186d40
    0x2186d15: cmp    r13d,0xffffffff
    0x2186d19: je     2186d40
    0x2186d1b: cmp    eax,0xffffffff
    0x2186d1e: je     2186d40
    0x2186d20: mov    rdi,QWORD PTR [r15+0xa0]
    0x2186d27: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x2186d2c: mov    rdi,rax
    0x2186d2f: mov    esi,r13d
    0x2186d32: call   1f3db60 <GameCore::AI::Economic::UnlockNewTradeRoute(GameCore::RouteTypes)@plt>
    0x2186d37: nop    WORD PTR [rax+rax*1+0x0]
    0x2186d40: add    rbx,0x8
    0x2186d44: cmp    r12,rbx
    0x2186d47: jne    2186ce0
    0x2186d49: mov    rdi,r15
    0x2186d4c: mov    esi,r14d
    0x2186d4f: call   1e6cad0 <GameCore::AI::Research::QueueNextTech(GameCore::TechTypes)@plt>
    0x2186d54: add    rsp,0x8
    0x2186d58: pop    rbx
    0x2186d59: pop    r12
    0x2186d5b: pop    r13
    0x2186d5d: pop    r14
    0x2186d5f: pop    r15
    0x2186d61: pop    rbp
    0x2186d62: ret
    */
    m_turnsRemainingOnCurrentResearch.m_value = 0;
    auto& rows = m_treeAnalysis.m_value;
    for (auto& row : rows) row.CalculateFullValue(rows, IsFavoredTech(row.GoalTech()));
    for (auto& handle : m_managedContracts.m_value) {
        if (workingResearchContract(handle)) {
            handle->Update(*this);
            handle->Execute(*this);
        } else {
            handle.Release();
        }
    }
    // Economic::UnlockNewTradeRoute for matching Route_XP2 rows remains pending.
    QueueNextTech(completedTech);
}

// Linux XP2 RVA 0x2186d70
GameCore::TechTypes Research::GetCurrentResearch() const {
    return TechTypes{m_pPlayer->GetTechs()->GetResearchingTech()};
}

// Linux XP2 RVA 0x2186d90
void Research::SetResearchTarget(GameCore::TechTypes tech) {
    m_researchTarget.m_value = tech;
}

// Linux XP2 RVA 0x2186db0
bool Research::HasTech(GameCore::TechTypes tech) const {
    return m_pPlayer->GetTechs()->HasTech(researchUpkeep(*m_pPlayer).tech_rules, static_cast<int>(tech));
}

// XP2 pending 0x2186dd0
GameCore::TechTypes Research::GetBestResearchAgreementTech(GameCore::PlayerTypes partner) const {
    /* XP2 assembly
    0x2186dd0: push   rbp
    0x2186dd1: push   r15
    0x2186dd3: push   r14
    0x2186dd5: push   r13
    0x2186dd7: push   r12
    0x2186dd9: push   rbx
    0x2186dda: sub    rsp,0x18
    0x2186dde: mov    ebp,esi
    0x2186de0: mov    rbx,rdi
    0x2186de3: mov    rdi,rsp
    0x2186de6: xor    esi,esi
    0x2186de8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2186ded: mov    r14d,0xffffffff
    0x2186df3: cmp    ebp,0xffffffff
    0x2186df6: je     2186eed
    0x2186dfc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2186e01: mov    rdi,rax
    0x2186e04: mov    esi,ebp
    0x2186e06: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2186e0b: mov    rdi,rax
    0x2186e0e: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2186e13: mov    r15,rax
    0x2186e16: add    rbx,0x208
    0x2186e1d: mov    rdi,rbx
    0x2186e20: call   1ea56c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2186e25: mov    rbp,rax
    0x2186e28: mov    rdi,rbx
    0x2186e2b: call   1f83550 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2186e30: mov    rbx,rax
    0x2186e33: cmp    rbp,rbx
    0x2186e36: je     2186eed
    0x2186e3c: mov    r14d,0xffffffff
    0x2186e42: lea    r12,[rsp+0x10]
    0x2186e47: mov    r13,rsp
    0x2186e4a: nop    WORD PTR [rax+rax*1+0x0]
    0x2186e50: mov    rdi,rbp
    0x2186e53: call   1e648c0 <GameCore::AI::TechTreeAnalysis::HasBoost() const@plt>
    0x2186e58: test   al,al
    0x2186e5a: jne    2186ee0
    0x2186e60: mov    rdi,rbp
    0x2186e63: call   1e98b20 <GameCore::AI::TechTreeAnalysis::HasTech() const@plt>
    0x2186e68: test   al,al
    0x2186e6a: jne    2186ee0
    0x2186e6c: mov    rdi,r12
    0x2186e6f: mov    rsi,rbp
    0x2186e72: call   1f0bf10 <GameCore::AI::TechTreeAnalysis::Value() const@plt>
    0x2186e77: mov    rdi,r12
    0x2186e7a: mov    rsi,r13
    0x2186e7d: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2186e82: test   al,al
    0x2186e84: je     2186ee0
    0x2186e86: mov    rdi,rbp
    0x2186e89: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2186e8e: mov    rdi,r15
    0x2186e91: mov    esi,eax
    0x2186e93: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2186e98: test   al,al
    0x2186e9a: jne    2186ee0
    0x2186e9c: mov    rdi,rbp
    0x2186e9f: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2186ea4: mov    rdi,r15
    0x2186ea7: mov    esi,eax
    0x2186ea9: call   1fb8978 <GameCore::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const@plt>
    0x2186eae: test   al,al
    0x2186eb0: jne    2186ee0
    0x2186eb2: lea    r14,[rsp+0x8]
    0x2186eb7: mov    rdi,r14
    0x2186eba: mov    rsi,rbp
    0x2186ebd: call   1f0bf10 <GameCore::AI::TechTreeAnalysis::Value() const@plt>
    0x2186ec2: mov    rdi,r13
    0x2186ec5: mov    rsi,r14
    0x2186ec8: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2186ecd: mov    rdi,rbp
    0x2186ed0: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2186ed5: mov    r14d,eax
    0x2186ed8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2186ee0: add    rbp,0x50
    0x2186ee4: cmp    rbx,rbp
    0x2186ee7: jne    2186e50
    0x2186eed: mov    eax,r14d
    0x2186ef0: add    rsp,0x18
    0x2186ef4: pop    rbx
    0x2186ef5: pop    r12
    0x2186ef7: pop    r13
    0x2186ef9: pop    r14
    0x2186efb: pop    r15
    0x2186efd: pop    rbp
    0x2186efe: ret
    */
    xp2::unimplemented(0x2186dd0);
}

// Linux XP2 RVA 0x2186f00
bool Research::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    if (!contract || !contract->Validate(*this)) return false;
    m_managedContracts.m_value.push_back(contract);
    return true;
}

// Linux XP2 RVA 0x2186f60
int Research::EstimatedTurnsToResearch(GameCore::TechTypes tech) const {
    if (tech == TechTypes{-1}) return 0;
    const auto& analysis = m_treeAnalysis.m_value[static_cast<int>(tech)];
    if (analysis.HasTech()) return 0;
    const int turns = analysis.GetNumTurns() > 0 ? analysis.GetNumTurns() : 500;
    const TechTypes current{m_pPlayer->GetTechs()->GetResearchingTech()};
    if (turns >= 500 || analysis.NextTech() == current || analysis.GoalTech() == current) return turns;
    return static_cast<int>(static_cast<unsigned>(turns) + m_turnsRemainingOnCurrentResearch.m_value);
}

// Linux XP2 RVA 0x2187000
FixedPoint Research::TechValue(TechTypes tech) const {
    if (tech == TechTypes{-1}) return FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    return m_treeAnalysis.m_value[static_cast<int>(tech)].Value();
}

// Linux XP2 RVA 0x2187040
bool Research::HasTechBoostFor(GameCore::TechTypes tech) const {
    return m_pPlayer->GetTechs()->HasBoostBeenTriggered(researchUpkeep(*m_pPlayer).tech_rules, static_cast<int>(tech));
}

// Linux XP2 RVA 0x2187060
void Research::IncreasePriority(GameCore::TechTypes tech, GameCore::FixedPoint amount) {
    auto& row = m_treeAnalysis.m_value[static_cast<unsigned>(tech)];
    if (row.Value().raw >= 0) row.Increase(amount);
}

// Linux XP2 RVA 0x2187100
void Research::AddFavoredTech(GameCore::TechTypes tech, bool favored) {
    if (IsFavoredTech(tech) != favored) m_favoredTechs.m_value[static_cast<int>(tech)] = favored;
}

// XP2 pending 0x21871b0
void Research::InitializePostLoad() {
    /* XP2 assembly
    0x21871b0: push   r14
    0x21871b2: push   rbx
    0x21871b3: push   rax
    0x21871b4: add    rdi,0x180
    0x21871bb: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x21871c0: mov    r14,rax
    0x21871c3: mov    rdi,r14
    0x21871c6: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21871cb: mov    rbx,rax
    0x21871ce: mov    rdi,r14
    0x21871d1: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21871d6: mov    r14,rax
    0x21871d9: cmp    rbx,r14
    0x21871dc: je     21871f1
    0x21871de: xchg   ax,ax
    0x21871e0: mov    rdi,rbx
    0x21871e3: call   1e08150 <GameCore::AI::Control::Handle::InitializePostLoad()@plt>
    0x21871e8: add    rbx,0x10
    0x21871ec: cmp    r14,rbx
    0x21871ef: jne    21871e0
    0x21871f1: add    rsp,0x8
    0x21871f5: pop    rbx
    0x21871f6: pop    r14
    0x21871f8: ret
    */
    xp2::unimplemented(0x21871b0);
}

// XP2 pending 0x2187200
void Research::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x2187200: push   rbp
    0x2187201: push   r15
    0x2187203: push   r14
    0x2187205: push   rbx
    0x2187206: push   rax
    0x2187207: mov    r14d,esi
    0x218720a: mov    rbx,rdi
    0x218720d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2187212: mov    rdi,rax
    0x2187215: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x218721a: mov    rdi,rax
    0x218721d: call   1e43dd0 <GameCore::AI::GlobalAi::GetTechsHandler()@plt>
    0x2187222: mov    r15,rax
    0x2187225: lea    rdi,[rbx+0x260]
    0x218722c: call   1e22b10 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::edit()@plt>
    0x2187231: mov    rdi,rax
    0x2187234: call   1f76a40 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::edit()@plt>
    0x2187239: mov    rbp,rax
    0x218723c: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2187243: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2187248: mov    rdi,r15
    0x218724b: mov    rsi,rbp
    0x218724e: mov    edx,r14d
    0x2187251: mov    ecx,eax
    0x2187253: call   1ea06f0 <GameCore::AI::Lists::Handler<bool>::ExecuteAgendaQuery(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x2187258: add    rbx,0x1a8
    0x218725f: mov    rdi,rbx
    0x2187262: call   1fa30e0 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>::edit()@plt>
    0x2187267: mov    rdi,rax
    0x218726a: mov    esi,r14d
    0x218726d: add    rsp,0x8
    0x2187271: pop    rbx
    0x2187272: pop    r14
    0x2187274: pop    r15
    0x2187276: pop    rbp
    0x2187277: jmp    1f53310 <GameCore::AI::BoostManager::AddPlayerAgenda(GameCore::AgendaTypes)@plt>
    */
    xp2::unimplemented(0x2187200);
}

// Linux XP2 RVA 0x2189660
const TreeModifierLists& Research::GetTechModifierAnalyzers() const {
    return m_techModifiers;
}

// Linux XP2 RVA 0x21d6250
bool Research::IsFavoredTech(GameCore::TechTypes tech) const {
    return m_favoredTechs.m_value[static_cast<int>(tech)];
}

} // namespace GameCore::AI
