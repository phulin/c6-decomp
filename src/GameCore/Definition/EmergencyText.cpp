#include "GameCore/Definition/EmergencyText.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f7570
void EmergencyText::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f7570: push   r14
    0x21f7572: push   rbx
    0x21f7573: push   rax
    0x21f7574: mov    rbx,rdi
    0x21f7577: test   rsi,rsi
    0x21f757a: je     21f75a6
    0x21f757c: mov    r14,rsp
    0x21f757f: mov    rdi,r14
    0x21f7582: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f7587: add    rbx,0x28
    0x21f758b: mov    rdi,rbx
    0x21f758e: mov    rsi,r14
    0x21f7591: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f7596: mov    rdi,rsp
    0x21f7599: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f759e: add    rsp,0x8
    0x21f75a2: pop    rbx
    0x21f75a3: pop    r14
    0x21f75a5: ret
    0x21f75a6: add    rbx,0x28
    0x21f75aa: mov    rdi,rbx
    0x21f75ad: add    rsp,0x8
    0x21f75b1: pop    rbx
    0x21f75b2: pop    r14
    0x21f75b4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f75b9: mov    rbx,rax
    0x21f75bc: mov    rdi,rsp
    0x21f75bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f75c4: mov    rdi,rbx
    0x21f75c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f7570);
}

// XP2 pending 0x21f75d0
void EmergencyText::SetDescriptionShorter(const char * descriptionShorter) {
    /* XP2 assembly
    0x21f75d0: push   r14
    0x21f75d2: push   rbx
    0x21f75d3: push   rax
    0x21f75d4: mov    rbx,rdi
    0x21f75d7: test   rsi,rsi
    0x21f75da: je     21f7606
    0x21f75dc: mov    r14,rsp
    0x21f75df: mov    rdi,r14
    0x21f75e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f75e7: add    rbx,0x38
    0x21f75eb: mov    rdi,rbx
    0x21f75ee: mov    rsi,r14
    0x21f75f1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f75f6: mov    rdi,rsp
    0x21f75f9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f75fe: add    rsp,0x8
    0x21f7602: pop    rbx
    0x21f7603: pop    r14
    0x21f7605: ret
    0x21f7606: add    rbx,0x38
    0x21f760a: mov    rdi,rbx
    0x21f760d: add    rsp,0x8
    0x21f7611: pop    rbx
    0x21f7612: pop    r14
    0x21f7614: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f7619: mov    rbx,rax
    0x21f761c: mov    rdi,rsp
    0x21f761f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7624: mov    rdi,rbx
    0x21f7627: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f75d0);
}

// XP2 pending 0x21f7630
void EmergencyText::SetExtraEffects(const char * extraEffects) {
    /* XP2 assembly
    0x21f7630: push   r14
    0x21f7632: push   rbx
    0x21f7633: push   rax
    0x21f7634: mov    rbx,rdi
    0x21f7637: test   rsi,rsi
    0x21f763a: je     21f7666
    0x21f763c: mov    r14,rsp
    0x21f763f: mov    rdi,r14
    0x21f7642: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f7647: add    rbx,0x48
    0x21f764b: mov    rdi,rbx
    0x21f764e: mov    rsi,r14
    0x21f7651: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f7656: mov    rdi,rsp
    0x21f7659: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f765e: add    rsp,0x8
    0x21f7662: pop    rbx
    0x21f7663: pop    r14
    0x21f7665: ret
    0x21f7666: add    rbx,0x48
    0x21f766a: mov    rdi,rbx
    0x21f766d: add    rsp,0x8
    0x21f7671: pop    rbx
    0x21f7672: pop    r14
    0x21f7674: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f7679: mov    rbx,rax
    0x21f767c: mov    rdi,rsp
    0x21f767f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7684: mov    rdi,rbx
    0x21f7687: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f7630);
}

// XP2 pending 0x21f7690
void EmergencyText::SetExtraFailureRewards(const char * extraFailureRewards) {
    /* XP2 assembly
    0x21f7690: push   r14
    0x21f7692: push   rbx
    0x21f7693: push   rax
    0x21f7694: mov    rbx,rdi
    0x21f7697: test   rsi,rsi
    0x21f769a: je     21f76c6
    0x21f769c: mov    r14,rsp
    0x21f769f: mov    rdi,r14
    0x21f76a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f76a7: add    rbx,0x58
    0x21f76ab: mov    rdi,rbx
    0x21f76ae: mov    rsi,r14
    0x21f76b1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f76b6: mov    rdi,rsp
    0x21f76b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f76be: add    rsp,0x8
    0x21f76c2: pop    rbx
    0x21f76c3: pop    r14
    0x21f76c5: ret
    0x21f76c6: add    rbx,0x58
    0x21f76ca: mov    rdi,rbx
    0x21f76cd: add    rsp,0x8
    0x21f76d1: pop    rbx
    0x21f76d2: pop    r14
    0x21f76d4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f76d9: mov    rbx,rax
    0x21f76dc: mov    rdi,rsp
    0x21f76df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f76e4: mov    rdi,rbx
    0x21f76e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f7690);
}

// XP2 pending 0x21f76f0
void EmergencyText::SetExtraRewards(const char * extraRewards) {
    /* XP2 assembly
    0x21f76f0: push   r14
    0x21f76f2: push   rbx
    0x21f76f3: push   rax
    0x21f76f4: mov    rbx,rdi
    0x21f76f7: test   rsi,rsi
    0x21f76fa: je     21f7726
    0x21f76fc: mov    r14,rsp
    0x21f76ff: mov    rdi,r14
    0x21f7702: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f7707: add    rbx,0x68
    0x21f770b: mov    rdi,rbx
    0x21f770e: mov    rsi,r14
    0x21f7711: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f7716: mov    rdi,rsp
    0x21f7719: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f771e: add    rsp,0x8
    0x21f7722: pop    rbx
    0x21f7723: pop    r14
    0x21f7725: ret
    0x21f7726: add    rbx,0x68
    0x21f772a: mov    rdi,rbx
    0x21f772d: add    rsp,0x8
    0x21f7731: pop    rbx
    0x21f7732: pop    r14
    0x21f7734: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f7739: mov    rbx,rax
    0x21f773c: mov    rdi,rsp
    0x21f773f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7744: mov    rdi,rbx
    0x21f7747: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f76f0);
}

// XP2 pending 0x21f7750
void EmergencyText::SetFlavor(const char * flavor) {
    /* XP2 assembly
    0x21f7750: push   r14
    0x21f7752: push   rbx
    0x21f7753: push   rax
    0x21f7754: mov    rbx,rdi
    0x21f7757: test   rsi,rsi
    0x21f775a: je     21f7786
    0x21f775c: mov    r14,rsp
    0x21f775f: mov    rdi,r14
    0x21f7762: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f7767: add    rbx,0x78
    0x21f776b: mov    rdi,rbx
    0x21f776e: mov    rsi,r14
    0x21f7771: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f7776: mov    rdi,rsp
    0x21f7779: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f777e: add    rsp,0x8
    0x21f7782: pop    rbx
    0x21f7783: pop    r14
    0x21f7785: ret
    0x21f7786: add    rbx,0x78
    0x21f778a: mov    rdi,rbx
    0x21f778d: add    rsp,0x8
    0x21f7791: pop    rbx
    0x21f7792: pop    r14
    0x21f7794: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f7799: mov    rbx,rax
    0x21f779c: mov    rdi,rsp
    0x21f779f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f77a4: mov    rdi,rbx
    0x21f77a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f7750);
}

// XP2 pending 0x21f77b0
void EmergencyText::SetType(const char * type) {
    /* XP2 assembly
    0x21f77b0: push   r14
    0x21f77b2: push   rbx
    0x21f77b3: push   rax
    0x21f77b4: mov    rbx,rsi
    0x21f77b7: mov    r14,rdi
    0x21f77ba: lea    rdi,[r14+0x20]
    0x21f77be: test   rbx,rbx
    0x21f77c1: je     21f77d5
    0x21f77c3: mov    rsi,rbx
    0x21f77c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f77cb: mov    rdi,rbx
    0x21f77ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f77d3: jmp    21f77dc
    0x21f77d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f77da: xor    eax,eax
    0x21f77dc: mov    DWORD PTR [r14+0x18],eax
    0x21f77e0: add    rsp,0x8
    0x21f77e4: pop    rbx
    0x21f77e5: pop    r14
    0x21f77e7: ret
    */
    xp2::unimplemented(0x21f77b0);
}

// Linux XP2 RVA 0x2231fb0
EmergencyText::EmergencyText() = default;

// XP2 pending 0x22320b0
void EmergencyText::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22320b0: mov    DWORD PTR [rdi+0x10],esi
    0x22320b3: ret
    */
    xp2::unimplemented(0x22320b0);
}

// Linux XP2 RVA 0x227b6f0
// Linux XP2 RVA 0x227b750
EmergencyText::~EmergencyText() = default;

// XP2 pending 0x22900c0
int32_t EmergencyText::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22900c0: mov    eax,DWORD PTR [rdi+0x10]
    0x22900c3: ret
    */
    xp2::unimplemented(0x22900c0);
}

// XP2 pending 0x22c7c60
void EmergencyText::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c7c60: mov    DWORD PTR [rdi+0x14],esi
    0x22c7c63: ret
    */
    xp2::unimplemented(0x22c7c60);
}

// XP2 pending 0x22c8190
uint32_t EmergencyText::GetTypeHash() const {
    /* XP2 assembly
    0x22c8190: mov    eax,DWORD PTR [rdi+0x18]
    0x22c8193: ret
    */
    xp2::unimplemented(0x22c8190);
}

// XP2 pending 0x231bd60
void EmergencyText::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bd60: push   r14
    0x231bd62: push   rbx
    0x231bd63: push   rax
    0x231bd64: mov    r14,rsi
    0x231bd67: mov    rbx,rdi
    0x231bd6a: call   1ef4390 <GameCore::Definition::EmergencyText::GetTypeName() const@plt>
    0x231bd6f: mov    rdi,rbx
    0x231bd72: mov    rsi,r14
    0x231bd75: mov    rdx,rax
    0x231bd78: add    rsp,0x8
    0x231bd7c: pop    rbx
    0x231bd7d: pop    r14
    0x231bd7f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231bd60);
}

// XP2 pending 0x231bd90
const char * EmergencyText::GetTypeName() const {
    /* XP2 assembly
    0x231bd90: add    rdi,0x20
    0x231bd94: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231bd90);
}

// XP2 pending 0x272ea40
const char * EmergencyText::GetDescription() const {
    /* XP2 assembly
    0x272ea40: push   rbx
    0x272ea41: mov    rbx,rdi
    0x272ea44: add    rbx,0x28
    0x272ea48: mov    rdi,rbx
    0x272ea4b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272ea50: test   al,al
    0x272ea52: je     272ea65
    0x272ea54: mov    rdi,rbx
    0x272ea57: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272ea5c: mov    rdi,rax
    0x272ea5f: pop    rbx
    0x272ea60: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272ea65: xor    eax,eax
    0x272ea67: pop    rbx
    0x272ea68: ret
    */
    xp2::unimplemented(0x272ea40);
}

// XP2 pending 0x272ea70
const char * EmergencyText::GetDescriptionShorter() const {
    /* XP2 assembly
    0x272ea70: push   rbx
    0x272ea71: mov    rbx,rdi
    0x272ea74: add    rbx,0x38
    0x272ea78: mov    rdi,rbx
    0x272ea7b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272ea80: test   al,al
    0x272ea82: je     272ea95
    0x272ea84: mov    rdi,rbx
    0x272ea87: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272ea8c: mov    rdi,rax
    0x272ea8f: pop    rbx
    0x272ea90: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272ea95: xor    eax,eax
    0x272ea97: pop    rbx
    0x272ea98: ret
    */
    xp2::unimplemented(0x272ea70);
}

// XP2 pending 0x272ebd0
const char * EmergencyText::GetFlavor() const {
    /* XP2 assembly
    0x272ebd0: push   rbx
    0x272ebd1: mov    rbx,rdi
    0x272ebd4: add    rbx,0x78
    0x272ebd8: mov    rdi,rbx
    0x272ebdb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272ebe0: test   al,al
    0x272ebe2: je     272ebf5
    0x272ebe4: mov    rdi,rbx
    0x272ebe7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272ebec: mov    rdi,rax
    0x272ebef: pop    rbx
    0x272ebf0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272ebf5: xor    eax,eax
    0x272ebf7: pop    rbx
    0x272ebf8: ret
    */
    xp2::unimplemented(0x272ebd0);
}

// XP2 pending 0x272ec00
const char * EmergencyText::GetExtraEffects() const {
    /* XP2 assembly
    0x272ec00: push   rbx
    0x272ec01: mov    rbx,rdi
    0x272ec04: add    rbx,0x48
    0x272ec08: mov    rdi,rbx
    0x272ec0b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272ec10: test   al,al
    0x272ec12: je     272ec25
    0x272ec14: mov    rdi,rbx
    0x272ec17: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272ec1c: mov    rdi,rax
    0x272ec1f: pop    rbx
    0x272ec20: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272ec25: xor    eax,eax
    0x272ec27: pop    rbx
    0x272ec28: ret
    */
    xp2::unimplemented(0x272ec00);
}

// XP2 pending 0x272ec30
const char * EmergencyText::GetExtraRewards() const {
    /* XP2 assembly
    0x272ec30: push   rbx
    0x272ec31: mov    rbx,rdi
    0x272ec34: add    rbx,0x68
    0x272ec38: mov    rdi,rbx
    0x272ec3b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272ec40: test   al,al
    0x272ec42: je     272ec55
    0x272ec44: mov    rdi,rbx
    0x272ec47: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272ec4c: mov    rdi,rax
    0x272ec4f: pop    rbx
    0x272ec50: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272ec55: xor    eax,eax
    0x272ec57: pop    rbx
    0x272ec58: ret
    */
    xp2::unimplemented(0x272ec30);
}

} // namespace GameCore::Definition
