#include "xp2/GameCore/Definition/ProposalType.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2207660
void ProposalType::SetDescription(const char * description) {
    /* XP2 assembly
    0x2207660: add    rdi,0x28
    0x2207664: test   rsi,rsi
    0x2207667: je     220766e
    0x2207669: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220766e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2207660);
}

// XP2 pending 0x2207680
void ProposalType::SetName(const char * name) {
    /* XP2 assembly
    0x2207680: add    rdi,0x30
    0x2207684: test   rsi,rsi
    0x2207687: je     220768e
    0x2207689: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220768e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2207680);
}

// XP2 pending 0x22076a0
void ProposalType::SetProposalType(const char * proposalType) {
    /* XP2 assembly
    0x22076a0: push   r15
    0x22076a2: push   r14
    0x22076a4: push   rbx
    0x22076a5: sub    rsp,0x10
    0x22076a9: mov    rbx,rsi
    0x22076ac: mov    r14,rdi
    0x22076af: test   rbx,rbx
    0x22076b2: je     22076e4
    0x22076b4: lea    r15,[rsp+0x8]
    0x22076b9: mov    rdi,r15
    0x22076bc: mov    rsi,rbx
    0x22076bf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22076c4: lea    rdi,[r14+0x38]
    0x22076c8: mov    rsi,r15
    0x22076cb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22076d0: lea    rdi,[rsp+0x8]
    0x22076d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22076da: mov    rdi,rbx
    0x22076dd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22076e2: jmp    22076ef
    0x22076e4: lea    rdi,[r14+0x38]
    0x22076e8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22076ed: xor    eax,eax
    0x22076ef: mov    DWORD PTR [r14+0x18],eax
    0x22076f3: add    rsp,0x10
    0x22076f7: pop    rbx
    0x22076f8: pop    r14
    0x22076fa: pop    r15
    0x22076fc: ret
    0x22076fd: mov    rbx,rax
    0x2207700: lea    rdi,[rsp+0x8]
    0x2207705: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220770a: mov    rdi,rbx
    0x220770d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22076a0);
}

// XP2 pending 0x22440e0
ProposalType::ProposalType() {
    /* XP2 assembly
    0x22440e0: push   r15
    0x22440e2: push   r14
    0x22440e4: push   r12
    0x22440e6: push   rbx
    0x22440e7: push   rax
    0x22440e8: mov    rbx,rdi
    0x22440eb: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22440f0: mov    rax,QWORD PTR [rip+0x18d0889]        # 3b14980 <vtable for GameCore::Definition::ProposalType+0xedf18>
    0x22440f7: add    rax,0x10
    0x22440fb: mov    QWORD PTR [rbx],rax
    0x22440fe: lea    rdi,[rbx+0x20]
    0x2244102: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2244107: lea    r14,[rbx+0x28]
    0x224410b: mov    rdi,r14
    0x224410e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244113: lea    r12,[rbx+0x30]
    0x2244117: mov    rdi,r12
    0x224411a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224411f: lea    rdi,[rbx+0x38]
    0x2244123: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2244128: add    rsp,0x8
    0x224412c: pop    rbx
    0x224412d: pop    r12
    0x224412f: pop    r14
    0x2244131: pop    r15
    0x2244133: ret
    0x2244134: mov    r15,rax
    0x2244137: mov    rdi,r12
    0x224413a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224413f: jmp    2244144
    0x2244141: mov    r15,rax
    0x2244144: mov    rdi,r14
    0x2244147: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224414c: jmp    2244151
    0x224414e: mov    r15,rax
    0x2244151: mov    rdi,rbx
    0x2244154: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2244159: mov    rdi,r15
    0x224415c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22440e0);
}

// XP2 pending 0x2244170
void ProposalType::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2244170: mov    DWORD PTR [rdi+0x10],esi
    0x2244173: ret
    */
    xp2::unimplemented(0x2244170);
}

// XP2 pending 0x2244180
void ProposalType::SetIsBigVersion(bool bigVersion) {
    /* XP2 assembly
    0x2244180: mov    al,BYTE PTR [rdi+0x48]
    0x2244183: and    al,0xfe
    0x2244185: or     al,sil
    0x2244188: mov    BYTE PTR [rdi+0x48],al
    0x224418b: ret
    */
    xp2::unimplemented(0x2244180);
}

// XP2 pending 0x2244190
void ProposalType::SetIcon(const xp2::Type<"GameCore::Optional<int>"> & icon) {
    /* XP2 assembly
    0x2244190: add    rdi,0x20
    0x2244194: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x2244190);
}

// XP2 pending 0x22441a0
void ProposalType::SetSort(int32_t sort) {
    /* XP2 assembly
    0x22441a0: mov    DWORD PTR [rdi+0x1c],esi
    0x22441a3: ret
    */
    xp2::unimplemented(0x22441a0);
}

// XP2 pending 0x227efa0
// XP2 pending 0x227efe0
ProposalType::~ProposalType() {
    /* XP2 assembly
    0x227efa0: push   rbx
    0x227efa1: mov    rbx,rdi
    0x227efa4: mov    rax,QWORD PTR [rip+0x18959d5]        # 3b14980 <vtable for GameCore::Definition::ProposalType+0xedf18>
    0x227efab: add    rax,0x10
    0x227efaf: mov    QWORD PTR [rbx],rax
    0x227efb2: lea    rdi,[rbx+0x38]
    0x227efb6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227efbb: lea    rdi,[rbx+0x30]
    0x227efbf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227efc4: lea    rdi,[rbx+0x28]
    0x227efc8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227efcd: mov    rdi,rbx
    0x227efd0: pop    rbx
    0x227efd1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227efe0: push   rbx
    0x227efe1: mov    rbx,rdi
    0x227efe4: call   1e84250 <GameCore::Definition::ProposalType::~ProposalType()@plt>
    0x227efe9: mov    rdi,rbx
    0x227efec: pop    rbx
    0x227efed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227efa0);
}

// XP2 pending 0x22f4900
void ProposalType::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f4900: mov    DWORD PTR [rdi+0x14],esi
    0x22f4903: ret
    */
    xp2::unimplemented(0x22f4900);
}

// XP2 pending 0x22f4e30
uint32_t ProposalType::GetTypeHash() const {
    /* XP2 assembly
    0x22f4e30: mov    eax,DWORD PTR [rdi+0x18]
    0x22f4e33: ret
    */
    xp2::unimplemented(0x22f4e30);
}

// XP2 pending 0x231d760
void ProposalType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d760: push   r14
    0x231d762: push   rbx
    0x231d763: push   rax
    0x231d764: mov    r14,rsi
    0x231d767: mov    rbx,rdi
    0x231d76a: call   1e36710 <GameCore::Definition::ProposalType::GetTypeName() const@plt>
    0x231d76f: mov    rdi,rbx
    0x231d772: mov    rsi,r14
    0x231d775: mov    rdx,rax
    0x231d778: add    rsp,0x8
    0x231d77c: pop    rbx
    0x231d77d: pop    r14
    0x231d77f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231d760);
}

// XP2 pending 0x231d790
const char * ProposalType::GetTypeName() const {
    /* XP2 assembly
    0x231d790: push   rbx
    0x231d791: mov    rbx,rdi
    0x231d794: add    rbx,0x38
    0x231d798: mov    rdi,rbx
    0x231d79b: call   1f17730 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator bool() const@plt>
    0x231d7a0: test   al,al
    0x231d7a2: je     231d7b5
    0x231d7a4: mov    rdi,rbx
    0x231d7a7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x231d7ac: mov    rdi,rax
    0x231d7af: pop    rbx
    0x231d7b0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x231d7b5: xor    eax,eax
    0x231d7b7: pop    rbx
    0x231d7b8: ret
    */
    xp2::unimplemented(0x231d790);
}

// XP2 pending 0x27ba8a0
uint32_t ProposalType::GetProposalTypeHash() const {
    /* XP2 assembly
    0x27ba8a0: mov    eax,DWORD PTR [rdi+0x18]
    0x27ba8a3: ret
    */
    xp2::unimplemented(0x27ba8a0);
}

} // namespace xp2::GameCore::Definition
