#include "xp2/GameCore/Map/Territory/Builder.hpp"

namespace xp2::GameCore::Map::Territory {

// XP2 pending 0x2d1a280
const GameCore::Map::Territory::Builder & Builder::Get() {
    /* XP2 assembly
    0x2d1a280: push   rax
    0x2d1a281: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d1a286: lea    rdi,[rax+0x8]
    0x2d1a28a: mov    rax,QWORD PTR [rip+0xe04aaf]        # 3b1ed40 <GameCore::Map::Territory::Builder::ms_uiComponentIndex-0xe1854>
    0x2d1a291: mov    esi,DWORD PTR [rax]
    0x2d1a293: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2d1a298: pop    rcx
    0x2d1a299: ret
    */
    xp2::unimplemented(0x2d1a280);
}

// XP2 pending 0x2d1a2e0
GameCore::Map::Territory::Builder & Builder::Edit() {
    /* XP2 assembly
    0x2d1a2e0: push   rax
    0x2d1a2e1: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d1a2e6: lea    rdi,[rax+0x8]
    0x2d1a2ea: mov    rax,QWORD PTR [rip+0xe04a4f]        # 3b1ed40 <GameCore::Map::Territory::Builder::ms_uiComponentIndex-0xe1854>
    0x2d1a2f1: mov    esi,DWORD PTR [rax]
    0x2d1a2f3: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2d1a2f8: pop    rcx
    0x2d1a2f9: ret
    */
    xp2::unimplemented(0x2d1a2e0);
}

// XP2 pending 0x2d1a340
void Builder::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2d1a340: push   r15
    0x2d1a342: push   r14
    0x2d1a344: push   r12
    0x2d1a346: push   rbx
    0x2d1a347: sub    rsp,0x38
    0x2d1a34b: mov    rbx,rsi
    0x2d1a34e: mov    r14,rdi
    0x2d1a351: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d1a356: mov    r15,rax
    0x2d1a359: mov    r12,rsp
    0x2d1a35c: mov    rdi,r12
    0x2d1a35f: mov    rsi,rbx
    0x2d1a362: call   1ef9d80 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function(std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)> const&)@plt>
    0x2d1a367: mov    rdi,r15
    0x2d1a36a: mov    rsi,r14
    0x2d1a36d: mov    rdx,r12
    0x2d1a370: call   1f8a6f0 <GameCore::Map::IInstance::RegisterComponent(char const*, std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>)@plt>
    0x2d1a375: mov    rcx,QWORD PTR [rip+0xe049c4]        # 3b1ed40 <GameCore::Map::Territory::Builder::ms_uiComponentIndex-0xe1854>
    0x2d1a37c: mov    DWORD PTR [rcx],eax
    0x2d1a37e: mov    rdi,rsp
    0x2d1a381: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2d1a386: add    rsp,0x38
    0x2d1a38a: pop    rbx
    0x2d1a38b: pop    r12
    0x2d1a38d: pop    r14
    0x2d1a38f: pop    r15
    0x2d1a391: ret
    0x2d1a392: mov    rbx,rax
    0x2d1a395: mov    rdi,rsp
    0x2d1a398: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2d1a39d: mov    rdi,rbx
    0x2d1a3a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d1a340);
}

// XP2 pending 0x2d1a3b0
GameCore::Map::Territory::Builder * Builder::CreateComponent(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2d1a3b0: push   rbp
    0x2d1a3b1: push   r14
    0x2d1a3b3: push   rbx
    0x2d1a3b4: mov    rbp,rdi
    0x2d1a3b7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d1a3bc: mov    r14d,eax
    0x2d1a3bf: lea    rdx,[rip+0x269d61]        # 2f84127 <typeinfo name for GameCore::Map::Terrain::Builder::GetClosestWater(GameCore::PlotCoord, GameCore::Map::Terrain::Builder::WaterSearchOptions, int) const::$_1+0x257>
    0x2d1a3c6: mov    edi,0x38
    0x2d1a3cb: mov    ecx,0x1d
    0x2d1a3d0: mov    r8d,0x33
    0x2d1a3d6: xor    r9d,r9d
    0x2d1a3d9: mov    esi,r14d
    0x2d1a3dc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d1a3e1: mov    rbx,rax
    0x2d1a3e4: mov    rdi,rbx
    0x2d1a3e7: mov    rsi,rbp
    0x2d1a3ea: call   1ee0bd0 <GameCore::Map::Territory::Builder::Builder(GameCore::Map::IInstance*)@plt>
    0x2d1a3ef: mov    rax,rbx
    0x2d1a3f2: pop    rbx
    0x2d1a3f3: pop    r14
    0x2d1a3f5: pop    rbp
    0x2d1a3f6: ret
    0x2d1a3f7: mov    rbp,rax
    0x2d1a3fa: lea    rdx,[rip+0x269d26]        # 2f84127 <typeinfo name for GameCore::Map::Terrain::Builder::GetClosestWater(GameCore::PlotCoord, GameCore::Map::Terrain::Builder::WaterSearchOptions, int) const::$_1+0x257>
    0x2d1a401: mov    ecx,0x1d
    0x2d1a406: mov    r8d,0x33
    0x2d1a40c: xor    r9d,r9d
    0x2d1a40f: mov    rdi,rbx
    0x2d1a412: mov    esi,r14d
    0x2d1a415: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d1a41a: mov    rdi,rbp
    0x2d1a41d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d1a3b0);
}

// XP2 pending 0x2d1a4c0
Builder::~Builder() {
    /* XP2 assembly
    0x2d1a4c0: push   rbx
    0x2d1a4c1: mov    rbx,rdi
    0x2d1a4c4: call   1e7eaa0 <GameCore::Map::Territory::Builder::~Builder()@plt>
    0x2d1a4c9: mov    rdi,rbx
    0x2d1a4cc: pop    rbx
    0x2d1a4cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d1a4c0);
}

} // namespace xp2::GameCore::Map::Territory
