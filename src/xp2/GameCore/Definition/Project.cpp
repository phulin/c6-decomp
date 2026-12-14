#include "xp2/GameCore/Definition/Project.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x20a0fa0
bool Project::IsWMD() const {
    /* XP2 assembly
    0x20a0fa0: mov    al,BYTE PTR [rdi+0xe8]
    0x20a0fa6: and    al,0x8
    0x20a0fa8: shr    al,0x3
    0x20a0fab: ret
    */
    xp2::unimplemented(0x20a0fa0);
}

// XP2 pending 0x210e3b0
int32_t Project::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210e3b0: mov    eax,DWORD PTR [rdi+0x10]
    0x210e3b3: ret
    */
    xp2::unimplemented(0x210e3b0);
}

// XP2 pending 0x21d5fd0
const GameCore::Definition::ProjectPrereqReferenceCollection & Project::GetAntecedantProjectCollectionReference() const {
    /* XP2 assembly
    0x21d5fd0: lea    rax,[rdi+0xf0]
    0x21d5fd7: ret
    */
    xp2::unimplemented(0x21d5fd0);
}

// XP2 pending 0x2205d80
void Project::SetAdvisorType(const char * advisorType) {
    /* XP2 assembly
    0x2205d80: push   r14
    0x2205d82: push   rbx
    0x2205d83: push   rax
    0x2205d84: mov    rbx,rdi
    0x2205d87: test   rsi,rsi
    0x2205d8a: je     2205db6
    0x2205d8c: mov    r14,rsp
    0x2205d8f: mov    rdi,r14
    0x2205d92: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205d97: add    rbx,0x58
    0x2205d9b: mov    rdi,rbx
    0x2205d9e: mov    rsi,r14
    0x2205da1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205da6: mov    rdi,rsp
    0x2205da9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205dae: add    rsp,0x8
    0x2205db2: pop    rbx
    0x2205db3: pop    r14
    0x2205db5: ret
    0x2205db6: add    rbx,0x58
    0x2205dba: mov    rdi,rbx
    0x2205dbd: add    rsp,0x8
    0x2205dc1: pop    rbx
    0x2205dc2: pop    r14
    0x2205dc4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205dc9: mov    rbx,rax
    0x2205dcc: mov    rdi,rsp
    0x2205dcf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205dd4: mov    rdi,rbx
    0x2205dd7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2205d80);
}

// XP2 pending 0x2205de0
void Project::SetCostProgressionModel(const char * costProgressionModel) {
    /* XP2 assembly
    0x2205de0: push   r14
    0x2205de2: push   rbx
    0x2205de3: push   rax
    0x2205de4: mov    rbx,rsi
    0x2205de7: mov    r14,rdi
    0x2205dea: lea    rdi,[r14+0x38]
    0x2205dee: test   rbx,rbx
    0x2205df1: je     2205e05
    0x2205df3: mov    rsi,rbx
    0x2205df6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2205dfb: mov    rdi,rbx
    0x2205dfe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2205e03: jmp    2205e0c
    0x2205e05: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2205e0a: xor    eax,eax
    0x2205e0c: mov    DWORD PTR [r14+0x18],eax
    0x2205e10: add    rsp,0x8
    0x2205e14: pop    rbx
    0x2205e15: pop    r14
    0x2205e17: ret
    */
    xp2::unimplemented(0x2205de0);
}

// XP2 pending 0x2205e20
void Project::SetDescription(const char * description) {
    /* XP2 assembly
    0x2205e20: push   r14
    0x2205e22: push   rbx
    0x2205e23: push   rax
    0x2205e24: mov    rbx,rdi
    0x2205e27: test   rsi,rsi
    0x2205e2a: je     2205e56
    0x2205e2c: mov    r14,rsp
    0x2205e2f: mov    rdi,r14
    0x2205e32: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205e37: add    rbx,0x68
    0x2205e3b: mov    rdi,rbx
    0x2205e3e: mov    rsi,r14
    0x2205e41: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205e46: mov    rdi,rsp
    0x2205e49: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205e4e: add    rsp,0x8
    0x2205e52: pop    rbx
    0x2205e53: pop    r14
    0x2205e55: ret
    0x2205e56: add    rbx,0x68
    0x2205e5a: mov    rdi,rbx
    0x2205e5d: add    rsp,0x8
    0x2205e61: pop    rbx
    0x2205e62: pop    r14
    0x2205e64: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205e69: mov    rbx,rax
    0x2205e6c: mov    rdi,rsp
    0x2205e6f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205e74: mov    rdi,rbx
    0x2205e77: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2205e20);
}

// XP2 pending 0x2205e80
void Project::SetName(const char * name) {
    /* XP2 assembly
    0x2205e80: add    rdi,0x40
    0x2205e84: test   rsi,rsi
    0x2205e87: je     2205e8e
    0x2205e89: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2205e8e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2205e80);
}

// XP2 pending 0x2205ea0
void Project::SetPopupText(const char * popupText) {
    /* XP2 assembly
    0x2205ea0: push   r14
    0x2205ea2: push   rbx
    0x2205ea3: push   rax
    0x2205ea4: mov    rbx,rdi
    0x2205ea7: test   rsi,rsi
    0x2205eaa: je     2205ed6
    0x2205eac: mov    r14,rsp
    0x2205eaf: mov    rdi,r14
    0x2205eb2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205eb7: add    rbx,0x78
    0x2205ebb: mov    rdi,rbx
    0x2205ebe: mov    rsi,r14
    0x2205ec1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205ec6: mov    rdi,rsp
    0x2205ec9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205ece: add    rsp,0x8
    0x2205ed2: pop    rbx
    0x2205ed3: pop    r14
    0x2205ed5: ret
    0x2205ed6: add    rbx,0x78
    0x2205eda: mov    rdi,rbx
    0x2205edd: add    rsp,0x8
    0x2205ee1: pop    rbx
    0x2205ee2: pop    r14
    0x2205ee4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205ee9: mov    rbx,rax
    0x2205eec: mov    rdi,rsp
    0x2205eef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205ef4: mov    rdi,rbx
    0x2205ef7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2205ea0);
}

// XP2 pending 0x2205f00
void Project::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x2205f00: push   r14
    0x2205f02: push   rbx
    0x2205f03: push   rax
    0x2205f04: mov    rbx,rdi
    0x2205f07: test   rsi,rsi
    0x2205f0a: je     2205f39
    0x2205f0c: mov    r14,rsp
    0x2205f0f: mov    rdi,r14
    0x2205f12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205f17: add    rbx,0x88
    0x2205f1e: mov    rdi,rbx
    0x2205f21: mov    rsi,r14
    0x2205f24: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205f29: mov    rdi,rsp
    0x2205f2c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205f31: add    rsp,0x8
    0x2205f35: pop    rbx
    0x2205f36: pop    r14
    0x2205f38: ret
    0x2205f39: add    rbx,0x88
    0x2205f40: mov    rdi,rbx
    0x2205f43: add    rsp,0x8
    0x2205f47: pop    rbx
    0x2205f48: pop    r14
    0x2205f4a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205f4f: mov    rbx,rax
    0x2205f52: mov    rdi,rsp
    0x2205f55: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205f5a: mov    rdi,rbx
    0x2205f5d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2205f00);
}

// XP2 pending 0x2205f70
void Project::SetPrereqDistrict(const char * prereqDistrict) {
    /* XP2 assembly
    0x2205f70: push   r14
    0x2205f72: push   rbx
    0x2205f73: push   rax
    0x2205f74: mov    rbx,rdi
    0x2205f77: test   rsi,rsi
    0x2205f7a: je     2205fa9
    0x2205f7c: mov    r14,rsp
    0x2205f7f: mov    rdi,r14
    0x2205f82: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205f87: add    rbx,0x98
    0x2205f8e: mov    rdi,rbx
    0x2205f91: mov    rsi,r14
    0x2205f94: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205f99: mov    rdi,rsp
    0x2205f9c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205fa1: add    rsp,0x8
    0x2205fa5: pop    rbx
    0x2205fa6: pop    r14
    0x2205fa8: ret
    0x2205fa9: add    rbx,0x98
    0x2205fb0: mov    rdi,rbx
    0x2205fb3: add    rsp,0x8
    0x2205fb7: pop    rbx
    0x2205fb8: pop    r14
    0x2205fba: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205fbf: mov    rbx,rax
    0x2205fc2: mov    rdi,rsp
    0x2205fc5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205fca: mov    rdi,rbx
    0x2205fcd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2205f70);
}

// XP2 pending 0x2205fe0
void Project::SetPrereqResource(const char * prereqResource) {
    /* XP2 assembly
    0x2205fe0: push   r14
    0x2205fe2: push   rbx
    0x2205fe3: push   rax
    0x2205fe4: mov    rbx,rdi
    0x2205fe7: test   rsi,rsi
    0x2205fea: je     2206019
    0x2205fec: mov    r14,rsp
    0x2205fef: mov    rdi,r14
    0x2205ff2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205ff7: add    rbx,0xa8
    0x2205ffe: mov    rdi,rbx
    0x2206001: mov    rsi,r14
    0x2206004: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2206009: mov    rdi,rsp
    0x220600c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2206011: add    rsp,0x8
    0x2206015: pop    rbx
    0x2206016: pop    r14
    0x2206018: ret
    0x2206019: add    rbx,0xa8
    0x2206020: mov    rdi,rbx
    0x2206023: add    rsp,0x8
    0x2206027: pop    rbx
    0x2206028: pop    r14
    0x220602a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220602f: mov    rbx,rax
    0x2206032: mov    rdi,rsp
    0x2206035: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220603a: mov    rdi,rbx
    0x220603d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2205fe0);
}

// XP2 pending 0x2206050
void Project::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x2206050: push   r14
    0x2206052: push   rbx
    0x2206053: push   rax
    0x2206054: mov    rbx,rdi
    0x2206057: test   rsi,rsi
    0x220605a: je     2206089
    0x220605c: mov    r14,rsp
    0x220605f: mov    rdi,r14
    0x2206062: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2206067: add    rbx,0xb8
    0x220606e: mov    rdi,rbx
    0x2206071: mov    rsi,r14
    0x2206074: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2206079: mov    rdi,rsp
    0x220607c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2206081: add    rsp,0x8
    0x2206085: pop    rbx
    0x2206086: pop    r14
    0x2206088: ret
    0x2206089: add    rbx,0xb8
    0x2206090: mov    rdi,rbx
    0x2206093: add    rsp,0x8
    0x2206097: pop    rbx
    0x2206098: pop    r14
    0x220609a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220609f: mov    rbx,rax
    0x22060a2: mov    rdi,rsp
    0x22060a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22060aa: mov    rdi,rbx
    0x22060ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2206050);
}

// XP2 pending 0x22060c0
void Project::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x22060c0: push   r14
    0x22060c2: push   rbx
    0x22060c3: push   rax
    0x22060c4: mov    rbx,rsi
    0x22060c7: mov    r14,rdi
    0x22060ca: lea    rdi,[r14+0x48]
    0x22060ce: test   rbx,rbx
    0x22060d1: je     22060e5
    0x22060d3: mov    rsi,rbx
    0x22060d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22060db: mov    rdi,rbx
    0x22060de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22060e3: jmp    22060ec
    0x22060e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22060ea: xor    eax,eax
    0x22060ec: mov    DWORD PTR [r14+0x1c],eax
    0x22060f0: add    rsp,0x8
    0x22060f4: pop    rbx
    0x22060f5: pop    r14
    0x22060f7: ret
    */
    xp2::unimplemented(0x22060c0);
}

// XP2 pending 0x2206100
void Project::SetRequiredBuilding(const char * requiredBuilding) {
    /* XP2 assembly
    0x2206100: push   r14
    0x2206102: push   rbx
    0x2206103: push   rax
    0x2206104: mov    rbx,rdi
    0x2206107: test   rsi,rsi
    0x220610a: je     2206139
    0x220610c: mov    r14,rsp
    0x220610f: mov    rdi,r14
    0x2206112: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2206117: add    rbx,0xc8
    0x220611e: mov    rdi,rbx
    0x2206121: mov    rsi,r14
    0x2206124: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2206129: mov    rdi,rsp
    0x220612c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2206131: add    rsp,0x8
    0x2206135: pop    rbx
    0x2206136: pop    r14
    0x2206138: ret
    0x2206139: add    rbx,0xc8
    0x2206140: mov    rdi,rbx
    0x2206143: add    rsp,0x8
    0x2206147: pop    rbx
    0x2206148: pop    r14
    0x220614a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220614f: mov    rbx,rax
    0x2206152: mov    rdi,rsp
    0x2206155: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220615a: mov    rdi,rbx
    0x220615d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2206100);
}

// XP2 pending 0x2206170
void Project::SetShortName(const char * shortName) {
    /* XP2 assembly
    0x2206170: add    rdi,0x50
    0x2206174: test   rsi,rsi
    0x2206177: je     220617e
    0x2206179: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220617e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2206170);
}

// XP2 pending 0x2206190
void Project::SetVisualBuildingType(const char * visualBuildingType) {
    /* XP2 assembly
    0x2206190: push   r14
    0x2206192: push   rbx
    0x2206193: push   rax
    0x2206194: mov    rbx,rdi
    0x2206197: test   rsi,rsi
    0x220619a: je     22061c9
    0x220619c: mov    r14,rsp
    0x220619f: mov    rdi,r14
    0x22061a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22061a7: add    rbx,0xd8
    0x22061ae: mov    rdi,rbx
    0x22061b1: mov    rsi,r14
    0x22061b4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22061b9: mov    rdi,rsp
    0x22061bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22061c1: add    rsp,0x8
    0x22061c5: pop    rbx
    0x22061c6: pop    r14
    0x22061c8: ret
    0x22061c9: add    rbx,0xd8
    0x22061d0: mov    rdi,rbx
    0x22061d3: add    rsp,0x8
    0x22061d7: pop    rbx
    0x22061d8: pop    r14
    0x22061da: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22061df: mov    rbx,rax
    0x22061e2: mov    rdi,rsp
    0x22061e5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22061ea: mov    rdi,rbx
    0x22061ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2206190);
}

// XP2 pending 0x2241fc0
Project::Project() {
    /* XP2 assembly
    0x2241fc0: push   rbp
    0x2241fc1: push   r15
    0x2241fc3: push   r14
    0x2241fc5: push   r13
    0x2241fc7: push   r12
    0x2241fc9: push   rbx
    0x2241fca: sub    rsp,0x48
    0x2241fce: mov    rbx,rdi
    0x2241fd1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241fd6: mov    rax,QWORD PTR [rip+0x18d617b]        # 3b18158 <vtable for GameCore::Definition::Project+0xf1970>
    0x2241fdd: add    rax,0x10
    0x2241fe1: mov    QWORD PTR [rbx],rax
    0x2241fe4: lea    rdi,[rbx+0x28]
    0x2241fe8: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2241fed: lea    rdi,[rbx+0x30]
    0x2241ff1: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2241ff6: lea    r14,[rbx+0x38]
    0x2241ffa: mov    rdi,r14
    0x2241ffd: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242002: lea    r12,[rbx+0x40]
    0x2242006: mov    rdi,r12
    0x2242009: mov    QWORD PTR [rsp+0x40],r14
    0x224200e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242013: lea    r15,[rbx+0x48]
    0x2242017: mov    rdi,r15
    0x224201a: mov    QWORD PTR [rsp+0x38],r12
    0x224201f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242024: lea    rbp,[rbx+0x50]
    0x2242028: mov    rdi,rbp
    0x224202b: mov    QWORD PTR [rsp+0x30],r15
    0x2242030: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242035: lea    r13,[rbx+0x58]
    0x2242039: mov    rdi,r13
    0x224203c: mov    QWORD PTR [rsp+0x28],rbp
    0x2242041: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2242046: lea    rdi,[rbx+0x68]
    0x224204a: mov    QWORD PTR [rsp+0x18],rdi
    0x224204f: mov    QWORD PTR [rsp+0x20],r13
    0x2242054: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2242059: lea    rbp,[rbx+0x78]
    0x224205d: mov    rdi,rbp
    0x2242060: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2242065: lea    rdi,[rbx+0x88]
    0x224206c: mov    QWORD PTR [rsp+0x8],rdi
    0x2242071: mov    QWORD PTR [rsp+0x10],rbp
    0x2242076: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224207b: lea    r13,[rbx+0x98]
    0x2242082: mov    rdi,r13
    0x2242085: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224208a: lea    rbp,[rbx+0xa8]
    0x2242091: mov    rdi,rbp
    0x2242094: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2242099: lea    r14,[rbx+0xb8]
    0x22420a0: mov    rdi,r14
    0x22420a3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22420a8: lea    r15,[rbx+0xc8]
    0x22420af: mov    rdi,r15
    0x22420b2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22420b7: lea    rdi,[rbx+0xd8]
    0x22420be: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22420c3: lea    rdi,[rbx+0xf0]
    0x22420ca: call   1e80580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::DefinitionReferenceCollection()@plt>
    0x22420cf: lea    rdi,[rbx+0x108]
    0x22420d6: call   1f24a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::DefinitionReferenceCollection()@plt>
    0x22420db: lea    rdi,[rbx+0x130]
    0x22420e2: call   1e80580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::DefinitionReferenceCollection()@plt>
    0x22420e7: add    rbx,0x168
    0x22420ee: mov    rdi,rbx
    0x22420f1: add    rsp,0x48
    0x22420f5: pop    rbx
    0x22420f6: pop    r12
    0x22420f8: pop    r13
    0x22420fa: pop    r14
    0x22420fc: pop    r15
    0x22420fe: pop    rbp
    0x22420ff: jmp    1eb1a80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>::DefinitionReferenceCollection()@plt>
    0x2242104: mov    r12,rax
    0x2242107: mov    rdi,r15
    0x224210a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224210f: jmp    2242114
    0x2242111: mov    r12,rax
    0x2242114: mov    rdi,r14
    0x2242117: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224211c: jmp    2242121
    0x224211e: mov    r12,rax
    0x2242121: mov    rdi,rbp
    0x2242124: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242129: jmp    224212e
    0x224212b: mov    r12,rax
    0x224212e: mov    rdi,r13
    0x2242131: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242136: jmp    224213b
    0x2242138: mov    r12,rax
    0x224213b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2242140: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242145: mov    rdi,QWORD PTR [rsp+0x10]
    0x224214a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224214f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2242154: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242159: mov    rdi,QWORD PTR [rsp+0x20]
    0x224215e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242163: mov    rdi,QWORD PTR [rsp+0x28]
    0x2242168: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224216d: mov    rdi,QWORD PTR [rsp+0x30]
    0x2242172: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2242177: mov    rdi,QWORD PTR [rsp+0x38]
    0x224217c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2242181: mov    rdi,QWORD PTR [rsp+0x40]
    0x2242186: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224218b: mov    rdi,rbx
    0x224218e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2242193: mov    rdi,r12
    0x2242196: call   1f76d40 <_Unwind_Resume@plt>
    0x224219b: mov    r12,rax
    0x224219e: jmp    2242145
    0x22421a0: mov    r12,rax
    0x22421a3: jmp    224214f
    0x22421a5: mov    r12,rax
    0x22421a8: jmp    2242159
    0x22421aa: mov    r12,rax
    0x22421ad: jmp    2242163
    0x22421af: mov    r12,rax
    0x22421b2: jmp    224216d
    0x22421b4: mov    r12,rax
    0x22421b7: jmp    2242177
    0x22421b9: mov    r12,rax
    0x22421bc: jmp    2242181
    0x22421be: mov    r12,rax
    0x22421c1: jmp    224218b
    */
    xp2::unimplemented(0x2241fc0);
}

// XP2 pending 0x22421d0
void Project::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22421d0: mov    DWORD PTR [rdi+0x10],esi
    0x22421d3: ret
    */
    xp2::unimplemented(0x22421d0);
}

// XP2 pending 0x22421e0
void Project::SetAmenitiesWhileActive(const xp2::Type<"GameCore::Optional<int>"> & amenitiesWhileActive) {
    /* XP2 assembly
    0x22421e0: add    rdi,0x28
    0x22421e4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x22421e0);
}

// XP2 pending 0x22421f0
void Project::SetCost(int32_t cost) {
    /* XP2 assembly
    0x22421f0: mov    DWORD PTR [rdi+0x20],esi
    0x22421f3: ret
    */
    xp2::unimplemented(0x22421f0);
}

// XP2 pending 0x2242200
void Project::SetCostProgressionParam1(int32_t costProgressionParam1) {
    /* XP2 assembly
    0x2242200: mov    DWORD PTR [rdi+0x24],esi
    0x2242203: ret
    */
    xp2::unimplemented(0x2242200);
}

// XP2 pending 0x2242210
void Project::SetMaxPlayerInstances(const xp2::Type<"GameCore::Optional<int>"> & maxPlayerInstances) {
    /* XP2 assembly
    0x2242210: add    rdi,0x30
    0x2242214: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x2242210);
}

// XP2 pending 0x2242220
void Project::SetIsOuterDefenseRepair(bool outerDefenseRepair) {
    /* XP2 assembly
    0x2242220: mov    al,BYTE PTR [rdi+0xe8]
    0x2242226: and    al,0xfe
    0x2242228: or     al,sil
    0x224222b: mov    BYTE PTR [rdi+0xe8],al
    0x2242231: ret
    */
    xp2::unimplemented(0x2242220);
}

// XP2 pending 0x2242240
void Project::SetIsSpaceRace(bool spaceRace) {
    /* XP2 assembly
    0x2242240: mov    al,BYTE PTR [rdi+0xe8]
    0x2242246: add    sil,sil
    0x2242249: and    al,0xfd
    0x224224b: or     al,sil
    0x224224e: mov    BYTE PTR [rdi+0xe8],al
    0x2242254: ret
    */
    xp2::unimplemented(0x2242240);
}

// XP2 pending 0x2242260
void Project::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    /* XP2 assembly
    0x2242260: mov    al,BYTE PTR [rdi+0xe8]
    0x2242266: shl    sil,0x2
    0x224226a: and    al,0xfb
    0x224226c: or     al,sil
    0x224226f: mov    BYTE PTR [rdi+0xe8],al
    0x2242275: ret
    */
    xp2::unimplemented(0x2242260);
}

// XP2 pending 0x2242280
void Project::SetIsWMD(bool wMD) {
    /* XP2 assembly
    0x2242280: mov    al,BYTE PTR [rdi+0xe8]
    0x2242286: shl    sil,0x3
    0x224228a: and    al,0xf7
    0x224228c: or     al,sil
    0x224228f: mov    BYTE PTR [rdi+0xe8],al
    0x2242295: ret
    */
    xp2::unimplemented(0x2242280);
}

// XP2 pending 0x227eac0
// XP2 pending 0x227eba0
Project::~Project() {
    /* XP2 assembly
    0x227eac0: push   rbx
    0x227eac1: mov    rbx,rdi
    0x227eac4: mov    rax,QWORD PTR [rip+0x189968d]        # 3b18158 <vtable for GameCore::Definition::Project+0xf1970>
    0x227eacb: add    rax,0x10
    0x227eacf: mov    QWORD PTR [rbx],rax
    0x227ead2: lea    rdi,[rbx+0x168]
    0x227ead9: call   1f426a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>::~DefinitionReferenceCollection()@plt>
    0x227eade: lea    rdi,[rbx+0x130]
    0x227eae5: call   1ee2d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::~DefinitionReferenceCollection()@plt>
    0x227eaea: lea    rdi,[rbx+0x108]
    0x227eaf1: call   1e252e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x227eaf6: lea    rdi,[rbx+0xf0]
    0x227eafd: call   1ee2d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::~DefinitionReferenceCollection()@plt>
    0x227eb02: lea    rdi,[rbx+0xd8]
    0x227eb09: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb0e: lea    rdi,[rbx+0xc8]
    0x227eb15: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb1a: lea    rdi,[rbx+0xb8]
    0x227eb21: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb26: lea    rdi,[rbx+0xa8]
    0x227eb2d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb32: lea    rdi,[rbx+0x98]
    0x227eb39: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb3e: lea    rdi,[rbx+0x88]
    0x227eb45: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb4a: lea    rdi,[rbx+0x78]
    0x227eb4e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb53: lea    rdi,[rbx+0x68]
    0x227eb57: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb5c: lea    rdi,[rbx+0x58]
    0x227eb60: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb65: lea    rdi,[rbx+0x50]
    0x227eb69: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227eb6e: lea    rdi,[rbx+0x48]
    0x227eb72: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227eb77: lea    rdi,[rbx+0x40]
    0x227eb7b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227eb80: lea    rdi,[rbx+0x38]
    0x227eb84: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227eb89: mov    rdi,rbx
    0x227eb8c: pop    rbx
    0x227eb8d: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227eba0: push   rbx
    0x227eba1: mov    rbx,rdi
    0x227eba4: call   1f04cc0 <GameCore::Definition::Project::~Project()@plt>
    0x227eba9: mov    rdi,rbx
    0x227ebac: pop    rbx
    0x227ebad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227eac0);
}

// XP2 pending 0x229aee0
void Project::SetAntecedantProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference) {
    /* XP2 assembly
    0x229aee0: add    rdi,0xf0
    0x229aee7: jmp    1ed0a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>&&)@plt>
    */
    xp2::unimplemented(0x229aee0);
}

// XP2 pending 0x229b260
void Project::SetGreatPersonPointsReference(GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    /* XP2 assembly
    0x229b260: add    rdi,0x108
    0x229b267: jmp    1e2bbc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>&&)@plt>
    */
    xp2::unimplemented(0x229b260);
}

// XP2 pending 0x229b320
void Project::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x229b320: mov    QWORD PTR [rdi+0x120],rsi
    0x229b327: ret
    */
    xp2::unimplemented(0x229b320);
}

// XP2 pending 0x229b350
void Project::SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference) {
    /* XP2 assembly
    0x229b350: mov    QWORD PTR [rdi+0x128],rsi
    0x229b357: ret
    */
    xp2::unimplemented(0x229b350);
}

// XP2 pending 0x229b380
void Project::SetPrereqProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference) {
    /* XP2 assembly
    0x229b380: add    rdi,0x130
    0x229b387: jmp    1ed0a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>&&)@plt>
    */
    xp2::unimplemented(0x229b380);
}

// XP2 pending 0x229b3b0
void Project::SetPrereqResourceReference(const GameCore::Definition::Resource * prereqResourceReference) {
    /* XP2 assembly
    0x229b3b0: mov    QWORD PTR [rdi+0x148],rsi
    0x229b3b7: ret
    */
    xp2::unimplemented(0x229b3b0);
}

// XP2 pending 0x229b3e0
void Project::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x229b3e0: mov    QWORD PTR [rdi+0x150],rsi
    0x229b3e7: ret
    */
    xp2::unimplemented(0x229b3e0);
}

// XP2 pending 0x229b410
void Project::SetRequiredBuildingReference(const GameCore::Definition::Building * requiredBuildingReference) {
    /* XP2 assembly
    0x229b410: mov    QWORD PTR [rdi+0x158],rsi
    0x229b417: ret
    */
    xp2::unimplemented(0x229b410);
}

// XP2 pending 0x229b440
void Project::SetVisualBuildingReference(const GameCore::Definition::Building * visualBuildingReference) {
    /* XP2 assembly
    0x229b440: mov    QWORD PTR [rdi+0x160],rsi
    0x229b447: ret
    */
    xp2::unimplemented(0x229b440);
}

// XP2 pending 0x229b730
void Project::SetYieldConversionsCollectionReference(GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference) {
    /* XP2 assembly
    0x229b730: add    rdi,0x168
    0x229b737: jmp    1ec7e50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>&&)@plt>
    */
    xp2::unimplemented(0x229b730);
}

// XP2 pending 0x22f1150
void Project::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f1150: mov    DWORD PTR [rdi+0x14],esi
    0x22f1153: ret
    */
    xp2::unimplemented(0x22f1150);
}

// XP2 pending 0x231d560
void Project::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d560: push   r14
    0x231d562: push   rbx
    0x231d563: push   rax
    0x231d564: mov    r14,rsi
    0x231d567: mov    rbx,rdi
    0x231d56a: call   1f625a0 <GameCore::Definition::Project::GetTypeName() const@plt>
    0x231d56f: mov    rdi,rbx
    0x231d572: mov    rsi,r14
    0x231d575: mov    rdx,rax
    0x231d578: add    rsp,0x8
    0x231d57c: pop    rbx
    0x231d57d: pop    r14
    0x231d57f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231d560);
}

// XP2 pending 0x277ea20
const char * Project::GetName() const {
    /* XP2 assembly
    0x277ea20: add    rdi,0x40
    0x277ea24: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x277ea20);
}

// XP2 pending 0x285f7a0
const GameCore::Definition::Building * Project::GetVisualBuildingReference() const {
    /* XP2 assembly
    0x285f7a0: mov    rax,QWORD PTR [rdi+0x160]
    0x285f7a7: ret
    */
    xp2::unimplemented(0x285f7a0);
}

} // namespace xp2::GameCore::Definition
