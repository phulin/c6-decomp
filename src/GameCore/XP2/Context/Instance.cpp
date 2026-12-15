#include "GameCore/XP2/Context/Instance.hpp"
#include "XP2/Types.hpp"

namespace GameCore::XP2::Context {

// XP2 pending 0x2d769b0
void Instance::Construct() {
    /* XP2 assembly
    0x2d769b0: push   rbx
    0x2d769b1: mov    rbx,rdi
    0x2d769b4: call   1e823b0 <GameCore::Context::Instance::Instance()@plt>
    0x2d769b9: mov    rax,QWORD PTR [rip+0xd9fe28]        # 3b167e8 <vtable for GameCore::XP2::Context::Instance+0x1d328>
    0x2d769c0: add    rax,0x10
    0x2d769c4: mov    QWORD PTR [rbx],rax
    0x2d769c7: pop    rbx
    0x2d769c8: ret
    */
    ::xp2::unimplemented(0x2d769b0);
}

// XP2 pending 0x2d769d0
GameCore::Game::Instance * Instance::CreateGame() {
    /* XP2 assembly
    0x2d769d0: push   rbp
    0x2d769d1: push   r14
    0x2d769d3: push   rbx
    0x2d769d4: mov    rbp,rdi
    0x2d769d7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d769dc: mov    r14d,eax
    0x2d769df: lea    rdx,[rip+0x2175dc]        # 2f8dfc2 <typeinfo name for GameCore::Cache::Map::Feature::Manager* (GameCore::Map::IInstance*)+0x42>
    0x2d769e6: mov    edi,0x2b0
    0x2d769eb: mov    ecx,0x2b
    0x2d769f0: mov    r8d,0x33
    0x2d769f6: xor    r9d,r9d
    0x2d769f9: mov    esi,r14d
    0x2d769fc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d76a01: mov    rbx,rax
    0x2d76a04: mov    rdi,rbx
    0x2d76a07: mov    rsi,rbp
    0x2d76a0a: call   1f02d70 <GameCore::XP2::Game::Instance::Instance(GameCore::Context::Instance*)@plt>
    0x2d76a0f: mov    rax,rbx
    0x2d76a12: pop    rbx
    0x2d76a13: pop    r14
    0x2d76a15: pop    rbp
    0x2d76a16: ret
    0x2d76a17: mov    rbp,rax
    0x2d76a1a: lea    rdx,[rip+0x2175a1]        # 2f8dfc2 <typeinfo name for GameCore::Cache::Map::Feature::Manager* (GameCore::Map::IInstance*)+0x42>
    0x2d76a21: mov    ecx,0x2b
    0x2d76a26: mov    r8d,0x33
    0x2d76a2c: xor    r9d,r9d
    0x2d76a2f: mov    rdi,rbx
    0x2d76a32: mov    esi,r14d
    0x2d76a35: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d76a3a: mov    rdi,rbp
    0x2d76a3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d769d0);
}

// XP2 pending 0x2d76a50
GameCore::Cache::Context::Instance * Instance::CreateCacheContext() {
    /* XP2 assembly
    0x2d76a50: push   rbp
    0x2d76a51: push   r14
    0x2d76a53: push   rbx
    0x2d76a54: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d76a59: mov    ebp,eax
    0x2d76a5b: lea    rdx,[rip+0x217560]        # 2f8dfc2 <typeinfo name for GameCore::Cache::Map::Feature::Manager* (GameCore::Map::IInstance*)+0x42>
    0x2d76a62: mov    edi,0x10
    0x2d76a67: mov    ecx,0x32
    0x2d76a6c: mov    r8d,0x33
    0x2d76a72: xor    r9d,r9d
    0x2d76a75: mov    esi,ebp
    0x2d76a77: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d76a7c: mov    rbx,rax
    0x2d76a7f: xorps  xmm0,xmm0
    0x2d76a82: movups XMMWORD PTR [rbx],xmm0
    0x2d76a85: mov    rdi,rbx
    0x2d76a88: call   1f84430 <GameCore::XP2::Cache::Context::Instance::Instance()@plt>
    0x2d76a8d: mov    rax,rbx
    0x2d76a90: pop    rbx
    0x2d76a91: pop    r14
    0x2d76a93: pop    rbp
    0x2d76a94: ret
    0x2d76a95: mov    r14,rax
    0x2d76a98: lea    rdx,[rip+0x217523]        # 2f8dfc2 <typeinfo name for GameCore::Cache::Map::Feature::Manager* (GameCore::Map::IInstance*)+0x42>
    0x2d76a9f: mov    ecx,0x32
    0x2d76aa4: mov    r8d,0x33
    0x2d76aaa: xor    r9d,r9d
    0x2d76aad: mov    rdi,rbx
    0x2d76ab0: mov    esi,ebp
    0x2d76ab2: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d76ab7: mov    rdi,r14
    0x2d76aba: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d76a50);
}

// XP2 pending 0x2d76ad0
::Types::GUID Instance::GetDLLGUID() const {
    /* XP2 assembly
    0x2d76ad0: mov    rcx,QWORD PTR [rip+0xd94329]        # 3b0ae00 <GameCore::XP2::Context::CIV6_DLL_GUID-0xf5858>
    0x2d76ad7: mov    rax,QWORD PTR [rcx]
    0x2d76ada: mov    rdx,QWORD PTR [rcx+0x8]
    0x2d76ade: ret
    */
    ::xp2::unimplemented(0x2d76ad0);
}

// XP2 pending 0x2d76ae0
const char * Instance::GetDLLVersion() const {
    /* XP2 assembly
    0x2d76ae0: mov    rax,QWORD PTR [rip+0xd9ecd1]        # 3b157b8 <GameCore::XP2::Context::CIV6_DLL_VERSION-0xeaeb0>
    0x2d76ae7: mov    rax,QWORD PTR [rax]
    0x2d76aea: ret
    */
    ::xp2::unimplemented(0x2d76ae0);
}

// XP2 pending 0x2d76af0
void Instance::GetSerializationVersion(unsigned int * puiMajor, unsigned int * puiMinor, const char ** ppszExtended) const {
    /* XP2 assembly
    0x2d76af0: test   rsi,rsi
    0x2d76af3: je     2d76b00
    0x2d76af5: mov    rax,QWORD PTR [rip+0xd97c7c]        # 3b0e778 <GameCore::XP2::Context::CIV6_SERIALIZATION_MAJOR_VERSION-0xf1ef8>
    0x2d76afc: mov    eax,DWORD PTR [rax]
    0x2d76afe: mov    DWORD PTR [rsi],eax
    0x2d76b00: test   rdx,rdx
    0x2d76b03: je     2d76b10
    0x2d76b05: mov    rax,QWORD PTR [rip+0xdaa824]        # 3b21330 <GameCore::XP2::Context::CIV6_SERIALIZATION_MINOR_VERSION-0xe69e0>
    0x2d76b0c: mov    eax,DWORD PTR [rax]
    0x2d76b0e: mov    DWORD PTR [rdx],eax
    0x2d76b10: test   rcx,rcx
    0x2d76b13: je     2d76b22
    0x2d76b15: mov    rax,QWORD PTR [rip+0xd93574]        # 3b0a090 <GameCore::XP2::Context::CIV6_SERIALIZATION_EXTENDED_VERSION_INFO-0xf65e8>
    0x2d76b1c: mov    rax,QWORD PTR [rax]
    0x2d76b1f: mov    QWORD PTR [rcx],rax
    0x2d76b22: ret
    */
    ::xp2::unimplemented(0x2d76af0);
}

// XP2 pending 0x2d76b50
void Instance::Destruct() {
    /* XP2 assembly
    0x2d76b50: push   rbx
    0x2d76b51: mov    rbx,rdi
    0x2d76b54: call   1fa7fa0 <GameCore::Context::Instance::~Instance()@plt>
    0x2d76b59: mov    rdi,rbx
    0x2d76b5c: pop    rbx
    0x2d76b5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d76b50);
}

} // namespace GameCore::XP2::Context
