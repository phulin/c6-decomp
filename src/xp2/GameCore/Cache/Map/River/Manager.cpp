#include "xp2/GameCore/Cache/Map/River/Manager.hpp"

namespace xp2::GameCore::Cache::Map::River {

// XP2 pending 0x28150f0
const GameCore::Cache::Map::River::Manager & Manager::Get() {
    /* XP2 assembly
    0x28150f0: push   rax
    0x28150f1: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x28150f6: lea    rdi,[rax+0x8]
    0x28150fa: mov    rax,QWORD PTR [rip+0x12f47b7]        # 3b098b8 <GameCore::Cache::Map::River::Manager::ms_uiComponentIndex-0xf64c8>
    0x2815101: mov    esi,DWORD PTR [rax]
    0x2815103: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2815108: pop    rcx
    0x2815109: ret
    */
    xp2::unimplemented(0x28150f0);
}

// XP2 pending 0x2815110
const GameCore::Cache::Map::River::Manager & Manager::Get(const GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2815110: push   rax
    0x2815111: add    rdi,0x8
    0x2815115: mov    rax,QWORD PTR [rip+0x12f479c]        # 3b098b8 <GameCore::Cache::Map::River::Manager::ms_uiComponentIndex-0xf64c8>
    0x281511c: mov    esi,DWORD PTR [rax]
    0x281511e: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2815123: pop    rcx
    0x2815124: ret
    */
    xp2::unimplemented(0x2815110);
}

// XP2 pending 0x2815130
const GameCore::Cache::Map::River::Manager & Manager::Get(const GameCore::Map::IInstance & kParent) {
    /* XP2 assembly
    0x2815130: push   rax
    0x2815131: add    rdi,0x8
    0x2815135: mov    rax,QWORD PTR [rip+0x12f477c]        # 3b098b8 <GameCore::Cache::Map::River::Manager::ms_uiComponentIndex-0xf64c8>
    0x281513c: mov    esi,DWORD PTR [rax]
    0x281513e: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2815143: pop    rcx
    0x2815144: ret
    */
    xp2::unimplemented(0x2815130);
}

// XP2 pending 0x2815150
GameCore::Cache::Map::River::Manager & Manager::Edit() {
    /* XP2 assembly
    0x2815150: push   rax
    0x2815151: call   1e2abf0 <GameCore::Cache::Map::EditInstance()@plt>
    0x2815156: lea    rdi,[rax+0x8]
    0x281515a: mov    rax,QWORD PTR [rip+0x12f4757]        # 3b098b8 <GameCore::Cache::Map::River::Manager::ms_uiComponentIndex-0xf64c8>
    0x2815161: mov    esi,DWORD PTR [rax]
    0x2815163: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2815168: pop    rcx
    0x2815169: ret
    */
    xp2::unimplemented(0x2815150);
}

// XP2 pending 0x2815170
GameCore::Cache::Map::River::Manager & Manager::Edit(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2815170: push   rax
    0x2815171: add    rdi,0x8
    0x2815175: mov    rax,QWORD PTR [rip+0x12f473c]        # 3b098b8 <GameCore::Cache::Map::River::Manager::ms_uiComponentIndex-0xf64c8>
    0x281517c: mov    esi,DWORD PTR [rax]
    0x281517e: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2815183: pop    rcx
    0x2815184: ret
    */
    xp2::unimplemented(0x2815170);
}

// XP2 pending 0x2815190
GameCore::Cache::Map::River::Manager & Manager::Edit(GameCore::Map::IInstance & kParent) {
    /* XP2 assembly
    0x2815190: push   rax
    0x2815191: add    rdi,0x8
    0x2815195: mov    rax,QWORD PTR [rip+0x12f471c]        # 3b098b8 <GameCore::Cache::Map::River::Manager::ms_uiComponentIndex-0xf64c8>
    0x281519c: mov    esi,DWORD PTR [rax]
    0x281519e: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x28151a3: pop    rcx
    0x28151a4: ret
    */
    xp2::unimplemented(0x2815190);
}

// XP2 pending 0x28151b0
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x28151b0: push   r15
    0x28151b2: push   r14
    0x28151b4: push   r12
    0x28151b6: push   rbx
    0x28151b7: sub    rsp,0x38
    0x28151bb: mov    rbx,rsi
    0x28151be: mov    r14,rdi
    0x28151c1: call   1e2abf0 <GameCore::Cache::Map::EditInstance()@plt>
    0x28151c6: mov    r15,rax
    0x28151c9: mov    r12,rsp
    0x28151cc: mov    rdi,r12
    0x28151cf: mov    rsi,rbx
    0x28151d2: call   1ef9d80 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function(std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)> const&)@plt>
    0x28151d7: mov    rdi,r15
    0x28151da: mov    rsi,r14
    0x28151dd: mov    rdx,r12
    0x28151e0: call   1f8a6f0 <GameCore::Map::IInstance::RegisterComponent(char const*, std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>)@plt>
    0x28151e5: mov    rcx,QWORD PTR [rip+0x12f46cc]        # 3b098b8 <GameCore::Cache::Map::River::Manager::ms_uiComponentIndex-0xf64c8>
    0x28151ec: mov    DWORD PTR [rcx],eax
    0x28151ee: mov    rdi,rsp
    0x28151f1: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x28151f6: add    rsp,0x38
    0x28151fa: pop    rbx
    0x28151fb: pop    r12
    0x28151fd: pop    r14
    0x28151ff: pop    r15
    0x2815201: ret
    0x2815202: mov    rbx,rax
    0x2815205: mov    rdi,rsp
    0x2815208: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x281520d: mov    rdi,rbx
    0x2815210: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28151b0);
}

// XP2 pending 0x2815220
GameCore::Cache::Map::River::Manager * Manager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2815220: push   rbp
    0x2815221: push   r14
    0x2815223: push   rbx
    0x2815224: mov    rbp,rdi
    0x2815227: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281522c: mov    r14d,eax
    0x281522f: lea    rdx,[rip+0x70222b]        # 2f17461 <typeinfo name for GameCore::Map::Feature::IManager+0x21>
    0x2815236: mov    edi,0x20
    0x281523b: mov    ecx,0x15
    0x2815240: mov    r8d,0x33
    0x2815246: xor    r9d,r9d
    0x2815249: mov    esi,r14d
    0x281524c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2815251: mov    rbx,rax
    0x2815254: mov    rdi,rbx
    0x2815257: mov    rsi,rbp
    0x281525a: call   1e80cf0 <GameCore::Cache::Map::River::Manager::Manager(GameCore::Map::IInstance*)@plt>
    0x281525f: mov    rax,rbx
    0x2815262: pop    rbx
    0x2815263: pop    r14
    0x2815265: pop    rbp
    0x2815266: ret
    0x2815267: mov    rbp,rax
    0x281526a: lea    rdx,[rip+0x7021f0]        # 2f17461 <typeinfo name for GameCore::Map::Feature::IManager+0x21>
    0x2815271: mov    ecx,0x15
    0x2815276: mov    r8d,0x33
    0x281527c: xor    r9d,r9d
    0x281527f: mov    rdi,rbx
    0x2815282: mov    esi,r14d
    0x2815285: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x281528a: mov    rdi,rbp
    0x281528d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2815220);
}

// XP2 pending 0x28152a0
Manager::Manager(xp2::Type<"GameCore::Cache::Map::River::Manager::ParentType"> * pkParent) {
    /* XP2 assembly
    0x28152a0: push   rbx
    0x28152a1: mov    rbx,rdi
    0x28152a4: call   1efc2d0 <GameCore::Cache::Map::Component::IInstance::IInstance(GameCore::Map::IInstance*)@plt>
    0x28152a9: mov    rax,QWORD PTR [rip+0x12f30f8]        # 3b083a8 <vtable for GameCore::Cache::Map::River::Manager+0x4f1a8>
    0x28152b0: add    rax,0x10
    0x28152b4: mov    QWORD PTR [rbx],rax
    0x28152b7: add    rbx,0x18
    0x28152bb: mov    rdi,rbx
    0x28152be: pop    rbx
    0x28152bf: jmp    1f34b80 <GameCore::Cache::Map::River::RiverDataModel::RiverDataModel()@plt>
    */
    xp2::unimplemented(0x28152a0);
}

// XP2 pending 0x28152d0
void Manager::Initialize(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x28152d0: mov    QWORD PTR [rdi+0x8],rsi
    0x28152d4: mov    rax,QWORD PTR [rdi]
    0x28152d7: mov    rax,QWORD PTR [rax+0x58]
    0x28152db: mov    esi,0x1
    0x28152e0: jmp    rax
    */
    xp2::unimplemented(0x28152d0);
}

// XP2 pending 0x28152f0
void Manager::Uninitialize() {
    /* XP2 assembly
    0x28152f0: ret
    */
    xp2::unimplemented(0x28152f0);
}

// XP2 pending 0x2815300
void Manager::Reset() {
    /* XP2 assembly
    0x2815300: ret
    */
    xp2::unimplemented(0x2815300);
}

// XP2 pending 0x2815310
void Manager::InitializeCache(bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2815310: mov    rax,QWORD PTR [rdi]
    0x2815313: mov    rax,QWORD PTR [rax+0x60]
    0x2815317: xor    edx,edx
    0x2815319: jmp    rax
    */
    xp2::unimplemented(0x2815310);
}

// XP2 pending 0x2815320
void Manager::UpdateCache(bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2815320: ret
    */
    xp2::unimplemented(0x2815320);
}

// XP2 pending 0x2815710
// XP2 pending 0x2815730
Manager::~Manager() {
    /* XP2 assembly
    0x2815710: push   rbx
    0x2815711: mov    rbx,rdi
    0x2815714: lea    rdi,[rbx+0x18]
    0x2815718: call   1f46860 <GameCore::Map::River::IRiverDataModel::~IRiverDataModel()@plt>
    0x281571d: mov    rdi,rbx
    0x2815720: pop    rbx
    0x2815721: jmp    1ed5570 <GameCore::Map::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2815730: push   rbx
    0x2815731: mov    rbx,rdi
    0x2815734: call   1fac460 <GameCore::Cache::Map::River::Manager::~Manager()@plt>
    0x2815739: mov    rdi,rbx
    0x281573c: pop    rbx
    0x281573d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2815710);
}

// XP2 pending 0x2c8bce0
const GameCore::Cache::Map::River::RiverDataModel & Manager::GetRiverModel() const {
    /* XP2 assembly
    0x2c8bce0: lea    rax,[rdi+0x18]
    0x2c8bce4: ret
    */
    xp2::unimplemented(0x2c8bce0);
}

} // namespace xp2::GameCore::Cache::Map::River
