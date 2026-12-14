#include "xp2/GameCore/AI/BehaviorTree/ContractManagerDecorator.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26da980
unsigned int ContractManagerDecorator::Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26da980: mov    eax,DWORD PTR [rsi+0x10]
    0x26da983: ret
    */
    xp2::unimplemented(0x26da980);
}

// XP2 pending 0x26da990
bool ContractManagerDecorator::UpdateContract(GameCore::AI::Control::Handle & contract, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, bool pastLimit, bool blockChild, bool isCountdown, GameCore::AI::BehaviorTree::ACTION_STATE & currentState) {
    /* XP2 assembly
    0x26da990: push   rbp
    0x26da991: push   r15
    0x26da993: push   r14
    0x26da995: push   r13
    0x26da997: push   r12
    0x26da999: push   rbx
    0x26da99a: push   rax
    0x26da99b: mov    r12,r9
    0x26da99e: mov    r13d,r8d
    0x26da9a1: mov    r15d,ecx
    0x26da9a4: mov    r14d,edx
    0x26da9a7: mov    QWORD PTR [rsp],rsi
    0x26da9ab: mov    rbx,rdi
    0x26da9ae: xor    esi,esi
    0x26da9b0: call   1fa5550 <GameCore::AI::Control::Handle::operator==(GameCore::AI::Control::Contract const*) const@plt>
    0x26da9b5: mov    bpl,0x1
    0x26da9b8: test   al,al
    0x26da9ba: jne    26daac5
    0x26da9c0: mov    rdi,rbx
    0x26da9c3: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26da9c8: mov    rdi,rax
    0x26da9cb: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26da9d0: cmp    eax,0x5
    0x26da9d3: jne    26da9fc
    0x26da9d5: test   r15b,r15b
    0x26da9d8: je     26daac5
    0x26da9de: mov    eax,DWORD PTR [r12]
    0x26da9e2: cmp    eax,0x3
    0x26da9e5: ja     26da9f5
    0x26da9e7: mov    ecx,0x2
    0x26da9ec: cmp    eax,0x2
    0x26da9ef: jne    26daac1
    0x26da9f5: mov    ecx,eax
    0x26da9f7: jmp    26daac1
    0x26da9fc: mov    ecx,eax
    0x26da9fe: or     ecx,0x2
    0x26daa01: cmp    ecx,0x3
    0x26daa04: jne    26daa6f
    0x26daa06: test   r14b,r14b
    0x26daa09: je     26daa53
    0x26daa0b: mov    rdi,rbx
    0x26daa0e: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26daa13: mov    rdi,rax
    0x26daa16: call   1e22d20 <GameCore::AI::Control::Contract::FailContract()@plt>
    0x26daa1b: mov    rdi,rbx
    0x26daa1e: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26daa23: mov    rdi,rax
    0x26daa26: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26daa2b: mov    rdi,QWORD PTR [rsp]
    0x26daa2f: mov    esi,eax
    0x26daa31: call   1ee1390 <GameCore::AI::BehaviorTree::BehaviorTree::RemoveContract(unsigned int)@plt>
    0x26daa36: mov    rdi,rbx
    0x26daa39: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x26daa3e: xor    eax,eax
    0x26daa40: cmp    DWORD PTR [r12],0x2
    0x26daa45: sete   al
    0x26daa48: mov    ecx,0x3
    0x26daa4d: sub    ecx,eax
    0x26daa4f: mov    DWORD PTR [r12],ecx
    0x26daa53: test   r15b,r15b
    0x26daa56: je     26daa8b
    0x26daa58: mov    eax,DWORD PTR [r12]
    0x26daa5c: cmp    eax,0x1
    0x26daa5f: mov    ecx,0x2
    0x26daa64: cmovne ecx,eax
    0x26daa67: mov    DWORD PTR [r12],ecx
    0x26daa6b: xor    ebp,ebp
    0x26daa6d: jmp    26daac5
    0x26daa6f: cmp    eax,0x7
    0x26daa72: jne    26daa8f
    0x26daa74: test   r15b,r15b
    0x26daa77: jne    26daa7e
    0x26daa79: test   r13b,r13b
    0x26daa7c: je     26daac5
    0x26daa7e: mov    eax,DWORD PTR [r12]
    0x26daa82: test   eax,eax
    0x26daa84: mov    ecx,0x1
    0x26daa89: jmp    26daabe
    0x26daa8b: xor    ebp,ebp
    0x26daa8d: jmp    26daac5
    0x26daa8f: mov    rdi,rbx
    0x26daa92: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26daa97: mov    rdi,rax
    0x26daa9a: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26daa9f: mov    rdi,QWORD PTR [rsp]
    0x26daaa3: mov    esi,eax
    0x26daaa5: call   1ee1390 <GameCore::AI::BehaviorTree::BehaviorTree::RemoveContract(unsigned int)@plt>
    0x26daaaa: mov    rdi,rbx
    0x26daaad: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x26daab2: mov    eax,DWORD PTR [r12]
    0x26daab6: cmp    eax,0x2
    0x26daab9: mov    ecx,0x3
    0x26daabe: cmovg  ecx,eax
    0x26daac1: mov    DWORD PTR [r12],ecx
    0x26daac5: mov    eax,ebp
    0x26daac7: add    rsp,0x8
    0x26daacb: pop    rbx
    0x26daacc: pop    r12
    0x26daace: pop    r13
    0x26daad0: pop    r14
    0x26daad2: pop    r15
    0x26daad4: pop    rbp
    0x26daad5: ret
    */
    xp2::unimplemented(0x26da990);
}

// XP2 pending 0x26daae0
GameCore::AI::BehaviorTree::ACTION_STATE ContractManagerDecorator::Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26daae0: push   rbp
    0x26daae1: push   r15
    0x26daae3: push   r14
    0x26daae5: push   r13
    0x26daae7: push   r12
    0x26daae9: push   rbx
    0x26daaea: sub    rsp,0x68
    0x26daaee: mov    QWORD PTR [rsp+0x30],rcx
    0x26daaf3: mov    r13,rsi
    0x26daaf6: mov    r15,rdi
    0x26daaf9: mov    rdi,r13
    0x26daafc: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dab01: test   rax,rax
    0x26dab04: jne    26dab18
    0x26dab06: lea    rdi,[r13+0x10]
    0x26dab0a: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26dab0f: test   rax,rax
    0x26dab12: je     26dac72
    0x26dab18: lea    rbp,[r13+0x20]
    0x26dab1c: mov    rdi,rbp
    0x26dab1f: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dab24: mov    ebx,0x4
    0x26dab29: test   rax,rax
    0x26dab2c: je     26daf57
    0x26dab32: mov    rdi,rbp
    0x26dab35: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dab3a: mov    r14d,DWORD PTR [rax]
    0x26dab3d: lea    rbp,[r13+0x40]
    0x26dab41: mov    rdi,rbp
    0x26dab44: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dab49: test   rax,rax
    0x26dab4c: je     26dab62
    0x26dab4e: mov    rdi,rbp
    0x26dab51: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dab56: mov    eax,DWORD PTR [rax]
    0x26dab58: test   eax,r14d
    0x26dab5b: jns    26dab70
    0x26dab5d: jmp    26daf57
    0x26dab62: mov    eax,0xffffffff
    0x26dab67: test   eax,r14d
    0x26dab6a: js     26daf57
    0x26dab70: mov    DWORD PTR [rsp+0x14],eax
    0x26dab74: lea    rbp,[r13+0x30]
    0x26dab78: mov    rdi,rbp
    0x26dab7b: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26dab80: mov    r12b,0x1
    0x26dab83: mov    BYTE PTR [rsp+0xf],0x1
    0x26dab88: test   rax,rax
    0x26dab8b: je     26dab9d
    0x26dab8d: mov    rdi,rbp
    0x26dab90: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26dab95: cmp    BYTE PTR [rax],0x0
    0x26dab98: setne  BYTE PTR [rsp+0xf]
    0x26dab9d: mov    eax,DWORD PTR [r15+0x8]
    0x26daba1: mov    QWORD PTR [rsp+0x38],r15
    0x26daba6: mov    DWORD PTR [r15+0x10],eax
    0x26dabaa: mov    DWORD PTR [rsp+0x10],0x0
    0x26dabb2: mov    eax,DWORD PTR [r13+0x50]
    0x26dabb6: lea    ecx,[rax+0x1]
    0x26dabb9: mov    DWORD PTR [r13+0x50],ecx
    0x26dabbd: cmp    eax,r14d
    0x26dabc0: setge  al
    0x26dabc3: test   r14d,r14d
    0x26dabc6: setns  r15b
    0x26dabca: and    r15b,al
    0x26dabcd: mov    rdi,r13
    0x26dabd0: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dabd5: test   rax,rax
    0x26dabd8: je     26dac7c
    0x26dabde: mov    rdi,r13
    0x26dabe1: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dabe6: mov    edx,DWORD PTR [rax]
    0x26dabe8: lea    rbx,[rsp+0x18]
    0x26dabed: mov    rdi,rbx
    0x26dabf0: mov    rbp,QWORD PTR [rsp+0x30]
    0x26dabf5: mov    rsi,rbp
    0x26dabf8: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26dabfd: xor    r8d,r8d
    0x26dac00: mov    eax,DWORD PTR [rsp+0x14]
    0x26dac04: test   eax,eax
    0x26dac06: setns  r8b
    0x26dac0a: movzx  edx,r15b
    0x26dac0e: movzx  ecx,BYTE PTR [rsp+0xf]
    0x26dac13: lea    r9,[rsp+0x10]
    0x26dac18: mov    rdi,rbx
    0x26dac1b: mov    rsi,rbp
    0x26dac1e: mov    ebp,eax
    0x26dac20: call   1e8f860 <GameCore::AI::BehaviorTree::ContractManagerDecorator::UpdateContract(GameCore::AI::Control::Handle&, GameCore::AI::BehaviorTree::BehaviorTree&, bool, bool, bool, GameCore::AI::BehaviorTree::ACTION_STATE&)@plt>
    0x26dac25: mov    r12d,eax
    0x26dac28: xor    ebx,ebx
    0x26dac2a: lea    rdi,[rsp+0x18]
    0x26dac2f: xor    esi,esi
    0x26dac31: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x26dac36: mov    ecx,0x0
    0x26dac3b: test   al,al
    0x26dac3d: je     26dac8f
    0x26dac3f: test   ebp,ebp
    0x26dac41: js     26dac8b
    0x26dac43: lea    rdi,[rsp+0x18]
    0x26dac48: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26dac4d: mov    rdi,rax
    0x26dac50: call   1eae560 <GameCore::AI::Control::Contract::TimeEstimate() const@plt>
    0x26dac55: test   eax,eax
    0x26dac57: js     26dac8b
    0x26dac59: lea    rdi,[rsp+0x18]
    0x26dac5e: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26dac63: mov    rdi,rax
    0x26dac66: call   1eae560 <GameCore::AI::Control::Contract::TimeEstimate() const@plt>
    0x26dac6b: cmp    eax,ebp
    0x26dac6d: setl   cl
    0x26dac70: jmp    26dac8d
    0x26dac72: mov    ebx,0x4
    0x26dac77: jmp    26daf57
    0x26dac7c: xor    ebx,ebx
    0x26dac7e: xor    eax,eax
    0x26dac80: mov    QWORD PTR [rsp+0x28],rax
    0x26dac85: mov    ebp,DWORD PTR [rsp+0x14]
    0x26dac89: jmp    26dac9e
    0x26dac8b: xor    ecx,ecx
    0x26dac8d: mov    bl,0x1
    0x26dac8f: mov    QWORD PTR [rsp+0x28],rcx
    0x26dac94: lea    rdi,[rsp+0x18]
    0x26dac99: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dac9e: mov    QWORD PTR [rsp+0x48],rbx
    0x26daca3: lea    rbx,[r13+0x10]
    0x26daca7: mov    rdi,rbx
    0x26dacaa: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26dacaf: test   rax,rax
    0x26dacb2: mov    QWORD PTR [rsp+0x58],r13
    0x26dacb7: mov    QWORD PTR [rsp+0x50],rbx
    0x26dacbc: je     26dadd0
    0x26dacc2: mov    rdi,rbx
    0x26dacc5: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26dacca: mov    r14,rax
    0x26daccd: mov    rdi,r14
    0x26dacd0: call   1e18770 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26dacd5: mov    r13,rax
    0x26dacd8: mov    rdi,r14
    0x26dacdb: call   1f070e0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26dace0: mov    QWORD PTR [rsp+0x60],rax
    0x26dace5: cmp    r13,rax
    0x26dace8: je     26dadd0
    0x26dacee: lea    r14,[rsp+0x18]
    0x26dacf3: movzx  eax,r15b
    0x26dacf7: mov    DWORD PTR [rsp+0x44],eax
    0x26dacfb: movzx  eax,BYTE PTR [rsp+0xf]
    0x26dad00: mov    DWORD PTR [rsp+0x40],eax
    0x26dad04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26dad10: xor    ebx,ebx
    0x26dad12: test   ebp,ebp
    0x26dad14: setns  bl
    0x26dad17: mov    edx,DWORD PTR [r13+0x0]
    0x26dad1b: mov    rdi,r14
    0x26dad1e: mov    rbp,QWORD PTR [rsp+0x30]
    0x26dad23: mov    rsi,rbp
    0x26dad26: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26dad2b: mov    rdi,r14
    0x26dad2e: mov    rsi,rbp
    0x26dad31: mov    edx,DWORD PTR [rsp+0x44]
    0x26dad35: mov    ecx,DWORD PTR [rsp+0x40]
    0x26dad39: mov    r8d,ebx
    0x26dad3c: lea    r9,[rsp+0x10]
    0x26dad41: call   1e8f860 <GameCore::AI::BehaviorTree::ContractManagerDecorator::UpdateContract(GameCore::AI::Control::Handle&, GameCore::AI::BehaviorTree::BehaviorTree&, bool, bool, bool, GameCore::AI::BehaviorTree::ACTION_STATE&)@plt>
    0x26dad46: mov    r15d,eax
    0x26dad49: xor    esi,esi
    0x26dad4b: mov    rdi,r14
    0x26dad4e: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x26dad53: test   al,al
    0x26dad55: je     26dad90
    0x26dad57: mov    ebp,DWORD PTR [rsp+0x14]
    0x26dad5b: test   ebp,ebp
    0x26dad5d: js     26dad96
    0x26dad5f: mov    rdi,r14
    0x26dad62: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26dad67: mov    rdi,rax
    0x26dad6a: call   1eae560 <GameCore::AI::Control::Contract::TimeEstimate() const@plt>
    0x26dad6f: test   eax,eax
    0x26dad71: js     26dad9a
    0x26dad73: mov    rdi,r14
    0x26dad76: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26dad7b: mov    rdi,rax
    0x26dad7e: call   1eae560 <GameCore::AI::Control::Contract::TimeEstimate() const@plt>
    0x26dad83: mov    ebp,DWORD PTR [rsp+0x14]
    0x26dad87: cmp    eax,ebp
    0x26dad89: setl   al
    0x26dad8c: jmp    26dada0
    0x26dad8e: xchg   ax,ax
    0x26dad90: mov    ebp,DWORD PTR [rsp+0x14]
    0x26dad94: jmp    26dadb6
    0x26dad96: xor    eax,eax
    0x26dad98: jmp    26dada0
    0x26dad9a: xor    eax,eax
    0x26dad9c: mov    ebp,DWORD PTR [rsp+0x14]
    0x26dada0: mov    rcx,QWORD PTR [rsp+0x28]
    0x26dada5: and    cl,0x1
    0x26dada8: or     cl,al
    0x26dadaa: mov    QWORD PTR [rsp+0x28],rcx
    0x26dadaf: mov    al,0x1
    0x26dadb1: mov    QWORD PTR [rsp+0x48],rax
    0x26dadb6: and    r12b,r15b
    0x26dadb9: mov    rdi,r14
    0x26dadbc: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dadc1: add    r13,0xc
    0x26dadc5: cmp    QWORD PTR [rsp+0x60],r13
    0x26dadca: jne    26dad10
    0x26dadd0: test   r12b,r12b
    0x26dadd3: mov    r12,QWORD PTR [rsp+0x58]
    0x26dadd8: je     26dade3
    0x26dadda: mov    DWORD PTR [r12+0x50],0x0
    0x26dade3: mov    r15d,DWORD PTR [rsp+0x10]
    0x26dade8: cmp    r15d,0x3
    0x26dadec: mov    rbx,QWORD PTR [rsp+0x50]
    0x26dadf1: jne    26daefc
    0x26dadf7: mov    rdi,r12
    0x26dadfa: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dadff: test   rax,rax
    0x26dae02: je     26dae4a
    0x26dae04: mov    rdi,r12
    0x26dae07: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dae0c: mov    edx,DWORD PTR [rax]
    0x26dae0e: lea    r14,[rsp+0x18]
    0x26dae13: mov    rdi,r14
    0x26dae16: mov    rsi,QWORD PTR [rsp+0x30]
    0x26dae1b: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26dae20: xor    esi,esi
    0x26dae22: mov    rdi,r14
    0x26dae25: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x26dae2a: test   al,al
    0x26dae2c: je     26dae40
    0x26dae2e: lea    rdi,[rsp+0x18]
    0x26dae33: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26dae38: mov    rdi,rax
    0x26dae3b: call   1e22d20 <GameCore::AI::Control::Contract::FailContract()@plt>
    0x26dae40: lea    rdi,[rsp+0x18]
    0x26dae45: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dae4a: mov    rdi,rbx
    0x26dae4d: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26dae52: test   rax,rax
    0x26dae55: je     26daefc
    0x26dae5b: mov    rdi,rbx
    0x26dae5e: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26dae63: mov    rbp,rax
    0x26dae66: mov    rdi,rbp
    0x26dae69: call   1e18770 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26dae6e: mov    rbx,rax
    0x26dae71: mov    rdi,rbp
    0x26dae74: mov    ebp,DWORD PTR [rsp+0x14]
    0x26dae78: call   1f070e0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26dae7d: mov    r14,rax
    0x26dae80: cmp    rbx,r14
    0x26dae83: je     26daefc
    0x26dae85: lea    rbp,[rsp+0x18]
    0x26dae8a: nop    WORD PTR [rax+rax*1+0x0]
    0x26dae90: mov    edx,DWORD PTR [rbx]
    0x26dae92: mov    rdi,rbp
    0x26dae95: mov    rsi,QWORD PTR [rsp+0x30]
    0x26dae9a: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26dae9f: xor    esi,esi
    0x26daea1: mov    rdi,rbp
    0x26daea4: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x26daea9: test   al,al
    0x26daeab: je     26daebd
    0x26daead: mov    rdi,rbp
    0x26daeb0: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26daeb5: mov    rdi,rax
    0x26daeb8: call   1e22d20 <GameCore::AI::Control::Contract::FailContract()@plt>
    0x26daebd: mov    rdi,rbp
    0x26daec0: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26daec5: add    rbx,0xc
    0x26daec9: cmp    r14,rbx
    0x26daecc: jne    26dae90
    0x26daece: cmp    r15d,0x3
    0x26daed2: mov    ebp,DWORD PTR [rsp+0x14]
    0x26daed6: je     26daefc
    0x26daed8: mov    al,BYTE PTR [rsp+0xf]
    0x26daedc: xor    al,0x1
    0x26daede: je     26daefc
    0x26daee0: mov    DWORD PTR [rsp+0x10],0x0
    0x26daee8: mov    rcx,QWORD PTR [rsp+0x38]
    0x26daeed: mov    eax,DWORD PTR [rcx+0x8]
    0x26daef0: mov    DWORD PTR [rcx+0x10],eax
    0x26daef3: mov    DWORD PTR [r12+0x50],0x0
    0x26daefc: mov    eax,DWORD PTR [rsp+0x10]
    0x26daf00: mov    ecx,eax
    0x26daf02: or     ecx,0x2
    0x26daf05: cmp    ecx,0x3
    0x26daf08: jne    26daf22
    0x26daf0a: cmp    eax,0x3
    0x26daf0d: sete   al
    0x26daf10: mov    cl,BYTE PTR [rsp+0xf]
    0x26daf14: or     cl,al
    0x26daf16: cmp    cl,0x1
    0x26daf19: mov    rcx,QWORD PTR [rsp+0x38]
    0x26daf1e: je     26daf4d
    0x26daf20: jmp    26daf53
    0x26daf22: cmp    BYTE PTR [rsp+0xf],0x0
    0x26daf27: mov    rcx,QWORD PTR [rsp+0x38]
    0x26daf2c: je     26daf3a
    0x26daf2e: test   BYTE PTR [rsp+0x48],0x1
    0x26daf33: jne    26daf45
    0x26daf35: cmp    eax,0x2
    0x26daf38: je     26daf45
    0x26daf3a: test   ebp,ebp
    0x26daf3c: js     26daf53
    0x26daf3e: test   BYTE PTR [rsp+0x28],0x1
    0x26daf43: jne    26daf68
    0x26daf45: mov    DWORD PTR [rsp+0x10],0x2
    0x26daf4d: mov    eax,DWORD PTR [rcx+0x4]
    0x26daf50: mov    DWORD PTR [rcx+0x10],eax
    0x26daf53: mov    ebx,DWORD PTR [rsp+0x10]
    0x26daf57: mov    eax,ebx
    0x26daf59: add    rsp,0x68
    0x26daf5d: pop    rbx
    0x26daf5e: pop    r12
    0x26daf60: pop    r13
    0x26daf62: pop    r14
    0x26daf64: pop    r15
    0x26daf66: pop    rbp
    0x26daf67: ret
    0x26daf68: mov    DWORD PTR [rsp+0x10],0x0
    0x26daf70: jmp    26daf53
    0x26daf72: jmp    26daf78
    0x26daf74: jmp    26daf78
    0x26daf76: jmp    26daf78
    0x26daf78: mov    rbx,rax
    0x26daf7b: lea    rdi,[rsp+0x18]
    0x26daf80: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26daf85: mov    rdi,rbx
    0x26daf88: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26daae0);
}

// XP2 pending 0x26daf90
unsigned int ContractManagerDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26daf90: push   rbp
    0x26daf91: push   r15
    0x26daf93: push   r14
    0x26daf95: push   rbx
    0x26daf96: push   rax
    0x26daf97: mov    r14,r8
    0x26daf9a: mov    rbp,rcx
    0x26daf9d: mov    r15d,esi
    0x26dafa0: mov    rbx,rdi
    0x26dafa3: cmp    DWORD PTR [rbx],0x0
    0x26dafa6: jne    26dafab
    0x26dafa8: mov    DWORD PTR [rbx],r15d
    0x26dafab: add    rbp,0x30
    0x26dafaf: mov    rdi,rbp
    0x26dafb2: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26dafb7: test   rax,rax
    0x26dafba: je     26dafc4
    0x26dafbc: mov    rdi,rbp
    0x26dafbf: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26dafc4: mov    eax,DWORD PTR [rbx]
    0x26dafc6: cmp    eax,r15d
    0x26dafc9: cmovl  eax,r15d
    0x26dafcd: mov    DWORD PTR [rbx],eax
    0x26dafcf: test   eax,eax
    0x26dafd1: je     26dafd7
    0x26dafd3: mov    eax,DWORD PTR [r14+0x4]
    0x26dafd7: add    rsp,0x8
    0x26dafdb: pop    rbx
    0x26dafdc: pop    r14
    0x26dafde: pop    r15
    0x26dafe0: pop    rbp
    0x26dafe1: ret
    */
    xp2::unimplemented(0x26daf90);
}

// XP2 pending 0x26daff0
const char * ContractManagerDecorator::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26daff0: push   rbp
    0x26daff1: push   r15
    0x26daff3: push   r14
    0x26daff5: push   r13
    0x26daff7: push   r12
    0x26daff9: push   rbx
    0x26daffa: sub    rsp,0x38
    0x26daffe: mov    r12,rcx
    0x26db001: mov    QWORD PTR [rsp+0x28],rdx
    0x26db006: mov    rbp,rdi
    0x26db009: mov    rdi,r12
    0x26db00c: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x26db011: mov    rdi,rbp
    0x26db014: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26db019: test   rax,rax
    0x26db01c: je     26db099
    0x26db01e: mov    rdi,rbp
    0x26db021: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26db026: mov    ebx,DWORD PTR [rax]
    0x26db028: lea    rdi,[rsp+0x10]
    0x26db02d: mov    rsi,QWORD PTR [rsp+0x28]
    0x26db032: mov    edx,ebx
    0x26db034: call   1fb6410 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int) const@plt>
    0x26db039: lea    eax,[rbx+0x1]
    0x26db03c: cmp    eax,0x2
    0x26db03f: jb     26db080
    0x26db041: lea    rdi,[rsp+0x10]
    0x26db046: call   1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    0x26db04b: test   rax,rax
    0x26db04e: je     26db080
    0x26db050: lea    rdi,[rsp+0x10]
    0x26db055: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x26db05a: mov    rdi,rax
    0x26db05d: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26db062: cmp    eax,0x5
    0x26db065: jne    26db1dc
    0x26db06b: lea    rsi,[rip+0x829f17]        # 2f04f89 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0xc9>
    0x26db072: xor    eax,eax
    0x26db074: mov    rdi,r12
    0x26db077: mov    edx,ebx
    0x26db079: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26db07e: jmp    26db08f
    0x26db080: lea    rsi,[rip+0x829ef5]        # 2f04f7c <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0xbc>
    0x26db087: mov    rdi,r12
    0x26db08a: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26db08f: lea    rdi,[rsp+0x10]
    0x26db094: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26db099: lea    rbx,[rbp+0x10]
    0x26db09d: mov    rdi,rbx
    0x26db0a0: call   1fb1740 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26db0a5: test   rax,rax
    0x26db0a8: je     26db1c5
    0x26db0ae: mov    QWORD PTR [rsp+0x20],rbp
    0x26db0b3: lea    rdi,[rsp+0x8]
    0x26db0b8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26db0bd: mov    rdi,rbx
    0x26db0c0: call   1fb1740 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26db0c5: mov    rbp,rax
    0x26db0c8: mov    rdi,rbp
    0x26db0cb: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26db0d0: mov    rbx,rax
    0x26db0d3: mov    rdi,rbp
    0x26db0d6: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26db0db: mov    r13,rax
    0x26db0de: cmp    rbx,r13
    0x26db0e1: je     26db1bb
    0x26db0e7: mov    rax,QWORD PTR [rsp+0x20]
    0x26db0ec: lea    rax,[rax+0x20]
    0x26db0f0: mov    QWORD PTR [rsp+0x30],rax
    0x26db0f5: lea    rbp,[rsp+0x10]
    0x26db0fa: nop    WORD PTR [rax+rax*1+0x0]
    0x26db100: mov    edx,DWORD PTR [rbx]
    0x26db102: mov    rdi,rbp
    0x26db105: mov    rsi,QWORD PTR [rsp+0x28]
    0x26db10a: call   1fb6410 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int) const@plt>
    0x26db10f: mov    rdi,rbp
    0x26db112: call   1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    0x26db117: test   rax,rax
    0x26db11a: je     26db126
    0x26db11c: mov    eax,DWORD PTR [rbx]
    0x26db11e: add    eax,0x1
    0x26db121: cmp    eax,0x1
    0x26db124: ja     26db157
    0x26db126: lea    rdi,[rsp+0x8]
    0x26db12b: lea    rsi,[rip+0x829e4a]        # 2f04f7c <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0xbc>
    0x26db132: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26db137: mov    rdi,r12
    0x26db13a: lea    rsi,[rsp+0x8]
    0x26db13f: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26db144: mov    rdi,rbp
    0x26db147: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26db14c: add    rbx,0xc
    0x26db150: cmp    r13,rbx
    0x26db153: jne    26db100
    0x26db155: jmp    26db1bb
    0x26db157: mov    rdi,rbp
    0x26db15a: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x26db15f: mov    rdi,rax
    0x26db162: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26db167: mov    r14d,DWORD PTR [rbx]
    0x26db16a: cmp    eax,0x5
    0x26db16d: jne    26db187
    0x26db16f: xor    eax,eax
    0x26db171: lea    rdi,[rsp+0x8]
    0x26db176: lea    rsi,[rip+0x829e0c]        # 2f04f89 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0xc9>
    0x26db17d: mov    edx,r14d
    0x26db180: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26db185: jmp    26db137
    0x26db187: mov    rax,QWORD PTR [rsp+0x20]
    0x26db18c: mov    r15d,DWORD PTR [rax+0x50]
    0x26db190: mov    rdi,QWORD PTR [rsp+0x30]
    0x26db195: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26db19a: mov    r8d,DWORD PTR [rax]
    0x26db19d: xor    eax,eax
    0x26db19f: lea    rdi,[rsp+0x8]
    0x26db1a4: lea    rsi,[rip+0x829df4]        # 2f04f9f <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0xdf>
    0x26db1ab: mov    edx,r14d
    0x26db1ae: mov    ecx,r15d
    0x26db1b1: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26db1b6: jmp    26db137
    0x26db1bb: lea    rdi,[rsp+0x8]
    0x26db1c0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26db1c5: mov    rdi,r12
    0x26db1c8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26db1cd: add    rsp,0x38
    0x26db1d1: pop    rbx
    0x26db1d2: pop    r12
    0x26db1d4: pop    r13
    0x26db1d6: pop    r14
    0x26db1d8: pop    r15
    0x26db1da: pop    rbp
    0x26db1db: ret
    0x26db1dc: mov    rdi,rbp
    0x26db1df: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26db1e4: mov    r14d,DWORD PTR [rax]
    0x26db1e7: mov    ebx,DWORD PTR [rbp+0x50]
    0x26db1ea: lea    rdi,[rbp+0x20]
    0x26db1ee: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26db1f3: mov    r8d,DWORD PTR [rax]
    0x26db1f6: lea    rsi,[rip+0x829da2]        # 2f04f9f <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0xdf>
    0x26db1fd: xor    eax,eax
    0x26db1ff: mov    rdi,r12
    0x26db202: mov    edx,r14d
    0x26db205: mov    ecx,ebx
    0x26db207: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26db20c: jmp    26db08f
    0x26db211: jmp    26db228
    0x26db213: mov    rbx,rax
    0x26db216: lea    rdi,[rsp+0x10]
    0x26db21b: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26db220: mov    rdi,rbx
    0x26db223: call   1f76d40 <_Unwind_Resume@plt>
    0x26db228: mov    rbx,rax
    0x26db22b: jmp    26db23a
    0x26db22d: mov    rbx,rax
    0x26db230: lea    rdi,[rsp+0x10]
    0x26db235: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26db23a: lea    rdi,[rsp+0x8]
    0x26db23f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26db244: mov    rdi,rbx
    0x26db247: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26daff0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
