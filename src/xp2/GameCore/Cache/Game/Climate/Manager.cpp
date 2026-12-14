#include "xp2/GameCore/Cache/Game/Climate/Manager.hpp"

namespace xp2::GameCore::Cache::Game::Climate {

// XP2 pending 0x272ff10
const GameCore::Cache::Game::Climate::Manager & Manager::Get() {
    /* XP2 assembly
    0x272ff10: push   rax
    0x272ff11: call   1e35440 <GameCore::Cache::Game::GetInstance()@plt>
    0x272ff16: lea    rdi,[rax+0x8]
    0x272ff1a: mov    rax,QWORD PTR [rip+0x13e3ce7]        # 3b13c08 <GameCore::Cache::Game::Climate::Manager::ms_uiComponentIndex-0xec0e8>
    0x272ff21: mov    esi,DWORD PTR [rax]
    0x272ff23: call   1f74b70 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x272ff28: pop    rcx
    0x272ff29: ret
    */
    xp2::unimplemented(0x272ff10);
}

// XP2 pending 0x272ff30
GameCore::Cache::Game::Climate::Manager & Manager::Edit() {
    /* XP2 assembly
    0x272ff30: push   rax
    0x272ff31: call   1ef1470 <GameCore::Cache::Game::EditInstance()@plt>
    0x272ff36: lea    rdi,[rax+0x8]
    0x272ff3a: mov    rax,QWORD PTR [rip+0x13e3cc7]        # 3b13c08 <GameCore::Cache::Game::Climate::Manager::ms_uiComponentIndex-0xec0e8>
    0x272ff41: mov    esi,DWORD PTR [rax]
    0x272ff43: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x272ff48: pop    rcx
    0x272ff49: ret
    */
    xp2::unimplemented(0x272ff30);
}

// XP2 pending 0x272ff50
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x272ff50: push   r15
    0x272ff52: push   r14
    0x272ff54: push   r12
    0x272ff56: push   rbx
    0x272ff57: sub    rsp,0x38
    0x272ff5b: mov    rbx,rsi
    0x272ff5e: mov    r14,rdi
    0x272ff61: call   1ef1470 <GameCore::Cache::Game::EditInstance()@plt>
    0x272ff66: mov    r15,rax
    0x272ff69: mov    r12,rsp
    0x272ff6c: mov    rdi,r12
    0x272ff6f: mov    rsi,rbx
    0x272ff72: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x272ff77: mov    rdi,r15
    0x272ff7a: mov    rsi,r14
    0x272ff7d: mov    rdx,r12
    0x272ff80: call   1e067b0 <GameCore::Cache::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x272ff85: mov    rcx,QWORD PTR [rip+0x13e3c7c]        # 3b13c08 <GameCore::Cache::Game::Climate::Manager::ms_uiComponentIndex-0xec0e8>
    0x272ff8c: mov    DWORD PTR [rcx],eax
    0x272ff8e: mov    rdi,rsp
    0x272ff91: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x272ff96: mov    rdi,r14
    0x272ff99: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x272ff9e: mov    rcx,QWORD PTR [rip+0x13d6ebb]        # 3b06e60 <GameCore::Cache::Game::Climate::Manager::ms_uiComponentID-0xfb080>
    0x272ffa5: mov    DWORD PTR [rcx],eax
    0x272ffa7: add    rsp,0x38
    0x272ffab: pop    rbx
    0x272ffac: pop    r12
    0x272ffae: pop    r14
    0x272ffb0: pop    r15
    0x272ffb2: ret
    0x272ffb3: mov    rbx,rax
    0x272ffb6: mov    rdi,rsp
    0x272ffb9: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x272ffbe: mov    rdi,rbx
    0x272ffc1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x272ff50);
}

// XP2 pending 0x272ffd0
GameCore::Cache::Game::Climate::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x272ffd0: push   rbp
    0x272ffd1: push   r14
    0x272ffd3: push   rbx
    0x272ffd4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x272ffd9: mov    ebp,eax
    0x272ffdb: lea    rdx,[rip+0x7d8246]        # 2f08228 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x78>
    0x272ffe2: mov    edi,0x3c0
    0x272ffe7: mov    ecx,0x12e
    0x272ffec: mov    r8d,0x33
    0x272fff2: xor    r9d,r9d
    0x272fff5: mov    esi,ebp
    0x272fff7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x272fffc: mov    rbx,rax
    0x272ffff: mov    rdi,rbx
    0x2730002: call   1f88550 <GameCore::Cache::Game::Climate::Manager::Manager()@plt>
    0x2730007: mov    rax,rbx
    0x273000a: pop    rbx
    0x273000b: pop    r14
    0x273000d: pop    rbp
    0x273000e: ret
    0x273000f: mov    r14,rax
    0x2730012: lea    rdx,[rip+0x7d820f]        # 2f08228 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x78>
    0x2730019: mov    ecx,0x12e
    0x273001e: mov    r8d,0x33
    0x2730024: xor    r9d,r9d
    0x2730027: mov    rdi,rbx
    0x273002a: mov    esi,ebp
    0x273002c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2730031: mov    rdi,r14
    0x2730034: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x272ffd0);
}

// XP2 pending 0x2730040
Manager::Manager() {
    /* XP2 assembly
    0x2730040: push   r14
    0x2730042: push   rbx
    0x2730043: push   rax
    0x2730044: mov    rbx,rdi
    0x2730047: call   1e56f70 <GameCore::Cache::Game::Component::IInstance::IInstance()@plt>
    0x273004c: mov    rax,QWORD PTR [rip+0x13d9fed]        # 3b0a040 <vtable for GameCore::Cache::Game::Climate::Manager+0x552e0>
    0x2730053: add    rax,0x10
    0x2730057: mov    QWORD PTR [rbx],rax
    0x273005a: lea    rdi,[rbx+0x18]
    0x273005e: call   1f51f10 <GameCore::Cache::Game::Climate::ClimateDataHandler::ClimateDataHandler()@plt>
    0x2730063: add    rsp,0x8
    0x2730067: pop    rbx
    0x2730068: pop    r14
    0x273006a: ret
    0x273006b: mov    r14,rax
    0x273006e: mov    rdi,rbx
    0x2730071: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x2730076: mov    rdi,r14
    0x2730079: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2730040);
}

// XP2 pending 0x2730080
// XP2 pending 0x27300b0
Manager::~Manager() {
    /* XP2 assembly
    0x2730080: push   rbx
    0x2730081: mov    rbx,rdi
    0x2730084: mov    rax,QWORD PTR [rip+0x13d9fb5]        # 3b0a040 <vtable for GameCore::Cache::Game::Climate::Manager+0x552e0>
    0x273008b: add    rax,0x10
    0x273008f: mov    QWORD PTR [rbx],rax
    0x2730092: lea    rdi,[rbx+0x18]
    0x2730096: call   1e54f00 <GameCore::Cache::Game::Climate::ClimateDataHandler::~ClimateDataHandler()@plt>
    0x273009b: mov    rdi,rbx
    0x273009e: pop    rbx
    0x273009f: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x27300b0: push   rbx
    0x27300b1: mov    rbx,rdi
    0x27300b4: call   1ee98c0 <GameCore::Cache::Game::Climate::Manager::~Manager()@plt>
    0x27300b9: mov    rdi,rbx
    0x27300bc: pop    rbx
    0x27300bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2730080);
}

// XP2 pending 0x27300d0
void Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    /* XP2 assembly
    0x27300d0: mov    QWORD PTR [rdi+0x8],rsi
    0x27300d4: ret
    */
    xp2::unimplemented(0x27300d0);
}

// XP2 pending 0x27300e0
void Manager::Uninitialize() {
    /* XP2 assembly
    0x27300e0: ret
    */
    xp2::unimplemented(0x27300e0);
}

// XP2 pending 0x27300f0
void Manager::Reset() {
    /* XP2 assembly
    0x27300f0: ret
    */
    xp2::unimplemented(0x27300f0);
}

// XP2 pending 0x2730100
void Manager::InitializeCache(bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2730100: xor    esi,esi
    0x2730102: xor    edx,edx
    0x2730104: jmp    1f39f90 <GameCore::Cache::Game::Climate::Manager::UpdateCache(bool, bool)@plt>
    */
    xp2::unimplemented(0x2730100);
}

// XP2 pending 0x2730110
void Manager::UpdateCache(bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2730110: push   rbx
    0x2730111: sub    rsp,0x3b0
    0x2730118: mov    rbx,rdi
    0x273011b: test   edx,edx
    0x273011d: je     273014d
    0x273011f: lea    rdi,[rsp+0x8]
    0x2730124: call   1f51f10 <GameCore::Cache::Game::Climate::ClimateDataHandler::ClimateDataHandler()@plt>
    0x2730129: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x273012e: mov    rdi,rax
    0x2730131: call   1f7d540 <GameCore::Game::Climate::Manager::GetValues() const@plt>
    0x2730136: lea    rdi,[rsp+0x8]
    0x273013b: mov    rsi,rax
    0x273013e: call   1f38840 <GameCore::Cache::Game::Climate::ClimateDataHandler::Update(GameCore::Game::Climate::ClimateData const&)@plt>
    0x2730143: lea    rdi,[rsp+0x8]
    0x2730148: call   1e54f00 <GameCore::Cache::Game::Climate::ClimateDataHandler::~ClimateDataHandler()@plt>
    0x273014d: add    rbx,0x18
    0x2730151: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2730156: mov    rdi,rax
    0x2730159: call   1f7d540 <GameCore::Game::Climate::Manager::GetValues() const@plt>
    0x273015e: mov    rdi,rbx
    0x2730161: mov    rsi,rax
    0x2730164: call   1f38840 <GameCore::Cache::Game::Climate::ClimateDataHandler::Update(GameCore::Game::Climate::ClimateData const&)@plt>
    0x2730169: add    rsp,0x3b0
    0x2730170: pop    rbx
    0x2730171: ret
    0x2730172: mov    rbx,rax
    0x2730175: lea    rdi,[rsp+0x8]
    0x273017a: call   1e54f00 <GameCore::Cache::Game::Climate::ClimateDataHandler::~ClimateDataHandler()@plt>
    0x273017f: mov    rdi,rbx
    0x2730182: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2730110);
}

// XP2 pending 0x273df50
const GameCore::Cache::Game::Climate::ClimateDataHandler & Manager::GetClimateHandler() const {
    /* XP2 assembly
    0x273df50: lea    rax,[rdi+0x18]
    0x273df54: ret
    */
    xp2::unimplemented(0x273df50);
}

// XP2 pending 0x273e2b0
GameCore::Cache::Game::Climate::ClimateDataHandler & Manager::EditClimateHandler() {
    /* XP2 assembly
    0x273e2b0: lea    rax,[rdi+0x18]
    0x273e2b4: ret
    */
    xp2::unimplemented(0x273e2b0);
}

// XP2 pending 0x2c87b60
const GameCore::Cache::Game::Climate::SeaLevelModel & Manager::GetSeaLevelModel() const {
    /* XP2 assembly
    0x2c87b60: mov    rcx,QWORD PTR [rdi+0x18]
    0x2c87b64: lea    rax,[rdi+0x18]
    0x2c87b68: add    rax,QWORD PTR [rcx-0x20]
    0x2c87b6c: ret
    */
    xp2::unimplemented(0x2c87b60);
}

// XP2 pending 0x2c87bb0
const GameCore::Cache::Game::Climate::AtmosphereModel & Manager::GetAtmosphereModel() const {
    /* XP2 assembly
    0x2c87bb0: mov    rcx,QWORD PTR [rdi+0x18]
    0x2c87bb4: lea    rax,[rdi+0x18]
    0x2c87bb8: add    rax,QWORD PTR [rcx-0x28]
    0x2c87bbc: ret
    */
    xp2::unimplemented(0x2c87bb0);
}

// XP2 pending 0x2c87c40
const GameCore::Cache::Game::Climate::ResourceModel & Manager::GetResourceModel() const {
    /* XP2 assembly
    0x2c87c40: mov    rcx,QWORD PTR [rdi+0x18]
    0x2c87c44: lea    rax,[rdi+0x18]
    0x2c87c48: add    rax,QWORD PTR [rcx-0x30]
    0x2c87c4c: ret
    */
    xp2::unimplemented(0x2c87c40);
}

// XP2 pending 0x2c87c80
const GameCore::Cache::Game::Climate::StormModel & Manager::GetStormModel() const {
    /* XP2 assembly
    0x2c87c80: mov    rcx,QWORD PTR [rdi+0x18]
    0x2c87c84: lea    rax,[rdi+0x18]
    0x2c87c88: add    rax,QWORD PTR [rcx-0x38]
    0x2c87c8c: ret
    */
    xp2::unimplemented(0x2c87c80);
}

// XP2 pending 0x2c87d90
const GameCore::Cache::Game::Climate::DroughtModel & Manager::GetDroughtModel() const {
    /* XP2 assembly
    0x2c87d90: mov    rcx,QWORD PTR [rdi+0x18]
    0x2c87d94: lea    rax,[rdi+0x18]
    0x2c87d98: add    rax,QWORD PTR [rcx-0x40]
    0x2c87d9c: ret
    */
    xp2::unimplemented(0x2c87d90);
}

// XP2 pending 0x2c87e10
const GameCore::Cache::Game::Climate::ClimateDataModel & Manager::GetClimateModel() const {
    /* XP2 assembly
    0x2c87e10: lea    rax,[rdi+0x18]
    0x2c87e14: ret
    */
    xp2::unimplemented(0x2c87e10);
}

} // namespace xp2::GameCore::Cache::Game::Climate
