#include "xp2/GameCore/Game/SecretSocietyManager.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2dcc240
SecretSocietyManager::~SecretSocietyManager() {
    /* XP2 assembly
    0x2dcc240: push   rbx
    0x2dcc241: mov    rbx,rdi
    0x2dcc244: call   1f6cf90 <GameCore::Game::SecretSocietyManager::~SecretSocietyManager()@plt>
    0x2dcc249: mov    rdi,rbx
    0x2dcc24c: pop    rbx
    0x2dcc24d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dcc240);
}

// XP2 pending 0x2dcc690
void SecretSocietyManager::InitializeLogging() {
    /* XP2 assembly
    0x2dcc690: push   r15
    0x2dcc692: push   r14
    0x2dcc694: push   rbx
    0x2dcc695: sub    rsp,0x10
    0x2dcc699: lea    rsi,[rip+0x1cecf0]        # 2f9b390 <typeinfo name for GameCore::Game::SecretSocietyManager+0x290>
    0x2dcc6a0: lea    r14,[rsp+0x8]
    0x2dcc6a5: mov    rdi,r14
    0x2dcc6a8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2dcc6ad: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2dcc6b2: mov    rbx,rax
    0x2dcc6b5: mov    rax,QWORD PTR [rbx]
    0x2dcc6b8: mov    r15,QWORD PTR [rax+0x40]
    0x2dcc6bc: mov    rdi,r14
    0x2dcc6bf: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dcc6c4: lea    rdx,[rip+0x1cece1]        # 2f9b3ac <typeinfo name for GameCore::Game::SecretSocietyManager+0x2ac>
    0x2dcc6cb: mov    esi,0x92bed9bc
    0x2dcc6d0: xor    ecx,ecx
    0x2dcc6d2: mov    rdi,rbx
    0x2dcc6d5: mov    r8,rax
    0x2dcc6d8: call   r15
    0x2dcc6db: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2dcc6e0: mov    rcx,QWORD PTR [rax]
    0x2dcc6e3: mov    esi,0x92bed9bc
    0x2dcc6e8: mov    edx,0x1
    0x2dcc6ed: mov    rdi,rax
    0x2dcc6f0: call   QWORD PTR [rcx+0x28]
    0x2dcc6f3: lea    rdi,[rsp+0x8]
    0x2dcc6f8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2dcc6fd: add    rsp,0x10
    0x2dcc701: pop    rbx
    0x2dcc702: pop    r14
    0x2dcc704: pop    r15
    0x2dcc706: ret
    0x2dcc707: mov    rbx,rax
    0x2dcc70a: lea    rdi,[rsp+0x8]
    0x2dcc70f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2dcc714: mov    rdi,rbx
    0x2dcc717: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dcc690);
}

// XP2 pending 0x2dccf70
void SecretSocietyManager::LogEvent(GameCore::SecretSocietyTypes eSociety, String::Basic sEvent) {
    /* XP2 assembly
    0x2dccf70: push   rbp
    0x2dccf71: push   r15
    0x2dccf73: push   r14
    0x2dccf75: push   r12
    0x2dccf77: push   rbx
    0x2dccf78: sub    rsp,0x10
    0x2dccf7c: mov    r14,rdx
    0x2dccf7f: mov    ebp,esi
    0x2dccf81: mov    r15,rdi
    0x2dccf84: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2dccf89: mov    rcx,QWORD PTR [rax]
    0x2dccf8c: mov    esi,0x92bed9bc
    0x2dccf91: mov    rdi,rax
    0x2dccf94: call   QWORD PTR [rcx+0x48]
    0x2dccf97: mov    rbx,rax
    0x2dccf9a: test   rbx,rbx
    0x2dccf9d: je     2dcd060
    0x2dccfa3: mov    rax,QWORD PTR [rbx]
    0x2dccfa6: mov    rdi,rbx
    0x2dccfa9: call   QWORD PTR [rax+0x38]
    0x2dccfac: test   al,al
    0x2dccfae: je     2dcd060
    0x2dccfb4: mov    rdi,r15
    0x2dccfb7: call   1eaf790 <GameCore::Game::SecretSocietyManager::GetParent() const@plt>
    0x2dccfbc: test   rax,rax
    0x2dccfbf: je     2dcd060
    0x2dccfc5: call   1e87d90 <GameCore::Definitions::GetSecretSocietyDefinitions()@plt>
    0x2dccfca: mov    rdi,rax
    0x2dccfcd: mov    esi,ebp
    0x2dccfcf: call   1f076a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::Find(unsigned int) const@plt>
    0x2dccfd4: test   rax,rax
    0x2dccfd7: je     2dccfe6
    0x2dccfd9: mov    rdi,rax
    0x2dccfdc: call   1f70190 <GameCore::Definition::SecretSociety::GetName() const@plt>
    0x2dccfe1: mov    r12,rax
    0x2dccfe4: jmp    2dccfed
    0x2dccfe6: lea    r12,[rip+0x1b380f]        # 2f807fc <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3c>
    0x2dccfed: mov    rdi,r15
    0x2dccff0: call   1eaf790 <GameCore::Game::SecretSocietyManager::GetParent() const@plt>
    0x2dccff5: mov    rdi,rax
    0x2dccff8: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2dccffd: mov    r15d,eax
    0x2dcd000: lea    rsi,[rip+0x2fd4b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2dcd007: lea    rdi,[rsp+0x8]
    0x2dcd00c: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2dcd011: mov    rdi,r14
    0x2dcd014: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dcd019: mov    rbp,rax
    0x2dcd01c: lea    rsi,[rip+0x1905d8]        # 2f5d5fb <Serialization::CurrentVersion+0xff>
    0x2dcd023: lea    rdi,[rsp+0x8]
    0x2dcd028: xor    eax,eax
    0x2dcd02a: mov    edx,r15d
    0x2dcd02d: mov    rcx,r12
    0x2dcd030: mov    r8,rbp
    0x2dcd033: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2dcd038: mov    rax,QWORD PTR [rbx]
    0x2dcd03b: mov    rbp,QWORD PTR [rax+0x10]
    0x2dcd03f: lea    rdi,[rsp+0x8]
    0x2dcd044: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dcd049: mov    rcx,rax
    0x2dcd04c: xor    eax,eax
    0x2dcd04e: mov    rdi,rbx
    0x2dcd051: mov    rsi,rcx
    0x2dcd054: call   rbp
    0x2dcd056: lea    rdi,[rsp+0x8]
    0x2dcd05b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2dcd060: add    rsp,0x10
    0x2dcd064: pop    rbx
    0x2dcd065: pop    r12
    0x2dcd067: pop    r14
    0x2dcd069: pop    r15
    0x2dcd06b: pop    rbp
    0x2dcd06c: ret
    0x2dcd06d: mov    rbx,rax
    0x2dcd070: lea    rdi,[rsp+0x8]
    0x2dcd075: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2dcd07a: mov    rdi,rbx
    0x2dcd07d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dccf70);
}

} // namespace xp2::GameCore::Game
