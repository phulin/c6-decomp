
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::BaseCommand
// XP2 pending 0x2d6ea10
GameCore::WorldBuilder::Player::BaseCommand::~BaseCommand() {
    /* XP2 assembly
    0x2d6ea10: ud2
    */
    throw "TODO: reconstruct 0x2d6ea10";
}
// XP2 pending 0x2d6c8c0
GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6c8c0: push   rbp
    0x2d6c8c1: push   rbx
    0x2d6c8c2: push   rax
    0x2d6c8c3: mov    ebp,esi
    0x2d6c8c5: mov    rbx,rdi
    0x2d6c8c8: call   1f2b5e0 <GameCore::WorldBuilder::Command::Instance::Instance()@plt>
    0x2d6c8cd: mov    rax,QWORD PTR [rip+0xdb3564]        # 3b1fe38 <vtable for GameCore::WorldBuilder::Player::BaseCommand+0x27970>
    0x2d6c8d4: add    rax,0x10
    0x2d6c8d8: mov    QWORD PTR [rbx],rax
    0x2d6c8db: mov    DWORD PTR [rbx+0x8],ebp
    0x2d6c8de: add    rsp,0x8
    0x2d6c8e2: pop    rbx
    0x2d6c8e3: pop    rbp
    0x2d6c8e4: ret
    */
    throw "TODO: reconstruct 0x2d6c8c0";
}
// XP2 pending 0x2d6c8f0
bool GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayer() const {
    /* XP2 assembly
    0x2d6c8f0: push   rbx
    0x2d6c8f1: mov    rbx,rdi
    0x2d6c8f4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6c8f9: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6c8fc: mov    rdi,rax
    0x2d6c8ff: pop    rbx
    0x2d6c900: jmp    1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2d6c8f0";
}
// XP2 pending 0x2d6c910
bool GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const {
    /* XP2 assembly
    0x2d6c910: push   rbx
    0x2d6c911: mov    rbx,rdi
    0x2d6c914: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6c919: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6c91c: mov    rdi,rax
    0x2d6c91f: pop    rbx
    0x2d6c920: jmp    1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2d6c910";
}
// XP2 pending 0x2d6c930
GameCore::Player::Instance * GameCore::WorldBuilder::Player::BaseCommand::GetPlayer() {
    /* XP2 assembly
    0x2d6c930: push   r14
    0x2d6c932: push   rbx
    0x2d6c933: push   rax
    0x2d6c934: mov    r14,rdi
    0x2d6c937: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6c93c: mov    rbx,rax
    0x2d6c93f: mov    esi,DWORD PTR [r14+0x8]
    0x2d6c943: mov    rdi,rbx
    0x2d6c946: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d6c94b: test   al,al
    0x2d6c94d: je     2d6c95d
    0x2d6c94f: mov    esi,DWORD PTR [r14+0x8]
    0x2d6c953: mov    rdi,rbx
    0x2d6c956: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d6c95b: jmp    2d6c95f
    0x2d6c95d: xor    eax,eax
    0x2d6c95f: add    rsp,0x8
    0x2d6c963: pop    rbx
    0x2d6c964: pop    r14
    0x2d6c966: ret
    */
    throw "TODO: reconstruct 0x2d6c930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandInitialize
// XP2 pending 0x2d6e810
GameCore::WorldBuilder::Player::CommandInitialize::~CommandInitialize() {
    /* XP2 assembly
    0x2d6e810: push   rbx
    0x2d6e811: mov    rbx,rdi
    0x2d6e814: call   1faa9a0 <GameCore::WorldBuilder::Player::CommandInitializeBase::~CommandInitializeBase()@plt>
    0x2d6e819: mov    rdi,rbx
    0x2d6e81c: pop    rbx
    0x2d6e81d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d6e810";
}
// XP2 pending 0x2d6e830
uint GameCore::WorldBuilder::Player::CommandInitialize::GetType() const {
    /* XP2 assembly
    0x2d6e830: mov    eax,0xc65235f6
    0x2d6e835: ret
    */
    throw "TODO: reconstruct 0x2d6e830";
}
// XP2 pending 0x2d6cb60
GameCore::WorldBuilder::Player::CommandInitialize::CommandInitialize(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6cb60: push   rbx
    0x2d6cb61: mov    rbx,rdi
    0x2d6cb64: call   1e05fa0 <GameCore::WorldBuilder::Player::CommandInitializeBase::CommandInitializeBase(GameCore::PlayerTypes)@plt>
    0x2d6cb69: mov    rax,QWORD PTR [rip+0xdb2fb0]        # 3b1fb20 <vtable for GameCore::WorldBuilder::Player::CommandInitialize+0x275a0>
    0x2d6cb70: add    rax,0x10
    0x2d6cb74: mov    QWORD PTR [rbx],rax
    0x2d6cb77: pop    rbx
    0x2d6cb78: ret
    */
    throw "TODO: reconstruct 0x2d6cb60";
}
// XP2 pending 0x2d6cb80
const char * GameCore::WorldBuilder::Player::CommandInitialize::GetName() const {
    /* XP2 assembly
    0x2d6cb80: lea    rax,[rip+0x21f931]        # 2f8c4b8 <rapidjson::internal::Pow10(int)::e+0x9a8>
    0x2d6cb87: ret
    */
    throw "TODO: reconstruct 0x2d6cb80";
}
// XP2 pending 0x2d6cd90
bool GameCore::WorldBuilder::Player::CommandInitialize::CanUndo() const {
    /* XP2 assembly
    0x2d6cd90: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6cd90";
}
// XP2 pending 0x2d6cda0
bool GameCore::WorldBuilder::Player::CommandInitialize::Undo() {
    /* XP2 assembly
    0x2d6cda0: push   rbp
    0x2d6cda1: push   rbx
    0x2d6cda2: push   rax
    0x2d6cda3: mov    rbx,rdi
    0x2d6cda6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cdab: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cdae: mov    rdi,rax
    0x2d6cdb1: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6cdb6: test   al,al
    0x2d6cdb8: je     2d6ce18
    0x2d6cdba: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cdbf: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cdc2: mov    rdi,rax
    0x2d6cdc5: call   1fa7ea0 <GameCore::Player::Manager::UninitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6cdca: xor    esi,esi
    0x2d6cdcc: mov    rdi,rbx
    0x2d6cdcf: call   1f51e30 <GameCore::WorldBuilder::Player::CommandInitializeBase::ApplyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States)@plt>
    0x2d6cdd4: mov    rdi,rsp
    0x2d6cdd7: mov    esi,0x2fa6252b
    0x2d6cddc: mov    edx,0x45cc4a59
    0x2d6cde1: call   1f082f0 <GameCore::Reporting::ConfigurationEvent::Type::Type(unsigned int, unsigned int)@plt>
    0x2d6cde6: mov    ebp,DWORD PTR [rbx+0x8]
    0x2d6cde9: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2d6cdee: mov    rdi,rax
    0x2d6cdf1: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x2d6cdf6: mov    rdi,rax
    0x2d6cdf9: call   1e64430 <GameCore::Configuration::Game::Instance::EditRootValues()@plt>
    0x2d6cdfe: mov    rdi,QWORD PTR [rsp]
    0x2d6ce02: mov    esi,ebp
    0x2d6ce04: mov    rdx,rax
    0x2d6ce07: call   1f336a0 <GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type, GameCore::PlayerTypes, Data::TypedVariantMap&)@plt>
    0x2d6ce0c: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6ce0f: call   1f44e90 <GameCore::WorldBuilder::Player::Manager::OnPlayerRemoved(GameCore::PlayerTypes)@plt>
    0x2d6ce14: mov    al,0x1
    0x2d6ce16: jmp    2d6ce1a
    0x2d6ce18: xor    eax,eax
    0x2d6ce1a: add    rsp,0x8
    0x2d6ce1e: pop    rbx
    0x2d6ce1f: pop    rbp
    0x2d6ce20: ret
    */
    throw "TODO: reconstruct 0x2d6cda0";
}
// XP2 pending 0x2d6cb90
bool GameCore::WorldBuilder::Player::CommandInitialize::CanRedo() const {
    /* XP2 assembly
    0x2d6cb90: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6cb90";
}
// XP2 pending 0x2d6cba0
bool GameCore::WorldBuilder::Player::CommandInitialize::Redo() {
    /* XP2 assembly
    0x2d6cba0: push   rbx
    0x2d6cba1: mov    rbx,rdi
    0x2d6cba4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cba9: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cbac: mov    rdi,rax
    0x2d6cbaf: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6cbb4: test   al,al
    0x2d6cbb6: je     2d6cbdf
    0x2d6cbb8: mov    esi,0x1
    0x2d6cbbd: mov    rdi,rbx
    0x2d6cbc0: call   1f51e30 <GameCore::WorldBuilder::Player::CommandInitializeBase::ApplyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States)@plt>
    0x2d6cbc5: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d6cbca: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cbcd: call   1ed0c70 <GameCore::WorldBuilder::Player::Manager::DoInitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6cbd2: test   al,al
    0x2d6cbd4: je     2d6cbdf
    0x2d6cbd6: call   1f6cf40 <GameCore::WorldBuilder::Player::Manager::OnPlayerAdded()@plt>
    0x2d6cbdb: mov    al,0x1
    0x2d6cbdd: jmp    2d6cbe1
    0x2d6cbdf: xor    eax,eax
    0x2d6cbe1: pop    rbx
    0x2d6cbe2: ret
    */
    throw "TODO: reconstruct 0x2d6cba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandInitializeBase
// XP2 pending 0x2d6e800
GameCore::WorldBuilder::Player::CommandInitializeBase::~CommandInitializeBase() {
    /* XP2 assembly
    0x2d6e800: ud2
    */
    throw "TODO: reconstruct 0x2d6e800";
}
// XP2 pending 0x2d6e840
GameCore::WorldBuilder::Player::CommandInitializeBase::~CommandInitializeBase() {
    /* XP2 assembly
    0x2d6e840: push   r15
    0x2d6e842: push   r14
    0x2d6e844: push   rbx
    0x2d6e845: mov    r14,rdi
    0x2d6e848: mov    rax,QWORD PTR [rip+0xdab389]        # 3b19bd8 <vtable for GameCore::WorldBuilder::Player::CommandInitializeBase+0x216b8>
    0x2d6e84f: add    rax,0x10
    0x2d6e853: mov    QWORD PTR [r14],rax
    0x2d6e856: lea    rbx,[r14+0x28]
    0x2d6e85a: mov    r15,0xffffffffffffffd0
    0x2d6e861: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d6e870: mov    rdi,rbx
    0x2d6e873: call   1f125f0 <GameCore::WorldBuilder::Player::CommandInitializeBase::State::~State()@plt>
    0x2d6e878: add    rbx,0xffffffffffffffe8
    0x2d6e87c: add    r15,0x18
    0x2d6e880: jne    2d6e870
    0x2d6e882: mov    rdi,r14
    0x2d6e885: pop    rbx
    0x2d6e886: pop    r14
    0x2d6e888: pop    r15
    0x2d6e88a: jmp    1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    */
    throw "TODO: reconstruct 0x2d6e840";
}
// XP2 pending 0x2d6c970
GameCore::WorldBuilder::Player::CommandInitializeBase::CommandInitializeBase(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6c970: push   r15
    0x2d6c972: push   r14
    0x2d6c974: push   r12
    0x2d6c976: push   rbx
    0x2d6c977: push   rax
    0x2d6c978: mov    r15,rdi
    0x2d6c97b: call   1eda910 <GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes)@plt>
    0x2d6c980: mov    rax,QWORD PTR [rip+0xdad251]        # 3b19bd8 <vtable for GameCore::WorldBuilder::Player::CommandInitializeBase+0x216b8>
    0x2d6c987: add    rax,0x10
    0x2d6c98b: mov    QWORD PTR [r15],rax
    0x2d6c98e: lea    rbx,[r15-0x8]
    0x2d6c992: xor    r12d,r12d
    0x2d6c995: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d6c9a0: lea    r14,[rbx+0x18]
    0x2d6c9a4: mov    rdi,r14
    0x2d6c9a7: call   1e831f0 <GameCore::WorldBuilder::Player::CommandInitializeBase::State::State()@plt>
    0x2d6c9ac: add    r12,0xffffffffffffffe8
    0x2d6c9b0: mov    rbx,r14
    0x2d6c9b3: cmp    r12,0xffffffffffffffd0
    0x2d6c9b7: jne    2d6c9a0
    0x2d6c9b9: xor    esi,esi
    0x2d6c9bb: mov    rdi,r15
    0x2d6c9be: call   1f60280 <GameCore::WorldBuilder::Player::CommandInitializeBase::CopyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States)@plt>
    0x2d6c9c3: add    rsp,0x8
    0x2d6c9c7: pop    rbx
    0x2d6c9c8: pop    r12
    0x2d6c9ca: pop    r14
    0x2d6c9cc: pop    r15
    0x2d6c9ce: ret
    0x2d6c9cf: mov    r14,rax
    0x2d6c9d2: lea    rbx,[r15+0x28]
    0x2d6c9d6: mov    r12,0xffffffffffffffd0
    0x2d6c9dd: nop    DWORD PTR [rax]
    0x2d6c9e0: mov    rdi,rbx
    0x2d6c9e3: call   1f125f0 <GameCore::WorldBuilder::Player::CommandInitializeBase::State::~State()@plt>
    0x2d6c9e8: add    rbx,0xffffffffffffffe8
    0x2d6c9ec: add    r12,0x18
    0x2d6c9f0: jne    2d6c9e0
    0x2d6c9f2: jmp    2d6ca12
    0x2d6c9f4: mov    r14,rax
    0x2d6c9f7: test   r12,r12
    0x2d6c9fa: je     2d6ca12
    0x2d6c9fc: nop    DWORD PTR [rax+0x0]
    0x2d6ca00: mov    rdi,rbx
    0x2d6ca03: call   1f125f0 <GameCore::WorldBuilder::Player::CommandInitializeBase::State::~State()@plt>
    0x2d6ca08: add    rbx,0xffffffffffffffe8
    0x2d6ca0c: add    r12,0x18
    0x2d6ca10: jne    2d6ca00
    0x2d6ca12: mov    rdi,r15
    0x2d6ca15: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6ca1a: mov    rdi,r14
    0x2d6ca1d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6c970";
}
// XP2 pending 0x2d6cb50
void GameCore::WorldBuilder::Player::CommandInitializeBase::Close() {
    /* XP2 assembly
    0x2d6cb50: mov    esi,0x1
    0x2d6cb55: jmp    1f60280 <GameCore::WorldBuilder::Player::CommandInitializeBase::CopyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States)@plt>
    */
    throw "TODO: reconstruct 0x2d6cb50";
}
// XP2 pending 0x2d6ca30
void GameCore::WorldBuilder::Player::CommandInitializeBase::CopyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States eState) {
    /* XP2 assembly
    0x2d6ca30: push   rbp
    0x2d6ca31: push   r15
    0x2d6ca33: push   r14
    0x2d6ca35: push   rbx
    0x2d6ca36: push   rax
    0x2d6ca37: mov    r14d,esi
    0x2d6ca3a: mov    rbx,rdi
    0x2d6ca3d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6ca42: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6ca45: mov    rdi,rax
    0x2d6ca48: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6ca4d: test   al,al
    0x2d6ca4f: je     2d6caab
    0x2d6ca51: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6ca56: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6ca59: mov    rdi,rax
    0x2d6ca5c: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6ca61: mov    r15,rax
    0x2d6ca64: mov    rdi,r15
    0x2d6ca67: call   1fb9118 <GameCore::Configuration::Player::Instance::GetSlotStatus() const@plt>
    0x2d6ca6c: mov    ecx,r14d
    0x2d6ca6f: lea    rbp,[rcx+rcx*2]
    0x2d6ca73: mov    DWORD PTR [rbx+rbp*8+0x10],eax
    0x2d6ca77: xor    esi,esi
    0x2d6ca79: mov    rdi,r15
    0x2d6ca7c: call   1fb94b8 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const@plt>
    0x2d6ca81: lea    rdi,[rbx+rbp*8]
    0x2d6ca85: add    rdi,0x18
    0x2d6ca89: mov    rsi,rax
    0x2d6ca8c: call   1ede330 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(char const*)@plt>
    0x2d6ca91: xor    esi,esi
    0x2d6ca93: mov    rdi,r15
    0x2d6ca96: call   1fb8f28 <GameCore::Configuration::Player::Instance::GetCivilizationTypeName(bool) const@plt>
    0x2d6ca9b: lea    rdi,[rbx+rbp*8]
    0x2d6ca9f: add    rdi,0x20
    0x2d6caa3: mov    rsi,rax
    0x2d6caa6: call   1ede330 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(char const*)@plt>
    0x2d6caab: add    rsp,0x8
    0x2d6caaf: pop    rbx
    0x2d6cab0: pop    r14
    0x2d6cab2: pop    r15
    0x2d6cab4: pop    rbp
    0x2d6cab5: ret
    */
    throw "TODO: reconstruct 0x2d6ca30";
}
// XP2 pending 0x2d6cac0
void GameCore::WorldBuilder::Player::CommandInitializeBase::ApplyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States eState) {
    /* XP2 assembly
    0x2d6cac0: push   rbp
    0x2d6cac1: push   r15
    0x2d6cac3: push   r14
    0x2d6cac5: push   rbx
    0x2d6cac6: push   rax
    0x2d6cac7: mov    r14d,esi
    0x2d6caca: mov    rbx,rdi
    0x2d6cacd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cad2: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cad5: mov    rdi,rax
    0x2d6cad8: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6cadd: test   al,al
    0x2d6cadf: je     2d6cb41
    0x2d6cae1: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6cae6: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cae9: mov    rdi,rax
    0x2d6caec: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6caf1: mov    r15,rax
    0x2d6caf4: mov    eax,r14d
    0x2d6caf7: lea    rbp,[rax+rax*2]
    0x2d6cafb: mov    esi,DWORD PTR [rbx+rbp*8+0x10]
    0x2d6caff: mov    rdi,r15
    0x2d6cb02: call   1fb29c0 <GameCore::Configuration::Player::Instance::SetSlotStatus(GameCore::SlotStatus)@plt>
    0x2d6cb07: lea    rdi,[rbx+rbp*8]
    0x2d6cb0b: add    rdi,0x18
    0x2d6cb0f: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d6cb14: mov    rdi,r15
    0x2d6cb17: mov    rsi,rax
    0x2d6cb1a: call   1ef6750 <GameCore::Configuration::Player::Instance::SetLeaderTypeName(char const*)@plt>
    0x2d6cb1f: lea    rdi,[rbx+rbp*8]
    0x2d6cb23: add    rdi,0x20
    0x2d6cb27: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d6cb2c: mov    rdi,r15
    0x2d6cb2f: mov    rsi,rax
    0x2d6cb32: add    rsp,0x8
    0x2d6cb36: pop    rbx
    0x2d6cb37: pop    r14
    0x2d6cb39: pop    r15
    0x2d6cb3b: pop    rbp
    0x2d6cb3c: jmp    1f831d0 <GameCore::Configuration::Player::Instance::SetCivilizationTypeName(char const*)@plt>
    0x2d6cb41: add    rsp,0x8
    0x2d6cb45: pop    rbx
    0x2d6cb46: pop    r14
    0x2d6cb48: pop    r15
    0x2d6cb4a: pop    rbp
    0x2d6cb4b: ret
    */
    throw "TODO: reconstruct 0x2d6cac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandInitializeBase::State
// XP2 pending 0x2d6e690
GameCore::WorldBuilder::Player::CommandInitializeBase::State::State() {
    /* XP2 assembly
    0x2d6e690: push   r14
    0x2d6e692: push   rbx
    0x2d6e693: push   rax
    0x2d6e694: mov    rbx,rdi
    0x2d6e697: lea    r14,[rbx+0x8]
    0x2d6e69b: mov    rdi,r14
    0x2d6e69e: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d6e6a3: add    rbx,0x10
    0x2d6e6a7: mov    rdi,rbx
    0x2d6e6aa: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d6e6af: add    rsp,0x8
    0x2d6e6b3: pop    rbx
    0x2d6e6b4: pop    r14
    0x2d6e6b6: ret
    0x2d6e6b7: mov    rbx,rax
    0x2d6e6ba: mov    rdi,r14
    0x2d6e6bd: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6e6c2: mov    rdi,rbx
    0x2d6e6c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6e690";
}
// XP2 pending 0x2d6e6d0
GameCore::WorldBuilder::Player::CommandInitializeBase::State::~State() {
    /* XP2 assembly
    0x2d6e6d0: push   rbx
    0x2d6e6d1: mov    rbx,rdi
    0x2d6e6d4: lea    rdi,[rbx+0x10]
    0x2d6e6d8: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6e6dd: add    rbx,0x8
    0x2d6e6e1: mov    rdi,rbx
    0x2d6e6e4: pop    rbx
    0x2d6e6e5: jmp    1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2d6e6d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandSetCivic
// XP2 pending 0x2d6e950
GameCore::WorldBuilder::Player::CommandSetCivic::~CommandSetCivic() {
    /* XP2 assembly
    0x2d6e950: push   rbx
    0x2d6e951: mov    rbx,rdi
    0x2d6e954: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6e959: mov    rdi,rbx
    0x2d6e95c: pop    rbx
    0x2d6e95d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d6e950";
}
// XP2 pending 0x2d6e970
uint GameCore::WorldBuilder::Player::CommandSetCivic::GetType() const {
    /* XP2 assembly
    0x2d6e970: mov    eax,0xf543f566
    0x2d6e975: ret
    */
    throw "TODO: reconstruct 0x2d6e970";
}
// XP2 pending 0x2d6d5a0
GameCore::WorldBuilder::Player::CommandSetCivic::CommandSetCivic(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eType, int iProgress) {
    /* XP2 assembly
    0x2d6d5a0: push   rbp
    0x2d6d5a1: push   r14
    0x2d6d5a3: push   rbx
    0x2d6d5a4: mov    r14d,ecx
    0x2d6d5a7: mov    ebp,edx
    0x2d6d5a9: mov    rbx,rdi
    0x2d6d5ac: call   1eda910 <GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes)@plt>
    0x2d6d5b1: mov    rax,QWORD PTR [rip+0xda2260]        # 3b0f818 <vtable for GameCore::WorldBuilder::Player::CommandSetCivic+0x170d0>
    0x2d6d5b8: add    rax,0x10
    0x2d6d5bc: mov    QWORD PTR [rbx],rax
    0x2d6d5bf: mov    DWORD PTR [rbx+0xc],ebp
    0x2d6d5c2: mov    DWORD PTR [rbx+0x10],r14d
    0x2d6d5c6: cmp    ebp,0xffffffff
    0x2d6d5c9: je     2d6d5fe
    0x2d6d5cb: mov    rdi,rbx
    0x2d6d5ce: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d5d3: test   rax,rax
    0x2d6d5d6: je     2d6d5fe
    0x2d6d5d8: mov    rdi,rax
    0x2d6d5db: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2d6d5e0: mov    rdi,rax
    0x2d6d5e3: mov    esi,ebp
    0x2d6d5e5: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x2d6d5ea: test   al,al
    0x2d6d5ec: je     2d6d5f7
    0x2d6d5ee: mov    DWORD PTR [rbx+0x14],0x64
    0x2d6d5f5: jmp    2d6d5fe
    0x2d6d5f7: mov    DWORD PTR [rbx+0x14],0xffffffff
    0x2d6d5fe: pop    rbx
    0x2d6d5ff: pop    r14
    0x2d6d601: pop    rbp
    0x2d6d602: ret
    0x2d6d603: mov    rbp,rax
    0x2d6d606: mov    rdi,rbx
    0x2d6d609: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6d60e: mov    rdi,rbp
    0x2d6d611: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6d5a0";
}
// XP2 pending 0x2d6d620
const char * GameCore::WorldBuilder::Player::CommandSetCivic::GetName() const {
    /* XP2 assembly
    0x2d6d620: lea    rax,[rip+0x21eee8]        # 2f8c50f <rapidjson::internal::Pow10(int)::e+0x9ff>
    0x2d6d627: ret
    */
    throw "TODO: reconstruct 0x2d6d620";
}
// XP2 pending 0x2d6d730
bool GameCore::WorldBuilder::Player::CommandSetCivic::CanUndo() const {
    /* XP2 assembly
    0x2d6d730: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6d730";
}
// XP2 pending 0x2d6d740
bool GameCore::WorldBuilder::Player::CommandSetCivic::Undo() {
    /* XP2 assembly
    0x2d6d740: push   rbx
    0x2d6d741: mov    rbx,rdi
    0x2d6d744: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d749: test   rax,rax
    0x2d6d74c: je     2d6d77c
    0x2d6d74e: mov    rdi,rax
    0x2d6d751: call   1ebd660 <GameCore::Player::Instance::EditCulture()@plt>
    0x2d6d756: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d759: xor    edx,edx
    0x2d6d75b: cmp    DWORD PTR [rbx+0x14],0x0
    0x2d6d75f: setns  dl
    0x2d6d762: mov    rdi,rax
    0x2d6d765: call   1fb9668 <GameCore::Player::Culture::SetCivic(GameCore::CivicTypes, bool)@plt>
    0x2d6d76a: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d76d: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d770: mov    edx,DWORD PTR [rbx+0x14]
    0x2d6d773: call   1f9c360 <GameCore::WorldBuilder::Player::Manager::OnPlayerCivicEdited(GameCore::PlayerTypes, GameCore::CivicTypes, int)@plt>
    0x2d6d778: mov    al,0x1
    0x2d6d77a: jmp    2d6d77e
    0x2d6d77c: xor    eax,eax
    0x2d6d77e: pop    rbx
    0x2d6d77f: ret
    */
    throw "TODO: reconstruct 0x2d6d740";
}
// XP2 pending 0x2d6d630
bool GameCore::WorldBuilder::Player::CommandSetCivic::CanRedo() const {
    /* XP2 assembly
    0x2d6d630: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6d630";
}
// XP2 pending 0x2d6d640
bool GameCore::WorldBuilder::Player::CommandSetCivic::Redo() {
    /* XP2 assembly
    0x2d6d640: push   rbx
    0x2d6d641: mov    rbx,rdi
    0x2d6d644: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d649: test   rax,rax
    0x2d6d64c: je     2d6d67c
    0x2d6d64e: mov    rdi,rax
    0x2d6d651: call   1ebd660 <GameCore::Player::Instance::EditCulture()@plt>
    0x2d6d656: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d659: xor    edx,edx
    0x2d6d65b: cmp    DWORD PTR [rbx+0x10],0x0
    0x2d6d65f: setns  dl
    0x2d6d662: mov    rdi,rax
    0x2d6d665: call   1fb9668 <GameCore::Player::Culture::SetCivic(GameCore::CivicTypes, bool)@plt>
    0x2d6d66a: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d66d: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d670: mov    edx,DWORD PTR [rbx+0x10]
    0x2d6d673: call   1f9c360 <GameCore::WorldBuilder::Player::Manager::OnPlayerCivicEdited(GameCore::PlayerTypes, GameCore::CivicTypes, int)@plt>
    0x2d6d678: mov    al,0x1
    0x2d6d67a: jmp    2d6d67e
    0x2d6d67c: xor    eax,eax
    0x2d6d67e: pop    rbx
    0x2d6d67f: ret
    */
    throw "TODO: reconstruct 0x2d6d640";
}
// XP2 pending 0x2d6d780
bool GameCore::WorldBuilder::Player::CommandSetCivic::IsValid() const {
    /* XP2 assembly
    0x2d6d780: push   rbx
    0x2d6d781: mov    rbx,rdi
    0x2d6d784: cmp    DWORD PTR [rbx+0xc],0xffffffff
    0x2d6d788: je     2d6d7a0
    0x2d6d78a: mov    rdi,rbx
    0x2d6d78d: call   1e7ec80 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayer() const@plt>
    0x2d6d792: test   al,al
    0x2d6d794: je     2d6d7a0
    0x2d6d796: mov    ecx,DWORD PTR [rbx+0x10]
    0x2d6d799: mov    al,0x1
    0x2d6d79b: cmp    ecx,DWORD PTR [rbx+0x14]
    0x2d6d79e: jne    2d6d7a2
    0x2d6d7a0: xor    eax,eax
    0x2d6d7a2: pop    rbx
    0x2d6d7a3: ret
    */
    throw "TODO: reconstruct 0x2d6d780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandSetEra
// XP2 pending 0x2d6e8f0
GameCore::WorldBuilder::Player::CommandSetEra::~CommandSetEra() {
    /* XP2 assembly
    0x2d6e8f0: push   rbx
    0x2d6e8f1: mov    rbx,rdi
    0x2d6e8f4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6e8f9: mov    rdi,rbx
    0x2d6e8fc: pop    rbx
    0x2d6e8fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d6e8f0";
}
// XP2 pending 0x2d6e910
uint GameCore::WorldBuilder::Player::CommandSetEra::GetType() const {
    /* XP2 assembly
    0x2d6e910: mov    eax,0x764958a7
    0x2d6e915: ret
    */
    throw "TODO: reconstruct 0x2d6e910";
}
// XP2 pending 0x2d6d1f0
GameCore::WorldBuilder::Player::CommandSetEra::CommandSetEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eType) {
    /* XP2 assembly
    0x2d6d1f0: push   rbp
    0x2d6d1f1: push   r14
    0x2d6d1f3: push   rbx
    0x2d6d1f4: mov    ebp,edx
    0x2d6d1f6: mov    rbx,rdi
    0x2d6d1f9: call   1eda910 <GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes)@plt>
    0x2d6d1fe: mov    rax,QWORD PTR [rip+0xdaafb3]        # 3b181b8 <vtable for GameCore::WorldBuilder::Player::CommandSetEra+0x1fb20>
    0x2d6d205: add    rax,0x10
    0x2d6d209: mov    QWORD PTR [rbx],rax
    0x2d6d20c: mov    DWORD PTR [rbx+0xc],ebp
    0x2d6d20f: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6d214: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6d217: mov    rdi,rax
    0x2d6d21a: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6d21f: mov    rdi,rax
    0x2d6d222: call   1f094c0 <GameCore::Configuration::Player::Instance::GetStartingEraTypeID() const@plt>
    0x2d6d227: test   eax,eax
    0x2d6d229: jne    2d6d256
    0x2d6d22b: mov    rdi,rbx
    0x2d6d22e: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d233: test   rax,rax
    0x2d6d236: je     2d6d251
    0x2d6d238: mov    rdi,rax
    0x2d6d23b: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x2d6d240: mov    rdi,rax
    0x2d6d243: call   1fb8d70 <GameCore::Player::Eras::GetEra() const@plt>
    0x2d6d248: mov    edi,eax
    0x2d6d24a: call   1f01510 <GameCore::Types::GetHash(GameCore::EraTypes)@plt>
    0x2d6d24f: jmp    2d6d256
    0x2d6d251: mov    eax,0xffffffff
    0x2d6d256: mov    DWORD PTR [rbx+0x10],eax
    0x2d6d259: pop    rbx
    0x2d6d25a: pop    r14
    0x2d6d25c: pop    rbp
    0x2d6d25d: ret
    0x2d6d25e: jmp    2d6d262
    0x2d6d260: jmp    2d6d262
    0x2d6d262: mov    r14,rax
    0x2d6d265: mov    rdi,rbx
    0x2d6d268: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6d26d: mov    rdi,r14
    0x2d6d270: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6d1f0";
}
// XP2 pending 0x2d6d280
const char * GameCore::WorldBuilder::Player::CommandSetEra::GetName() const {
    /* XP2 assembly
    0x2d6d280: lea    rax,[rip+0x21f269]        # 2f8c4f0 <rapidjson::internal::Pow10(int)::e+0x9e0>
    0x2d6d287: ret
    */
    throw "TODO: reconstruct 0x2d6d280";
}
// XP2 pending 0x2d6d310
bool GameCore::WorldBuilder::Player::CommandSetEra::CanUndo() const {
    /* XP2 assembly
    0x2d6d310: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6d310";
}
// XP2 pending 0x2d6d320
bool GameCore::WorldBuilder::Player::CommandSetEra::Undo() {
    /* XP2 assembly
    0x2d6d320: push   rbp
    0x2d6d321: push   r14
    0x2d6d323: push   rbx
    0x2d6d324: mov    rbx,rdi
    0x2d6d327: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6d32c: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6d32f: mov    rdi,rax
    0x2d6d332: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6d337: mov    rbp,rax
    0x2d6d33a: mov    edi,DWORD PTR [rbx+0x10]
    0x2d6d33d: call   1f643e0 <GameCore::WorldBuilder::Player::GetConfigEraTypeName(GameCore::EraTypes)@plt>
    0x2d6d342: mov    rdi,rbp
    0x2d6d345: mov    rsi,rax
    0x2d6d348: call   1e7ade0 <GameCore::Configuration::Player::Instance::SetStartingEraTypeName(char const*)@plt>
    0x2d6d34d: mov    rdi,rbx
    0x2d6d350: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d355: mov    r14,rax
    0x2d6d358: test   r14,r14
    0x2d6d35b: je     2d6d37e
    0x2d6d35d: mov    edi,DWORD PTR [rbx+0x10]
    0x2d6d360: call   1f033d0 <GameCore::Types::GetIndex(GameCore::EraTypes)@plt>
    0x2d6d365: mov    ebp,eax
    0x2d6d367: cmp    ebp,0xffffffff
    0x2d6d36a: je     2d6d37e
    0x2d6d36c: mov    rdi,r14
    0x2d6d36f: call   1f2e470 <GameCore::Player::Instance::EditEras()@plt>
    0x2d6d374: mov    rdi,rax
    0x2d6d377: mov    esi,ebp
    0x2d6d379: call   1ebf9c0 <GameCore::Player::Eras::SetEra(GameCore::EraTypes)@plt>
    0x2d6d37e: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d381: call   1e8d050 <GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes)@plt>
    0x2d6d386: xor    eax,eax
    0x2d6d388: pop    rbx
    0x2d6d389: pop    r14
    0x2d6d38b: pop    rbp
    0x2d6d38c: ret
    */
    throw "TODO: reconstruct 0x2d6d320";
}
// XP2 pending 0x2d6d290
bool GameCore::WorldBuilder::Player::CommandSetEra::CanRedo() const {
    /* XP2 assembly
    0x2d6d290: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6d290";
}
// XP2 pending 0x2d6d2a0
bool GameCore::WorldBuilder::Player::CommandSetEra::Redo() {
    /* XP2 assembly
    0x2d6d2a0: push   rbp
    0x2d6d2a1: push   r14
    0x2d6d2a3: push   rbx
    0x2d6d2a4: mov    rbx,rdi
    0x2d6d2a7: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6d2ac: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6d2af: mov    rdi,rax
    0x2d6d2b2: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6d2b7: mov    rbp,rax
    0x2d6d2ba: mov    edi,DWORD PTR [rbx+0xc]
    0x2d6d2bd: call   1f643e0 <GameCore::WorldBuilder::Player::GetConfigEraTypeName(GameCore::EraTypes)@plt>
    0x2d6d2c2: mov    rdi,rbp
    0x2d6d2c5: mov    rsi,rax
    0x2d6d2c8: call   1e7ade0 <GameCore::Configuration::Player::Instance::SetStartingEraTypeName(char const*)@plt>
    0x2d6d2cd: mov    rdi,rbx
    0x2d6d2d0: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d2d5: mov    r14,rax
    0x2d6d2d8: test   r14,r14
    0x2d6d2db: je     2d6d2fe
    0x2d6d2dd: mov    edi,DWORD PTR [rbx+0xc]
    0x2d6d2e0: call   1f033d0 <GameCore::Types::GetIndex(GameCore::EraTypes)@plt>
    0x2d6d2e5: mov    ebp,eax
    0x2d6d2e7: cmp    ebp,0xffffffff
    0x2d6d2ea: je     2d6d2fe
    0x2d6d2ec: mov    rdi,r14
    0x2d6d2ef: call   1f2e470 <GameCore::Player::Instance::EditEras()@plt>
    0x2d6d2f4: mov    rdi,rax
    0x2d6d2f7: mov    esi,ebp
    0x2d6d2f9: call   1ebf9c0 <GameCore::Player::Eras::SetEra(GameCore::EraTypes)@plt>
    0x2d6d2fe: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d301: call   1e8d050 <GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes)@plt>
    0x2d6d306: mov    al,0x1
    0x2d6d308: pop    rbx
    0x2d6d309: pop    r14
    0x2d6d30b: pop    rbp
    0x2d6d30c: ret
    */
    throw "TODO: reconstruct 0x2d6d2a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandSetFaith
// XP2 pending 0x2d6e9b0
GameCore::WorldBuilder::Player::CommandSetFaith::~CommandSetFaith() {
    /* XP2 assembly
    0x2d6e9b0: push   rbx
    0x2d6e9b1: mov    rbx,rdi
    0x2d6e9b4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6e9b9: mov    rdi,rbx
    0x2d6e9bc: pop    rbx
    0x2d6e9bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d6e9b0";
}
// XP2 pending 0x2d6e9d0
uint GameCore::WorldBuilder::Player::CommandSetFaith::GetType() const {
    /* XP2 assembly
    0x2d6e9d0: mov    eax,0xbbec9e
    0x2d6e9d5: ret
    */
    throw "TODO: reconstruct 0x2d6e9d0";
}
// XP2 pending 0x2d6d920
GameCore::WorldBuilder::Player::CommandSetFaith::CommandSetFaith(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount) {
    /* XP2 assembly
    0x2d6d920: push   r14
    0x2d6d922: push   rbx
    0x2d6d923: push   rax
    0x2d6d924: mov    r14,rdx
    0x2d6d927: mov    rbx,rdi
    0x2d6d92a: call   1eda910 <GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes)@plt>
    0x2d6d92f: mov    rax,QWORD PTR [rip+0xdacf32]        # 3b1a868 <vtable for GameCore::WorldBuilder::Player::CommandSetFaith+0x22070>
    0x2d6d936: add    rax,0x10
    0x2d6d93a: mov    QWORD PTR [rbx],rax
    0x2d6d93d: lea    rdi,[rbx+0xc]
    0x2d6d941: mov    rsi,r14
    0x2d6d944: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6d949: lea    r14,[rbx+0x10]
    0x2d6d94d: mov    rdi,r14
    0x2d6d950: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2d6d955: mov    rdi,rbx
    0x2d6d958: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d95d: test   rax,rax
    0x2d6d960: je     2d6d980
    0x2d6d962: mov    rdi,rax
    0x2d6d965: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2d6d96a: mov    rdi,rsp
    0x2d6d96d: mov    rsi,rax
    0x2d6d970: call   1fb9728 <GameCore::Player::Religion::GetFaithBalance() const@plt>
    0x2d6d975: mov    rsi,rsp
    0x2d6d978: mov    rdi,r14
    0x2d6d97b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2d6d980: add    rsp,0x8
    0x2d6d984: pop    rbx
    0x2d6d985: pop    r14
    0x2d6d987: ret
    0x2d6d988: jmp    2d6d98c
    0x2d6d98a: jmp    2d6d98c
    0x2d6d98c: mov    r14,rax
    0x2d6d98f: mov    rdi,rbx
    0x2d6d992: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6d997: mov    rdi,r14
    0x2d6d99a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6d920";
}
// XP2 pending 0x2d6d9a0
const char * GameCore::WorldBuilder::Player::CommandSetFaith::GetName() const {
    /* XP2 assembly
    0x2d6d9a0: lea    rax,[rip+0x21eb79]        # 2f8c520 <rapidjson::internal::Pow10(int)::e+0xa10>
    0x2d6d9a7: ret
    */
    throw "TODO: reconstruct 0x2d6d9a0";
}
// XP2 pending 0x2d6da20
bool GameCore::WorldBuilder::Player::CommandSetFaith::CanUndo() const {
    /* XP2 assembly
    0x2d6da20: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6da20";
}
// XP2 pending 0x2d6da30
bool GameCore::WorldBuilder::Player::CommandSetFaith::Undo() {
    /* XP2 assembly
    0x2d6da30: push   r15
    0x2d6da32: push   r14
    0x2d6da34: push   rbx
    0x2d6da35: sub    rsp,0x10
    0x2d6da39: mov    rbx,rdi
    0x2d6da3c: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6da41: test   rax,rax
    0x2d6da44: je     2d6da79
    0x2d6da46: mov    rdi,rax
    0x2d6da49: call   1e6e590 <GameCore::Player::Instance::EditReligion()@plt>
    0x2d6da4e: mov    r14,rax
    0x2d6da51: lea    rsi,[rbx+0x10]
    0x2d6da55: lea    r15,[rsp+0x8]
    0x2d6da5a: mov    rdi,r15
    0x2d6da5d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6da62: mov    rdi,r14
    0x2d6da65: mov    rsi,r15
    0x2d6da68: call   1fb9100 <GameCore::Player::Religion::SetFaithBalance(FixedPointT<8u>)@plt>
    0x2d6da6d: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6da70: call   1e8d050 <GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes)@plt>
    0x2d6da75: mov    al,0x1
    0x2d6da77: jmp    2d6da7b
    0x2d6da79: xor    eax,eax
    0x2d6da7b: add    rsp,0x10
    0x2d6da7f: pop    rbx
    0x2d6da80: pop    r14
    0x2d6da82: pop    r15
    0x2d6da84: ret
    */
    throw "TODO: reconstruct 0x2d6da30";
}
// XP2 pending 0x2d6d9b0
bool GameCore::WorldBuilder::Player::CommandSetFaith::CanRedo() const {
    /* XP2 assembly
    0x2d6d9b0: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6d9b0";
}
// XP2 pending 0x2d6d9c0
bool GameCore::WorldBuilder::Player::CommandSetFaith::Redo() {
    /* XP2 assembly
    0x2d6d9c0: push   r15
    0x2d6d9c2: push   r14
    0x2d6d9c4: push   rbx
    0x2d6d9c5: sub    rsp,0x10
    0x2d6d9c9: mov    rbx,rdi
    0x2d6d9cc: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d9d1: test   rax,rax
    0x2d6d9d4: je     2d6da09
    0x2d6d9d6: mov    rdi,rax
    0x2d6d9d9: call   1e6e590 <GameCore::Player::Instance::EditReligion()@plt>
    0x2d6d9de: mov    r14,rax
    0x2d6d9e1: lea    rsi,[rbx+0xc]
    0x2d6d9e5: lea    r15,[rsp+0x8]
    0x2d6d9ea: mov    rdi,r15
    0x2d6d9ed: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6d9f2: mov    rdi,r14
    0x2d6d9f5: mov    rsi,r15
    0x2d6d9f8: call   1fb9100 <GameCore::Player::Religion::SetFaithBalance(FixedPointT<8u>)@plt>
    0x2d6d9fd: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6da00: call   1e8d050 <GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes)@plt>
    0x2d6da05: mov    al,0x1
    0x2d6da07: jmp    2d6da0b
    0x2d6da09: xor    eax,eax
    0x2d6da0b: add    rsp,0x10
    0x2d6da0f: pop    rbx
    0x2d6da10: pop    r14
    0x2d6da12: pop    r15
    0x2d6da14: ret
    */
    throw "TODO: reconstruct 0x2d6d9c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandSetGold
// XP2 pending 0x2d6e980
GameCore::WorldBuilder::Player::CommandSetGold::~CommandSetGold() {
    /* XP2 assembly
    0x2d6e980: push   rbx
    0x2d6e981: mov    rbx,rdi
    0x2d6e984: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6e989: mov    rdi,rbx
    0x2d6e98c: pop    rbx
    0x2d6e98d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d6e980";
}
// XP2 pending 0x2d6e9a0
uint GameCore::WorldBuilder::Player::CommandSetGold::GetType() const {
    /* XP2 assembly
    0x2d6e9a0: mov    eax,0x690e3026
    0x2d6e9a5: ret
    */
    throw "TODO: reconstruct 0x2d6e9a0";
}
// XP2 pending 0x2d6d7b0
GameCore::WorldBuilder::Player::CommandSetGold::CommandSetGold(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount) {
    /* XP2 assembly
    0x2d6d7b0: push   r14
    0x2d6d7b2: push   rbx
    0x2d6d7b3: push   rax
    0x2d6d7b4: mov    r14,rdx
    0x2d6d7b7: mov    rbx,rdi
    0x2d6d7ba: call   1eda910 <GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes)@plt>
    0x2d6d7bf: mov    rax,QWORD PTR [rip+0xdac30a]        # 3b19ad0 <vtable for GameCore::WorldBuilder::Player::CommandSetGold+0x21330>
    0x2d6d7c6: add    rax,0x10
    0x2d6d7ca: mov    QWORD PTR [rbx],rax
    0x2d6d7cd: lea    rdi,[rbx+0xc]
    0x2d6d7d1: mov    rsi,r14
    0x2d6d7d4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6d7d9: lea    r14,[rbx+0x10]
    0x2d6d7dd: mov    rdi,r14
    0x2d6d7e0: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2d6d7e5: mov    rdi,rbx
    0x2d6d7e8: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d7ed: test   rax,rax
    0x2d6d7f0: je     2d6d810
    0x2d6d7f2: mov    rdi,rax
    0x2d6d7f5: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2d6d7fa: mov    rdi,rsp
    0x2d6d7fd: mov    rsi,rax
    0x2d6d800: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x2d6d805: mov    rsi,rsp
    0x2d6d808: mov    rdi,r14
    0x2d6d80b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2d6d810: add    rsp,0x8
    0x2d6d814: pop    rbx
    0x2d6d815: pop    r14
    0x2d6d817: ret
    0x2d6d818: jmp    2d6d81c
    0x2d6d81a: jmp    2d6d81c
    0x2d6d81c: mov    r14,rax
    0x2d6d81f: mov    rdi,rbx
    0x2d6d822: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6d827: mov    rdi,r14
    0x2d6d82a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6d7b0";
}
// XP2 pending 0x2d6d830
const char * GameCore::WorldBuilder::Player::CommandSetGold::GetName() const {
    /* XP2 assembly
    0x2d6d830: lea    rax,[rip+0x21ece9]        # 2f8c520 <rapidjson::internal::Pow10(int)::e+0xa10>
    0x2d6d837: ret
    */
    throw "TODO: reconstruct 0x2d6d830";
}
// XP2 pending 0x2d6d8b0
bool GameCore::WorldBuilder::Player::CommandSetGold::CanUndo() const {
    /* XP2 assembly
    0x2d6d8b0: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6d8b0";
}
// XP2 pending 0x2d6d8c0
bool GameCore::WorldBuilder::Player::CommandSetGold::Undo() {
    /* XP2 assembly
    0x2d6d8c0: push   r15
    0x2d6d8c2: push   r14
    0x2d6d8c4: push   rbx
    0x2d6d8c5: sub    rsp,0x10
    0x2d6d8c9: mov    rbx,rdi
    0x2d6d8cc: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d8d1: test   rax,rax
    0x2d6d8d4: je     2d6d909
    0x2d6d8d6: mov    rdi,rax
    0x2d6d8d9: call   1f48ff0 <GameCore::Player::Instance::EditTreasury()@plt>
    0x2d6d8de: mov    r14,rax
    0x2d6d8e1: lea    rsi,[rbx+0x10]
    0x2d6d8e5: lea    r15,[rsp+0x8]
    0x2d6d8ea: mov    rdi,r15
    0x2d6d8ed: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6d8f2: mov    rdi,r14
    0x2d6d8f5: mov    rsi,r15
    0x2d6d8f8: call   1fb8930 <GameCore::Player::Treasury::SetGoldBalance(FixedPointT<8u>)@plt>
    0x2d6d8fd: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d900: call   1e8d050 <GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes)@plt>
    0x2d6d905: mov    al,0x1
    0x2d6d907: jmp    2d6d90b
    0x2d6d909: xor    eax,eax
    0x2d6d90b: add    rsp,0x10
    0x2d6d90f: pop    rbx
    0x2d6d910: pop    r14
    0x2d6d912: pop    r15
    0x2d6d914: ret
    */
    throw "TODO: reconstruct 0x2d6d8c0";
}
// XP2 pending 0x2d6d840
bool GameCore::WorldBuilder::Player::CommandSetGold::CanRedo() const {
    /* XP2 assembly
    0x2d6d840: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6d840";
}
// XP2 pending 0x2d6d850
bool GameCore::WorldBuilder::Player::CommandSetGold::Redo() {
    /* XP2 assembly
    0x2d6d850: push   r15
    0x2d6d852: push   r14
    0x2d6d854: push   rbx
    0x2d6d855: sub    rsp,0x10
    0x2d6d859: mov    rbx,rdi
    0x2d6d85c: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d861: test   rax,rax
    0x2d6d864: je     2d6d899
    0x2d6d866: mov    rdi,rax
    0x2d6d869: call   1f48ff0 <GameCore::Player::Instance::EditTreasury()@plt>
    0x2d6d86e: mov    r14,rax
    0x2d6d871: lea    rsi,[rbx+0xc]
    0x2d6d875: lea    r15,[rsp+0x8]
    0x2d6d87a: mov    rdi,r15
    0x2d6d87d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6d882: mov    rdi,r14
    0x2d6d885: mov    rsi,r15
    0x2d6d888: call   1fb8930 <GameCore::Player::Treasury::SetGoldBalance(FixedPointT<8u>)@plt>
    0x2d6d88d: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d890: call   1e8d050 <GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes)@plt>
    0x2d6d895: mov    al,0x1
    0x2d6d897: jmp    2d6d89b
    0x2d6d899: xor    eax,eax
    0x2d6d89b: add    rsp,0x10
    0x2d6d89f: pop    rbx
    0x2d6d8a0: pop    r14
    0x2d6d8a2: pop    r15
    0x2d6d8a4: ret
    */
    throw "TODO: reconstruct 0x2d6d850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandSetLeader
// XP2 pending 0x2d6e8c0
GameCore::WorldBuilder::Player::CommandSetLeader::~CommandSetLeader() {
    /* XP2 assembly
    0x2d6e8c0: push   rbx
    0x2d6e8c1: mov    rbx,rdi
    0x2d6e8c4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6e8c9: mov    rdi,rbx
    0x2d6e8cc: pop    rbx
    0x2d6e8cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d6e8c0";
}
// XP2 pending 0x2d6cfd0
GameCore::WorldBuilder::Player::CommandSetLeader::CommandSetLeader(GameCore::PlayerTypes ePlayer, GameCore::LeaderTypes eLeader, GameCore::CivilizationTypes eCiv, GameCore::CivilizationLevelTypes eCivLevel) {
    /* XP2 assembly
    0x2d6cfd0: push   rbp
    0x2d6cfd1: push   r15
    0x2d6cfd3: push   r14
    0x2d6cfd5: push   rbx
    0x2d6cfd6: push   rax
    0x2d6cfd7: mov    r14d,r8d
    0x2d6cfda: mov    r15d,ecx
    0x2d6cfdd: mov    ebx,edx
    0x2d6cfdf: mov    rbp,rdi
    0x2d6cfe2: call   1eda910 <GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes)@plt>
    0x2d6cfe7: mov    rax,QWORD PTR [rip+0xda6e1a]        # 3b13e08 <vtable for GameCore::WorldBuilder::Player::CommandSetLeader+0x1b7c8>
    0x2d6cfee: add    rax,0x10
    0x2d6cff2: mov    QWORD PTR [rbp+0x0],rax
    0x2d6cff6: mov    DWORD PTR [rbp+0xc],ebx
    0x2d6cff9: mov    DWORD PTR [rbp+0x10],r15d
    0x2d6cffd: mov    DWORD PTR [rbp+0x14],r14d
    0x2d6d001: add    rsp,0x8
    0x2d6d005: pop    rbx
    0x2d6d006: pop    r14
    0x2d6d008: pop    r15
    0x2d6d00a: pop    rbp
    0x2d6d00b: ret
    */
    throw "TODO: reconstruct 0x2d6cfd0";
}
// XP2 pending 0x2d6e8e0
uint GameCore::WorldBuilder::Player::CommandSetLeader::GetType() const {
    /* XP2 assembly
    0x2d6e8e0: mov    eax,0x1849697f
    0x2d6e8e5: ret
    */
    throw "TODO: reconstruct 0x2d6e8e0";
}
// XP2 pending 0x2d6d010
const char * GameCore::WorldBuilder::Player::CommandSetLeader::GetName() const {
    /* XP2 assembly
    0x2d6d010: lea    rax,[rip+0x21f4c7]        # 2f8c4de <rapidjson::internal::Pow10(int)::e+0x9ce>
    0x2d6d017: ret
    */
    throw "TODO: reconstruct 0x2d6d010";
}
// XP2 pending 0x2d6d1d0
bool GameCore::WorldBuilder::Player::CommandSetLeader::CanUndo() const {
    /* XP2 assembly
    0x2d6d1d0: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6d1d0";
}
// XP2 pending 0x2d6d1e0
bool GameCore::WorldBuilder::Player::CommandSetLeader::Undo() {
    /* XP2 assembly
    0x2d6d1e0: mov    rax,QWORD PTR [rdi]
    0x2d6d1e3: jmp    QWORD PTR [rax+0x38]
    */
    throw "TODO: reconstruct 0x2d6d1e0";
}
// XP2 pending 0x2d6d020
bool GameCore::WorldBuilder::Player::CommandSetLeader::CanRedo() const {
    /* XP2 assembly
    0x2d6d020: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6d020";
}
// XP2 pending 0x2d6d030
bool GameCore::WorldBuilder::Player::CommandSetLeader::Redo() {
    /* XP2 assembly
    0x2d6d030: push   rbp
    0x2d6d031: push   r15
    0x2d6d033: push   r14
    0x2d6d035: push   rbx
    0x2d6d036: push   rax
    0x2d6d037: mov    rbx,rdi
    0x2d6d03a: call   1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    0x2d6d03f: test   al,al
    0x2d6d041: je     2d6d138
    0x2d6d047: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6d04c: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6d04f: mov    rdi,rax
    0x2d6d052: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6d057: mov    rbp,rax
    0x2d6d05a: mov    rdi,rbp
    0x2d6d05d: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x2d6d062: mov    r14d,eax
    0x2d6d065: mov    rdi,rbp
    0x2d6d068: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2d6d06d: mov    r15d,eax
    0x2d6d070: mov    rdi,rbp
    0x2d6d073: call   1fb9160 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const@plt>
    0x2d6d078: mov    edi,DWORD PTR [rbx+0xc]
    0x2d6d07b: call   1e6d850 <GameCore::WorldBuilder::Player::GetConfigLeaderTypeName(GameCore::LeaderTypes)@plt>
    0x2d6d080: mov    rdi,rbp
    0x2d6d083: mov    rsi,rax
    0x2d6d086: call   1ef6750 <GameCore::Configuration::Player::Instance::SetLeaderTypeName(char const*)@plt>
    0x2d6d08b: mov    edi,DWORD PTR [rbx+0x10]
    0x2d6d08e: call   1e66560 <GameCore::WorldBuilder::Player::GetConfigCivilizationTypeName(GameCore::CivilizationTypes)@plt>
    0x2d6d093: mov    rdi,rbp
    0x2d6d096: mov    rsi,rax
    0x2d6d099: call   1f831d0 <GameCore::Configuration::Player::Instance::SetCivilizationTypeName(char const*)@plt>
    0x2d6d09e: mov    rdi,rbx
    0x2d6d0a1: call   1e7ec80 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayer() const@plt>
    0x2d6d0a6: test   al,al
    0x2d6d0a8: jne    2d6d0c9
    0x2d6d0aa: mov    eax,DWORD PTR [rbx+0x10]
    0x2d6d0ad: lea    ecx,[rax+0x1]
    0x2d6d0b0: cmp    ecx,0x2
    0x2d6d0b3: jb     2d6d0c9
    0x2d6d0b5: cmp    eax,0x193ce2ac
    0x2d6d0ba: je     2d6d0c9
    0x2d6d0bc: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d6d0c1: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6d0c4: call   1ed0c70 <GameCore::WorldBuilder::Player::Manager::DoInitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6d0c9: mov    rdi,rbp
    0x2d6d0cc: call   1f2dbe0 <GameCore::Configuration::Player::Instance::SetLeaderDefaults()@plt>
    0x2d6d0d1: mov    rdi,rbp
    0x2d6d0d4: call   1ea2270 <GameCore::Configuration::Player::Instance::SetCivilizationDefaults()@plt>
    0x2d6d0d9: mov    edi,DWORD PTR [rbx+0x14]
    0x2d6d0dc: call   1f0aaa0 <GameCore::WorldBuilder::Player::GetConfigCivilizationLevelTypeName(GameCore::CivilizationLevelTypes)@plt>
    0x2d6d0e1: mov    rdi,rbp
    0x2d6d0e4: mov    rsi,rax
    0x2d6d0e7: call   1f53350 <GameCore::Configuration::Player::Instance::SetCivilizationLevelTypeName(char const*)@plt>
    0x2d6d0ec: mov    rdi,rsp
    0x2d6d0ef: mov    esi,0x2fa6252b
    0x2d6d0f4: mov    edx,0xff1f4649
    0x2d6d0f9: call   1f082f0 <GameCore::Reporting::ConfigurationEvent::Type::Type(unsigned int, unsigned int)@plt>
    0x2d6d0fe: mov    ebp,DWORD PTR [rbx+0x8]
    0x2d6d101: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2d6d106: mov    rdi,rax
    0x2d6d109: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x2d6d10e: mov    rdi,rax
    0x2d6d111: call   1e64430 <GameCore::Configuration::Game::Instance::EditRootValues()@plt>
    0x2d6d116: mov    rdi,QWORD PTR [rsp]
    0x2d6d11a: mov    esi,ebp
    0x2d6d11c: mov    rdx,rax
    0x2d6d11f: call   1f336a0 <GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type, GameCore::PlayerTypes, Data::TypedVariantMap&)@plt>
    0x2d6d124: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d127: call   1e8d050 <GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes)@plt>
    0x2d6d12c: mov    DWORD PTR [rbx+0xc],r14d
    0x2d6d130: mov    DWORD PTR [rbx+0x10],r15d
    0x2d6d134: mov    al,0x1
    0x2d6d136: jmp    2d6d13a
    0x2d6d138: xor    eax,eax
    0x2d6d13a: add    rsp,0x8
    0x2d6d13e: pop    rbx
    0x2d6d13f: pop    r14
    0x2d6d141: pop    r15
    0x2d6d143: pop    rbp
    0x2d6d144: ret
    */
    throw "TODO: reconstruct 0x2d6d030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandSetStartPos
// XP2 pending 0x2d6e9e0
GameCore::WorldBuilder::Player::CommandSetStartPos::~CommandSetStartPos() {
    /* XP2 assembly
    0x2d6e9e0: push   rbx
    0x2d6e9e1: mov    rbx,rdi
    0x2d6e9e4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6e9e9: mov    rdi,rbx
    0x2d6e9ec: pop    rbx
    0x2d6e9ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d6e9e0";
}
// XP2 pending 0x2d6da90
GameCore::WorldBuilder::Player::CommandSetStartPos::CommandSetStartPos(int iPlot, const GameCore::Map::StartPosInfo & kInfo) {
    /* XP2 assembly
    0x2d6da90: push   rbp
    0x2d6da91: push   r14
    0x2d6da93: push   rbx
    0x2d6da94: mov    r14,rdx
    0x2d6da97: mov    ebp,esi
    0x2d6da99: mov    rbx,rdi
    0x2d6da9c: call   1f2b5e0 <GameCore::WorldBuilder::Command::Instance::Instance()@plt>
    0x2d6daa1: mov    rax,QWORD PTR [rip+0xda7b78]        # 3b15620 <vtable for GameCore::WorldBuilder::Player::CommandSetStartPos+0x1cdd0>
    0x2d6daa8: add    rax,0x10
    0x2d6daac: mov    QWORD PTR [rbx],rax
    0x2d6daaf: mov    DWORD PTR [rbx+0x8],ebp
    0x2d6dab2: mov    DWORD PTR [rbx+0xc],0xffffffff
    0x2d6dab9: mov    rax,QWORD PTR [r14]
    0x2d6dabc: mov    QWORD PTR [rbx+0x10],rax
    0x2d6dac0: pop    rbx
    0x2d6dac1: pop    r14
    0x2d6dac3: pop    rbp
    0x2d6dac4: ret
    */
    throw "TODO: reconstruct 0x2d6da90";
}
// XP2 pending 0x2d6dad0
GameCore::WorldBuilder::Player::CommandSetStartPos::CommandSetStartPos(const GameCore::PlotCoord & rLoc, const GameCore::Map::StartPosInfo & kInfo) {
    /* XP2 assembly
    0x2d6dad0: push   r15
    0x2d6dad2: push   r14
    0x2d6dad4: push   rbx
    0x2d6dad5: mov    r14,rdx
    0x2d6dad8: mov    rbx,rsi
    0x2d6dadb: mov    r15,rdi
    0x2d6dade: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d6dae3: mov    rdi,rax
    0x2d6dae6: mov    rsi,rbx
    0x2d6dae9: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2d6daee: mov    rdi,r15
    0x2d6daf1: mov    esi,eax
    0x2d6daf3: mov    rdx,r14
    0x2d6daf6: pop    rbx
    0x2d6daf7: pop    r14
    0x2d6daf9: pop    r15
    0x2d6dafb: jmp    1f49330 <GameCore::WorldBuilder::Player::CommandSetStartPos::CommandSetStartPos(int, GameCore::Map::StartPosInfo const&)@plt>
    */
    throw "TODO: reconstruct 0x2d6dad0";
}
// XP2 pending 0x2d6ea00
uint GameCore::WorldBuilder::Player::CommandSetStartPos::GetType() const {
    /* XP2 assembly
    0x2d6ea00: mov    eax,0x23d2a0f6
    0x2d6ea05: ret
    */
    throw "TODO: reconstruct 0x2d6ea00";
}
// XP2 pending 0x2d6db00
const char * GameCore::WorldBuilder::Player::CommandSetStartPos::GetName() const {
    /* XP2 assembly
    0x2d6db00: lea    rax,[rip+0x21ea29]        # 2f8c530 <rapidjson::internal::Pow10(int)::e+0xa20>
    0x2d6db07: ret
    */
    throw "TODO: reconstruct 0x2d6db00";
}
// XP2 pending 0x2d6dc80
bool GameCore::WorldBuilder::Player::CommandSetStartPos::CanUndo() const {
    /* XP2 assembly
    0x2d6dc80: push   rbx
    0x2d6dc81: mov    rbx,rdi
    0x2d6dc84: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d6dc89: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6dc8c: mov    rdi,rax
    0x2d6dc8f: pop    rbx
    0x2d6dc90: jmp    1f65f70 <GameCore::Map::IInstance::IsPlot(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2d6dc80";
}
// XP2 pending 0x2d6dca0
bool GameCore::WorldBuilder::Player::CommandSetStartPos::Undo() {
    /* XP2 assembly
    0x2d6dca0: mov    rax,QWORD PTR [rdi]
    0x2d6dca3: jmp    QWORD PTR [rax+0x38]
    */
    throw "TODO: reconstruct 0x2d6dca0";
}
// XP2 pending 0x2d6db10
bool GameCore::WorldBuilder::Player::CommandSetStartPos::CanRedo() const {
    /* XP2 assembly
    0x2d6db10: push   rbx
    0x2d6db11: mov    rbx,rdi
    0x2d6db14: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d6db19: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6db1c: mov    rdi,rax
    0x2d6db1f: pop    rbx
    0x2d6db20: jmp    1f65f70 <GameCore::Map::IInstance::IsPlot(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2d6db10";
}
// XP2 pending 0x2d6db30
bool GameCore::WorldBuilder::Player::CommandSetStartPos::Redo() {
    /* XP2 assembly
    0x2d6db30: push   rbp
    0x2d6db31: push   r15
    0x2d6db33: push   r14
    0x2d6db35: push   rbx
    0x2d6db36: push   rax
    0x2d6db37: mov    rbx,rdi
    0x2d6db3a: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d6db3f: mov    rbp,rax
    0x2d6db42: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6db45: mov    rdi,rbp
    0x2d6db48: call   1f65f70 <GameCore::Map::IInstance::IsPlot(unsigned int) const@plt>
    0x2d6db4d: test   al,al
    0x2d6db4f: je     2d6db7e
    0x2d6db51: mov    rdi,rbp
    0x2d6db54: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2d6db59: mov    r14,rax
    0x2d6db5c: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6db5f: mov    rdi,r14
    0x2d6db62: call   1f124a0 <GameCore::Map::StartPositioner::GetStartPosInfo(int) const@plt>
    0x2d6db67: mov    QWORD PTR [rsp],rax
    0x2d6db6b: lea    rbp,[rbx+0x10]
    0x2d6db6f: mov    rdi,rsp
    0x2d6db72: mov    rsi,rbp
    0x2d6db75: call   1f63520 <GameCore::Map::StartPosInfo::operator==(GameCore::Map::StartPosInfo const&) const@plt>
    0x2d6db7a: test   al,al
    0x2d6db7c: je     2d6db82
    0x2d6db7e: xor    eax,eax
    0x2d6db80: jmp    2d6dbee
    0x2d6db82: mov    eax,DWORD PTR [rbp+0x0]
    0x2d6db85: add    eax,0xffffffff
    0x2d6db88: mov    r15d,0xffffffff
    0x2d6db8e: cmp    eax,0x2
    0x2d6db91: ja     2d6dba1
    0x2d6db93: mov    rdi,r14
    0x2d6db96: mov    rsi,rbp
    0x2d6db99: call   1f3a490 <GameCore::Map::StartPositioner::GetStartPosition(GameCore::Map::StartPosInfo const&) const@plt>
    0x2d6db9e: mov    r15d,eax
    0x2d6dba1: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6dba4: mov    rdi,r14
    0x2d6dba7: mov    rdx,rbp
    0x2d6dbaa: call   1f11c80 <GameCore::Map::StartPositioner::SetStartPosition(int, GameCore::Map::StartPosInfo const&)@plt>
    0x2d6dbaf: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6dbb2: call   1e271a0 <GameCore::WorldBuilder::Player::Manager::OnStartPosChanged(int)@plt>
    0x2d6dbb7: cmp    r15d,0xffffffff
    0x2d6dbbb: je     2d6dbc5
    0x2d6dbbd: mov    edi,r15d
    0x2d6dbc0: call   1e271a0 <GameCore::WorldBuilder::Player::Manager::OnStartPosChanged(int)@plt>
    0x2d6dbc5: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6dbc8: cmp    esi,0xffffffff
    0x2d6dbcb: je     2d6dbe0
    0x2d6dbcd: mov    rdx,rsp
    0x2d6dbd0: mov    rdi,r14
    0x2d6dbd3: call   1f11c80 <GameCore::Map::StartPositioner::SetStartPosition(int, GameCore::Map::StartPosInfo const&)@plt>
    0x2d6dbd8: mov    edi,DWORD PTR [rbx+0xc]
    0x2d6dbdb: call   1e271a0 <GameCore::WorldBuilder::Player::Manager::OnStartPosChanged(int)@plt>
    0x2d6dbe0: mov    rax,QWORD PTR [rsp]
    0x2d6dbe4: mov    QWORD PTR [rbx+0x10],rax
    0x2d6dbe8: mov    DWORD PTR [rbx+0xc],r15d
    0x2d6dbec: mov    al,0x1
    0x2d6dbee: add    rsp,0x8
    0x2d6dbf2: pop    rbx
    0x2d6dbf3: pop    r14
    0x2d6dbf5: pop    r15
    0x2d6dbf7: pop    rbp
    0x2d6dbf8: ret
    */
    throw "TODO: reconstruct 0x2d6db30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandSetTech
// XP2 pending 0x2d6e920
GameCore::WorldBuilder::Player::CommandSetTech::~CommandSetTech() {
    /* XP2 assembly
    0x2d6e920: push   rbx
    0x2d6e921: mov    rbx,rdi
    0x2d6e924: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6e929: mov    rdi,rbx
    0x2d6e92c: pop    rbx
    0x2d6e92d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d6e920";
}
// XP2 pending 0x2d6e940
uint GameCore::WorldBuilder::Player::CommandSetTech::GetType() const {
    /* XP2 assembly
    0x2d6e940: mov    eax,0xc85771f4
    0x2d6e945: ret
    */
    throw "TODO: reconstruct 0x2d6e940";
}
// XP2 pending 0x2d6d390
GameCore::WorldBuilder::Player::CommandSetTech::CommandSetTech(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eType, int iProgress) {
    /* XP2 assembly
    0x2d6d390: push   rbp
    0x2d6d391: push   r14
    0x2d6d393: push   rbx
    0x2d6d394: mov    r14d,ecx
    0x2d6d397: mov    ebp,edx
    0x2d6d399: mov    rbx,rdi
    0x2d6d39c: call   1eda910 <GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes)@plt>
    0x2d6d3a1: mov    rax,QWORD PTR [rip+0xdb2b18]        # 3b1fec0 <vtable for GameCore::WorldBuilder::Player::CommandSetTech+0x277d0>
    0x2d6d3a8: add    rax,0x10
    0x2d6d3ac: mov    QWORD PTR [rbx],rax
    0x2d6d3af: mov    DWORD PTR [rbx+0xc],ebp
    0x2d6d3b2: mov    DWORD PTR [rbx+0x10],r14d
    0x2d6d3b6: cmp    ebp,0xffffffff
    0x2d6d3b9: je     2d6d3ee
    0x2d6d3bb: mov    rdi,rbx
    0x2d6d3be: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d3c3: test   rax,rax
    0x2d6d3c6: je     2d6d3ee
    0x2d6d3c8: mov    rdi,rax
    0x2d6d3cb: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2d6d3d0: mov    rdi,rax
    0x2d6d3d3: mov    esi,ebp
    0x2d6d3d5: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2d6d3da: test   al,al
    0x2d6d3dc: je     2d6d3e7
    0x2d6d3de: mov    DWORD PTR [rbx+0x14],0x64
    0x2d6d3e5: jmp    2d6d3ee
    0x2d6d3e7: mov    DWORD PTR [rbx+0x14],0xffffffff
    0x2d6d3ee: pop    rbx
    0x2d6d3ef: pop    r14
    0x2d6d3f1: pop    rbp
    0x2d6d3f2: ret
    0x2d6d3f3: mov    rbp,rax
    0x2d6d3f6: mov    rdi,rbx
    0x2d6d3f9: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6d3fe: mov    rdi,rbp
    0x2d6d401: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6d390";
}
// XP2 pending 0x2d6d410
const char * GameCore::WorldBuilder::Player::CommandSetTech::GetName() const {
    /* XP2 assembly
    0x2d6d410: lea    rax,[rip+0x21f0e8]        # 2f8c4ff <rapidjson::internal::Pow10(int)::e+0x9ef>
    0x2d6d417: ret
    */
    throw "TODO: reconstruct 0x2d6d410";
}
// XP2 pending 0x2d6d520
bool GameCore::WorldBuilder::Player::CommandSetTech::CanUndo() const {
    /* XP2 assembly
    0x2d6d520: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6d520";
}
// XP2 pending 0x2d6d530
bool GameCore::WorldBuilder::Player::CommandSetTech::Undo() {
    /* XP2 assembly
    0x2d6d530: push   rbx
    0x2d6d531: mov    rbx,rdi
    0x2d6d534: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d539: test   rax,rax
    0x2d6d53c: je     2d6d56c
    0x2d6d53e: mov    rdi,rax
    0x2d6d541: call   1e764c0 <GameCore::Player::Instance::EditTechs()@plt>
    0x2d6d546: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d549: xor    edx,edx
    0x2d6d54b: cmp    DWORD PTR [rbx+0x14],0x0
    0x2d6d54f: setns  dl
    0x2d6d552: mov    rdi,rax
    0x2d6d555: call   1fb88d8 <GameCore::Player::Techs::SetTech(GameCore::TechTypes, bool)@plt>
    0x2d6d55a: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d55d: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d560: mov    edx,DWORD PTR [rbx+0x14]
    0x2d6d563: call   1e19320 <GameCore::WorldBuilder::Player::Manager::OnPlayerTechEdited(GameCore::PlayerTypes, GameCore::TechTypes, int)@plt>
    0x2d6d568: mov    al,0x1
    0x2d6d56a: jmp    2d6d56e
    0x2d6d56c: xor    eax,eax
    0x2d6d56e: pop    rbx
    0x2d6d56f: ret
    */
    throw "TODO: reconstruct 0x2d6d530";
}
// XP2 pending 0x2d6d420
bool GameCore::WorldBuilder::Player::CommandSetTech::CanRedo() const {
    /* XP2 assembly
    0x2d6d420: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6d420";
}
// XP2 pending 0x2d6d430
bool GameCore::WorldBuilder::Player::CommandSetTech::Redo() {
    /* XP2 assembly
    0x2d6d430: push   rbx
    0x2d6d431: mov    rbx,rdi
    0x2d6d434: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d439: test   rax,rax
    0x2d6d43c: je     2d6d46c
    0x2d6d43e: mov    rdi,rax
    0x2d6d441: call   1e764c0 <GameCore::Player::Instance::EditTechs()@plt>
    0x2d6d446: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d449: xor    edx,edx
    0x2d6d44b: cmp    DWORD PTR [rbx+0x10],0x0
    0x2d6d44f: setns  dl
    0x2d6d452: mov    rdi,rax
    0x2d6d455: call   1fb88d8 <GameCore::Player::Techs::SetTech(GameCore::TechTypes, bool)@plt>
    0x2d6d45a: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d45d: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d460: mov    edx,DWORD PTR [rbx+0x10]
    0x2d6d463: call   1e19320 <GameCore::WorldBuilder::Player::Manager::OnPlayerTechEdited(GameCore::PlayerTypes, GameCore::TechTypes, int)@plt>
    0x2d6d468: mov    al,0x1
    0x2d6d46a: jmp    2d6d46e
    0x2d6d46c: xor    eax,eax
    0x2d6d46e: pop    rbx
    0x2d6d46f: ret
    */
    throw "TODO: reconstruct 0x2d6d430";
}
// XP2 pending 0x2d6d570
bool GameCore::WorldBuilder::Player::CommandSetTech::IsValid() const {
    /* XP2 assembly
    0x2d6d570: push   rbx
    0x2d6d571: mov    rbx,rdi
    0x2d6d574: cmp    DWORD PTR [rbx+0xc],0xffffffff
    0x2d6d578: je     2d6d590
    0x2d6d57a: mov    rdi,rbx
    0x2d6d57d: call   1e7ec80 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayer() const@plt>
    0x2d6d582: test   al,al
    0x2d6d584: je     2d6d590
    0x2d6d586: mov    ecx,DWORD PTR [rbx+0x10]
    0x2d6d589: mov    al,0x1
    0x2d6d58b: cmp    ecx,DWORD PTR [rbx+0x14]
    0x2d6d58e: jne    2d6d592
    0x2d6d590: xor    eax,eax
    0x2d6d592: pop    rbx
    0x2d6d593: ret
    */
    throw "TODO: reconstruct 0x2d6d570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandUninitialize
// XP2 pending 0x2d6e890
GameCore::WorldBuilder::Player::CommandUninitialize::~CommandUninitialize() {
    /* XP2 assembly
    0x2d6e890: push   rbx
    0x2d6e891: mov    rbx,rdi
    0x2d6e894: call   1faa9a0 <GameCore::WorldBuilder::Player::CommandInitializeBase::~CommandInitializeBase()@plt>
    0x2d6e899: mov    rdi,rbx
    0x2d6e89c: pop    rbx
    0x2d6e89d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d6e890";
}
// XP2 pending 0x2d6e8b0
uint GameCore::WorldBuilder::Player::CommandUninitialize::GetType() const {
    /* XP2 assembly
    0x2d6e8b0: mov    eax,0xe592b04f
    0x2d6e8b5: ret
    */
    throw "TODO: reconstruct 0x2d6e8b0";
}
// XP2 pending 0x2d6ceb0
GameCore::WorldBuilder::Player::CommandUninitialize::CommandUninitialize(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6ceb0: push   rbx
    0x2d6ceb1: mov    rbx,rdi
    0x2d6ceb4: call   1e05fa0 <GameCore::WorldBuilder::Player::CommandInitializeBase::CommandInitializeBase(GameCore::PlayerTypes)@plt>
    0x2d6ceb9: mov    rax,QWORD PTR [rip+0xdab348]        # 3b18208 <vtable for GameCore::WorldBuilder::Player::CommandUninitialize+0x1fc28>
    0x2d6cec0: add    rax,0x10
    0x2d6cec4: mov    QWORD PTR [rbx],rax
    0x2d6cec7: pop    rbx
    0x2d6cec8: ret
    */
    throw "TODO: reconstruct 0x2d6ceb0";
}
// XP2 pending 0x2d6ced0
const char * GameCore::WorldBuilder::Player::CommandUninitialize::GetName() const {
    /* XP2 assembly
    0x2d6ced0: lea    rax,[rip+0x21f5f3]        # 2f8c4ca <rapidjson::internal::Pow10(int)::e+0x9ba>
    0x2d6ced7: ret
    */
    throw "TODO: reconstruct 0x2d6ced0";
}
// XP2 pending 0x2d6cf80
bool GameCore::WorldBuilder::Player::CommandUninitialize::CanUndo() const {
    /* XP2 assembly
    0x2d6cf80: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6cf80";
}
// XP2 pending 0x2d6cf90
bool GameCore::WorldBuilder::Player::CommandUninitialize::Undo() {
    /* XP2 assembly
    0x2d6cf90: push   rbx
    0x2d6cf91: mov    rbx,rdi
    0x2d6cf94: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cf99: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cf9c: mov    rdi,rax
    0x2d6cf9f: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6cfa4: test   al,al
    0x2d6cfa6: je     2d6cfc8
    0x2d6cfa8: xor    esi,esi
    0x2d6cfaa: mov    rdi,rbx
    0x2d6cfad: call   1f51e30 <GameCore::WorldBuilder::Player::CommandInitializeBase::ApplyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States)@plt>
    0x2d6cfb2: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d6cfb7: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cfba: call   1ed0c70 <GameCore::WorldBuilder::Player::Manager::DoInitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6cfbf: test   al,al
    0x2d6cfc1: je     2d6cfc8
    0x2d6cfc3: call   1f6cf40 <GameCore::WorldBuilder::Player::Manager::OnPlayerAdded()@plt>
    0x2d6cfc8: xor    eax,eax
    0x2d6cfca: pop    rbx
    0x2d6cfcb: ret
    */
    throw "TODO: reconstruct 0x2d6cf90";
}
// XP2 pending 0x2d6cee0
bool GameCore::WorldBuilder::Player::CommandUninitialize::CanRedo() const {
    /* XP2 assembly
    0x2d6cee0: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    throw "TODO: reconstruct 0x2d6cee0";
}
// XP2 pending 0x2d6cef0
bool GameCore::WorldBuilder::Player::CommandUninitialize::Redo() {
    /* XP2 assembly
    0x2d6cef0: push   rbp
    0x2d6cef1: push   rbx
    0x2d6cef2: push   rax
    0x2d6cef3: mov    rbx,rdi
    0x2d6cef6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cefb: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cefe: mov    rdi,rax
    0x2d6cf01: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6cf06: test   al,al
    0x2d6cf08: je     2d6cf6b
    0x2d6cf0a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cf0f: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cf12: mov    rdi,rax
    0x2d6cf15: call   1fa7ea0 <GameCore::Player::Manager::UninitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6cf1a: mov    esi,0x1
    0x2d6cf1f: mov    rdi,rbx
    0x2d6cf22: call   1f51e30 <GameCore::WorldBuilder::Player::CommandInitializeBase::ApplyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States)@plt>
    0x2d6cf27: mov    rdi,rsp
    0x2d6cf2a: mov    esi,0x2fa6252b
    0x2d6cf2f: mov    edx,0x45cc4a59
    0x2d6cf34: call   1f082f0 <GameCore::Reporting::ConfigurationEvent::Type::Type(unsigned int, unsigned int)@plt>
    0x2d6cf39: mov    ebp,DWORD PTR [rbx+0x8]
    0x2d6cf3c: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2d6cf41: mov    rdi,rax
    0x2d6cf44: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x2d6cf49: mov    rdi,rax
    0x2d6cf4c: call   1e64430 <GameCore::Configuration::Game::Instance::EditRootValues()@plt>
    0x2d6cf51: mov    rdi,QWORD PTR [rsp]
    0x2d6cf55: mov    esi,ebp
    0x2d6cf57: mov    rdx,rax
    0x2d6cf5a: call   1f336a0 <GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type, GameCore::PlayerTypes, Data::TypedVariantMap&)@plt>
    0x2d6cf5f: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6cf62: call   1f44e90 <GameCore::WorldBuilder::Player::Manager::OnPlayerRemoved(GameCore::PlayerTypes)@plt>
    0x2d6cf67: mov    al,0x1
    0x2d6cf69: jmp    2d6cf6d
    0x2d6cf6b: xor    eax,eax
    0x2d6cf6d: add    rsp,0x8
    0x2d6cf71: pop    rbx
    0x2d6cf72: pop    rbp
    0x2d6cf73: ret
    */
    throw "TODO: reconstruct 0x2d6cef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::Manager
// XP2 pending 0x2d6dcb0
GameCore::WorldBuilder::Player::Manager::Manager() {
    /* XP2 assembly
    0x2d6dcb0: ret
    */
    throw "TODO: reconstruct 0x2d6dcb0";
}
// XP2 pending 0x2d6dcc0
GameCore::WorldBuilder::Player::Manager::~Manager() {
    /* XP2 assembly
    0x2d6dcc0: ret
    */
    throw "TODO: reconstruct 0x2d6dcc0";
}
// XP2 pending 0x2d6dcd0
void GameCore::WorldBuilder::Player::Manager::Initialize() {
    /* XP2 assembly
    0x2d6dcd0: ret
    */
    throw "TODO: reconstruct 0x2d6dcd0";
}
// XP2 pending 0x2d6dce0
void GameCore::WorldBuilder::Player::Manager::Uninitialize() {
    /* XP2 assembly
    0x2d6dce0: ret
    */
    throw "TODO: reconstruct 0x2d6dce0";
}
// XP2 pending 0x2d6dcf0
bool GameCore::WorldBuilder::Player::Manager::InitializePlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6dcf0: push   rbp
    0x2d6dcf1: push   r14
    0x2d6dcf3: push   rbx
    0x2d6dcf4: mov    ebx,esi
    0x2d6dcf6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6dcfb: mov    rbp,rax
    0x2d6dcfe: mov    rdi,rbp
    0x2d6dd01: mov    esi,ebx
    0x2d6dd03: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6dd08: test   al,al
    0x2d6dd0a: je     2d6dd8a
    0x2d6dd0c: mov    rdi,rbp
    0x2d6dd0f: mov    esi,ebx
    0x2d6dd11: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d6dd16: test   al,al
    0x2d6dd18: jne    2d6dd8a
    0x2d6dd1a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6dd1f: mov    ebp,eax
    0x2d6dd21: lea    rdx,[rip+0x21e81b]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6dd28: mov    edi,0x40
    0x2d6dd2d: mov    ecx,0x37d
    0x2d6dd32: mov    r8d,0x33
    0x2d6dd38: xor    r9d,r9d
    0x2d6dd3b: mov    esi,ebp
    0x2d6dd3d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6dd42: mov    r14,rax
    0x2d6dd45: mov    rdi,r14
    0x2d6dd48: mov    esi,ebx
    0x2d6dd4a: call   1ea8bd0 <GameCore::WorldBuilder::Player::CommandInitialize::CommandInitialize(GameCore::PlayerTypes)@plt>
    0x2d6dd4f: mov    esi,ebx
    0x2d6dd51: call   1ed0c70 <GameCore::WorldBuilder::Player::Manager::DoInitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6dd56: test   al,al
    0x2d6dd58: je     2d6dd7c
    0x2d6dd5a: call   1f6cf40 <GameCore::WorldBuilder::Player::Manager::OnPlayerAdded()@plt>
    0x2d6dd5f: mov    rax,QWORD PTR [r14]
    0x2d6dd62: mov    rdi,r14
    0x2d6dd65: call   QWORD PTR [rax+0x48]
    0x2d6dd68: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6dd6d: mov    rdi,rax
    0x2d6dd70: mov    rsi,r14
    0x2d6dd73: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6dd78: mov    al,0x1
    0x2d6dd7a: jmp    2d6dd8c
    0x2d6dd7c: test   r14,r14
    0x2d6dd7f: je     2d6dd8a
    0x2d6dd81: mov    rax,QWORD PTR [r14]
    0x2d6dd84: mov    rdi,r14
    0x2d6dd87: call   QWORD PTR [rax+0x8]
    0x2d6dd8a: xor    eax,eax
    0x2d6dd8c: pop    rbx
    0x2d6dd8d: pop    r14
    0x2d6dd8f: pop    rbp
    0x2d6dd90: ret
    0x2d6dd91: mov    rbx,rax
    0x2d6dd94: lea    rdx,[rip+0x21e7a8]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6dd9b: mov    ecx,0x37d
    0x2d6dda0: mov    r8d,0x33
    0x2d6dda6: xor    r9d,r9d
    0x2d6dda9: mov    rdi,r14
    0x2d6ddac: mov    esi,ebp
    0x2d6ddae: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6ddb3: mov    rdi,rbx
    0x2d6ddb6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6dcf0";
}
// XP2 pending 0x2d6ddc0
void GameCore::WorldBuilder::Player::Manager::UninitializePlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6ddc0: push   rbp
    0x2d6ddc1: push   r14
    0x2d6ddc3: push   rbx
    0x2d6ddc4: sub    rsp,0x10
    0x2d6ddc8: mov    ebx,esi
    0x2d6ddca: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6ddcf: mov    rdi,rax
    0x2d6ddd2: mov    esi,ebx
    0x2d6ddd4: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6ddd9: test   al,al
    0x2d6dddb: je     2d6deec
    0x2d6dde1: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d6dde6: mov    rdi,rax
    0x2d6dde9: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d6ddee: mov    rdi,rax
    0x2d6ddf1: call   1ecf5b0 <GameCore::WorldBuilder::Command::Manager::StartBlock()@plt>
    0x2d6ddf6: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d6ddfb: mov    rdi,rax
    0x2d6ddfe: call   1efdc20 <GameCore::WorldBuilder::Manager::GetUnitManager()@plt>
    0x2d6de03: mov    rdi,rax
    0x2d6de06: mov    esi,ebx
    0x2d6de08: call   1f78e20 <GameCore::WorldBuilder::Unit::Manager::RemoveAll(GameCore::PlayerTypes)@plt>
    0x2d6de0d: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d6de12: mov    rdi,rax
    0x2d6de15: call   1f94490 <GameCore::WorldBuilder::Manager::GetCityManager()@plt>
    0x2d6de1a: mov    rdi,rax
    0x2d6de1d: mov    esi,ebx
    0x2d6de1f: call   1fac1d0 <GameCore::WorldBuilder::City::Manager::RemoveAll(GameCore::PlayerTypes)@plt>
    0x2d6de24: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6de29: mov    ebp,eax
    0x2d6de2b: lea    rdx,[rip+0x21e711]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6de32: mov    edi,0x40
    0x2d6de37: mov    ecx,0x39c
    0x2d6de3c: mov    r8d,0x33
    0x2d6de42: xor    r9d,r9d
    0x2d6de45: mov    esi,ebp
    0x2d6de47: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6de4c: mov    r14,rax
    0x2d6de4f: mov    rdi,r14
    0x2d6de52: mov    esi,ebx
    0x2d6de54: call   1f534a0 <GameCore::WorldBuilder::Player::CommandUninitialize::CommandUninitialize(GameCore::PlayerTypes)@plt>
    0x2d6de59: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6de5e: mov    rdi,rax
    0x2d6de61: mov    esi,ebx
    0x2d6de63: call   1fa7ea0 <GameCore::Player::Manager::UninitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6de68: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6de6d: mov    rdi,rax
    0x2d6de70: mov    esi,ebx
    0x2d6de72: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6de77: mov    rdi,rax
    0x2d6de7a: call   1fb7b00 <GameCore::Configuration::Player::Instance::UnInitialize()@plt>
    0x2d6de7f: mov    rax,QWORD PTR [r14]
    0x2d6de82: mov    rdi,r14
    0x2d6de85: call   QWORD PTR [rax+0x48]
    0x2d6de88: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6de8d: mov    rdi,rax
    0x2d6de90: mov    rsi,r14
    0x2d6de93: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6de98: mov    edi,ebx
    0x2d6de9a: call   1f44e90 <GameCore::WorldBuilder::Player::Manager::OnPlayerRemoved(GameCore::PlayerTypes)@plt>
    0x2d6de9f: lea    rdi,[rsp+0x8]
    0x2d6dea4: mov    esi,0x2fa6252b
    0x2d6dea9: mov    edx,0x45cc4a59
    0x2d6deae: call   1f082f0 <GameCore::Reporting::ConfigurationEvent::Type::Type(unsigned int, unsigned int)@plt>
    0x2d6deb3: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2d6deb8: mov    rdi,rax
    0x2d6debb: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x2d6dec0: mov    rdi,rax
    0x2d6dec3: call   1e64430 <GameCore::Configuration::Game::Instance::EditRootValues()@plt>
    0x2d6dec8: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d6decd: mov    esi,ebx
    0x2d6decf: mov    rdx,rax
    0x2d6ded2: call   1f336a0 <GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type, GameCore::PlayerTypes, Data::TypedVariantMap&)@plt>
    0x2d6ded7: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d6dedc: mov    rdi,rax
    0x2d6dedf: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d6dee4: mov    rdi,rax
    0x2d6dee7: call   1f53660 <GameCore::WorldBuilder::Command::Manager::EndBlock()@plt>
    0x2d6deec: add    rsp,0x10
    0x2d6def0: pop    rbx
    0x2d6def1: pop    r14
    0x2d6def3: pop    rbp
    0x2d6def4: ret
    0x2d6def5: mov    rbx,rax
    0x2d6def8: lea    rdx,[rip+0x21e644]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6deff: mov    ecx,0x39c
    0x2d6df04: mov    r8d,0x33
    0x2d6df0a: xor    r9d,r9d
    0x2d6df0d: mov    rdi,r14
    0x2d6df10: mov    esi,ebp
    0x2d6df12: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6df17: mov    rdi,rbx
    0x2d6df1a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6ddc0";
}
// XP2 pending 0x2d6df20
bool GameCore::WorldBuilder::Player::Manager::IsPlayerInitialized(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2d6df20: push   rbx
    0x2d6df21: mov    ebx,esi
    0x2d6df23: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6df28: mov    rdi,rax
    0x2d6df2b: mov    esi,ebx
    0x2d6df2d: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d6df32: test   al,al
    0x2d6df34: je     2d6df77
    0x2d6df36: call   1f880a0 <GameCore::Configuration::Game::GetInstance()@plt>
    0x2d6df3b: mov    rdi,rax
    0x2d6df3e: mov    esi,ebx
    0x2d6df40: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2d6df45: mov    rbx,rax
    0x2d6df48: mov    rdi,rbx
    0x2d6df4b: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2d6df50: add    eax,0x1
    0x2d6df53: cmp    eax,0x2
    0x2d6df56: jb     2d6df77
    0x2d6df58: mov    rdi,rbx
    0x2d6df5b: call   1fb9160 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const@plt>
    0x2d6df60: cmp    eax,0x253718b0
    0x2d6df65: jne    2d6df7b
    0x2d6df67: mov    rdi,rbx
    0x2d6df6a: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x2d6df6f: add    eax,0x1
    0x2d6df72: cmp    eax,0x2
    0x2d6df75: jae    2d6df7b
    0x2d6df77: xor    eax,eax
    0x2d6df79: pop    rbx
    0x2d6df7a: ret
    0x2d6df7b: mov    al,0x1
    0x2d6df7d: jmp    2d6df79
    */
    throw "TODO: reconstruct 0x2d6df20";
}
// XP2 pending 0x2d6df80
bool GameCore::WorldBuilder::Player::Manager::SetPlayerLeader(GameCore::PlayerTypes ePlayer, GameCore::LeaderTypes eLeader, GameCore::CivilizationTypes eCivilization, GameCore::CivilizationLevelTypes eCivLevel) {
    /* XP2 assembly
    0x2d6df80: push   rbp
    0x2d6df81: push   r15
    0x2d6df83: push   r14
    0x2d6df85: push   r13
    0x2d6df87: push   r12
    0x2d6df89: push   rbx
    0x2d6df8a: push   rax
    0x2d6df8b: mov    r14d,r8d
    0x2d6df8e: mov    r13d,ecx
    0x2d6df91: mov    ebx,edx
    0x2d6df93: mov    r15d,esi
    0x2d6df96: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6df9b: mov    rdi,rax
    0x2d6df9e: mov    esi,r15d
    0x2d6dfa1: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6dfa6: mov    ecx,eax
    0x2d6dfa8: xor    eax,eax
    0x2d6dfaa: test   cl,cl
    0x2d6dfac: je     2d6e01e
    0x2d6dfae: cmp    ebx,0x45e1d15f
    0x2d6dfb4: cmove  ebx,eax
    0x2d6dfb7: cmp    r13d,0x45e1d15f
    0x2d6dfbe: cmove  r13d,eax
    0x2d6dfc2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6dfc7: mov    r12d,eax
    0x2d6dfca: lea    rdx,[rip+0x21e572]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6dfd1: mov    edi,0x18
    0x2d6dfd6: mov    ecx,0x3d3
    0x2d6dfdb: mov    r8d,0x33
    0x2d6dfe1: xor    r9d,r9d
    0x2d6dfe4: mov    esi,r12d
    0x2d6dfe7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6dfec: mov    rbp,rax
    0x2d6dfef: mov    rdi,rbp
    0x2d6dff2: mov    esi,r15d
    0x2d6dff5: mov    edx,ebx
    0x2d6dff7: mov    ecx,r13d
    0x2d6dffa: mov    r8d,r14d
    0x2d6dffd: call   1e532b0 <GameCore::WorldBuilder::Player::CommandSetLeader::CommandSetLeader(GameCore::PlayerTypes, GameCore::LeaderTypes, GameCore::CivilizationTypes, GameCore::CivilizationLevelTypes)@plt>
    0x2d6e002: mov    rax,QWORD PTR [rbp+0x0]
    0x2d6e006: mov    rdi,rbp
    0x2d6e009: call   QWORD PTR [rax+0x38]
    0x2d6e00c: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e011: mov    rdi,rax
    0x2d6e014: mov    rsi,rbp
    0x2d6e017: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6e01c: mov    al,0x1
    0x2d6e01e: add    rsp,0x8
    0x2d6e022: pop    rbx
    0x2d6e023: pop    r12
    0x2d6e025: pop    r13
    0x2d6e027: pop    r14
    0x2d6e029: pop    r15
    0x2d6e02b: pop    rbp
    0x2d6e02c: ret
    0x2d6e02d: mov    rbx,rax
    0x2d6e030: lea    rdx,[rip+0x21e50c]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e037: mov    ecx,0x3d3
    0x2d6e03c: mov    r8d,0x33
    0x2d6e042: xor    r9d,r9d
    0x2d6e045: mov    rdi,rbp
    0x2d6e048: mov    esi,r12d
    0x2d6e04b: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6e050: mov    rdi,rbx
    0x2d6e053: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6df80";
}
// XP2 pending 0x2d6e060
bool GameCore::WorldBuilder::Player::Manager::SetPlayerSlotStatus(GameCore::PlayerTypes ePlayer, GameCore::SlotStatus eSlotStatus) {
    /* XP2 assembly
    0x2d6e060: push   rbp
    0x2d6e061: push   rbx
    0x2d6e062: push   rax
    0x2d6e063: mov    ebx,edx
    0x2d6e065: mov    ebp,esi
    0x2d6e067: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6e06c: mov    rdi,rax
    0x2d6e06f: mov    esi,ebp
    0x2d6e071: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6e076: mov    rdi,rax
    0x2d6e079: mov    esi,ebx
    0x2d6e07b: call   1fb29c0 <GameCore::Configuration::Player::Instance::SetSlotStatus(GameCore::SlotStatus)@plt>
    0x2d6e080: mov    al,0x1
    0x2d6e082: add    rsp,0x8
    0x2d6e086: pop    rbx
    0x2d6e087: pop    rbp
    0x2d6e088: ret
    */
    throw "TODO: reconstruct 0x2d6e060";
}
// XP2 pending 0x2d6e090
bool GameCore::WorldBuilder::Player::Manager::SetPlayerStartingPosition(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d6e090: push   rbp
    0x2d6e091: push   r15
    0x2d6e093: push   r14
    0x2d6e095: push   rbx
    0x2d6e096: push   rax
    0x2d6e097: mov    r14,rdx
    0x2d6e09a: mov    ebp,esi
    0x2d6e09c: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e0a1: mov    rbx,rax
    0x2d6e0a4: mov    r15,rsp
    0x2d6e0a7: mov    rdi,r15
    0x2d6e0aa: mov    esi,ebp
    0x2d6e0ac: call   1e335f0 <GameCore::Map::StartPosInfo::StartPosInfo(GameCore::PlayerTypes)@plt>
    0x2d6e0b1: mov    rdi,rbx
    0x2d6e0b4: mov    rsi,r14
    0x2d6e0b7: mov    rdx,r15
    0x2d6e0ba: call   1f1dcb0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo&&)@plt>
    0x2d6e0bf: add    rsp,0x8
    0x2d6e0c3: pop    rbx
    0x2d6e0c4: pop    r14
    0x2d6e0c6: pop    r15
    0x2d6e0c8: pop    rbp
    0x2d6e0c9: ret
    */
    throw "TODO: reconstruct 0x2d6e090";
}
// XP2 pending 0x2d6e0d0
bool GameCore::WorldBuilder::Player::Manager::SetLeaderStartingPosition(GameCore::LeaderTypes eLeader, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d6e0d0: push   rbp
    0x2d6e0d1: push   r15
    0x2d6e0d3: push   r14
    0x2d6e0d5: push   rbx
    0x2d6e0d6: push   rax
    0x2d6e0d7: mov    r14,rdx
    0x2d6e0da: mov    ebp,esi
    0x2d6e0dc: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e0e1: mov    rbx,rax
    0x2d6e0e4: mov    r15,rsp
    0x2d6e0e7: mov    rdi,r15
    0x2d6e0ea: mov    esi,ebp
    0x2d6e0ec: call   1e5cce0 <GameCore::Map::StartPosInfo::StartPosInfo(GameCore::LeaderTypes)@plt>
    0x2d6e0f1: mov    rdi,rbx
    0x2d6e0f4: mov    rsi,r14
    0x2d6e0f7: mov    rdx,r15
    0x2d6e0fa: call   1f1dcb0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo&&)@plt>
    0x2d6e0ff: add    rsp,0x8
    0x2d6e103: pop    rbx
    0x2d6e104: pop    r14
    0x2d6e106: pop    r15
    0x2d6e108: pop    rbp
    0x2d6e109: ret
    */
    throw "TODO: reconstruct 0x2d6e0d0";
}
// XP2 pending 0x2d6e110
bool GameCore::WorldBuilder::Player::Manager::SetCivilizationStartingPosition(GameCore::CivilizationTypes eCiv, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d6e110: push   rbp
    0x2d6e111: push   r15
    0x2d6e113: push   r14
    0x2d6e115: push   rbx
    0x2d6e116: push   rax
    0x2d6e117: mov    r14,rdx
    0x2d6e11a: mov    ebp,esi
    0x2d6e11c: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e121: mov    rbx,rax
    0x2d6e124: mov    r15,rsp
    0x2d6e127: mov    rdi,r15
    0x2d6e12a: mov    esi,ebp
    0x2d6e12c: call   1e47ef0 <GameCore::Map::StartPosInfo::StartPosInfo(GameCore::CivilizationTypes)@plt>
    0x2d6e131: mov    rdi,rbx
    0x2d6e134: mov    rsi,r14
    0x2d6e137: mov    rdx,r15
    0x2d6e13a: call   1f1dcb0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo&&)@plt>
    0x2d6e13f: add    rsp,0x8
    0x2d6e143: pop    rbx
    0x2d6e144: pop    r14
    0x2d6e146: pop    r15
    0x2d6e148: pop    rbp
    0x2d6e149: ret
    */
    throw "TODO: reconstruct 0x2d6e110";
}
// XP2 pending 0x2d6e150
bool GameCore::WorldBuilder::Player::Manager::SetRandomMajorStartingPosition(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d6e150: push   r14
    0x2d6e152: push   rbx
    0x2d6e153: push   rax
    0x2d6e154: mov    r14,rsi
    0x2d6e157: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e15c: mov    rbx,rax
    0x2d6e15f: call   1f73100 <GameCore::Map::StartPosInfo::RandomMajor()@plt>
    0x2d6e164: mov    QWORD PTR [rsp],rax
    0x2d6e168: mov    rdx,rsp
    0x2d6e16b: mov    rdi,rbx
    0x2d6e16e: mov    rsi,r14
    0x2d6e171: call   1f1dcb0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo&&)@plt>
    0x2d6e176: add    rsp,0x8
    0x2d6e17a: pop    rbx
    0x2d6e17b: pop    r14
    0x2d6e17d: ret
    */
    throw "TODO: reconstruct 0x2d6e150";
}
// XP2 pending 0x2d6e180
bool GameCore::WorldBuilder::Player::Manager::SetRandomMinorStartingPosition(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d6e180: push   r14
    0x2d6e182: push   rbx
    0x2d6e183: push   rax
    0x2d6e184: mov    r14,rsi
    0x2d6e187: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e18c: mov    rbx,rax
    0x2d6e18f: call   1f9ff20 <GameCore::Map::StartPosInfo::RandomMinor()@plt>
    0x2d6e194: mov    QWORD PTR [rsp],rax
    0x2d6e198: mov    rdx,rsp
    0x2d6e19b: mov    rdi,rbx
    0x2d6e19e: mov    rsi,r14
    0x2d6e1a1: call   1f1dcb0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo&&)@plt>
    0x2d6e1a6: add    rsp,0x8
    0x2d6e1aa: pop    rbx
    0x2d6e1ab: pop    r14
    0x2d6e1ad: ret
    */
    throw "TODO: reconstruct 0x2d6e180";
}
// XP2 pending 0x2d6e1b0
bool GameCore::WorldBuilder::Player::Manager::ClearPlayerStartingPosition(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6e1b0: push   rbx
    0x2d6e1b1: sub    rsp,0x10
    0x2d6e1b5: mov    ebx,esi
    0x2d6e1b7: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6e1bc: mov    rdi,rax
    0x2d6e1bf: mov    esi,ebx
    0x2d6e1c1: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2d6e1c6: lea    rbx,[rsp+0x8]
    0x2d6e1cb: mov    rdi,rbx
    0x2d6e1ce: mov    rsi,rax
    0x2d6e1d1: call   1f2fae0 <GameCore::Configuration::Player::Instance::GetStartingPosition() const@plt>
    0x2d6e1d6: mov    rdi,rbx
    0x2d6e1d9: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d6e1de: test   al,al
    0x2d6e1e0: je     2d6e205
    0x2d6e1e2: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e1e7: mov    rbx,rax
    0x2d6e1ea: call   1fac340 <GameCore::Map::StartPosInfo::None()@plt>
    0x2d6e1ef: mov    QWORD PTR [rsp],rax
    0x2d6e1f3: lea    rsi,[rsp+0x8]
    0x2d6e1f8: mov    rdx,rsp
    0x2d6e1fb: mov    rdi,rbx
    0x2d6e1fe: call   1f1dcb0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo&&)@plt>
    0x2d6e203: jmp    2d6e207
    0x2d6e205: xor    eax,eax
    0x2d6e207: add    rsp,0x10
    0x2d6e20b: pop    rbx
    0x2d6e20c: ret
    */
    throw "TODO: reconstruct 0x2d6e1b0";
}
// XP2 pending 0x2d6e210
bool GameCore::WorldBuilder::Player::Manager::ClearStartingPosition(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d6e210: push   r14
    0x2d6e212: push   rbx
    0x2d6e213: push   rax
    0x2d6e214: mov    r14,rsi
    0x2d6e217: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e21c: mov    rbx,rax
    0x2d6e21f: call   1fac340 <GameCore::Map::StartPosInfo::None()@plt>
    0x2d6e224: mov    QWORD PTR [rsp],rax
    0x2d6e228: mov    rdx,rsp
    0x2d6e22b: mov    rdi,rbx
    0x2d6e22e: mov    rsi,r14
    0x2d6e231: call   1f1dcb0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo&&)@plt>
    0x2d6e236: add    rsp,0x8
    0x2d6e23a: pop    rbx
    0x2d6e23b: pop    r14
    0x2d6e23d: ret
    */
    throw "TODO: reconstruct 0x2d6e210";
}
// XP2 pending 0x2d6e240
bool GameCore::WorldBuilder::Player::Manager::SetEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eEra) {
    /* XP2 assembly
    0x2d6e240: push   rbp
    0x2d6e241: push   r15
    0x2d6e243: push   r14
    0x2d6e245: push   rbx
    0x2d6e246: push   rax
    0x2d6e247: mov    ebp,edx
    0x2d6e249: mov    r15d,esi
    0x2d6e24c: xor    eax,eax
    0x2d6e24e: cmp    ebp,0x45e1d15f
    0x2d6e254: cmove  ebp,eax
    0x2d6e257: cmp    ebp,0x23e4013a
    0x2d6e25d: mov    eax,0xffffffff
    0x2d6e262: cmove  ebp,eax
    0x2d6e265: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6e26a: mov    r14d,eax
    0x2d6e26d: lea    rdx,[rip+0x21e2cf]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e274: mov    edi,0x18
    0x2d6e279: mov    ecx,0x420
    0x2d6e27e: mov    r8d,0x33
    0x2d6e284: xor    r9d,r9d
    0x2d6e287: mov    esi,r14d
    0x2d6e28a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6e28f: mov    rbx,rax
    0x2d6e292: mov    rdi,rbx
    0x2d6e295: mov    esi,r15d
    0x2d6e298: mov    edx,ebp
    0x2d6e29a: call   1f4c370 <GameCore::WorldBuilder::Player::CommandSetEra::CommandSetEra(GameCore::PlayerTypes, GameCore::EraTypes)@plt>
    0x2d6e29f: mov    rdi,rbx
    0x2d6e2a2: call   1e7ec80 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayer() const@plt>
    0x2d6e2a7: test   al,al
    0x2d6e2a9: je     2d6e2c8
    0x2d6e2ab: mov    rax,QWORD PTR [rbx]
    0x2d6e2ae: mov    rdi,rbx
    0x2d6e2b1: call   QWORD PTR [rax+0x38]
    0x2d6e2b4: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e2b9: mov    rdi,rax
    0x2d6e2bc: mov    rsi,rbx
    0x2d6e2bf: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6e2c4: mov    al,0x1
    0x2d6e2c6: jmp    2d6e2d8
    0x2d6e2c8: test   rbx,rbx
    0x2d6e2cb: je     2d6e2d6
    0x2d6e2cd: mov    rax,QWORD PTR [rbx]
    0x2d6e2d0: mov    rdi,rbx
    0x2d6e2d3: call   QWORD PTR [rax+0x8]
    0x2d6e2d6: xor    eax,eax
    0x2d6e2d8: add    rsp,0x8
    0x2d6e2dc: pop    rbx
    0x2d6e2dd: pop    r14
    0x2d6e2df: pop    r15
    0x2d6e2e1: pop    rbp
    0x2d6e2e2: ret
    0x2d6e2e3: mov    rbp,rax
    0x2d6e2e6: lea    rdx,[rip+0x21e256]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e2ed: mov    ecx,0x420
    0x2d6e2f2: mov    r8d,0x33
    0x2d6e2f8: xor    r9d,r9d
    0x2d6e2fb: mov    rdi,rbx
    0x2d6e2fe: mov    esi,r14d
    0x2d6e301: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6e306: mov    rdi,rbp
    0x2d6e309: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6e240";
}
// XP2 pending 0x2d6e310
bool GameCore::WorldBuilder::Player::Manager::SetHasTech(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eTech, int iProgress) {
    /* XP2 assembly
    0x2d6e310: push   rbp
    0x2d6e311: push   r15
    0x2d6e313: push   r14
    0x2d6e315: push   r12
    0x2d6e317: push   rbx
    0x2d6e318: mov    r15d,ecx
    0x2d6e31b: mov    r12d,esi
    0x2d6e31e: mov    edi,edx
    0x2d6e320: call   1f8f060 <GameCore::Types::GetIndex(GameCore::TechTypes)@plt>
    0x2d6e325: mov    ebp,eax
    0x2d6e327: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6e32c: mov    r14d,eax
    0x2d6e32f: lea    rdx,[rip+0x21e20d]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e336: mov    edi,0x18
    0x2d6e33b: mov    ecx,0x433
    0x2d6e340: mov    r8d,0x33
    0x2d6e346: xor    r9d,r9d
    0x2d6e349: mov    esi,r14d
    0x2d6e34c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6e351: mov    rbx,rax
    0x2d6e354: mov    rdi,rbx
    0x2d6e357: mov    esi,r12d
    0x2d6e35a: mov    edx,ebp
    0x2d6e35c: mov    ecx,r15d
    0x2d6e35f: call   1f1adc0 <GameCore::WorldBuilder::Player::CommandSetTech::CommandSetTech(GameCore::PlayerTypes, GameCore::TechTypes, int)@plt>
    0x2d6e364: mov    rax,QWORD PTR [rbx]
    0x2d6e367: mov    rdi,rbx
    0x2d6e36a: call   QWORD PTR [rax+0x40]
    0x2d6e36d: test   al,al
    0x2d6e36f: je     2d6e38e
    0x2d6e371: mov    rax,QWORD PTR [rbx]
    0x2d6e374: mov    rdi,rbx
    0x2d6e377: call   QWORD PTR [rax+0x38]
    0x2d6e37a: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e37f: mov    rdi,rax
    0x2d6e382: mov    rsi,rbx
    0x2d6e385: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6e38a: mov    al,0x1
    0x2d6e38c: jmp    2d6e399
    0x2d6e38e: mov    rax,QWORD PTR [rbx]
    0x2d6e391: mov    rdi,rbx
    0x2d6e394: call   QWORD PTR [rax+0x8]
    0x2d6e397: xor    eax,eax
    0x2d6e399: pop    rbx
    0x2d6e39a: pop    r12
    0x2d6e39c: pop    r14
    0x2d6e39e: pop    r15
    0x2d6e3a0: pop    rbp
    0x2d6e3a1: ret
    0x2d6e3a2: mov    rbp,rax
    0x2d6e3a5: lea    rdx,[rip+0x21e197]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e3ac: mov    ecx,0x433
    0x2d6e3b1: mov    r8d,0x33
    0x2d6e3b7: xor    r9d,r9d
    0x2d6e3ba: mov    rdi,rbx
    0x2d6e3bd: mov    esi,r14d
    0x2d6e3c0: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6e3c5: mov    rdi,rbp
    0x2d6e3c8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6e310";
}
// XP2 pending 0x2d6e3d0
bool GameCore::WorldBuilder::Player::Manager::SetHasCivic(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eCivic, int iProgress) {
    /* XP2 assembly
    0x2d6e3d0: push   rbp
    0x2d6e3d1: push   r15
    0x2d6e3d3: push   r14
    0x2d6e3d5: push   r12
    0x2d6e3d7: push   rbx
    0x2d6e3d8: mov    r15d,ecx
    0x2d6e3db: mov    r12d,esi
    0x2d6e3de: mov    edi,edx
    0x2d6e3e0: call   1ee13e0 <GameCore::Types::GetIndex(GameCore::CivicTypes)@plt>
    0x2d6e3e5: mov    ebp,eax
    0x2d6e3e7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6e3ec: mov    r14d,eax
    0x2d6e3ef: lea    rdx,[rip+0x21e14d]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e3f6: mov    edi,0x18
    0x2d6e3fb: mov    ecx,0x446
    0x2d6e400: mov    r8d,0x33
    0x2d6e406: xor    r9d,r9d
    0x2d6e409: mov    esi,r14d
    0x2d6e40c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6e411: mov    rbx,rax
    0x2d6e414: mov    rdi,rbx
    0x2d6e417: mov    esi,r12d
    0x2d6e41a: mov    edx,ebp
    0x2d6e41c: mov    ecx,r15d
    0x2d6e41f: call   1e81fd0 <GameCore::WorldBuilder::Player::CommandSetCivic::CommandSetCivic(GameCore::PlayerTypes, GameCore::CivicTypes, int)@plt>
    0x2d6e424: mov    rax,QWORD PTR [rbx]
    0x2d6e427: mov    rdi,rbx
    0x2d6e42a: call   QWORD PTR [rax+0x40]
    0x2d6e42d: test   al,al
    0x2d6e42f: je     2d6e44e
    0x2d6e431: mov    rax,QWORD PTR [rbx]
    0x2d6e434: mov    rdi,rbx
    0x2d6e437: call   QWORD PTR [rax+0x38]
    0x2d6e43a: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e43f: mov    rdi,rax
    0x2d6e442: mov    rsi,rbx
    0x2d6e445: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6e44a: mov    al,0x1
    0x2d6e44c: jmp    2d6e459
    0x2d6e44e: mov    rax,QWORD PTR [rbx]
    0x2d6e451: mov    rdi,rbx
    0x2d6e454: call   QWORD PTR [rax+0x8]
    0x2d6e457: xor    eax,eax
    0x2d6e459: pop    rbx
    0x2d6e45a: pop    r12
    0x2d6e45c: pop    r14
    0x2d6e45e: pop    r15
    0x2d6e460: pop    rbp
    0x2d6e461: ret
    0x2d6e462: mov    rbp,rax
    0x2d6e465: lea    rdx,[rip+0x21e0d7]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e46c: mov    ecx,0x446
    0x2d6e471: mov    r8d,0x33
    0x2d6e477: xor    r9d,r9d
    0x2d6e47a: mov    rdi,rbx
    0x2d6e47d: mov    esi,r14d
    0x2d6e480: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6e485: mov    rdi,rbp
    0x2d6e488: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6e3d0";
}
// XP2 pending 0x2d6e490
bool GameCore::WorldBuilder::Player::Manager::SetGold(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount) {
    /* XP2 assembly
    0x2d6e490: push   rbp
    0x2d6e491: push   r15
    0x2d6e493: push   r14
    0x2d6e495: push   rbx
    0x2d6e496: push   rax
    0x2d6e497: mov    rbp,rdx
    0x2d6e49a: mov    r15d,esi
    0x2d6e49d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6e4a2: mov    r14d,eax
    0x2d6e4a5: lea    rdx,[rip+0x21e097]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e4ac: mov    edi,0x18
    0x2d6e4b1: mov    ecx,0x457
    0x2d6e4b6: mov    r8d,0x33
    0x2d6e4bc: xor    r9d,r9d
    0x2d6e4bf: mov    esi,r14d
    0x2d6e4c2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6e4c7: mov    rbx,rax
    0x2d6e4ca: mov    rdi,rsp
    0x2d6e4cd: mov    rsi,rbp
    0x2d6e4d0: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6e4d5: mov    rdx,rsp
    0x2d6e4d8: mov    rdi,rbx
    0x2d6e4db: mov    esi,r15d
    0x2d6e4de: call   1e1c640 <GameCore::WorldBuilder::Player::CommandSetGold::CommandSetGold(GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x2d6e4e3: mov    rax,QWORD PTR [rbx]
    0x2d6e4e6: mov    rdi,rbx
    0x2d6e4e9: call   QWORD PTR [rax+0x40]
    0x2d6e4ec: test   al,al
    0x2d6e4ee: je     2d6e50d
    0x2d6e4f0: mov    rax,QWORD PTR [rbx]
    0x2d6e4f3: mov    rdi,rbx
    0x2d6e4f6: call   QWORD PTR [rax+0x38]
    0x2d6e4f9: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e4fe: mov    rdi,rax
    0x2d6e501: mov    rsi,rbx
    0x2d6e504: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6e509: mov    al,0x1
    0x2d6e50b: jmp    2d6e518
    0x2d6e50d: mov    rax,QWORD PTR [rbx]
    0x2d6e510: mov    rdi,rbx
    0x2d6e513: call   QWORD PTR [rax+0x8]
    0x2d6e516: xor    eax,eax
    0x2d6e518: add    rsp,0x8
    0x2d6e51c: pop    rbx
    0x2d6e51d: pop    r14
    0x2d6e51f: pop    r15
    0x2d6e521: pop    rbp
    0x2d6e522: ret
    0x2d6e523: mov    rbp,rax
    0x2d6e526: lea    rdx,[rip+0x21e016]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e52d: mov    ecx,0x457
    0x2d6e532: mov    r8d,0x33
    0x2d6e538: xor    r9d,r9d
    0x2d6e53b: mov    rdi,rbx
    0x2d6e53e: mov    esi,r14d
    0x2d6e541: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6e546: mov    rdi,rbp
    0x2d6e549: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6e490";
}
// XP2 pending 0x2d6e550
bool GameCore::WorldBuilder::Player::Manager::SetFaith(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount) {
    /* XP2 assembly
    0x2d6e550: push   rbp
    0x2d6e551: push   r15
    0x2d6e553: push   r14
    0x2d6e555: push   rbx
    0x2d6e556: push   rax
    0x2d6e557: mov    rbp,rdx
    0x2d6e55a: mov    r15d,esi
    0x2d6e55d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6e562: mov    r14d,eax
    0x2d6e565: lea    rdx,[rip+0x21dfd7]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e56c: mov    edi,0x18
    0x2d6e571: mov    ecx,0x468
    0x2d6e576: mov    r8d,0x33
    0x2d6e57c: xor    r9d,r9d
    0x2d6e57f: mov    esi,r14d
    0x2d6e582: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6e587: mov    rbx,rax
    0x2d6e58a: mov    rdi,rsp
    0x2d6e58d: mov    rsi,rbp
    0x2d6e590: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6e595: mov    rdx,rsp
    0x2d6e598: mov    rdi,rbx
    0x2d6e59b: mov    esi,r15d
    0x2d6e59e: call   1ec73e0 <GameCore::WorldBuilder::Player::CommandSetFaith::CommandSetFaith(GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x2d6e5a3: mov    rax,QWORD PTR [rbx]
    0x2d6e5a6: mov    rdi,rbx
    0x2d6e5a9: call   QWORD PTR [rax+0x40]
    0x2d6e5ac: test   al,al
    0x2d6e5ae: je     2d6e5cd
    0x2d6e5b0: mov    rax,QWORD PTR [rbx]
    0x2d6e5b3: mov    rdi,rbx
    0x2d6e5b6: call   QWORD PTR [rax+0x38]
    0x2d6e5b9: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e5be: mov    rdi,rax
    0x2d6e5c1: mov    rsi,rbx
    0x2d6e5c4: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6e5c9: mov    al,0x1
    0x2d6e5cb: jmp    2d6e5d8
    0x2d6e5cd: mov    rax,QWORD PTR [rbx]
    0x2d6e5d0: mov    rdi,rbx
    0x2d6e5d3: call   QWORD PTR [rax+0x8]
    0x2d6e5d6: xor    eax,eax
    0x2d6e5d8: add    rsp,0x8
    0x2d6e5dc: pop    rbx
    0x2d6e5dd: pop    r14
    0x2d6e5df: pop    r15
    0x2d6e5e1: pop    rbp
    0x2d6e5e2: ret
    0x2d6e5e3: mov    rbp,rax
    0x2d6e5e6: lea    rdx,[rip+0x21df56]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e5ed: mov    ecx,0x468
    0x2d6e5f2: mov    r8d,0x33
    0x2d6e5f8: xor    r9d,r9d
    0x2d6e5fb: mov    rdi,rbx
    0x2d6e5fe: mov    esi,r14d
    0x2d6e601: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6e606: mov    rdi,rbp
    0x2d6e609: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6e550";
}
// XP2 pending 0x2d6e610
GameCore::PlayerTypes GameCore::WorldBuilder::Player::Manager::AddPlayer(bool bAI) {
    /* XP2 assembly
    0x2d6e610: push   rbp
    0x2d6e611: push   r15
    0x2d6e613: push   r14
    0x2d6e615: push   rbx
    0x2d6e616: push   rax
    0x2d6e617: mov    r14d,esi
    0x2d6e61a: xor    ebp,ebp
    0x2d6e61c: mov    ebx,0xffffffff
    0x2d6e621: call   1f880a0 <GameCore::Configuration::Game::GetInstance()@plt>
    0x2d6e626: mov    r15,rax
    0x2d6e629: nop    DWORD PTR [rax+0x0]
    0x2d6e630: mov    rdi,r15
    0x2d6e633: mov    esi,ebp
    0x2d6e635: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2d6e63a: mov    rdi,rax
    0x2d6e63d: call   1fb9118 <GameCore::Configuration::Player::Instance::GetSlotStatus() const@plt>
    0x2d6e642: or     eax,0x2
    0x2d6e645: cmp    eax,0x2
    0x2d6e648: cmove  ebx,ebp
    0x2d6e64b: add    ebp,0x1
    0x2d6e64e: cmp    ebp,0x3f
    0x2d6e651: ja     2d6e658
    0x2d6e653: cmp    eax,0x2
    0x2d6e656: jne    2d6e630
    0x2d6e658: cmp    ebx,0xffffffff
    0x2d6e65b: je     2d6e679
    0x2d6e65d: xor    r14b,0x1
    0x2d6e661: movzx  eax,r14b
    0x2d6e665: lea    edx,[rax+rax*1]
    0x2d6e668: add    edx,0x1
    0x2d6e66b: mov    esi,ebx
    0x2d6e66d: call   1f2e040 <GameCore::WorldBuilder::Player::Manager::SetPlayerSlotStatus(GameCore::PlayerTypes, GameCore::SlotStatus)@plt>
    0x2d6e672: mov    esi,ebx
    0x2d6e674: call   1ed7ed0 <GameCore::WorldBuilder::Player::Manager::InitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6e679: mov    eax,ebx
    0x2d6e67b: add    rsp,0x8
    0x2d6e67f: pop    rbx
    0x2d6e680: pop    r14
    0x2d6e682: pop    r15
    0x2d6e684: pop    rbp
    0x2d6e685: ret
    */
    throw "TODO: reconstruct 0x2d6e610";
}
// XP2 pending 0x2d6cbf0
GameCore::WorldBuilder::Player::Manager & GameCore::WorldBuilder::Player::Manager::GetInstance() {
    /* XP2 assembly
    0x2d6cbf0: push   rax
    0x2d6cbf1: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d6cbf6: mov    rdi,rax
    0x2d6cbf9: call   1e16610 <GameCore::WorldBuilder::Manager::GetPlayerManager()@plt>
    0x2d6cbfe: pop    rcx
    0x2d6cbff: ret
    */
    throw "TODO: reconstruct 0x2d6cbf0";
}
// XP2 pending 0x2d6cd60
void GameCore::WorldBuilder::Player::Manager::OnPlayerAdded() {
    /* XP2 assembly
    0x2d6cd60: push   rax
    0x2d6cd61: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d6cd66: mov    rcx,QWORD PTR [rax]
    0x2d6cd69: mov    r8,QWORD PTR [rcx+0x90]
    0x2d6cd70: lea    rdx,[rip+0x21f81f]        # 2f8c596 <rapidjson::internal::Pow10(int)::e+0xa86>
    0x2d6cd77: mov    esi,0x2
    0x2d6cd7c: xor    ecx,ecx
    0x2d6cd7e: mov    rdi,rax
    0x2d6cd81: pop    rax
    0x2d6cd82: jmp    r8
    */
    throw "TODO: reconstruct 0x2d6cd60";
}
// XP2 pending 0x2d6ce30
void GameCore::WorldBuilder::Player::Manager::OnPlayerRemoved(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6ce30: push   r14
    0x2d6ce32: push   rbx
    0x2d6ce33: push   rax
    0x2d6ce34: mov    ebx,edi
    0x2d6ce36: mov    r14,rsp
    0x2d6ce39: mov    rdi,r14
    0x2d6ce3c: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x2d6ce41: mov    rdi,r14
    0x2d6ce44: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6ce49: mov    rcx,QWORD PTR [rax]
    0x2d6ce4c: mov    rdi,rax
    0x2d6ce4f: mov    esi,ebx
    0x2d6ce51: call   QWORD PTR [rcx+0x20]
    0x2d6ce54: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d6ce59: mov    rbx,rax
    0x2d6ce5c: mov    rax,QWORD PTR [rbx]
    0x2d6ce5f: mov    r14,QWORD PTR [rax+0x90]
    0x2d6ce66: mov    rdi,rsp
    0x2d6ce69: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x2d6ce6e: lea    rdx,[rip+0x21f73a]        # 2f8c5af <rapidjson::internal::Pow10(int)::e+0xa9f>
    0x2d6ce75: mov    esi,0x2
    0x2d6ce7a: mov    rdi,rbx
    0x2d6ce7d: mov    rcx,rax
    0x2d6ce80: call   r14
    0x2d6ce83: mov    rdi,rsp
    0x2d6ce86: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6ce8b: add    rsp,0x8
    0x2d6ce8f: pop    rbx
    0x2d6ce90: pop    r14
    0x2d6ce92: ret
    0x2d6ce93: mov    rbx,rax
    0x2d6ce96: mov    rdi,rsp
    0x2d6ce99: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6ce9e: mov    rdi,rbx
    0x2d6cea1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6ce30";
}
// XP2 pending 0x2d6d150
void GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6d150: push   r14
    0x2d6d152: push   rbx
    0x2d6d153: push   rax
    0x2d6d154: mov    ebx,edi
    0x2d6d156: mov    r14,rsp
    0x2d6d159: mov    rdi,r14
    0x2d6d15c: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x2d6d161: mov    rdi,r14
    0x2d6d164: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6d169: mov    rcx,QWORD PTR [rax]
    0x2d6d16c: mov    rdi,rax
    0x2d6d16f: mov    esi,ebx
    0x2d6d171: call   QWORD PTR [rcx+0x20]
    0x2d6d174: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d6d179: mov    rbx,rax
    0x2d6d17c: mov    rax,QWORD PTR [rbx]
    0x2d6d17f: mov    r14,QWORD PTR [rax+0x90]
    0x2d6d186: mov    rdi,rsp
    0x2d6d189: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x2d6d18e: lea    rdx,[rip+0x21f435]        # 2f8c5ca <rapidjson::internal::Pow10(int)::e+0xaba>
    0x2d6d195: mov    esi,0x2
    0x2d6d19a: mov    rdi,rbx
    0x2d6d19d: mov    rcx,rax
    0x2d6d1a0: call   r14
    0x2d6d1a3: mov    rdi,rsp
    0x2d6d1a6: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6d1ab: add    rsp,0x8
    0x2d6d1af: pop    rbx
    0x2d6d1b0: pop    r14
    0x2d6d1b2: ret
    0x2d6d1b3: mov    rbx,rax
    0x2d6d1b6: mov    rdi,rsp
    0x2d6d1b9: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6d1be: mov    rdi,rbx
    0x2d6d1c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6d150";
}
// XP2 pending 0x2d6d470
void GameCore::WorldBuilder::Player::Manager::OnPlayerTechEdited(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eTech, int iProgress) {
    /* XP2 assembly
    0x2d6d470: push   rbp
    0x2d6d471: push   r15
    0x2d6d473: push   r14
    0x2d6d475: push   rbx
    0x2d6d476: push   rax
    0x2d6d477: mov    r14d,edx
    0x2d6d47a: mov    r15d,esi
    0x2d6d47d: mov    ebx,edi
    0x2d6d47f: mov    rbp,rsp
    0x2d6d482: mov    rdi,rbp
    0x2d6d485: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x2d6d48a: mov    rdi,rbp
    0x2d6d48d: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6d492: mov    rcx,QWORD PTR [rax]
    0x2d6d495: mov    rdi,rax
    0x2d6d498: mov    esi,ebx
    0x2d6d49a: call   QWORD PTR [rcx+0x20]
    0x2d6d49d: mov    rdi,rsp
    0x2d6d4a0: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6d4a5: mov    rcx,QWORD PTR [rax]
    0x2d6d4a8: mov    rdi,rax
    0x2d6d4ab: mov    esi,r15d
    0x2d6d4ae: call   QWORD PTR [rcx+0x20]
    0x2d6d4b1: mov    rdi,rsp
    0x2d6d4b4: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6d4b9: mov    rcx,QWORD PTR [rax]
    0x2d6d4bc: mov    rdi,rax
    0x2d6d4bf: mov    esi,r14d
    0x2d6d4c2: call   QWORD PTR [rcx+0x20]
    0x2d6d4c5: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d6d4ca: mov    rbx,rax
    0x2d6d4cd: mov    rax,QWORD PTR [rbx]
    0x2d6d4d0: mov    rbp,QWORD PTR [rax+0x90]
    0x2d6d4d7: mov    rdi,rsp
    0x2d6d4da: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x2d6d4df: lea    rdx,[rip+0x21f0fe]        # 2f8c5e4 <rapidjson::internal::Pow10(int)::e+0xad4>
    0x2d6d4e6: mov    esi,0x2
    0x2d6d4eb: mov    rdi,rbx
    0x2d6d4ee: mov    rcx,rax
    0x2d6d4f1: call   rbp
    0x2d6d4f3: mov    rdi,rsp
    0x2d6d4f6: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6d4fb: add    rsp,0x8
    0x2d6d4ff: pop    rbx
    0x2d6d500: pop    r14
    0x2d6d502: pop    r15
    0x2d6d504: pop    rbp
    0x2d6d505: ret
    0x2d6d506: mov    rbx,rax
    0x2d6d509: mov    rdi,rsp
    0x2d6d50c: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6d511: mov    rdi,rbx
    0x2d6d514: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6d470";
}
// XP2 pending 0x2d6d680
void GameCore::WorldBuilder::Player::Manager::OnPlayerCivicEdited(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eCivic, int iProgress) {
    /* XP2 assembly
    0x2d6d680: push   rbp
    0x2d6d681: push   r15
    0x2d6d683: push   r14
    0x2d6d685: push   rbx
    0x2d6d686: push   rax
    0x2d6d687: mov    r14d,edx
    0x2d6d68a: mov    r15d,esi
    0x2d6d68d: mov    ebx,edi
    0x2d6d68f: mov    rbp,rsp
    0x2d6d692: mov    rdi,rbp
    0x2d6d695: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x2d6d69a: mov    rdi,rbp
    0x2d6d69d: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6d6a2: mov    rcx,QWORD PTR [rax]
    0x2d6d6a5: mov    rdi,rax
    0x2d6d6a8: mov    esi,ebx
    0x2d6d6aa: call   QWORD PTR [rcx+0x20]
    0x2d6d6ad: mov    rdi,rsp
    0x2d6d6b0: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6d6b5: mov    rcx,QWORD PTR [rax]
    0x2d6d6b8: mov    rdi,rax
    0x2d6d6bb: mov    esi,r15d
    0x2d6d6be: call   QWORD PTR [rcx+0x20]
    0x2d6d6c1: mov    rdi,rsp
    0x2d6d6c4: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6d6c9: mov    rcx,QWORD PTR [rax]
    0x2d6d6cc: mov    rdi,rax
    0x2d6d6cf: mov    esi,r14d
    0x2d6d6d2: call   QWORD PTR [rcx+0x20]
    0x2d6d6d5: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d6d6da: mov    rbx,rax
    0x2d6d6dd: mov    rax,QWORD PTR [rbx]
    0x2d6d6e0: mov    rbp,QWORD PTR [rax+0x90]
    0x2d6d6e7: mov    rdi,rsp
    0x2d6d6ea: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x2d6d6ef: lea    rdx,[rip+0x21ef0c]        # 2f8c602 <rapidjson::internal::Pow10(int)::e+0xaf2>
    0x2d6d6f6: mov    esi,0x2
    0x2d6d6fb: mov    rdi,rbx
    0x2d6d6fe: mov    rcx,rax
    0x2d6d701: call   rbp
    0x2d6d703: mov    rdi,rsp
    0x2d6d706: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6d70b: add    rsp,0x8
    0x2d6d70f: pop    rbx
    0x2d6d710: pop    r14
    0x2d6d712: pop    r15
    0x2d6d714: pop    rbp
    0x2d6d715: ret
    0x2d6d716: mov    rbx,rax
    0x2d6d719: mov    rdi,rsp
    0x2d6d71c: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6d721: mov    rdi,rbx
    0x2d6d724: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6d680";
}
// XP2 pending 0x2d6dc00
void GameCore::WorldBuilder::Player::Manager::OnStartPosChanged(int iPlot) {
    /* XP2 assembly
    0x2d6dc00: push   r14
    0x2d6dc02: push   rbx
    0x2d6dc03: push   rax
    0x2d6dc04: mov    ebx,edi
    0x2d6dc06: mov    r14,rsp
    0x2d6dc09: mov    rdi,r14
    0x2d6dc0c: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x2d6dc11: mov    rdi,r14
    0x2d6dc14: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6dc19: mov    rcx,QWORD PTR [rax]
    0x2d6dc1c: mov    rdi,rax
    0x2d6dc1f: mov    esi,ebx
    0x2d6dc21: call   QWORD PTR [rcx+0x20]
    0x2d6dc24: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d6dc29: mov    rbx,rax
    0x2d6dc2c: mov    rax,QWORD PTR [rbx]
    0x2d6dc2f: mov    r14,QWORD PTR [rax+0x90]
    0x2d6dc36: mov    rdi,rsp
    0x2d6dc39: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x2d6dc3e: lea    rdx,[rip+0x21e9dc]        # 2f8c621 <rapidjson::internal::Pow10(int)::e+0xb11>
    0x2d6dc45: mov    esi,0x2
    0x2d6dc4a: mov    rdi,rbx
    0x2d6dc4d: mov    rcx,rax
    0x2d6dc50: call   r14
    0x2d6dc53: mov    rdi,rsp
    0x2d6dc56: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6dc5b: add    rsp,0x8
    0x2d6dc5f: pop    rbx
    0x2d6dc60: pop    r14
    0x2d6dc62: ret
    0x2d6dc63: mov    rbx,rax
    0x2d6dc66: mov    rdi,rsp
    0x2d6dc69: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6dc6e: mov    rdi,rbx
    0x2d6dc71: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6dc00";
}
// XP2 pending 0x2d6cc00
bool GameCore::WorldBuilder::Player::Manager::DoInitializePlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6cc00: push   rbp
    0x2d6cc01: push   r14
    0x2d6cc03: push   rbx
    0x2d6cc04: sub    rsp,0x20
    0x2d6cc08: mov    ebx,esi
    0x2d6cc0a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cc0f: mov    rdi,rax
    0x2d6cc12: mov    esi,ebx
    0x2d6cc14: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6cc19: test   al,al
    0x2d6cc1b: je     2d6cd50
    0x2d6cc21: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6cc26: mov    rdi,rax
    0x2d6cc29: mov    esi,ebx
    0x2d6cc2b: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6cc30: mov    r14,rax
    0x2d6cc33: mov    rdi,r14
    0x2d6cc36: call   1fb9118 <GameCore::Configuration::Player::Instance::GetSlotStatus() const@plt>
    0x2d6cc3b: xor    ebp,ebp
    0x2d6cc3d: cmp    eax,0x3
    0x2d6cc40: ja     2d6cd52
    0x2d6cc46: cmp    eax,0x2
    0x2d6cc49: je     2d6cd52
    0x2d6cc4f: mov    rdi,r14
    0x2d6cc52: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x2d6cc57: cmp    eax,0xffffffff
    0x2d6cc5a: je     2d6cc81
    0x2d6cc5c: mov    rdi,r14
    0x2d6cc5f: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x2d6cc64: test   eax,eax
    0x2d6cc66: je     2d6cc81
    0x2d6cc68: mov    rdi,r14
    0x2d6cc6b: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2d6cc70: cmp    eax,0xffffffff
    0x2d6cc73: je     2d6cc81
    0x2d6cc75: mov    rdi,r14
    0x2d6cc78: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2d6cc7d: test   eax,eax
    0x2d6cc7f: jne    2d6ccbf
    0x2d6cc81: mov    rdi,r14
    0x2d6cc84: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x2d6cc89: test   eax,eax
    0x2d6cc8b: jne    2d6cca8
    0x2d6cc8d: mov    rdi,r14
    0x2d6cc90: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2d6cc95: test   eax,eax
    0x2d6cc97: jne    2d6cca8
    0x2d6cc99: lea    rsi,[rip+0x1d081b]        # 2f3d4bb <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x23fb>
    0x2d6cca0: mov    rdi,r14
    0x2d6cca3: call   1ef6750 <GameCore::Configuration::Player::Instance::SetLeaderTypeName(char const*)@plt>
    0x2d6cca8: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2d6ccad: mov    rdi,rax
    0x2d6ccb0: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x2d6ccb5: mov    edi,ebx
    0x2d6ccb7: mov    rsi,rax
    0x2d6ccba: call   1e2d970 <GameCore::Game::Initializer::ResolveRandomLeader(GameCore::PlayerTypes, GameCore::Configuration::Game::Instance&)@plt>
    0x2d6ccbf: lea    rdi,[rsp+0x8]
    0x2d6ccc4: mov    esi,0x2fa6252b
    0x2d6ccc9: mov    edx,0x237ddda8
    0x2d6ccce: call   1f082f0 <GameCore::Reporting::ConfigurationEvent::Type::Type(unsigned int, unsigned int)@plt>
    0x2d6ccd3: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2d6ccd8: mov    rdi,rax
    0x2d6ccdb: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x2d6cce0: mov    rdi,rax
    0x2d6cce3: call   1e64430 <GameCore::Configuration::Game::Instance::EditRootValues()@plt>
    0x2d6cce8: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d6cced: mov    esi,ebx
    0x2d6ccef: mov    rdx,rax
    0x2d6ccf2: call   1f336a0 <GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type, GameCore::PlayerTypes, Data::TypedVariantMap&)@plt>
    0x2d6ccf7: mov    rdi,r14
    0x2d6ccfa: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2d6ccff: mov    bpl,0x1
    0x2d6cd02: cmp    eax,0xffffffff
    0x2d6cd05: je     2d6cd52
    0x2d6cd07: lea    r14,[rsp+0x10]
    0x2d6cd0c: mov    rdi,r14
    0x2d6cd0f: call   1f05a40 <GameCore::Player::InitializationParameters::InitializationParameters()@plt>
    0x2d6cd14: mov    BYTE PTR [rsp+0x18],0x1
    0x2d6cd19: mov    DWORD PTR [rsp+0x10],ebx
    0x2d6cd1d: call   1e6e630 <GameCore::Player::Manager::Edit()@plt>
    0x2d6cd22: mov    rdi,rax
    0x2d6cd25: mov    rsi,r14
    0x2d6cd28: call   1eaedc0 <GameCore::Player::Manager::InitializePlayer(GameCore::Player::InitializationParameters const&)@plt>
    0x2d6cd2d: call   1e6e630 <GameCore::Player::Manager::Edit()@plt>
    0x2d6cd32: mov    rdi,rax
    0x2d6cd35: mov    esi,ebx
    0x2d6cd37: call   1f0a7f0 <GameCore::Player::Manager::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2d6cd3c: mov    rdi,rax
    0x2d6cd3f: call   1f2e470 <GameCore::Player::Instance::EditEras()@plt>
    0x2d6cd44: xor    esi,esi
    0x2d6cd46: mov    rdi,rax
    0x2d6cd49: call   1ebf9c0 <GameCore::Player::Eras::SetEra(GameCore::EraTypes)@plt>
    0x2d6cd4e: jmp    2d6cd52
    0x2d6cd50: xor    ebp,ebp
    0x2d6cd52: mov    eax,ebp
    0x2d6cd54: add    rsp,0x20
    0x2d6cd58: pop    rbx
    0x2d6cd59: pop    r14
    0x2d6cd5b: pop    rbp
    0x2d6cd5c: ret
    */
    throw "TODO: reconstruct 0x2d6cc00";
}
#endif // XP2 scaffold
