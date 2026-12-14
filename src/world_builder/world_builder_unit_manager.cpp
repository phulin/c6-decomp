
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Unit::BaseCommand
// XP2 pending 0x2d74420
GameCore::WorldBuilder::Unit::BaseCommand::~BaseCommand() {
    /* XP2 assembly
    0x2d74420: ud2
    */
    throw "TODO: reconstruct 0x2d74420";
}
// XP2 pending 0x2d73b00
GameCore::WorldBuilder::Unit::BaseCommand::BaseCommand(GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2d73b00: push   r15
    0x2d73b02: push   r14
    0x2d73b04: push   rbx
    0x2d73b05: sub    rsp,0x10
    0x2d73b09: mov    r14,rsi
    0x2d73b0c: mov    r15,rdi
    0x2d73b0f: call   1f2b5e0 <GameCore::WorldBuilder::Command::Instance::Instance()@plt>
    0x2d73b14: mov    rax,QWORD PTR [rip+0xd932b5]        # 3b06dd0 <vtable for GameCore::WorldBuilder::Unit::BaseCommand+0xdfc8>
    0x2d73b1b: add    rax,0x10
    0x2d73b1f: mov    QWORD PTR [r15],rax
    0x2d73b22: lea    rbx,[r15+0x8]
    0x2d73b26: mov    rdi,rbx
    0x2d73b29: call   1f3c1d0 <GameCore::Player::UnitID::UnitID()@plt>
    0x2d73b2e: test   r14,r14
    0x2d73b31: je     2d73b57
    0x2d73b33: lea    rdi,[rsp+0x8]
    0x2d73b38: mov    rsi,r14
    0x2d73b3b: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d73b40: lea    rsi,[rsp+0x8]
    0x2d73b45: mov    rdi,rbx
    0x2d73b48: call   1f1e760 <GameCore::Player::UnitID::operator=(GameCore::Player::UnitID&&)@plt>
    0x2d73b4d: mov    rdi,r14
    0x2d73b50: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2d73b55: jmp    2d73b5c
    0x2d73b57: mov    eax,0xffffffff
    0x2d73b5c: mov    DWORD PTR [r15+0x10],eax
    0x2d73b60: add    rsp,0x10
    0x2d73b64: pop    rbx
    0x2d73b65: pop    r14
    0x2d73b67: pop    r15
    0x2d73b69: ret
    0x2d73b6a: jmp    2d73b6c
    0x2d73b6c: mov    rbx,rax
    0x2d73b6f: mov    rdi,r15
    0x2d73b72: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d73b77: mov    rdi,rbx
    0x2d73b7a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d73b00";
}
// XP2 pending 0x2d73b80
bool GameCore::WorldBuilder::Unit::BaseCommand::IsValidID() const {
    /* XP2 assembly
    0x2d73b80: push   r14
    0x2d73b82: push   rbx
    0x2d73b83: push   rax
    0x2d73b84: mov    rbx,rdi
    0x2d73b87: add    rbx,0x8
    0x2d73b8b: mov    rdi,rbx
    0x2d73b8e: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d73b93: test   al,al
    0x2d73b95: je     2d73bc7
    0x2d73b97: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d73b9c: mov    r14,rax
    0x2d73b9f: mov    rdi,rbx
    0x2d73ba2: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d73ba7: mov    rdi,r14
    0x2d73baa: mov    esi,eax
    0x2d73bac: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d73bb1: test   al,al
    0x2d73bb3: je     2d73bc7
    0x2d73bb5: mov    rdi,rbx
    0x2d73bb8: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d73bbd: mov    rcx,rax
    0x2d73bc0: mov    al,0x1
    0x2d73bc2: test   rcx,rcx
    0x2d73bc5: jne    2d73bc9
    0x2d73bc7: xor    eax,eax
    0x2d73bc9: add    rsp,0x8
    0x2d73bcd: pop    rbx
    0x2d73bce: pop    r14
    0x2d73bd0: ret
    */
    throw "TODO: reconstruct 0x2d73b80";
}
// XP2 pending 0x2d73be0
bool GameCore::WorldBuilder::Unit::BaseCommand::IsValidPlayer() const {
    /* XP2 assembly
    0x2d73be0: push   r14
    0x2d73be2: push   rbx
    0x2d73be3: push   rax
    0x2d73be4: mov    rbx,rdi
    0x2d73be7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d73bec: mov    r14,rax
    0x2d73bef: add    rbx,0x8
    0x2d73bf3: mov    rdi,rbx
    0x2d73bf6: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d73bfb: mov    rdi,r14
    0x2d73bfe: mov    esi,eax
    0x2d73c00: add    rsp,0x8
    0x2d73c04: pop    rbx
    0x2d73c05: pop    r14
    0x2d73c07: jmp    1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2d73be0";
}
// XP2 pending 0x2d73c10
GameCore::Player::Instance * GameCore::WorldBuilder::Unit::BaseCommand::GetPlayer() {
    /* XP2 assembly
    0x2d73c10: push   r14
    0x2d73c12: push   rbx
    0x2d73c13: push   rax
    0x2d73c14: mov    rbx,rdi
    0x2d73c17: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d73c1c: mov    r14,rax
    0x2d73c1f: add    rbx,0x8
    0x2d73c23: mov    rdi,rbx
    0x2d73c26: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d73c2b: mov    rdi,r14
    0x2d73c2e: mov    esi,eax
    0x2d73c30: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d73c35: test   al,al
    0x2d73c37: je     2d73c4d
    0x2d73c39: mov    rdi,rbx
    0x2d73c3c: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d73c41: mov    rdi,r14
    0x2d73c44: mov    esi,eax
    0x2d73c46: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d73c4b: jmp    2d73c4f
    0x2d73c4d: xor    eax,eax
    0x2d73c4f: add    rsp,0x8
    0x2d73c53: pop    rbx
    0x2d73c54: pop    r14
    0x2d73c56: ret
    */
    throw "TODO: reconstruct 0x2d73c10";
}
// XP2 pending 0x2d73c60
GameCore::Player::Units * GameCore::WorldBuilder::Unit::BaseCommand::GetPlayerUnits() {
    /* XP2 assembly
    0x2d73c60: push   rax
    0x2d73c61: call   1ea0cb0 <GameCore::WorldBuilder::Unit::BaseCommand::GetPlayer()@plt>
    0x2d73c66: test   rax,rax
    0x2d73c69: je     2d73c75
    0x2d73c6b: mov    rdi,rax
    0x2d73c6e: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d73c73: pop    rcx
    0x2d73c74: ret
    0x2d73c75: xor    eax,eax
    0x2d73c77: pop    rcx
    0x2d73c78: ret
    */
    throw "TODO: reconstruct 0x2d73c60";
}
// XP2 pending 0x2d73c80
GameCore::Unit::Instance * GameCore::WorldBuilder::Unit::BaseCommand::GetUnit() {
    /* XP2 assembly
    0x2d73c80: push   r14
    0x2d73c82: push   rbx
    0x2d73c83: push   rax
    0x2d73c84: mov    rbx,rdi
    0x2d73c87: call   1eed5f0 <GameCore::WorldBuilder::Unit::BaseCommand::GetPlayerUnits()@plt>
    0x2d73c8c: mov    r14,rax
    0x2d73c8f: test   r14,r14
    0x2d73c92: je     2d73cb1
    0x2d73c94: add    rbx,0x8
    0x2d73c98: mov    rdi,rbx
    0x2d73c9b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d73ca0: mov    rdi,r14
    0x2d73ca3: mov    esi,eax
    0x2d73ca5: add    rsp,0x8
    0x2d73ca9: pop    rbx
    0x2d73caa: pop    r14
    0x2d73cac: jmp    1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2d73cb1: xor    eax,eax
    0x2d73cb3: add    rsp,0x8
    0x2d73cb7: pop    rbx
    0x2d73cb8: pop    r14
    0x2d73cba: ret
    */
    throw "TODO: reconstruct 0x2d73c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Unit::CommandCreate
// XP2 pending 0x2d74390
GameCore::WorldBuilder::Unit::CommandCreate::~CommandCreate() {
    /* XP2 assembly
    0x2d74390: push   rbx
    0x2d74391: mov    rbx,rdi
    0x2d74394: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d74399: mov    rdi,rbx
    0x2d7439c: pop    rbx
    0x2d7439d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d74390";
}
// XP2 pending 0x2d743b0
uint GameCore::WorldBuilder::Unit::CommandCreate::GetType() const {
    /* XP2 assembly
    0x2d743b0: mov    eax,0x7b055aac
    0x2d743b5: ret
    */
    throw "TODO: reconstruct 0x2d743b0";
}
// XP2 pending 0x2d73cc0
GameCore::WorldBuilder::Unit::CommandCreate::CommandCreate(GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2d73cc0: push   r15
    0x2d73cc2: push   r14
    0x2d73cc4: push   rbx
    0x2d73cc5: mov    rbx,rsi
    0x2d73cc8: mov    r14,rdi
    0x2d73ccb: call   1e682f0 <GameCore::WorldBuilder::Unit::BaseCommand::BaseCommand(GameCore::Unit::Instance*)@plt>
    0x2d73cd0: mov    rax,QWORD PTR [rip+0xd98271]        # 3b0bf48 <vtable for GameCore::WorldBuilder::Unit::CommandCreate+0x130e8>
    0x2d73cd7: add    rax,0x10
    0x2d73cdb: mov    QWORD PTR [r14],rax
    0x2d73cde: lea    r15,[r14+0x14]
    0x2d73ce2: mov    rdi,r15
    0x2d73ce5: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d73cea: test   rbx,rbx
    0x2d73ced: je     2d73cfd
    0x2d73cef: mov    rdi,rbx
    0x2d73cf2: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d73cf7: mov    rax,QWORD PTR [rax]
    0x2d73cfa: mov    QWORD PTR [r15],rax
    0x2d73cfd: pop    rbx
    0x2d73cfe: pop    r14
    0x2d73d00: pop    r15
    0x2d73d02: ret
    0x2d73d03: mov    rbx,rax
    0x2d73d06: mov    rdi,r14
    0x2d73d09: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d73d0e: mov    rdi,rbx
    0x2d73d11: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d73cc0";
}
// XP2 pending 0x2d73d20
const char * GameCore::WorldBuilder::Unit::CommandCreate::GetName() const {
    /* XP2 assembly
    0x2d73d20: lea    rax,[rip+0x219ab1]        # 2f8d7d8 <typeinfo name for Platform::TempHeapFallbackAllocator<54, 0>+0xb8>
    0x2d73d27: ret
    */
    throw "TODO: reconstruct 0x2d73d20";
}
// XP2 pending 0x2d73dc0
bool GameCore::WorldBuilder::Unit::CommandCreate::CanUndo() const {
    /* XP2 assembly
    0x2d73dc0: jmp    1e91b80 <GameCore::WorldBuilder::Unit::BaseCommand::IsValidID() const@plt>
    */
    throw "TODO: reconstruct 0x2d73dc0";
}
// XP2 pending 0x2d73dd0
bool GameCore::WorldBuilder::Unit::CommandCreate::Undo() {
    /* XP2 assembly
    0x2d73dd0: push   rbx
    0x2d73dd1: call   1fac7a0 <GameCore::WorldBuilder::Unit::BaseCommand::GetUnit()@plt>
    0x2d73dd6: mov    rbx,rax
    0x2d73dd9: test   rbx,rbx
    0x2d73ddc: je     2d73df5
    0x2d73dde: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2d73de3: mov    rcx,QWORD PTR [rax]
    0x2d73de6: xor    edx,edx
    0x2d73de8: mov    rdi,rax
    0x2d73deb: mov    rsi,rbx
    0x2d73dee: call   QWORD PTR [rcx+0x70]
    0x2d73df1: mov    al,0x1
    0x2d73df3: jmp    2d73df7
    0x2d73df5: xor    eax,eax
    0x2d73df7: pop    rbx
    0x2d73df8: ret
    */
    throw "TODO: reconstruct 0x2d73dd0";
}
// XP2 pending 0x2d73d30
bool GameCore::WorldBuilder::Unit::CommandCreate::CanRedo() const {
    /* XP2 assembly
    0x2d73d30: jmp    1e64060 <GameCore::WorldBuilder::Unit::BaseCommand::IsValidPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x2d73d30";
}
// XP2 pending 0x2d73d40
bool GameCore::WorldBuilder::Unit::CommandCreate::Redo() {
    /* XP2 assembly
    0x2d73d40: push   r15
    0x2d73d42: push   r14
    0x2d73d44: push   rbx
    0x2d73d45: sub    rsp,0x30
    0x2d73d49: mov    rbx,rdi
    0x2d73d4c: call   1eed5f0 <GameCore::WorldBuilder::Unit::BaseCommand::GetPlayerUnits()@plt>
    0x2d73d51: mov    r14,rax
    0x2d73d54: test   r14,r14
    0x2d73d57: je     2d73da9
    0x2d73d59: lea    r15,[rsp+0x10]
    0x2d73d5e: mov    rdi,r15
    0x2d73d61: call   1e193e0 <GameCore::Unit::InitializationParameters::InitializationParameters()@plt>
    0x2d73d66: mov    eax,DWORD PTR [rbx+0x10]
    0x2d73d69: mov    DWORD PTR [rsp+0x14],eax
    0x2d73d6d: mov    edx,DWORD PTR [rbx+0x14]
    0x2d73d70: mov    ecx,DWORD PTR [rbx+0x18]
    0x2d73d73: xor    r8d,r8d
    0x2d73d76: mov    rdi,r14
    0x2d73d79: mov    rsi,r15
    0x2d73d7c: call   1f2f2b0 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&, int, int, GameCore::Unit::Placement::Parameters const*)@plt>
    0x2d73d81: test   rax,rax
    0x2d73d84: je     2d73da9
    0x2d73d86: lea    r14,[rsp+0x8]
    0x2d73d8b: mov    rdi,r14
    0x2d73d8e: mov    rsi,rax
    0x2d73d91: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d73d96: add    rbx,0x8
    0x2d73d9a: mov    rdi,rbx
    0x2d73d9d: mov    rsi,r14
    0x2d73da0: call   1f1e760 <GameCore::Player::UnitID::operator=(GameCore::Player::UnitID&&)@plt>
    0x2d73da5: mov    al,0x1
    0x2d73da7: jmp    2d73dab
    0x2d73da9: xor    eax,eax
    0x2d73dab: add    rsp,0x30
    0x2d73daf: pop    rbx
    0x2d73db0: pop    r14
    0x2d73db2: pop    r15
    0x2d73db4: ret
    */
    throw "TODO: reconstruct 0x2d73d40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Unit::CommandRemove
// XP2 pending 0x2d743c0
GameCore::WorldBuilder::Unit::CommandRemove::~CommandRemove() {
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
    throw "TODO: reconstruct 0x2d743c0";
}
// XP2 pending 0x2d743f0
GameCore::WorldBuilder::Unit::CommandRemove::~CommandRemove() {
    /* XP2 assembly
    0x2d743f0: push   rbx
    0x2d743f1: mov    rbx,rdi
    0x2d743f4: call   1e218f0 <GameCore::WorldBuilder::Unit::CommandRemove::~CommandRemove()@plt>
    0x2d743f9: mov    rdi,rbx
    0x2d743fc: pop    rbx
    0x2d743fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d743f0";
}
// XP2 pending 0x2d74410
uint GameCore::WorldBuilder::Unit::CommandRemove::GetType() const {
    /* XP2 assembly
    0x2d74410: mov    eax,0x9c53a767
    0x2d74415: ret
    */
    throw "TODO: reconstruct 0x2d74410";
}
// XP2 pending 0x2d73e00
GameCore::WorldBuilder::Unit::CommandRemove::CommandRemove(GameCore::Unit::Instance * pkUnit) {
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
    throw "TODO: reconstruct 0x2d73e00";
}
// XP2 pending 0x2d73ef0
const char * GameCore::WorldBuilder::Unit::CommandRemove::GetName() const {
    /* XP2 assembly
    0x2d73ef0: lea    rax,[rip+0x21993e]        # 2f8d835 <typeinfo name for Platform::TempHeapFallbackAllocator<54, 0>+0x115>
    0x2d73ef7: ret
    */
    throw "TODO: reconstruct 0x2d73ef0";
}
// XP2 pending 0x2d73f40
bool GameCore::WorldBuilder::Unit::CommandRemove::CanUndo() const {
    /* XP2 assembly
    0x2d73f40: jmp    1e64060 <GameCore::WorldBuilder::Unit::BaseCommand::IsValidPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x2d73f40";
}
// XP2 pending 0x2d73f50
bool GameCore::WorldBuilder::Unit::CommandRemove::Undo() {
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
    throw "TODO: reconstruct 0x2d73f50";
}
// XP2 pending 0x2d73f00
bool GameCore::WorldBuilder::Unit::CommandRemove::CanRedo() const {
    /* XP2 assembly
    0x2d73f00: jmp    1e64060 <GameCore::WorldBuilder::Unit::BaseCommand::IsValidPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x2d73f00";
}
// XP2 pending 0x2d73f10
bool GameCore::WorldBuilder::Unit::CommandRemove::Redo() {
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
    throw "TODO: reconstruct 0x2d73f10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Unit::Manager
// XP2 pending 0x2d73fe0
GameCore::WorldBuilder::Unit::Manager::Manager() {
    /* XP2 assembly
    0x2d73fe0: ret
    */
    throw "TODO: reconstruct 0x2d73fe0";
}
// XP2 pending 0x2d73ff0
GameCore::WorldBuilder::Unit::Manager::~Manager() {
    /* XP2 assembly
    0x2d73ff0: ret
    */
    throw "TODO: reconstruct 0x2d73ff0";
}
// XP2 pending 0x2d74000
void GameCore::WorldBuilder::Unit::Manager::Initialize() {
    /* XP2 assembly
    0x2d74000: ret
    */
    throw "TODO: reconstruct 0x2d74000";
}
// XP2 pending 0x2d74010
void GameCore::WorldBuilder::Unit::Manager::Uninitialize() {
    /* XP2 assembly
    0x2d74010: ret
    */
    throw "TODO: reconstruct 0x2d74010";
}
// XP2 pending 0x2d74020
GameCore::Player::UnitID GameCore::WorldBuilder::Unit::Manager::Create(GameCore::UnitTypes eUnit, GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d74020: push   rbp
    0x2d74021: push   r15
    0x2d74023: push   r14
    0x2d74025: push   r12
    0x2d74027: push   rbx
    0x2d74028: sub    rsp,0x20
    0x2d7402c: mov    r12,r8
    0x2d7402f: mov    ebx,ecx
    0x2d74031: mov    r14d,edx
    0x2d74034: mov    r15,rdi
    0x2d74037: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d7403c: mov    rbp,rax
    0x2d7403f: mov    rdi,rbp
    0x2d74042: mov    esi,ebx
    0x2d74044: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d74049: test   al,al
    0x2d7404b: je     2d740e8
    0x2d74051: mov    rdi,rbp
    0x2d74054: mov    esi,ebx
    0x2d74056: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d7405b: mov    rdi,rax
    0x2d7405e: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d74063: mov    rbx,rax
    0x2d74066: mov    rbp,rsp
    0x2d74069: mov    rdi,rbp
    0x2d7406c: call   1e193e0 <GameCore::Unit::InitializationParameters::InitializationParameters()@plt>
    0x2d74071: mov    DWORD PTR [rsp+0x4],r14d
    0x2d74076: mov    edx,DWORD PTR [r12]
    0x2d7407a: mov    ecx,DWORD PTR [r12+0x4]
    0x2d7407f: xor    r8d,r8d
    0x2d74082: mov    rdi,rbx
    0x2d74085: mov    rsi,rbp
    0x2d74088: call   1f2f2b0 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&, int, int, GameCore::Unit::Placement::Parameters const*)@plt>
    0x2d7408d: mov    r14,rax
    0x2d74090: test   r14,r14
    0x2d74093: je     2d740e8
    0x2d74095: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d7409a: mov    ebp,eax
    0x2d7409c: lea    rdx,[rip+0x219741]        # 2f8d7e4 <typeinfo name for Platform::TempHeapFallbackAllocator<54, 0>+0xc4>
    0x2d740a3: mov    edi,0x20
    0x2d740a8: mov    ecx,0xf7
    0x2d740ad: mov    r8d,0x33
    0x2d740b3: xor    r9d,r9d
    0x2d740b6: mov    esi,ebp
    0x2d740b8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d740bd: mov    rbx,rax
    0x2d740c0: mov    rdi,rbx
    0x2d740c3: mov    rsi,r14
    0x2d740c6: call   1f38f60 <GameCore::WorldBuilder::Unit::CommandCreate::CommandCreate(GameCore::Unit::Instance*)@plt>
    0x2d740cb: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d740d0: mov    rdi,rax
    0x2d740d3: mov    rsi,rbx
    0x2d740d6: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d740db: mov    rdi,r15
    0x2d740de: mov    rsi,r14
    0x2d740e1: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d740e6: jmp    2d740f0
    0x2d740e8: mov    rdi,r15
    0x2d740eb: call   1f3c1d0 <GameCore::Player::UnitID::UnitID()@plt>
    0x2d740f0: mov    rax,r15
    0x2d740f3: add    rsp,0x20
    0x2d740f7: pop    rbx
    0x2d740f8: pop    r12
    0x2d740fa: pop    r14
    0x2d740fc: pop    r15
    0x2d740fe: pop    rbp
    0x2d740ff: ret
    0x2d74100: mov    r14,rax
    0x2d74103: lea    rdx,[rip+0x2196da]        # 2f8d7e4 <typeinfo name for Platform::TempHeapFallbackAllocator<54, 0>+0xc4>
    0x2d7410a: mov    ecx,0xf7
    0x2d7410f: mov    r8d,0x33
    0x2d74115: xor    r9d,r9d
    0x2d74118: mov    rdi,rbx
    0x2d7411b: mov    esi,ebp
    0x2d7411d: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d74122: mov    rdi,r14
    0x2d74125: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d74020";
}
// XP2 pending 0x2d74130
void GameCore::WorldBuilder::Unit::Manager::Remove(const GameCore::Player::UnitID & kUnit) {
    /* XP2 assembly
    0x2d74130: push   rbp
    0x2d74131: push   r14
    0x2d74133: push   rbx
    0x2d74134: mov    rbx,rsi
    0x2d74137: mov    rdi,rbx
    0x2d7413a: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d7413f: test   al,al
    0x2d74141: je     2d741ae
    0x2d74143: mov    rdi,rbx
    0x2d74146: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d7414b: mov    rbx,rax
    0x2d7414e: test   rbx,rbx
    0x2d74151: je     2d741ae
    0x2d74153: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d74158: mov    r14d,eax
    0x2d7415b: lea    rdx,[rip+0x219682]        # 2f8d7e4 <typeinfo name for Platform::TempHeapFallbackAllocator<54, 0>+0xc4>
    0x2d74162: mov    edi,0x30
    0x2d74167: mov    ecx,0x109
    0x2d7416c: mov    r8d,0x33
    0x2d74172: xor    r9d,r9d
    0x2d74175: mov    esi,r14d
    0x2d74178: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d7417d: mov    rbp,rax
    0x2d74180: mov    rdi,rbp
    0x2d74183: mov    rsi,rbx
    0x2d74186: call   1ed02f0 <GameCore::WorldBuilder::Unit::CommandRemove::CommandRemove(GameCore::Unit::Instance*)@plt>
    0x2d7418b: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d74190: mov    rdi,rax
    0x2d74193: mov    rsi,rbp
    0x2d74196: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d7419b: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2d741a0: mov    rcx,QWORD PTR [rax]
    0x2d741a3: xor    edx,edx
    0x2d741a5: mov    rdi,rax
    0x2d741a8: mov    rsi,rbx
    0x2d741ab: call   QWORD PTR [rcx+0x70]
    0x2d741ae: pop    rbx
    0x2d741af: pop    r14
    0x2d741b1: pop    rbp
    0x2d741b2: ret
    0x2d741b3: mov    rbx,rax
    0x2d741b6: lea    rdx,[rip+0x219627]        # 2f8d7e4 <typeinfo name for Platform::TempHeapFallbackAllocator<54, 0>+0xc4>
    0x2d741bd: mov    ecx,0x109
    0x2d741c2: mov    r8d,0x33
    0x2d741c8: xor    r9d,r9d
    0x2d741cb: mov    rdi,rbp
    0x2d741ce: mov    esi,r14d
    0x2d741d1: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d741d6: mov    rdi,rbx
    0x2d741d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d74130";
}
// XP2 pending 0x2d741e0
void GameCore::WorldBuilder::Unit::Manager::RemoveAll(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d741e0: push   r15
    0x2d741e2: push   r14
    0x2d741e4: push   r12
    0x2d741e6: push   rbx
    0x2d741e7: sub    rsp,0x18
    0x2d741eb: mov    ebx,esi
    0x2d741ed: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d741f2: mov    rdi,rax
    0x2d741f5: mov    esi,ebx
    0x2d741f7: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d741fc: test   al,al
    0x2d741fe: je     2d742f5
    0x2d74204: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d74209: mov    rdi,rax
    0x2d7420c: mov    esi,ebx
    0x2d7420e: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d74213: mov    rbx,rax
    0x2d74216: mov    rdi,rbx
    0x2d74219: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2d7421e: mov    rdi,rax
    0x2d74221: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x2d74226: test   eax,eax
    0x2d74228: je     2d742f5
    0x2d7422e: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d74233: mov    rdi,rax
    0x2d74236: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d7423b: mov    rdi,rax
    0x2d7423e: call   1ecf5b0 <GameCore::WorldBuilder::Command::Manager::StartBlock()@plt>
    0x2d74243: mov    rdi,rbx
    0x2d74246: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d7424b: mov    rbx,rax
    0x2d7424e: mov    rdi,rbx
    0x2d74251: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2d74256: mov    QWORD PTR [rsp+0x8],rax
    0x2d7425b: mov    rdi,rbx
    0x2d7425e: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2d74263: mov    QWORD PTR [rsp],rax
    0x2d74267: lea    rdi,[rsp+0x8]
    0x2d7426c: mov    rsi,rsp
    0x2d7426f: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2d74274: test   al,al
    0x2d74276: je     2d742e0
    0x2d74278: lea    r14,[rsp+0x10]
    0x2d7427d: mov    r15,rsp
    0x2d74280: lea    r12,[rsp+0x8]
    0x2d74285: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d74290: mov    rdi,rbx
    0x2d74293: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2d74298: mov    QWORD PTR [rsp+0x10],rax
    0x2d7429d: mov    rdi,r14
    0x2d742a0: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x2d742a5: mov    rdi,r15
    0x2d742a8: mov    rsi,rax
    0x2d742ab: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d742b0: mov    rsi,r15
    0x2d742b3: call   1ed9ca0 <GameCore::WorldBuilder::Unit::Manager::Remove(GameCore::Player::UnitID const&)@plt>
    0x2d742b8: mov    rdi,rbx
    0x2d742bb: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2d742c0: mov    QWORD PTR [rsp+0x8],rax
    0x2d742c5: mov    rdi,rbx
    0x2d742c8: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2d742cd: mov    QWORD PTR [rsp],rax
    0x2d742d1: mov    rdi,r12
    0x2d742d4: mov    rsi,r15
    0x2d742d7: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2d742dc: test   al,al
    0x2d742de: jne    2d74290
    0x2d742e0: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d742e5: mov    rdi,rax
    0x2d742e8: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d742ed: mov    rdi,rax
    0x2d742f0: call   1f53660 <GameCore::WorldBuilder::Command::Manager::EndBlock()@plt>
    0x2d742f5: add    rsp,0x18
    0x2d742f9: pop    rbx
    0x2d742fa: pop    r12
    0x2d742fc: pop    r14
    0x2d742fe: pop    r15
    0x2d74300: ret
    */
    throw "TODO: reconstruct 0x2d741e0";
}
// XP2 pending 0x2d74310
GameCore::WorldBuilder::Unit::Manager & GameCore::WorldBuilder::Unit::Manager::GetInstance() {
    /* XP2 assembly
    0x2d74310: push   rax
    0x2d74311: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d74316: mov    rdi,rax
    0x2d74319: call   1efdc20 <GameCore::WorldBuilder::Manager::GetUnitManager()@plt>
    0x2d7431e: pop    rcx
    0x2d7431f: ret
    */
    throw "TODO: reconstruct 0x2d74310";
}
#endif // XP2 scaffold
