#include "xp2/GameCore/Player/Manager.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2667930
GameCore::PlayerTypes Manager::GetLocalObserver() const {
    /* XP2 assembly
    0x2667930: mov    eax,DWORD PTR [rdi+0x1c6c]
    0x2667936: ret
    */
    xp2::unimplemented(0x2667930);
}

// XP2 pending 0x2667940
bool Manager::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2667940: mov    eax,DWORD PTR [rdi+0x1c6c]
    0x2667946: cmp    eax,esi
    0x2667948: sete   cl
    0x266794b: cmp    eax,0x3e8
    0x2667950: sete   al
    0x2667953: or     al,cl
    0x2667955: ret
    */
    xp2::unimplemented(0x2667940);
}

// XP2 pending 0x2b52b80
void Manager::SetAsObserver(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2b52b80: push   rbp
    0x2b52b81: push   rbx
    0x2b52b82: push   rax
    0x2b52b83: mov    ebp,esi
    0x2b52b85: mov    rbx,rdi
    0x2b52b88: call   1e89020 <GameCore::Player::Manager::IsAlive(GameCore::PlayerTypes) const@plt>
    0x2b52b8d: test   al,al
    0x2b52b8f: jne    2b52c1d
    0x2b52b95: mov    rdi,rbx
    0x2b52b98: mov    esi,ebp
    0x2b52b9a: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2b52b9f: mov    rdi,rax
    0x2b52ba2: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2b52ba7: test   al,al
    0x2b52ba9: je     2b52c1d
    0x2b52bab: call   1f4b360 <GameCore::Context::Globals::EditConfiguration()@plt>
    0x2b52bb0: mov    rdi,rax
    0x2b52bb3: mov    esi,ebp
    0x2b52bb5: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2b52bba: mov    esi,0x4
    0x2b52bbf: mov    rdi,rax
    0x2b52bc2: call   1fb29c0 <GameCore::Configuration::Player::Instance::SetSlotStatus(GameCore::SlotStatus)@plt>
    0x2b52bc7: mov    rax,QWORD PTR [rip+0xfcc7f2]        # 3b1f3c0 <GameCore::Configuration::Player::Key_SlotStatus-0xe5a50>
    0x2b52bce: mov    edx,DWORD PTR [rax]
    0x2b52bd0: mov    rdi,rsp
    0x2b52bd3: mov    esi,0x6d134254
    0x2b52bd8: call   1f082f0 <GameCore::Reporting::ConfigurationEvent::Type::Type(unsigned int, unsigned int)@plt>
    0x2b52bdd: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2b52be2: mov    rdi,rax
    0x2b52be5: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x2b52bea: mov    rdi,rax
    0x2b52bed: call   1e64430 <GameCore::Configuration::Game::Instance::EditRootValues()@plt>
    0x2b52bf2: mov    rdi,QWORD PTR [rsp]
    0x2b52bf6: mov    esi,ebp
    0x2b52bf8: mov    rdx,rax
    0x2b52bfb: call   1f336a0 <GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type, GameCore::PlayerTypes, Data::TypedVariantMap&)@plt>
    0x2b52c00: mov    edi,ebp
    0x2b52c02: call   1e8ac60 <GameCore::Player::Processor::PlayerTypeChanged(GameCore::PlayerTypes)@plt>
    0x2b52c07: call   1e2cd20 <GameCore::Context::Globals::GetLocalPlayer()@plt>
    0x2b52c0c: cmp    eax,ebp
    0x2b52c0e: jne    2b52c1d
    0x2b52c10: mov    esi,0x3e8
    0x2b52c15: mov    rdi,rbx
    0x2b52c18: call   1e93490 <GameCore::Player::Manager::SetLocalObserverTo(GameCore::PlayerTypes)@plt>
    0x2b52c1d: add    rsp,0x8
    0x2b52c21: pop    rbx
    0x2b52c22: pop    rbp
    0x2b52c23: ret
    */
    xp2::unimplemented(0x2b52b80);
}

// XP2 pending 0x2b52d80
void Manager::InitializeLocalObserver(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2b52d80: mov    DWORD PTR [rdi+0x1c6c],esi
    0x2b52d86: ret
    */
    xp2::unimplemented(0x2b52d80);
}

// XP2 pending 0x2b52e00
const char * Manager::GetCivilizationName(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2b52e00: push   r15
    0x2b52e02: push   r14
    0x2b52e04: push   rbx
    0x2b52e05: mov    ebx,esi
    0x2b52e07: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2b52e0c: test   al,al
    0x2b52e0e: je     2b52e56
    0x2b52e10: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2b52e15: mov    rdi,rax
    0x2b52e18: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2b52e1d: mov    r14,rax
    0x2b52e20: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2b52e25: mov    r15,rax
    0x2b52e28: mov    rdi,r14
    0x2b52e2b: mov    esi,ebx
    0x2b52e2d: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2b52e32: mov    rdi,rax
    0x2b52e35: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2b52e3a: mov    rdi,r15
    0x2b52e3d: mov    esi,eax
    0x2b52e3f: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x2b52e44: test   rax,rax
    0x2b52e47: je     2b52e56
    0x2b52e49: mov    rdi,rax
    0x2b52e4c: pop    rbx
    0x2b52e4d: pop    r14
    0x2b52e4f: pop    r15
    0x2b52e51: jmp    1f1ca90 <GameCore::Definition::Civilization::GetTypeName() const@plt>
    0x2b52e56: lea    rax,[rip+0x412fe7]        # 2f65e44 <Serialization::CurrentVersion+0xdc>
    0x2b52e5d: pop    rbx
    0x2b52e5e: pop    r14
    0x2b52e60: pop    r15
    0x2b52e62: ret
    */
    xp2::unimplemented(0x2b52e00);
}

// XP2 pending 0x2b52ec0
const GameCore::Player::PropertyValue * Manager::FindProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const {
    /* XP2 assembly
    0x2b52ec0: push   rbp
    0x2b52ec1: push   r14
    0x2b52ec3: push   rbx
    0x2b52ec4: mov    r14d,ecx
    0x2b52ec7: mov    ebp,edx
    0x2b52ec9: mov    rbx,rdi
    0x2b52ecc: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2b52ed1: test   rax,rax
    0x2b52ed4: je     2b52f0e
    0x2b52ed6: mov    rdi,rax
    0x2b52ed9: call   1f53670 <GameCore::Player::Instance::GetDynamicProperties() const@plt>
    0x2b52ede: mov    rcx,QWORD PTR [rax]
    0x2b52ee1: mov    rdi,rax
    0x2b52ee4: mov    esi,ebp
    0x2b52ee6: call   QWORD PTR [rcx+0x60]
    0x2b52ee9: test   rax,rax
    0x2b52eec: je     2b52f0e
    0x2b52eee: mov    rdi,rax
    0x2b52ef1: call   1ec2200 <Data::TypedVariant::operator Data::TypedVariantKeyedContainer const*() const@plt>
    0x2b52ef6: test   rax,rax
    0x2b52ef9: je     2b52f0e
    0x2b52efb: mov    rcx,QWORD PTR [rax]
    0x2b52efe: mov    rcx,QWORD PTR [rcx+0x60]
    0x2b52f02: mov    rdi,rax
    0x2b52f05: mov    esi,r14d
    0x2b52f08: pop    rbx
    0x2b52f09: pop    r14
    0x2b52f0b: pop    rbp
    0x2b52f0c: jmp    rcx
    0x2b52f0e: mov    rdi,rbx
    0x2b52f11: mov    esi,ebp
    0x2b52f13: mov    edx,r14d
    0x2b52f16: pop    rbx
    0x2b52f17: pop    r14
    0x2b52f19: pop    rbp
    0x2b52f1a: jmp    1f16550 <GameCore::Player::Manager::FindDefaultProperty(unsigned int, unsigned int) const@plt>
    */
    xp2::unimplemented(0x2b52ec0);
}

// XP2 pending 0x2b52f20
const GameCore::Player::PropertyValue * Manager::FindDefaultProperty(GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const {
    /* XP2 assembly
    0x2b52f20: push   rbx
    0x2b52f21: mov    ebx,edx
    0x2b52f23: add    rdi,0x1ca0
    0x2b52f2a: call   1ee0320 <Data::TypedVariantMap::FindVariant(unsigned int) const@plt>
    0x2b52f2f: test   rax,rax
    0x2b52f32: je     2b52f50
    0x2b52f34: mov    rdi,rax
    0x2b52f37: call   1ec2200 <Data::TypedVariant::operator Data::TypedVariantKeyedContainer const*() const@plt>
    0x2b52f3c: test   rax,rax
    0x2b52f3f: je     2b52f50
    0x2b52f41: mov    rcx,QWORD PTR [rax]
    0x2b52f44: mov    rcx,QWORD PTR [rcx+0x60]
    0x2b52f48: mov    rdi,rax
    0x2b52f4b: mov    esi,ebx
    0x2b52f4d: pop    rbx
    0x2b52f4e: jmp    rcx
    0x2b52f50: xor    eax,eax
    0x2b52f52: pop    rbx
    0x2b52f53: ret
    */
    xp2::unimplemented(0x2b52f20);
}

// XP2 pending 0x2b52f60
const GameCore::Player::PropertyValue & Manager::GetProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kKey) const {
    /* XP2 assembly
    0x2b52f60: push   rax
    0x2b52f61: call   1f63da0 <GameCore::Player::Manager::FindProperty(GameCore::PlayerTypes, unsigned int) const@plt>
    0x2b52f66: test   rax,rax
    0x2b52f69: jne    2b52f72
    0x2b52f6b: mov    rax,QWORD PTR [rip+0xfb78ee]        # 3b0a860 <GameCore::Player::ms_kEmptyValue-0xfb828>
    0x2b52f72: pop    rcx
    0x2b52f73: ret
    */
    xp2::unimplemented(0x2b52f60);
}

// XP2 pending 0x2b52f80
const GameCore::Player::PropertyValue & Manager::GetProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const {
    /* XP2 assembly
    0x2b52f80: push   rax
    0x2b52f81: call   1f41d20 <GameCore::Player::Manager::FindProperty(GameCore::PlayerTypes, unsigned int, unsigned int) const@plt>
    0x2b52f86: test   rax,rax
    0x2b52f89: jne    2b52f92
    0x2b52f8b: mov    rax,QWORD PTR [rip+0xfb78ce]        # 3b0a860 <GameCore::Player::ms_kEmptyValue-0xfb828>
    0x2b52f92: pop    rcx
    0x2b52f93: ret
    */
    xp2::unimplemented(0x2b52f80);
}

// XP2 pending 0x2b52fa0
const GameCore::Player::PropertyValue & Manager::GetDefaultProperty(GameCore::Player::PropertyKey kKey) const {
    /* XP2 assembly
    0x2b52fa0: push   rax
    0x2b52fa1: call   1e3f940 <GameCore::Player::Manager::FindDefaultProperty(unsigned int) const@plt>
    0x2b52fa6: test   rax,rax
    0x2b52fa9: jne    2b52fb2
    0x2b52fab: mov    rax,QWORD PTR [rip+0xfb78ae]        # 3b0a860 <GameCore::Player::ms_kEmptyValue-0xfb828>
    0x2b52fb2: pop    rcx
    0x2b52fb3: ret
    */
    xp2::unimplemented(0x2b52fa0);
}

// XP2 pending 0x2b52fc0
const GameCore::Player::PropertyValue & Manager::GetDefaultProperty(GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const {
    /* XP2 assembly
    0x2b52fc0: push   rax
    0x2b52fc1: call   1f16550 <GameCore::Player::Manager::FindDefaultProperty(unsigned int, unsigned int) const@plt>
    0x2b52fc6: test   rax,rax
    0x2b52fc9: jne    2b52fd2
    0x2b52fcb: mov    rax,QWORD PTR [rip+0xfb788e]        # 3b0a860 <GameCore::Player::ms_kEmptyValue-0xfb828>
    0x2b52fd2: pop    rcx
    0x2b52fd3: ret
    */
    xp2::unimplemented(0x2b52fc0);
}

// XP2 pending 0x2b52fe0
xp2::Type<"GameCore::Player::Manager::PropertyMap"> & Manager::EditDefaultProperties() {
    /* XP2 assembly
    0x2b52fe0: lea    rax,[rdi+0x1ca0]
    0x2b52fe7: ret
    */
    xp2::unimplemented(0x2b52fe0);
}

// XP2 pending 0x2b53860
Manager::AIPlayerComponentEntry::AIPlayerComponentEntry() {
    /* XP2 assembly
    0x2b53860: push   rbx
    0x2b53861: mov    rbx,rdi
    0x2b53864: lea    rdi,[rbx+0x8]
    0x2b53868: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2b5386d: mov    QWORD PTR [rbx+0x30],0x0
    0x2b53875: pop    rbx
    0x2b53876: ret
    */
    xp2::unimplemented(0x2b53860);
}

// XP2 pending 0x2b53880
Manager::AIPlayerComponentEntry::~AIPlayerComponentEntry() {
    /* XP2 assembly
    0x2b53880: push   rbx
    0x2b53881: mov    rbx,rdi
    0x2b53884: lea    rdi,[rbx+0x10]
    0x2b53888: call   1e98640 <std::__1::function<GameCore::AI::PlayerComponent* ()>::~function()@plt>
    0x2b5388d: add    rbx,0x8
    0x2b53891: mov    rdi,rbx
    0x2b53894: pop    rbx
    0x2b53895: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2b53880);
}

// XP2 pending 0x2b54c30
Manager::AIPlayerComponentEntry::AIPlayerComponentEntry(Manager::AIPlayerComponentEntry &&) {
    /* XP2 assembly
    0x2b54c30: push   r14
    0x2b54c32: push   rbx
    0x2b54c33: push   rax
    0x2b54c34: mov    r14,rsi
    0x2b54c37: mov    rbx,rdi
    0x2b54c3a: mov    eax,DWORD PTR [r14]
    0x2b54c3d: mov    DWORD PTR [rbx],eax
    0x2b54c3f: lea    rdi,[rbx+0x8]
    0x2b54c43: lea    rsi,[r14+0x8]
    0x2b54c47: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2b54c4c: add    rbx,0x10
    0x2b54c50: add    r14,0x10
    0x2b54c54: mov    rdi,rbx
    0x2b54c57: mov    rsi,r14
    0x2b54c5a: add    rsp,0x8
    0x2b54c5e: pop    rbx
    0x2b54c5f: pop    r14
    0x2b54c61: jmp    1e5b310 <std::__1::function<GameCore::AI::PlayerComponent* ()>::function(std::__1::function<GameCore::AI::PlayerComponent* ()>&&)@plt>
    */
    xp2::unimplemented(0x2b54c30);
}

// XP2 pending 0x2b537e0
Manager::PlayerComponentEntry::PlayerComponentEntry() {
    /* XP2 assembly
    0x2b537e0: push   rbx
    0x2b537e1: mov    rbx,rdi
    0x2b537e4: lea    rdi,[rbx+0x8]
    0x2b537e8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2b537ed: mov    QWORD PTR [rbx+0x30],0x0
    0x2b537f5: pop    rbx
    0x2b537f6: ret
    */
    xp2::unimplemented(0x2b537e0);
}

// XP2 pending 0x2b53800
Manager::PlayerComponentEntry::~PlayerComponentEntry() {
    /* XP2 assembly
    0x2b53800: push   rbx
    0x2b53801: mov    rbx,rdi
    0x2b53804: lea    rdi,[rbx+0x10]
    0x2b53808: call   1e90f30 <std::__1::function<GameCore::Player::Component::IInstance* ()>::~function()@plt>
    0x2b5380d: add    rbx,0x8
    0x2b53811: mov    rdi,rbx
    0x2b53814: pop    rbx
    0x2b53815: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2b53800);
}

// XP2 pending 0x2b54770
Manager::PlayerComponentEntry::PlayerComponentEntry(Manager::PlayerComponentEntry &&) {
    /* XP2 assembly
    0x2b54770: push   r14
    0x2b54772: push   rbx
    0x2b54773: push   rax
    0x2b54774: mov    r14,rsi
    0x2b54777: mov    rbx,rdi
    0x2b5477a: mov    eax,DWORD PTR [r14]
    0x2b5477d: mov    DWORD PTR [rbx],eax
    0x2b5477f: lea    rdi,[rbx+0x8]
    0x2b54783: lea    rsi,[r14+0x8]
    0x2b54787: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2b5478c: add    rbx,0x10
    0x2b54790: add    r14,0x10
    0x2b54794: mov    rdi,rbx
    0x2b54797: mov    rsi,r14
    0x2b5479a: add    rsp,0x8
    0x2b5479e: pop    rbx
    0x2b5479f: pop    r14
    0x2b547a1: jmp    1f0c9b0 <std::__1::function<GameCore::Player::Component::IInstance* ()>::function(std::__1::function<GameCore::Player::Component::IInstance* ()>&&)@plt>
    */
    xp2::unimplemented(0x2b54770);
}

} // namespace xp2::GameCore::Player
