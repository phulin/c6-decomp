#include "GameCore/Definition/ScenarioSpecificCommand.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2216fa0
void ScenarioSpecificCommand::SetCommandName(const char * commandName) {
    /* XP2 assembly
    0x2216fa0: add    rdi,0x20
    0x2216fa4: test   rsi,rsi
    0x2216fa7: je     2216fae
    0x2216fa9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2216fae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2216fa0);
}

// XP2 pending 0x2216fc0
void ScenarioSpecificCommand::SetTargetHeuristic(const char * targetHeuristic) {
    /* XP2 assembly
    0x2216fc0: push   r15
    0x2216fc2: push   r14
    0x2216fc4: push   rbx
    0x2216fc5: sub    rsp,0x10
    0x2216fc9: mov    rbx,rsi
    0x2216fcc: mov    r14,rdi
    0x2216fcf: test   rbx,rbx
    0x2216fd2: je     2217004
    0x2216fd4: lea    r15,[rsp+0x8]
    0x2216fd9: mov    rdi,r15
    0x2216fdc: mov    rsi,rbx
    0x2216fdf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2216fe4: lea    rdi,[r14+0x30]
    0x2216fe8: mov    rsi,r15
    0x2216feb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2216ff0: lea    rdi,[rsp+0x8]
    0x2216ff5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2216ffa: mov    rdi,rbx
    0x2216ffd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2217002: jmp    221700f
    0x2217004: lea    rdi,[r14+0x30]
    0x2217008: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221700d: xor    eax,eax
    0x221700f: mov    DWORD PTR [r14+0x18],eax
    0x2217013: add    rsp,0x10
    0x2217017: pop    rbx
    0x2217018: pop    r14
    0x221701a: pop    r15
    0x221701c: ret
    0x221701d: mov    rbx,rax
    0x2217020: lea    rdi,[rsp+0x8]
    0x2217025: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221702a: mov    rdi,rbx
    0x221702d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2216fc0);
}

// XP2 pending 0x2217040
void ScenarioSpecificCommand::SetTraitName(const char * traitName) {
    /* XP2 assembly
    0x2217040: add    rdi,0x28
    0x2217044: test   rsi,rsi
    0x2217047: je     221704e
    0x2217049: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221704e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2217040);
}

// Linux XP2 RVA 0x226dc10
ScenarioSpecificCommand::ScenarioSpecificCommand() = default;

// XP2 pending 0x226dc90
void ScenarioSpecificCommand::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226dc90: mov    DWORD PTR [rdi+0x10],esi
    0x226dc93: ret
    */
    xp2::unimplemented(0x226dc90);
}

// Linux XP2 RVA 0x22801c0
// Linux XP2 RVA 0x2280200
ScenarioSpecificCommand::~ScenarioSpecificCommand() = default;

// XP2 pending 0x23028d0
void ScenarioSpecificCommand::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x23028d0: mov    DWORD PTR [rdi+0x14],esi
    0x23028d3: ret
    */
    xp2::unimplemented(0x23028d0);
}

// XP2 pending 0x231e220
void ScenarioSpecificCommand::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e220: ret
    */
    xp2::unimplemented(0x231e220);
}

} // namespace GameCore::Definition
