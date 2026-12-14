#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/ConcurrentNode.hpp"
#include "GameCore/AI/BehaviorTree/SequenceNode.hpp"
#include "GameCore/AI/BehaviorTree/PriorityNode.hpp"
#include "GameCore/AI/BehaviorTree/DifficultyDecorator.hpp"
#include "GameCore/AI/BehaviorTree/NotNode.hpp"
#include "GameCore/AI/BehaviorTree/IntervalDecorator.hpp"
#include "GameCore/AI/BehaviorTree/TurnLimitDecorator.hpp"
#include "GameCore/AI/BehaviorTree/NotifyOwnerNode.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRaidingScoreNode.hpp"
#include "c6/initialization/starting_grants.hpp"
#include "c6/npc.hpp"
#include "c6/player_signals.hpp"
#include "c6/recycled_id_container.hpp"
#include "GameCore/AI/Control/Handle.hpp"

namespace GameCore::AI::BehaviorTree {
using enum ACTION_STATE;

const BehaviorTree::Functions& BehaviorTree::lookup(NODE_TYPE type) {
    static const Functions missing{.next = DefaultNextIndexFunction};
    const auto slot = static_cast<unsigned>(type);
    return slot < functions.size() ? functions[slot] : missing;
}

// Linux XP2 RVA 0x1fcce50
void BehaviorTree::AssignTrigger(const GameCore::AI::GameModifierAnalysis & trigger) {
    m_trigger = trigger;
}

// Linux XP2 RVA 0x1fcce60
unsigned BehaviorTree::GetControlId() const {
    return m_parent ? m_parent->GetControlId() : m_controlId;
}

// Linux XP2 RVA 0x1fe4830
unsigned BehaviorTree::GetTreeId() const {
    return m_parent ? m_parent->GetTreeId() : m_treeId;
}

// Linux XP2 RVA 0x1fe4d20
void BehaviorTree::ChangeOwnerName(const std::string& name) {
    m_ownerName = name;
}

// Linux XP2 RVA 0x1fe4d30
void BehaviorTree::SetPresentValue(c6::FixedPointT<8> value) {
    m_presentValue = value;
}

// Linux XP2 RVA 0x1fe4d40
void BehaviorTree::SetRecruitPriority(Control::ControlPriority priority) {
    m_recruitPriority = priority;
}

// Linux XP2 RVA 0x1fe5970
const GameCore::AI::GameModifierAnalysis & BehaviorTree::GetTrigger() const {
    return m_trigger;
}

// Linux XP2 RVA 0x1fe5980
void BehaviorTree::MarkForDestroy() {
    m_markForDestroy = true;
}

// Linux XP2 RVA 0x214eeb0
Control::ControlPriority BehaviorTree::GetRecruitPriority() const {
    return m_recruitPriority == Control::ControlPriority{-1} ? GetRequestPriority() : m_recruitPriority;
}

// Linux XP2 RVA 0x214f930
Control::ControlPriority BehaviorTree::GetRequestPriority() const {
    return m_parent ? m_parent->GetRequestPriority() : m_requestPriority;
}

// Linux XP2 RVA 0x2167520
bool BehaviorTree::CanRecruit() const {
    return m_allowRecruiting;
}

// XP2 pending 0x26b38d0
void BehaviorTree::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26b38d0: push   r14
    0x26b38d2: push   rbx
    0x26b38d3: push   rax
    0x26b38d4: mov    rbx,rsi
    0x26b38d7: mov    r14,rdi
    0x26b38da: mov    DWORD PTR [rsp+0x4],0x5
    0x26b38e2: lea    rsi,[rsp+0x4]
    0x26b38e7: mov    rdi,rbx
    0x26b38ea: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26b38ef: lea    rsi,[r14+0x98]
    0x26b38f6: mov    rdi,rbx
    0x26b38f9: call   1e22f20 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b38fe: mov    rdi,QWORD PTR [r14+0x230]
    0x26b3905: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b390a: mov    rdi,rax
    0x26b390d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26b3912: mov    DWORD PTR [rsp],eax
    0x26b3915: mov    rsi,rsp
    0x26b3918: mov    rdi,rbx
    0x26b391b: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x26b3920: lea    rsi,[r14+0x1a8]
    0x26b3927: mov    rdi,rbx
    0x26b392a: call   1e22f20 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b392f: lea    rsi,[r14+0x130]
    0x26b3936: mov    rdi,rbx
    0x26b3939: call   1e3ed80 <Serialization::OStream& operator<< <bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b393e: lea    rsi,[r14+0x148]
    0x26b3945: mov    rdi,rbx
    0x26b3948: call   1e3ed80 <Serialization::OStream& operator<< <bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b394d: lea    rsi,[r14+0x160]
    0x26b3954: mov    rdi,rbx
    0x26b3957: call   1e3ed80 <Serialization::OStream& operator<< <bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b395c: lea    rsi,[r14+0x178]
    0x26b3963: mov    rdi,rbx
    0x26b3966: call   1e3ed80 <Serialization::OStream& operator<< <bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b396b: lea    rsi,[r14+0x190]
    0x26b3972: mov    rdi,rbx
    0x26b3975: call   1e3ed80 <Serialization::OStream& operator<< <bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b397a: lea    rsi,[r14+0x260]
    0x26b3981: mov    rdi,rbx
    0x26b3984: call   1f57d40 <Serialization::OStream& operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b3989: lea    rsi,[r14+0x248]
    0x26b3990: mov    rdi,rbx
    0x26b3993: call   1f57d40 <Serialization::OStream& operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b3998: lea    rsi,[r14+0x1d8]
    0x26b399f: mov    rdi,rbx
    0x26b39a2: call   1f16dc0 <void Serialization::EnumToStream<FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> >(Serialization::OStream&, FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b39a7: lea    rsi,[r14+0x1f0]
    0x26b39ae: mov    rdi,rbx
    0x26b39b1: call   1f16dc0 <void Serialization::EnumToStream<FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> >(Serialization::OStream&, FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b39b6: lea    rsi,[r14+0x1c0]
    0x26b39bd: mov    rdi,rbx
    0x26b39c0: call   1e22f20 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b39c5: lea    rsi,[r14+0x368]
    0x26b39cc: mov    rdi,rbx
    0x26b39cf: call   1e22f20 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b39d4: lea    rsi,[r14+0x208]
    0x26b39db: mov    rdi,rbx
    0x26b39de: call   1fb1120 <Serialization::OStream& operator<< <FixedPointT<8u>, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b39e3: lea    rsi,[r14+0x278]
    0x26b39ea: mov    rdi,rbx
    0x26b39ed: call   1f518f0 <Serialization::OStream& operator<< <GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b39f2: lea    rsi,[r14+0x100]
    0x26b39f9: mov    rdi,rbx
    0x26b39fc: call   1f9aff0 <Serialization::OStream& operator<< <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b3a01: lea    rsi,[r14+0xd8]
    0x26b3a08: mov    rdi,rbx
    0x26b3a0b: call   1e9a320 <Serialization::OStream& operator<< <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b3a10: lea    rsi,[r14+0xb0]
    0x26b3a17: mov    rdi,rbx
    0x26b3a1a: call   1ed8cd0 <Serialization::OStream& operator<< <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b3a1f: lea    rsi,[r14+0x380]
    0x26b3a26: mov    rdi,rbx
    0x26b3a29: call   1fa6ae0 <Serialization::OStream& operator<< <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b3a2e: add    rsp,0x8
    0x26b3a32: pop    rbx
    0x26b3a33: pop    r14
    0x26b3a35: ret
    */
    xp2::unimplemented(0x26b38d0);
}

// XP2 pending 0x26b3a60
void BehaviorTree::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26b3a60: push   rbp
    0x26b3a61: push   r15
    0x26b3a63: push   r14
    0x26b3a65: push   r12
    0x26b3a67: push   rbx
    0x26b3a68: sub    rsp,0x20
    0x26b3a6c: mov    r14,rsi
    0x26b3a6f: mov    rbx,rdi
    0x26b3a72: call   1f447f0 <GameCore::AI::BehaviorTree::BehaviorTree::Uninitialize()@plt>
    0x26b3a77: lea    rsi,[rsp+0xc]
    0x26b3a7c: mov    rdi,r14
    0x26b3a7f: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26b3a84: lea    rsi,[rsp+0x1c]
    0x26b3a89: mov    rdi,r14
    0x26b3a8c: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26b3a91: lea    rsi,[rsp+0x18]
    0x26b3a96: mov    rdi,r14
    0x26b3a99: call   1e592e0 <void Serialization::EnumFromStream<GameCore::PlayerTypes>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x26b3a9e: mov    edi,DWORD PTR [rsp+0x18]
    0x26b3aa2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26b3aa7: mov    r15,rax
    0x26b3aaa: mov    ebp,DWORD PTR [rsp+0x1c]
    0x26b3aae: mov    rdi,r15
    0x26b3ab1: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x26b3ab6: xor    ecx,ecx
    0x26b3ab8: mov    rdi,rbx
    0x26b3abb: mov    esi,ebp
    0x26b3abd: mov    rdx,rax
    0x26b3ac0: call   1e81b50 <GameCore::AI::BehaviorTree::BehaviorTree::Initialize(unsigned int, GameCore::AI::BehaviorTree::Manager&, bool)@plt>
    0x26b3ac5: lea    rbp,[rbx+0x1a8]
    0x26b3acc: mov    rdi,r14
    0x26b3acf: mov    rsi,rbp
    0x26b3ad2: call   1e62c90 <Serialization::IStream& operator>><unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3ad7: lea    rsi,[rip+0x850266]        # 2f03d44 <GameCore::INVALID_ID>
    0x26b3ade: mov    rdi,rbp
    0x26b3ae1: call   1e92ff0 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::operator!=(unsigned int const&) const@plt>
    0x26b3ae6: test   al,al
    0x26b3ae8: je     26b3b1a
    0x26b3aea: mov    rdi,r15
    0x26b3aed: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26b3af2: mov    esi,DWORD PTR [rbx+0x1b8]
    0x26b3af8: mov    rdi,rax
    0x26b3afb: call   1e870d0 <GameCore::AI::Control::Manager::Find(unsigned int)@plt>
    0x26b3b00: test   rax,rax
    0x26b3b03: je     26b3b1a
    0x26b3b05: mov    esi,DWORD PTR [rbx+0x1b8]
    0x26b3b0b: lea    rdx,[rbx+0x220]
    0x26b3b12: mov    rdi,rax
    0x26b3b15: call   1e8be50 <GameCore::AI::Control::Instance::Initialize(unsigned int, GameCore::AI::Control::Callbacks*)@plt>
    0x26b3b1a: lea    rsi,[rbx+0x130]
    0x26b3b21: mov    rdi,r14
    0x26b3b24: call   1f37a50 <Serialization::IStream& operator>><bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3b29: lea    rsi,[rbx+0x148]
    0x26b3b30: mov    rdi,r14
    0x26b3b33: call   1f37a50 <Serialization::IStream& operator>><bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3b38: lea    rsi,[rbx+0x160]
    0x26b3b3f: mov    rdi,r14
    0x26b3b42: call   1f37a50 <Serialization::IStream& operator>><bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3b47: lea    rsi,[rbx+0x178]
    0x26b3b4e: mov    edx,DWORD PTR [rsp+0xc]
    0x26b3b52: mov    DWORD PTR [rsp+0x8],0x2
    0x26b3b5a: mov    BYTE PTR [rsp+0x10],0x1
    0x26b3b5f: lea    rcx,[rsp+0x8]
    0x26b3b64: lea    r8,[rsp+0x10]
    0x26b3b69: mov    rdi,r14
    0x26b3b6c: call   1ec0680 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>, bool>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>&, int, int&&, bool&&)@plt>
    0x26b3b71: lea    rsi,[rbx+0x190]
    0x26b3b78: mov    edx,DWORD PTR [rsp+0xc]
    0x26b3b7c: mov    DWORD PTR [rsp+0x8],0x5
    0x26b3b84: mov    BYTE PTR [rsp+0x10],0x0
    0x26b3b89: lea    rcx,[rsp+0x8]
    0x26b3b8e: lea    r8,[rsp+0x10]
    0x26b3b93: mov    rdi,r14
    0x26b3b96: call   1ec0680 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>, bool>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>&, int, int&&, bool&&)@plt>
    0x26b3b9b: lea    rsi,[rbx+0x260]
    0x26b3ba2: mov    rdi,r14
    0x26b3ba5: call   1f74a90 <Serialization::IStream& operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3baa: lea    rsi,[rbx+0x248]
    0x26b3bb1: mov    rdi,r14
    0x26b3bb4: call   1f74a90 <Serialization::IStream& operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3bb9: lea    rdi,[rbx+0x1d8]
    0x26b3bc0: call   1e1b1e0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b3bc5: mov    rdi,r14
    0x26b3bc8: mov    rsi,rax
    0x26b3bcb: call   1fb0a10 <void Serialization::EnumFromStream<GameCore::AI::Control::ControlPriority>(Serialization::IStream&, GameCore::AI::Control::ControlPriority&)@plt>
    0x26b3bd0: lea    rdi,[rbx+0x1f0]
    0x26b3bd7: call   1e1b1e0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b3bdc: mov    rdi,r14
    0x26b3bdf: mov    rsi,rax
    0x26b3be2: call   1fb0a10 <void Serialization::EnumFromStream<GameCore::AI::Control::ControlPriority>(Serialization::IStream&, GameCore::AI::Control::ControlPriority&)@plt>
    0x26b3be7: lea    rsi,[rbx+0x1c0]
    0x26b3bee: mov    rdi,r14
    0x26b3bf1: call   1e62c90 <Serialization::IStream& operator>><unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3bf6: lea    r12,[rbx+0x368]
    0x26b3bfd: mov    rdi,r12
    0x26b3c00: call   1e3ff30 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b3c05: mov    edx,DWORD PTR [rsp+0xc]
    0x26b3c09: mov    DWORD PTR [rsp+0x8],0x3
    0x26b3c11: lea    r8,[rip+0x85012c]        # 2f03d44 <GameCore::INVALID_ID>
    0x26b3c18: lea    rcx,[rsp+0x8]
    0x26b3c1d: mov    rdi,r14
    0x26b3c20: mov    rsi,rax
    0x26b3c23: call   1e556a0 <Serialization::IStream& Serialization::ReadVersioned<unsigned int, unsigned int const&>(Serialization::IStream&, unsigned int&, int, int&&, unsigned int const&)@plt>
    0x26b3c28: mov    esi,DWORD PTR [rbx+0x1d0]
    0x26b3c2e: mov    rdi,rbx
    0x26b3c31: call   1f69160 <GameCore::AI::BehaviorTree::BehaviorTree::InitializeTreeId(unsigned int)@plt>
    0x26b3c36: cmp    DWORD PTR [rsp+0xc],0x2
    0x26b3c3b: ja     26b3c78
    0x26b3c3d: mov    rdi,r15
    0x26b3c40: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x26b3c45: mov    esi,DWORD PTR [rbx+0x1b8]
    0x26b3c4b: mov    rdi,rax
    0x26b3c4e: call   1f43200 <GameCore::AI::Military::GetOperationForTree(unsigned int)@plt>
    0x26b3c53: test   rax,rax
    0x26b3c56: je     26b3c62
    0x26b3c58: mov    rdi,rax
    0x26b3c5b: call   1e0b8c0 <GameCore::AI::Operation::Operation::GetControlId() const@plt>
    0x26b3c60: jmp    26b3c67
    0x26b3c62: mov    eax,0xffffffff
    0x26b3c67: mov    DWORD PTR [rsp+0x8],eax
    0x26b3c6b: lea    rsi,[rsp+0x8]
    0x26b3c70: mov    rdi,r12
    0x26b3c73: call   1f3a110 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(unsigned int&&)@plt>
    0x26b3c78: lea    rdi,[rbx+0x208]
    0x26b3c7f: call   1f1a940 <FAutoVariable<FixedPointT<8u>, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b3c84: mov    rbp,rax
    0x26b3c87: mov    r15d,DWORD PTR [rsp+0xc]
    0x26b3c8c: mov    DWORD PTR [rsp+0x8],0x4
    0x26b3c94: lea    r12,[rsp+0x10]
    0x26b3c99: xor    esi,esi
    0x26b3c9b: mov    rdi,r12
    0x26b3c9e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26b3ca3: lea    rcx,[rsp+0x8]
    0x26b3ca8: mov    rdi,r14
    0x26b3cab: mov    rsi,rbp
    0x26b3cae: mov    edx,r15d
    0x26b3cb1: mov    r8,r12
    0x26b3cb4: call   1e19e40 <Serialization::IStream& Serialization::ReadVersioned<FixedPointT<8u>, FixedPointT<8u> >(Serialization::IStream&, FixedPointT<8u>&, int, int&&, FixedPointT<8u>&&)@plt>
    0x26b3cb9: lea    rsi,[rbx+0x278]
    0x26b3cc0: mov    rdi,r14
    0x26b3cc3: call   1f1d640 <Serialization::IStream& operator>><GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3cc8: lea    rsi,[rbx+0x100]
    0x26b3ccf: mov    rdi,r14
    0x26b3cd2: call   1e7a470 <Serialization::IStream& operator>><Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3cd7: lea    rsi,[rbx+0xd8]
    0x26b3cde: mov    rdi,r14
    0x26b3ce1: call   1f5e7c0 <Serialization::IStream& operator>><Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3ce6: lea    rsi,[rbx+0xb0]
    0x26b3ced: mov    rdi,r14
    0x26b3cf0: call   1e03dc0 <Serialization::IStream& operator>><Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3cf5: mov    rdi,rbx
    0x26b3cf8: call   1e093e0 <GameCore::AI::BehaviorTree::BehaviorTree::SyncDefsToBlackboard()@plt>
    0x26b3cfd: add    rbx,0x380
    0x26b3d04: mov    rdi,r14
    0x26b3d07: mov    rsi,rbx
    0x26b3d0a: call   1ee8fe0 <Serialization::IStream& operator>><Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3d0f: add    rsp,0x20
    0x26b3d13: pop    rbx
    0x26b3d14: pop    r12
    0x26b3d16: pop    r14
    0x26b3d18: pop    r15
    0x26b3d1a: pop    rbp
    0x26b3d1b: ret
    */
    xp2::unimplemented(0x26b3a60);
}

// Linux XP2 RVA 0x26b3d60
BehaviorTree::BehaviorTree() {
    m_syncArchive.Register("m_numNodes", &m_numNodes);
    m_syncArchive.Register("m_definitions", &m_definitions);
    m_syncArchive.Register("m_decisionStates", &m_decisionStates);
    m_syncArchive.Register("m_actionStates", &m_actionStates);
    m_syncArchive.Register("m_isActive", &m_isActive);
    m_syncArchive.Register("m_isTemporary", &m_isTemporary);
    m_syncArchive.Register("m_markForDestroy", &m_markForDestroy);
    m_syncArchive.Register("m_allowRecruiting", &m_allowRecruiting);
    m_syncArchive.Register("m_actionsTaken", &m_actionsTaken);
    m_syncArchive.Register("m_controlId", &m_controlId);
    m_syncArchive.Register("m_treeId", &m_treeId);
    m_syncArchive.Register("m_requestPriority", &m_requestPriority);
    m_syncArchive.Register("m_recruitPriority", &m_recruitPriority);
    m_syncArchive.Register("m_presentValue", &m_presentValue);
    m_syncArchive.Register("m_ownerName", &m_ownerName);
    m_syncArchive.Register("m_name", &m_name);
    m_syncArchive.Register("m_trigger", &m_trigger);
    m_syncArchive.Register("m_operationId", &m_operationId);
    m_syncArchive.Register("m_managedContracts", &m_managedContracts);
    static const bool initialized = (InitializeUpdateFunctions(), true);
    (void)initialized;
}

// Linux XP2 RVA 0x26b4600
void BehaviorTree::InitializeUpdateFunctions() {
    using enum NODE_TYPE;
    functions.fill({});
    for (auto& entry : functions) entry.next = DefaultNextIndexFunction;
    const auto slot = [](NODE_TYPE type) -> Functions& { return functions[static_cast<unsigned>(type)]; };
    slot(NT_CONCURRENT).selector = ConcurrentNode::Update;
    slot(NT_PRIORITY).selector = PriorityNode::Update;
    slot(NT_SEQUENCE).selector = SequenceNode::Update;
    slot(NT_DIFFICULTY_DECORATOR).decorator = DifficultyDecorator::Update;
    slot(NT_NOT).decorator = NotNode::Update;
    slot(NT_INTERVAL_DECORATOR).decorator = IntervalDecorator::Update;
    slot(NT_TURNLIMIT_DECORATOR).decorator = TurnLimitDecorator::Update;
    slot(NT_CONCURRENT).parent = ConcurrentNode::ParentUpdate;
    slot(NT_PRIORITY).parent = PriorityNode::ParentUpdate;
    slot(NT_SEQUENCE).parent = SequenceNode::ParentUpdate;
    slot(NT_DIFFICULTY_DECORATOR).parent = DifficultyDecorator::ParentUpdate;
    slot(NT_NOT).parent = NotNode::ParentUpdate;
    slot(NT_INTERVAL_DECORATOR).parent = IntervalDecorator::ParentUpdate;
    slot(NT_TURNLIMIT_DECORATOR).parent = TurnLimitDecorator::ParentUpdate;
    slot(NT_NOTIFY_OWNER).leaf = NotifyOwnerNode::Update;
    slot(NT_BARBARIAN_RAID).decision = BarbarianRaidingScoreNode::Update;
    slot(NT_NOTIFY_OWNER).execute = NotifyOwnerNode::Execute;
    slot(NT_DIFFICULTY_DECORATOR).next = DifficultyDecorator::Next;
    slot(NT_INTERVAL_DECORATOR).next = IntervalDecorator::Next;
    slot(NT_SEQUENCE).next = SequenceNode::Next;
}

// XP2 pending 0x26b5c20
void BehaviorTree::SynchronizeDefinitions(::c6::FAutoVariableBase * nodeDefs) {
    /* XP2 assembly
    0x26b5c20: push   rbp
    0x26b5c21: push   rbx
    0x26b5c22: push   rax
    0x26b5c23: mov    rax,QWORD PTR [rdi]
    0x26b5c26: call   QWORD PTR [rax+0x58]
    0x26b5c29: mov    rbx,rsp
    0x26b5c2c: mov    rdi,rbx
    0x26b5c2f: mov    rsi,rax
    0x26b5c32: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x26b5c37: mov    rdi,rbx
    0x26b5c3a: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x26b5c3f: mov    ebp,eax
    0x26b5c41: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x26b5c46: mov    rdi,rax
    0x26b5c49: mov    esi,ebp
    0x26b5c4b: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26b5c50: mov    rdi,rax
    0x26b5c53: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x26b5c58: mov    rbp,rax
    0x26b5c5b: mov    rdi,rbx
    0x26b5c5e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26b5c63: mov    rdi,rbp
    0x26b5c66: mov    esi,eax
    0x26b5c68: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x26b5c6d: test   rax,rax
    0x26b5c70: je     26b5c7a
    0x26b5c72: mov    rdi,rax
    0x26b5c75: call   1e093e0 <GameCore::AI::BehaviorTree::BehaviorTree::SyncDefsToBlackboard()@plt>
    0x26b5c7a: add    rsp,0x8
    0x26b5c7e: pop    rbx
    0x26b5c7f: pop    rbp
    0x26b5c80: ret
    */
    xp2::unimplemented(0x26b5c20);
}

// Linux XP2 RVA 0x26b5c90
BehaviorTree::~BehaviorTree() {
    Uninitialize();
}

// Linux XP2 RVA 0x26b5ea0
void BehaviorTree::Uninitialize() {
    if (m_treeManager && manager().GetOwner()) {
        auto& owner = *manager().GetOwner();
        auto& control = owner.GetAiControlManager();
        if (m_controlId != UINT32_MAX) {
            const auto it = std::ranges::find(control.controllers, m_controlId, &c6::AIController::id);
            if (it != control.controllers.end() && it->callbacks == &m_callbacks)
                control.DestroyController(m_controlId);
        }
        owner.GetSignals().request_units.Unsubscribe(m_onRequestUnitHandle);
    }
    for (auto& def : m_definitions) def.Data.UninitializeData(def.NodeType);
    m_definitions.clear();
    m_decisionStates.clear();
    m_actionStates.clear();
    m_numNodes = 0;
    m_parent = nullptr;
    m_isActive = m_isTemporary = m_markForDestroy = false;
    m_allowRecruiting = true;
    m_actionsTaken = false;
    m_controlId = m_treeId = UINT32_MAX;
    m_requestPriority = m_recruitPriority = Control::ControlPriority{-1};
    m_ownerName.clear();
    m_name.clear();
    m_treeManager = nullptr;
    // EditOperation returns null after the manager pointer is cleared.
}

// Linux XP2 RVA 0x26b61d0
void BehaviorTree::Initialize(unsigned int numNodes, Manager & manager, bool isPrototype) {
    m_numNodes = numNodes;
    m_definitions.assign(numNodes, {});
    m_decisionStates.assign(numNodes, {});
    m_actionStates.resize(numNodes, BT_READY);
    m_treeManager = &manager;
    if (!isPrototype) InitializeSignals();
}

// Linux XP2 RVA 0x26b6300
void BehaviorTree::InitializeSignals() {
    m_onRequestUnitHandle = manager().GetOwner()->GetSignals().request_units.Subscribe(
        std::bind_front(&BehaviorTree::ReleaseUnits, this));
}

// XP2 pending 0x26b63a0
void BehaviorTree::InitializePostLoad() {
    /* XP2 assembly
    0x26b63a0: push   r14
    0x26b63a2: push   rbx
    0x26b63a3: push   rax
    0x26b63a4: add    rdi,0x380
    0x26b63ab: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b63b0: mov    r14,rax
    0x26b63b3: mov    rdi,r14
    0x26b63b6: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b63bb: mov    rbx,rax
    0x26b63be: mov    rdi,r14
    0x26b63c1: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b63c6: mov    r14,rax
    0x26b63c9: cmp    rbx,r14
    0x26b63cc: je     26b63e1
    0x26b63ce: xchg   ax,ax
    0x26b63d0: mov    rdi,rbx
    0x26b63d3: call   1e08150 <GameCore::AI::Control::Handle::InitializePostLoad()@plt>
    0x26b63d8: add    rbx,0x10
    0x26b63dc: cmp    r14,rbx
    0x26b63df: jne    26b63d0
    0x26b63e1: add    rsp,0x8
    0x26b63e5: pop    rbx
    0x26b63e6: pop    r14
    0x26b63e8: ret
    */
    xp2::unimplemented(0x26b63a0);
}

// Linux XP2 RVA 0x26b63f0
void BehaviorTree::InitializeTreeId(unsigned index) {
    m_treeId = index;
    const Player::ComponentID id{static_cast<std::int16_t>(manager().GetOwner()->id), 0x3f, index};
    m_syncArchive.SetID(id.GetBits());
    m_syncArchive.getHeader().SetPriority(5);
    m_syncArchive.debug_full_payload_delta_union = true;
}

// XP2 pending 0x26b6480
GameCore::AI::Operation::Operation * BehaviorTree::EditOperation() {
    /* XP2 assembly
    0x26b6480: push   rbx
    0x26b6481: mov    rbx,rdi
    0x26b6484: mov    rdi,QWORD PTR [rbx+0x230]
    0x26b648b: test   rdi,rdi
    0x26b648e: je     26b64ac
    0x26b6490: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b6495: mov    rdi,rax
    0x26b6498: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x26b649d: mov    esi,DWORD PTR [rbx+0x378]
    0x26b64a3: mov    rdi,rax
    0x26b64a6: pop    rbx
    0x26b64a7: jmp    1e404a0 <GameCore::AI::Military::EditOperation(unsigned int)@plt>
    0x26b64ac: xor    eax,eax
    0x26b64ae: pop    rbx
    0x26b64af: ret
    */
    xp2::unimplemented(0x26b6480);
}

// Linux XP2 RVA 0x26b64b0
void BehaviorTree::AddToAiControl(GameCore::Player::Instance & player, Control::ControlPriority priority) {
    if (auto* controller = player.GetAiControlManager().CreateController(&m_callbacks)) {
        controller->SetRunPriority(priority);
        m_controlId = controller->GetID();
    }
    m_requestPriority = priority;
}

// Linux XP2 RVA 0x26b6520
void BehaviorTree::Reset(Control::ControlPriority priority, bool firstActivation) {
    if (m_requestPriority != priority) return;
    std::fill(m_actionStates.begin(), m_actionStates.end(), BT_READY);
    m_isActive = false;
    if (m_treeManager) EditBlackboard().CleanJobs(manager().currentTurn());
    m_actionsTaken = false;
}

// Linux XP2 RVA 0x26b66b0
bool BehaviorTree::Update(Control::ControlPriority priority) {
    if (!m_numNodes || !m_treeManager || m_requestPriority != priority || m_markForDestroy) return true;
    const auto& owner = *manager().GetOwner();
    if (m_actionStates[0] != BT_READY && m_actionStates[0] != BT_DEFERRED) return true;
    for (unsigned i = 0; i < m_numNodes; i = Next(i)) {
        m_actionStates[i] = UpdateNode(i, owner, m_definitions[i], m_decisionStates[i]);
        if (m_actionStates[i] == BT_ERROR) m_actionStates[0] = BT_ERROR;
    }
    const auto result = m_actionStates[0];
    if (result != BT_READY && result != BT_ERROR && result != BT_DEFERRED) {
        DoGameCoreActions(priority);
        m_actionsTaken = true;
    }
    return result != BT_DEFERRED;
}

// Linux XP2 RVA 0x26b6890
ACTION_STATE BehaviorTree::UpdateNode(unsigned int index, const GameCore::Player::Instance & owner, NodeDefinition & definition, DecisionState & decision) {
    using enum NODE_SHAPE;
    const auto parent = m_decisionStates[index].Parent;
    const bool deferred = parent != index && m_actionStates.at(parent) == BT_DEFERRED;
    const auto& f = lookup(definition.NodeType);
    ACTION_STATE result;
    switch (definition.NodeShape) {
    case NS_PARENT:
        if (!f.selector) return BT_ERROR;
        result = f.selector(decision, definition.Data);
        break;
    case NS_LEAF:
        if (!f.leaf) return BT_ERROR;
        result = f.leaf(definition.Data, owner, *this);
        break;
    case NS_DECISION:
    case NS_SUBTREE:
        if (!f.decision) return BT_ERROR;
        result = f.decision(definition.Data, m_actionStates[index], deferred, owner, *this);
        break;
    case NS_DECORATOR:
        if (!f.decorator) return BT_ERROR;
        result = f.decorator(decision, definition.Data, owner, *this);
        break;
    default: return BT_ERROR;
    }
    return deferred ? BT_DEFERRED : result;
}

// Linux XP2 RVA 0x26b6a20
unsigned int BehaviorTree::Next(unsigned int index) {
    const auto next = lookup(m_definitions[index].NodeType).next(index, m_decisionStates[index]);
    return std::max(next, ParentUpdate(index));
}

// Linux XP2 RVA 0x26b6a90
void BehaviorTree::DoGameCoreActions(Control::ControlPriority priority) {
    if (m_requestPriority != priority || m_actionsTaken) return;
    for (unsigned i = 0; i < m_numNodes; ++i) {
        auto& def = m_definitions[i];
        const auto execute = lookup(def.NodeType).execute;
        if (execute && (m_actionStates[i] == BT_SUCCESS || m_actionStates[i] == BT_RUNNING))
            execute(def.Data, *this, manager(), *manager().GetOwner());
    }
    if (!m_markForDestroy && (!m_isTemporary || GetActionState() == BT_RUNNING || GetActionState() == BT_READY))
        ReleaseUnusedUnits();
    m_actionsTaken = true;
}

static c6::NpcUnit* controlledUnit(c6::AIControl& control, unsigned id) {
    for (auto* unit : control.units)
        if (unit->record && unit->record->GetID() == id) return unit;
    return nullptr;
}

// Linux XP2 RVA 0x26b6c40
void BehaviorTree::ReleaseUnusedUnits() {
    auto& control = manager().GetOwner()->GetAiControlManager();
    if (control.human) return;
    std::vector<unsigned> units;
    control.GetMyUnits(m_controlId, units);
    for (auto id : units) {
        auto* unit = controlledUnit(control, id);
        if (!unit || unit->record->HasProcessedTurn()) continue;
        if (m_allowRecruiting && m_operationId != UINT32_MAX)
            unit->record->controller = unit->controller = UINT32_MAX;
        else
            unit->record->processed_turn = true;
    }
}

// Linux XP2 RVA 0x26b6d70
std::vector<unsigned> BehaviorTree::ReleaseUnits(Control::ControlPriority priority, int value, bool steal, unsigned requestor) {
    if (!m_treeManager || !manager().GetOwner() || requestor == m_controlId || (!CanRecruit() && !steal))
        return {};
    if (m_requestPriority >= priority &&
        (!CanRecruit() || m_requestPriority != priority || m_presentValue.AsInt() >= value)) return {};
    auto& control = manager().GetOwner()->GetAiControlManager();
    std::vector<unsigned> units, available;
    control.GetMyUnits(m_controlId, units);
    for (auto id : units) {
        auto* unit = controlledUnit(control, id);
        if (!unit || unit->record->operations.IsDelayedDeath()) continue;
        const auto* formation = unit->record->EditFormation(*manager().grants);
        if (formation && formation->members.size() == 1) available.push_back(id);
    }
    return available;
}

// Linux XP2 RVA 0x26b6f50
bool BehaviorTree::CheckForDestroy(Control::ControlPriority priority) {
    if (priority != m_requestPriority) return false;
    if (!m_markForDestroy && (!m_isTemporary || GetActionState() == BT_RUNNING || GetActionState() == BT_READY))
        return false;
    manager().DestroyTree(m_treeId, m_operationId);
    return true;
}

// XP2 pending 0x26b6fb0
int BehaviorTree::CreateChildTree(const String::Basic & treeName, const char * tags) {
    /* XP2 assembly
    0x26b6fb0: mov    eax,0xffffffff
    0x26b6fb5: ret
    */
    xp2::unimplemented(0x26b6fb0);
}

// XP2 pending 0x26b6fc0
GameCore::AI::BehaviorTree::BehaviorTree * BehaviorTree::GetChildTree(int i) {
    /* XP2 assembly
    0x26b6fc0: xor    eax,eax
    0x26b6fc2: ret
    */
    xp2::unimplemented(0x26b6fc0);
}

// XP2 pending 0x26b6fd0
GameCore::AI::BehaviorTree::BehaviorTree & BehaviorTree::GetNextChild() {
    /* XP2 assembly
    0x26b6fd0: mov    rax,rdi
    0x26b6fd3: ret
    */
    xp2::unimplemented(0x26b6fd0);
}

// Linux XP2 RVA 0x26b6fe0
const Blackboard & BehaviorTree::GetBlackboard() const {
    return manager().GetBlackboard();
}

// Linux XP2 RVA 0x26b6ff0
Blackboard & BehaviorTree::EditBlackboard() {
    return manager().EditBlackboard();
}

// XP2 pending 0x26b7000
void BehaviorTree::AssignOperation(GameCore::AI::Operation::Operation * operation) {
    /* XP2 assembly
    0x26b7000: push   rbx
    0x26b7001: sub    rsp,0x10
    0x26b7005: mov    rbx,rdi
    0x26b7008: mov    rdi,rsi
    0x26b700b: call   1e0b8c0 <GameCore::AI::Operation::Operation::GetControlId() const@plt>
    0x26b7010: mov    DWORD PTR [rsp+0xc],eax
    0x26b7014: add    rbx,0x368
    0x26b701b: lea    rsi,[rsp+0xc]
    0x26b7020: mov    rdi,rbx
    0x26b7023: call   1f3a110 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(unsigned int&&)@plt>
    0x26b7028: add    rsp,0x10
    0x26b702c: pop    rbx
    0x26b702d: ret
    */
    xp2::unimplemented(0x26b7000);
}

// XP2 pending 0x26b7030
const GameCore::AI::Operation::Operation * BehaviorTree::GetOperation() const {
    /* XP2 assembly
    0x26b7030: push   rbx
    0x26b7031: mov    rbx,rdi
    0x26b7034: mov    rdi,QWORD PTR [rbx+0x230]
    0x26b703b: test   rdi,rdi
    0x26b703e: je     26b705c
    0x26b7040: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b7045: mov    rdi,rax
    0x26b7048: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x26b704d: mov    esi,DWORD PTR [rbx+0x378]
    0x26b7053: mov    rdi,rax
    0x26b7056: pop    rbx
    0x26b7057: jmp    1e77280 <GameCore::AI::Military::GetOperation(unsigned int) const@plt>
    0x26b705c: xor    eax,eax
    0x26b705e: pop    rbx
    0x26b705f: ret
    */
    xp2::unimplemented(0x26b7030);
}

// XP2 pending 0x26b7060
void BehaviorTree::ManageContract(GameCore::AI::Control::Handle & contract) {
    /* XP2 assembly
    0x26b7060: push   rbx
    0x26b7061: mov    rbx,rsi
    0x26b7064: add    rdi,0x380
    0x26b706b: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b7070: mov    rdi,rax
    0x26b7073: mov    rsi,rbx
    0x26b7076: pop    rbx
    0x26b7077: jmp    1e06740 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Control::Handle const&)@plt>
    */
    xp2::unimplemented(0x26b7060);
}

// XP2 pending 0x26b7080
GameCore::AI::Control::Handle BehaviorTree::GetContract(GameCore::IDType id) {
    /* XP2 assembly
    0x26b7080: push   rbp
    0x26b7081: push   r15
    0x26b7083: push   r14
    0x26b7085: push   rbx
    0x26b7086: push   rax
    0x26b7087: mov    r15d,edx
    0x26b708a: mov    rbp,rsi
    0x26b708d: mov    r14,rdi
    0x26b7090: add    rbp,0x390
    0x26b7097: mov    rdi,rbp
    0x26b709a: call   1e9d170 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26b709f: mov    rbx,rax
    0x26b70a2: mov    rdi,rbp
    0x26b70a5: call   1e36600 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26b70aa: mov    rbp,rax
    0x26b70ad: cmp    rbx,rbp
    0x26b70b0: je     26b70de
    0x26b70b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b70c0: mov    rdi,rbx
    0x26b70c3: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x26b70c8: mov    rdi,rax
    0x26b70cb: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26b70d0: cmp    eax,r15d
    0x26b70d3: je     26b70e8
    0x26b70d5: add    rbx,0x10
    0x26b70d9: cmp    rbp,rbx
    0x26b70dc: jne    26b70c0
    0x26b70de: mov    rdi,r14
    0x26b70e1: call   1ed8370 <GameCore::AI::Control::Handle::Handle()@plt>
    0x26b70e6: jmp    26b70f3
    0x26b70e8: mov    rdi,r14
    0x26b70eb: mov    rsi,rbx
    0x26b70ee: call   1f25230 <GameCore::AI::Control::Handle::Handle(GameCore::AI::Control::Handle const&)@plt>
    0x26b70f3: mov    rax,r14
    0x26b70f6: add    rsp,0x8
    0x26b70fa: pop    rbx
    0x26b70fb: pop    r14
    0x26b70fd: pop    r15
    0x26b70ff: pop    rbp
    0x26b7100: ret
    */
    xp2::unimplemented(0x26b7080);
}

// XP2 pending 0x26b7110
const GameCore::AI::Control::Handle BehaviorTree::GetContract(GameCore::IDType id) const {
    /* XP2 assembly
    0x26b7110: push   rbp
    0x26b7111: push   r15
    0x26b7113: push   r14
    0x26b7115: push   rbx
    0x26b7116: push   rax
    0x26b7117: mov    r15d,edx
    0x26b711a: mov    rbp,rsi
    0x26b711d: mov    r14,rdi
    0x26b7120: add    rbp,0x390
    0x26b7127: mov    rdi,rbp
    0x26b712a: call   1e9d170 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26b712f: mov    rbx,rax
    0x26b7132: mov    rdi,rbp
    0x26b7135: call   1e36600 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26b713a: mov    rbp,rax
    0x26b713d: cmp    rbx,rbp
    0x26b7140: je     26b716e
    0x26b7142: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b7150: mov    rdi,rbx
    0x26b7153: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x26b7158: mov    rdi,rax
    0x26b715b: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26b7160: cmp    eax,r15d
    0x26b7163: je     26b7178
    0x26b7165: add    rbx,0x10
    0x26b7169: cmp    rbp,rbx
    0x26b716c: jne    26b7150
    0x26b716e: mov    rdi,r14
    0x26b7171: call   1ed8370 <GameCore::AI::Control::Handle::Handle()@plt>
    0x26b7176: jmp    26b7183
    0x26b7178: mov    rdi,r14
    0x26b717b: mov    rsi,rbx
    0x26b717e: call   1f25230 <GameCore::AI::Control::Handle::Handle(GameCore::AI::Control::Handle const&)@plt>
    0x26b7183: mov    rax,r14
    0x26b7186: add    rsp,0x8
    0x26b718a: pop    rbx
    0x26b718b: pop    r14
    0x26b718d: pop    r15
    0x26b718f: pop    rbp
    0x26b7190: ret
    */
    xp2::unimplemented(0x26b7110);
}

// XP2 pending 0x26b71a0
void BehaviorTree::RemoveContract(GameCore::IDType id) {
    /* XP2 assembly
    0x26b71a0: push   r15
    0x26b71a2: push   r14
    0x26b71a4: push   rbx
    0x26b71a5: sub    rsp,0x10
    0x26b71a9: mov    rbx,rdi
    0x26b71ac: mov    DWORD PTR [rsp+0xc],esi
    0x26b71b0: add    rbx,0x380
    0x26b71b7: mov    rdi,rbx
    0x26b71ba: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b71bf: mov    r14,rax
    0x26b71c2: mov    rdi,rbx
    0x26b71c5: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b71ca: mov    rdi,rax
    0x26b71cd: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b71d2: mov    r15,rax
    0x26b71d5: mov    rdi,rbx
    0x26b71d8: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b71dd: mov    rdi,rax
    0x26b71e0: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b71e5: lea    rdx,[rsp+0xc]
    0x26b71ea: mov    rdi,r15
    0x26b71ed: mov    rsi,rax
    0x26b71f0: call   26b7220 <GameCore::AI::Control::Handle* std::__1::remove_if<GameCore::AI::Control::Handle*, GameCore::AI::BehaviorTree::BehaviorTree::RemoveContract(unsigned int)::$_0>(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*, GameCore::AI::BehaviorTree::BehaviorTree::RemoveContract(unsigned int)::$_0)>
    0x26b71f5: mov    r15,rax
    0x26b71f8: mov    rdi,rbx
    0x26b71fb: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b7200: mov    rdi,rax
    0x26b7203: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b7208: mov    rdi,r14
    0x26b720b: mov    rsi,r15
    0x26b720e: mov    rdx,rax
    0x26b7211: call   1f02870 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*)@plt>
    0x26b7216: add    rsp,0x10
    0x26b721a: pop    rbx
    0x26b721b: pop    r14
    0x26b721d: pop    r15
    0x26b721f: ret
    */
    xp2::unimplemented(0x26b71a0);
}

// Linux XP2 RVA 0x26b72b0
unsigned int BehaviorTree::ParentUpdate(unsigned int index) {
    while (m_decisionStates[index].Parent < index) {
        const auto parent = m_decisionStates[index].Parent;
        auto& def = m_definitions[parent];
        if (def.NodeShape != NODE_SHAPE::NS_PARENT && def.NodeShape != NODE_SHAPE::NS_DECORATOR) break;
        const auto update = lookup(def.NodeType).parent;
        if (!update) break;
        const auto jump = update(m_actionStates[parent], m_actionStates[index], index, def.Data,
                                 m_decisionStates[parent], manager());
        if (!jump) break;
        // The comparison recurses, then the tail path visits the parent again on a tie.
        if (jump > ParentUpdate(parent)) return jump;
        index = parent;
    }
    return 0;
}

// XP2 pending 0x26b7460
void BehaviorTree::SyncDefsToBlackboard() {
    /* XP2 assembly
    0x26b7460: push   rbp
    0x26b7461: push   r15
    0x26b7463: push   r14
    0x26b7465: push   rbx
    0x26b7466: push   rax
    0x26b7467: mov    r14,rdi
    0x26b746a: cmp    QWORD PTR [r14+0x230],0x0
    0x26b7472: je     26b74dc
    0x26b7474: lea    rdi,[r14+0xb0]
    0x26b747b: call   1f69a70 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b7480: mov    r15,rax
    0x26b7483: mov    rdi,r15
    0x26b7486: call   1f2df50 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b748b: mov    rbx,rax
    0x26b748e: mov    rdi,r15
    0x26b7491: call   1e210d0 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b7496: mov    r15,rax
    0x26b7499: cmp    rbx,r15
    0x26b749c: je     26b74dc
    0x26b749e: sub    r15,rbx
    0x26b74a1: add    rbx,0x8
    0x26b74a5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b74b0: mov    ebp,DWORD PTR [rbx-0x4]
    0x26b74b3: mov    rdi,QWORD PTR [r14+0x230]
    0x26b74ba: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26b74bf: mov    rdi,rbx
    0x26b74c2: mov    esi,ebp
    0x26b74c4: mov    rdx,rax
    0x26b74c7: call   1f88460 <GameCore::AI::BehaviorTree::NodeData::SyncNodeData(GameCore::AI::BehaviorTree::NODE_TYPE, GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26b74cc: add    rbx,0xb8
    0x26b74d3: add    r15,0xffffffffffffff48
    0x26b74da: jne    26b74b0
    0x26b74dc: add    rsp,0x8
    0x26b74e0: pop    rbx
    0x26b74e1: pop    r14
    0x26b74e3: pop    r15
    0x26b74e5: pop    rbp
    0x26b74e6: ret
    */
    xp2::unimplemented(0x26b7460);
}

// XP2 pending 0x26b74f0
void BehaviorTree::LogNode(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::BehaviorTree::NodeDefinition & def, const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result) {
    /* XP2 assembly
    0x26b74f0: push   rbp
    0x26b74f1: push   r15
    0x26b74f3: push   r14
    0x26b74f5: push   r13
    0x26b74f7: push   r12
    0x26b74f9: push   rbx
    0x26b74fa: sub    rsp,0x28
    0x26b74fe: mov    r15d,r8d
    0x26b7501: mov    r14,rcx
    0x26b7504: mov    rbx,rdx
    0x26b7507: mov    r12,rsi
    0x26b750a: mov    rbp,rdi
    0x26b750d: test   r12,r12
    0x26b7510: je     26b7618
    0x26b7516: mov    rdi,rsp
    0x26b7519: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26b751e: call   1f85070 <GameCore::Definitions::GetNodeDefinitionDefinitions()@plt>
    0x26b7523: mov    esi,DWORD PTR [rbx+0x4]
    0x26b7526: mov    rdi,rax
    0x26b7529: call   1f66960 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::At(unsigned int) const@plt>
    0x26b752e: mov    rdi,rax
    0x26b7531: call   1e6f230 <GameCore::Definition::NodeDefinition::GetNodeType() const@plt>
    0x26b7536: test   rax,rax
    0x26b7539: je     26b7610
    0x26b753f: mov    rax,QWORD PTR [r12]
    0x26b7543: mov    rax,QWORD PTR [rax+0x10]
    0x26b7547: mov    QWORD PTR [rsp+0x20],rax
    0x26b754c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26b7551: mov    rdi,rax
    0x26b7554: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26b7559: mov    DWORD PTR [rsp+0xc],eax
    0x26b755d: mov    rdi,QWORD PTR [rbp+0x230]
    0x26b7564: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b7569: mov    rdi,rax
    0x26b756c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26b7571: mov    DWORD PTR [rsp+0x8],eax
    0x26b7575: lea    rdi,[rbp+0x258]
    0x26b757c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26b7581: mov    QWORD PTR [rsp+0x18],rax
    0x26b7586: lea    rdi,[rbp+0x270]
    0x26b758d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26b7592: mov    QWORD PTR [rsp+0x10],rax
    0x26b7597: call   1f85070 <GameCore::Definitions::GetNodeDefinitionDefinitions()@plt>
    0x26b759c: mov    esi,DWORD PTR [rbx+0x4]
    0x26b759f: mov    rdi,rax
    0x26b75a2: call   1f66960 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::At(unsigned int) const@plt>
    0x26b75a7: mov    rdi,rax
    0x26b75aa: call   1e6f230 <GameCore::Definition::NodeDefinition::GetNodeType() const@plt>
    0x26b75af: mov    r13,rax
    0x26b75b2: mov    esi,DWORD PTR [rbx+0x4]
    0x26b75b5: mov    rdi,QWORD PTR [rip+0x1468c5c]        # 3b20218 <GameCore::AI::BehaviorTree::BehaviorTree::s_LogFunctions-0xe15d0>
    0x26b75bc: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b75c1: mov    rcx,rsp
    0x26b75c4: mov    rdi,r14
    0x26b75c7: mov    esi,r15d
    0x26b75ca: mov    rdx,rbp
    0x26b75cd: call   QWORD PTR [rax]
    0x26b75cf: mov    rbp,rax
    0x26b75d2: movsxd rbx,r15d
    0x26b75d5: lea    r10,[rip+0x13fbdf4]        # 3ab33d0 <GameCore::AI::BehaviorTree::ACTION_STATE_NAMES>
    0x26b75dc: sub    rsp,0x8
    0x26b75e0: lea    rsi,[rip+0x84c89c]        # 2f03e83 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x133>
    0x26b75e7: mov    eax,0x0
    0x26b75ec: mov    rdi,r12
    0x26b75ef: mov    edx,DWORD PTR [rsp+0x14]
    0x26b75f3: mov    ecx,DWORD PTR [rsp+0x10]
    0x26b75f7: mov    r8,QWORD PTR [rsp+0x20]
    0x26b75fc: mov    r9,QWORD PTR [rsp+0x18]
    0x26b7601: push   rbp
    0x26b7602: push   r13
    0x26b7604: push   QWORD PTR [r10+rbx*8]
    0x26b7608: call   QWORD PTR [rsp+0x40]
    0x26b760c: add    rsp,0x20
    0x26b7610: mov    rdi,rsp
    0x26b7613: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b7618: add    rsp,0x28
    0x26b761c: pop    rbx
    0x26b761d: pop    r12
    0x26b761f: pop    r13
    0x26b7621: pop    r14
    0x26b7623: pop    r15
    0x26b7625: pop    rbp
    0x26b7626: ret
    0x26b7627: mov    rbx,rax
    0x26b762a: mov    rdi,rsp
    0x26b762d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b7632: mov    rdi,rbx
    0x26b7635: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26b74f0);
}

// Linux XP2 RVA 0x26b7760
const std::string& BehaviorTree::GetTreeName() const {
    return m_name;
}

// Linux XP2 RVA 0x26b8400
ACTION_STATE BehaviorTree::GetActionState() const {
    return m_numNodes ? m_actionStates[0] : BT_ERROR;
}

// Linux XP2 RVA 0x26b8ba0
unsigned int BehaviorTree::DefaultNextIndexFunction(unsigned int index, const DecisionState & decision) {
    return index + 1;
}

// XP2 pending 0x26b8bb0
const char * BehaviorTree::DefaultLogFunction(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE state, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b8bb0: lea    rax,[rip+0x74419b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26b8bb7: ret
    */
    xp2::unimplemented(0x26b8bb0);
}

// Linux XP2 RVA 0x26d72c0
c6::FixedPointT<8> BehaviorTree::GetPresentValue() const {
    return m_presentValue;
}

// Linux XP2 RVA 0x26dc9a0
void BehaviorTree::Activate() {
    m_isActive = true;
}

// Linux XP2 RVA 0x26ddac0
void BehaviorTree::SetAllowRecruiting(bool allow) {
    m_allowRecruiting = allow;
}

// Linux XP2 RVA 0x26e5860
bool BehaviorTree::IsInitialized() const {
    return m_numNodes != 0;
}

// Linux XP2 RVA 0x26e5970
void BehaviorTree::MakeTemporary() {
    m_isTemporary = true;
}

// Linux XP2 RVA 0x26e5c20
::c6::FAutoArchive & BehaviorTree::GetAutoArchive() {
    return m_syncArchive;
}

} // namespace GameCore::AI::BehaviorTree
