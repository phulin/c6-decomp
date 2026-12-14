#include "xp2/GameCore/WorldBuilder/Unit/CommandRemove.hpp"

namespace xp2::GameCore::WorldBuilder::Unit {

// XP2 pending 0x2d73e00
CommandRemove::CommandRemove(GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2d73e00: push   rbp
    0x2d73e01: push   r15
    0x2d73e03: push   r14
    0x2d73e05: push   r12
    0x2d73e07: push   rbx
    0x2d73e08: sub    rsp,0x10
    0x2d73e0c: mov    rbx,rsi
    0x2d73e0f: mov    r15,rdi
    0x2d73e12: call   1e682f0 <GameCore::WorldBuilder::Unit::BaseCommand::BaseCommand(GameCore::Unit::Instance*)@plt>
    0x2d73e17: mov    rax,QWORD PTR [rip+0xd9a0fa]        # 3b0df18 <vtable for GameCore::WorldBuilder::Unit::CommandRemove+0x15060>
    0x2d73e1e: add    rax,0x10
    0x2d73e22: mov    QWORD PTR [r15],rax
    0x2d73e25: lea    r14,[r15+0x18]
    0x2d73e29: mov    rdi,r14
    0x2d73e2c: call   1f49590 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::list()@plt>
    0x2d73e31: test   rbx,rbx
    0x2d73e34: je     2d73e8e
    0x2d73e36: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d73e3b: mov    r12d,eax
    0x2d73e3e: lea    rdx,[rip+0x21999f]        # 2f8d7e4 <typeinfo name for Platform::TempHeapFallbackAllocator<54, 0>+0xc4>
    0x2d73e45: mov    edi,0x20
    0x2d73e4a: mov    ecx,0x9f
    0x2d73e4f: mov    r8d,0x33
    0x2d73e55: xor    r9d,r9d
    0x2d73e58: mov    esi,r12d
    0x2d73e5b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d73e60: mov    rbp,rax
    0x2d73e63: mov    rdi,rbp
    0x2d73e66: mov    rsi,rbx
    0x2d73e69: call   1f38f60 <GameCore::WorldBuilder::Unit::CommandCreate::CommandCreate(GameCore::Unit::Instance*)@plt>
    0x2d73e6e: mov    rdi,rsp
    0x2d73e71: xor    edx,edx
    0x2d73e73: mov    rsi,rbp
    0x2d73e76: call   1edb2f0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::Unit::CommandCreate>(GameCore::WorldBuilder::Unit::CommandCreate*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::Unit::CommandCreate*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d73e7b: mov    rsi,rsp
    0x2d73e7e: mov    rdi,r14
    0x2d73e81: call   1ead260 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::push_back(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&)@plt>
    0x2d73e86: mov    rdi,rsp
    0x2d73e89: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d73e8e: add    rsp,0x10
    0x2d73e92: pop    rbx
    0x2d73e93: pop    r12
    0x2d73e95: pop    r14
    0x2d73e97: pop    r15
    0x2d73e99: pop    rbp
    0x2d73e9a: ret
    0x2d73e9b: mov    rbx,rax
    0x2d73e9e: mov    rdi,rsp
    0x2d73ea1: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d73ea6: jmp    2d73ed7
    0x2d73ea8: jmp    2d73ed4
    0x2d73eaa: mov    rbx,rax
    0x2d73ead: lea    rdx,[rip+0x219930]        # 2f8d7e4 <typeinfo name for Platform::TempHeapFallbackAllocator<54, 0>+0xc4>
    0x2d73eb4: mov    ecx,0x9f
    0x2d73eb9: mov    r8d,0x33
    0x2d73ebf: xor    r9d,r9d
    0x2d73ec2: mov    rdi,rbp
    0x2d73ec5: mov    esi,r12d
    0x2d73ec8: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d73ecd: jmp    2d73ed7
    0x2d73ecf: mov    rbx,rax
    0x2d73ed2: jmp    2d73edf
    0x2d73ed4: mov    rbx,rax
    0x2d73ed7: mov    rdi,r14
    0x2d73eda: call   1f5d3d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::~ListBase()@plt>
    0x2d73edf: mov    rdi,r15
    0x2d73ee2: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d73ee7: mov    rdi,rbx
    0x2d73eea: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d73e00);
}

// XP2 pending 0x2d73ef0
const char * CommandRemove::GetName() const {
    /* XP2 assembly
    0x2d73ef0: lea    rax,[rip+0x21993e]        # 2f8d835 <typeinfo name for Platform::TempHeapFallbackAllocator<54, 0>+0x115>
    0x2d73ef7: ret
    */
    xp2::unimplemented(0x2d73ef0);
}

// XP2 pending 0x2d73f00
bool CommandRemove::CanRedo() const {
    /* XP2 assembly
    0x2d73f00: jmp    1e64060 <GameCore::WorldBuilder::Unit::BaseCommand::IsValidPlayer() const@plt>
    */
    xp2::unimplemented(0x2d73f00);
}

// XP2 pending 0x2d73f10
bool CommandRemove::Redo() {
    /* XP2 assembly
    0x2d73f10: push   rbx
    0x2d73f11: call   1fac7a0 <GameCore::WorldBuilder::Unit::BaseCommand::GetUnit()@plt>
    0x2d73f16: mov    rbx,rax
    0x2d73f19: test   rbx,rbx
    0x2d73f1c: je     2d73f35
    0x2d73f1e: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2d73f23: mov    rcx,QWORD PTR [rax]
    0x2d73f26: xor    edx,edx
    0x2d73f28: mov    rdi,rax
    0x2d73f2b: mov    rsi,rbx
    0x2d73f2e: call   QWORD PTR [rcx+0x70]
    0x2d73f31: mov    al,0x1
    0x2d73f33: jmp    2d73f37
    0x2d73f35: xor    eax,eax
    0x2d73f37: pop    rbx
    0x2d73f38: ret
    */
    xp2::unimplemented(0x2d73f10);
}

// XP2 pending 0x2d73f40
bool CommandRemove::CanUndo() const {
    /* XP2 assembly
    0x2d73f40: jmp    1e64060 <GameCore::WorldBuilder::Unit::BaseCommand::IsValidPlayer() const@plt>
    */
    xp2::unimplemented(0x2d73f40);
}

// XP2 pending 0x2d73f50
bool CommandRemove::Undo() {
    /* XP2 assembly
    0x2d73f50: push   r15
    0x2d73f52: push   r14
    0x2d73f54: push   rbx
    0x2d73f55: sub    rsp,0x10
    0x2d73f59: mov    r14,rdi
    0x2d73f5c: add    r14,0x18
    0x2d73f60: lea    r15,[rsp+0x8]
    0x2d73f65: mov    rdi,r15
    0x2d73f68: mov    rsi,r14
    0x2d73f6b: call   1edbb20 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::begin()@plt>
    0x2d73f70: mov    rbx,rsp
    0x2d73f73: mov    rdi,rbx
    0x2d73f76: mov    rsi,r14
    0x2d73f79: call   1e5da20 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::end()@plt>
    0x2d73f7e: mov    rdi,r15
    0x2d73f81: mov    rsi,rbx
    0x2d73f84: call   1ecdba0 <bool eastl::operator!=<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>(eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&, eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&)@plt>
    0x2d73f89: test   al,al
    0x2d73f8b: je     2d73fd3
    0x2d73f8d: lea    rbx,[rsp+0x8]
    0x2d73f92: mov    r15,rsp
    0x2d73f95: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d73fa0: mov    rdi,rbx
    0x2d73fa3: call   1edcbd0 <eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>::operator*() const@plt>
    0x2d73fa8: mov    rdi,QWORD PTR [rax]
    0x2d73fab: mov    rax,QWORD PTR [rdi]
    0x2d73fae: call   QWORD PTR [rax+0x38]
    0x2d73fb1: mov    rdi,rbx
    0x2d73fb4: call   1e3d110 <eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>::operator++()@plt>
    0x2d73fb9: mov    rdi,r15
    0x2d73fbc: mov    rsi,r14
    0x2d73fbf: call   1e5da20 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::end()@plt>
    0x2d73fc4: mov    rdi,rbx
    0x2d73fc7: mov    rsi,r15
    0x2d73fca: call   1ecdba0 <bool eastl::operator!=<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>(eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&, eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&)@plt>
    0x2d73fcf: test   al,al
    0x2d73fd1: jne    2d73fa0
    0x2d73fd3: mov    al,0x1
    0x2d73fd5: add    rsp,0x10
    0x2d73fd9: pop    rbx
    0x2d73fda: pop    r14
    0x2d73fdc: pop    r15
    0x2d73fde: ret
    */
    xp2::unimplemented(0x2d73f50);
}

// XP2 pending 0x2d743c0
// XP2 pending 0x2d743f0
CommandRemove::~CommandRemove() {
    /* XP2 assembly
    0x2d743c0: push   rbx
    0x2d743c1: mov    rbx,rdi
    0x2d743c4: mov    rax,QWORD PTR [rip+0xd99b4d]        # 3b0df18 <vtable for GameCore::WorldBuilder::Unit::CommandRemove+0x15060>
    0x2d743cb: add    rax,0x10
    0x2d743cf: mov    QWORD PTR [rbx],rax
    0x2d743d2: lea    rdi,[rbx+0x18]
    0x2d743d6: call   1f5d3d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::~ListBase()@plt>
    0x2d743db: mov    rdi,rbx
    0x2d743de: pop    rbx
    0x2d743df: jmp    1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x2d743f0: push   rbx
    0x2d743f1: mov    rbx,rdi
    0x2d743f4: call   1e218f0 <GameCore::WorldBuilder::Unit::CommandRemove::~CommandRemove()@plt>
    0x2d743f9: mov    rdi,rbx
    0x2d743fc: pop    rbx
    0x2d743fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d743c0);
}

// XP2 pending 0x2d74410
unsigned int CommandRemove::GetType() const {
    /* XP2 assembly
    0x2d74410: mov    eax,0x9c53a767
    0x2d74415: ret
    */
    xp2::unimplemented(0x2d74410);
}

} // namespace xp2::GameCore::WorldBuilder::Unit
