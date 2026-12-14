#include "xp2/GameCore/WorldBuilder/City/CommandRemove.hpp"

namespace xp2::GameCore::WorldBuilder::City {

// XP2 pending 0x2d58920
CommandRemove::CommandRemove(GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x2d58920: push   rbp
    0x2d58921: push   r15
    0x2d58923: push   r14
    0x2d58925: push   r12
    0x2d58927: push   rbx
    0x2d58928: sub    rsp,0x10
    0x2d5892c: mov    rbx,rsi
    0x2d5892f: mov    r15,rdi
    0x2d58932: call   1e6d820 <GameCore::WorldBuilder::City::BaseCommand::BaseCommand(GameCore::City::Instance*)@plt>
    0x2d58937: mov    rax,QWORD PTR [rip+0xdc56a2]        # 3b1dfe0 <vtable for GameCore::WorldBuilder::City::CommandRemove+0x26c18>
    0x2d5893e: add    rax,0x10
    0x2d58942: mov    QWORD PTR [r15],rax
    0x2d58945: lea    r14,[r15+0x10]
    0x2d58949: mov    rdi,r14
    0x2d5894c: call   1f49590 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::list()@plt>
    0x2d58951: test   rbx,rbx
    0x2d58954: je     2d589ae
    0x2d58956: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5895b: mov    r12d,eax
    0x2d5895e: lea    rdx,[rip+0x230880]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d58965: mov    edi,0x20
    0x2d5896a: mov    ecx,0xac
    0x2d5896f: mov    r8d,0x33
    0x2d58975: xor    r9d,r9d
    0x2d58978: mov    esi,r12d
    0x2d5897b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d58980: mov    rbp,rax
    0x2d58983: mov    rdi,rbp
    0x2d58986: mov    rsi,rbx
    0x2d58989: call   1e2f0f0 <GameCore::WorldBuilder::City::CommandCreate::CommandCreate(GameCore::City::Instance*)@plt>
    0x2d5898e: mov    rdi,rsp
    0x2d58991: xor    edx,edx
    0x2d58993: mov    rsi,rbp
    0x2d58996: call   1ee38f0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::City::CommandCreate>(GameCore::WorldBuilder::City::CommandCreate*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::City::CommandCreate*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d5899b: mov    rsi,rsp
    0x2d5899e: mov    rdi,r14
    0x2d589a1: call   1ead260 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::push_back(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&)@plt>
    0x2d589a6: mov    rdi,rsp
    0x2d589a9: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d589ae: add    rsp,0x10
    0x2d589b2: pop    rbx
    0x2d589b3: pop    r12
    0x2d589b5: pop    r14
    0x2d589b7: pop    r15
    0x2d589b9: pop    rbp
    0x2d589ba: ret
    0x2d589bb: mov    rbx,rax
    0x2d589be: mov    rdi,rsp
    0x2d589c1: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d589c6: jmp    2d589f7
    0x2d589c8: jmp    2d589f4
    0x2d589ca: mov    rbx,rax
    0x2d589cd: lea    rdx,[rip+0x230811]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d589d4: mov    ecx,0xac
    0x2d589d9: mov    r8d,0x33
    0x2d589df: xor    r9d,r9d
    0x2d589e2: mov    rdi,rbp
    0x2d589e5: mov    esi,r12d
    0x2d589e8: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d589ed: jmp    2d589f7
    0x2d589ef: mov    rbx,rax
    0x2d589f2: jmp    2d589ff
    0x2d589f4: mov    rbx,rax
    0x2d589f7: mov    rdi,r14
    0x2d589fa: call   1f5d3d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::~ListBase()@plt>
    0x2d589ff: mov    rdi,r15
    0x2d58a02: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d58a07: mov    rdi,rbx
    0x2d58a0a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d58920);
}

// XP2 pending 0x2d58a10
const char * CommandRemove::GetName() const {
    /* XP2 assembly
    0x2d58a10: lea    rax,[rip+0x23081f]        # 2f89236 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x216>
    0x2d58a17: ret
    */
    xp2::unimplemented(0x2d58a10);
}

// XP2 pending 0x2d58a20
bool CommandRemove::CanRedo() const {
    /* XP2 assembly
    0x2d58a20: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    xp2::unimplemented(0x2d58a20);
}

// XP2 pending 0x2d58a30
bool CommandRemove::Redo() {
    /* XP2 assembly
    0x2d58a30: push   rax
    0x2d58a31: call   1ee91c0 <GameCore::WorldBuilder::City::BaseCommand::GetCity()@plt>
    0x2d58a36: test   rax,rax
    0x2d58a39: je     2d58a4c
    0x2d58a3b: mov    esi,0x1
    0x2d58a40: mov    rdi,rax
    0x2d58a43: call   1e26060 <GameCore::City::Manager::Destroy(GameCore::City::Instance*, bool)@plt>
    0x2d58a48: mov    al,0x1
    0x2d58a4a: jmp    2d58a4e
    0x2d58a4c: xor    eax,eax
    0x2d58a4e: pop    rcx
    0x2d58a4f: ret
    */
    xp2::unimplemented(0x2d58a30);
}

// XP2 pending 0x2d58a50
bool CommandRemove::CanUndo() const {
    /* XP2 assembly
    0x2d58a50: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    xp2::unimplemented(0x2d58a50);
}

// XP2 pending 0x2d58a60
bool CommandRemove::Undo() {
    /* XP2 assembly
    0x2d58a60: push   r15
    0x2d58a62: push   r14
    0x2d58a64: push   rbx
    0x2d58a65: sub    rsp,0x10
    0x2d58a69: mov    r14,rdi
    0x2d58a6c: add    r14,0x10
    0x2d58a70: lea    r15,[rsp+0x8]
    0x2d58a75: mov    rdi,r15
    0x2d58a78: mov    rsi,r14
    0x2d58a7b: call   1edbb20 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::begin()@plt>
    0x2d58a80: mov    rbx,rsp
    0x2d58a83: mov    rdi,rbx
    0x2d58a86: mov    rsi,r14
    0x2d58a89: call   1e5da20 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::end()@plt>
    0x2d58a8e: mov    rdi,r15
    0x2d58a91: mov    rsi,rbx
    0x2d58a94: call   1ecdba0 <bool eastl::operator!=<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>(eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&, eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&)@plt>
    0x2d58a99: test   al,al
    0x2d58a9b: je     2d58ae3
    0x2d58a9d: lea    rbx,[rsp+0x8]
    0x2d58aa2: mov    r15,rsp
    0x2d58aa5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d58ab0: mov    rdi,rbx
    0x2d58ab3: call   1edcbd0 <eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>::operator*() const@plt>
    0x2d58ab8: mov    rdi,QWORD PTR [rax]
    0x2d58abb: mov    rax,QWORD PTR [rdi]
    0x2d58abe: call   QWORD PTR [rax+0x38]
    0x2d58ac1: mov    rdi,rbx
    0x2d58ac4: call   1e3d110 <eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>::operator++()@plt>
    0x2d58ac9: mov    rdi,r15
    0x2d58acc: mov    rsi,r14
    0x2d58acf: call   1e5da20 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::end()@plt>
    0x2d58ad4: mov    rdi,rbx
    0x2d58ad7: mov    rsi,r15
    0x2d58ada: call   1ecdba0 <bool eastl::operator!=<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>(eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&, eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&)@plt>
    0x2d58adf: test   al,al
    0x2d58ae1: jne    2d58ab0
    0x2d58ae3: mov    al,0x1
    0x2d58ae5: add    rsp,0x10
    0x2d58ae9: pop    rbx
    0x2d58aea: pop    r14
    0x2d58aec: pop    r15
    0x2d58aee: ret
    */
    xp2::unimplemented(0x2d58a60);
}

// XP2 pending 0x2d5a820
// XP2 pending 0x2d5a850
CommandRemove::~CommandRemove() {
    /* XP2 assembly
    0x2d5a820: push   rbx
    0x2d5a821: mov    rbx,rdi
    0x2d5a824: mov    rax,QWORD PTR [rip+0xdc37b5]        # 3b1dfe0 <vtable for GameCore::WorldBuilder::City::CommandRemove+0x26c18>
    0x2d5a82b: add    rax,0x10
    0x2d5a82f: mov    QWORD PTR [rbx],rax
    0x2d5a832: lea    rdi,[rbx+0x10]
    0x2d5a836: call   1f5d3d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::~ListBase()@plt>
    0x2d5a83b: mov    rdi,rbx
    0x2d5a83e: pop    rbx
    0x2d5a83f: jmp    1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x2d5a850: push   rbx
    0x2d5a851: mov    rbx,rdi
    0x2d5a854: call   1f03dd0 <GameCore::WorldBuilder::City::CommandRemove::~CommandRemove()@plt>
    0x2d5a859: mov    rdi,rbx
    0x2d5a85c: pop    rbx
    0x2d5a85d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d5a820);
}

// XP2 pending 0x2d5a870
unsigned int CommandRemove::GetType() const {
    /* XP2 assembly
    0x2d5a870: mov    eax,0xde59ec7f
    0x2d5a875: ret
    */
    xp2::unimplemented(0x2d5a870);
}

} // namespace xp2::GameCore::WorldBuilder::City
