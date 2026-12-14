#include "GameCore/Definition/diplomatic_visibility_source.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f3fc0
void DiplomaticVisibilitySource::SetActionDescription(const char * actionDescription) {
    /* XP2 assembly
    0x21f3fc0: add    rdi,0x20
    0x21f3fc4: test   rsi,rsi
    0x21f3fc7: je     21f3fce
    0x21f3fc9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f3fce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f3fc0);
}

// XP2 pending 0x21f3fe0
void DiplomaticVisibilitySource::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f3fe0: add    rdi,0x28
    0x21f3fe4: test   rsi,rsi
    0x21f3fe7: je     21f3fee
    0x21f3fe9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f3fee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f3fe0);
}

// XP2 pending 0x21f4000
void DiplomaticVisibilitySource::SetGossipString(const char * gossipString) {
    /* XP2 assembly
    0x21f4000: add    rdi,0x30
    0x21f4004: test   rsi,rsi
    0x21f4007: je     21f400e
    0x21f4009: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f400e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f4000);
}

// XP2 pending 0x21f4020
void DiplomaticVisibilitySource::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    /* XP2 assembly
    0x21f4020: push   r14
    0x21f4022: push   rbx
    0x21f4023: push   rax
    0x21f4024: mov    rbx,rdi
    0x21f4027: test   rsi,rsi
    0x21f402a: je     21f4056
    0x21f402c: mov    r14,rsp
    0x21f402f: mov    rdi,r14
    0x21f4032: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f4037: add    rbx,0x40
    0x21f403b: mov    rdi,rbx
    0x21f403e: mov    rsi,r14
    0x21f4041: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f4046: mov    rdi,rsp
    0x21f4049: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f404e: add    rsp,0x8
    0x21f4052: pop    rbx
    0x21f4053: pop    r14
    0x21f4055: ret
    0x21f4056: add    rbx,0x40
    0x21f405a: mov    rdi,rbx
    0x21f405d: add    rsp,0x8
    0x21f4061: pop    rbx
    0x21f4062: pop    r14
    0x21f4064: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f4069: mov    rbx,rax
    0x21f406c: mov    rdi,rsp
    0x21f406f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f4074: mov    rdi,rbx
    0x21f4077: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f4020);
}

// XP2 pending 0x21f4080
void DiplomaticVisibilitySource::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x21f4080: push   r14
    0x21f4082: push   rbx
    0x21f4083: push   rax
    0x21f4084: mov    rbx,rdi
    0x21f4087: test   rsi,rsi
    0x21f408a: je     21f40b6
    0x21f408c: mov    r14,rsp
    0x21f408f: mov    rdi,r14
    0x21f4092: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f4097: add    rbx,0x50
    0x21f409b: mov    rdi,rbx
    0x21f409e: mov    rsi,r14
    0x21f40a1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f40a6: mov    rdi,rsp
    0x21f40a9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f40ae: add    rsp,0x8
    0x21f40b2: pop    rbx
    0x21f40b3: pop    r14
    0x21f40b5: ret
    0x21f40b6: add    rbx,0x50
    0x21f40ba: mov    rdi,rbx
    0x21f40bd: add    rsp,0x8
    0x21f40c1: pop    rbx
    0x21f40c2: pop    r14
    0x21f40c4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f40c9: mov    rbx,rax
    0x21f40cc: mov    rdi,rsp
    0x21f40cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f40d4: mov    rdi,rbx
    0x21f40d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f4080);
}

// XP2 pending 0x21f40e0
void DiplomaticVisibilitySource::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21f40e0: push   r14
    0x21f40e2: push   rbx
    0x21f40e3: push   rax
    0x21f40e4: mov    rbx,rdi
    0x21f40e7: test   rsi,rsi
    0x21f40ea: je     21f4116
    0x21f40ec: mov    r14,rsp
    0x21f40ef: mov    rdi,r14
    0x21f40f2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f40f7: add    rbx,0x60
    0x21f40fb: mov    rdi,rbx
    0x21f40fe: mov    rsi,r14
    0x21f4101: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f4106: mov    rdi,rsp
    0x21f4109: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f410e: add    rsp,0x8
    0x21f4112: pop    rbx
    0x21f4113: pop    r14
    0x21f4115: ret
    0x21f4116: add    rbx,0x60
    0x21f411a: mov    rdi,rbx
    0x21f411d: add    rsp,0x8
    0x21f4121: pop    rbx
    0x21f4122: pop    r14
    0x21f4124: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f4129: mov    rbx,rax
    0x21f412c: mov    rdi,rsp
    0x21f412f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f4134: mov    rdi,rbx
    0x21f4137: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f40e0);
}

// XP2 pending 0x21f4140
void DiplomaticVisibilitySource::SetVisibilitySourceType(const char * visibilitySourceType) {
    /* XP2 assembly
    0x21f4140: push   r14
    0x21f4142: push   rbx
    0x21f4143: push   rax
    0x21f4144: mov    rbx,rsi
    0x21f4147: mov    r14,rdi
    0x21f414a: lea    rdi,[r14+0x38]
    0x21f414e: test   rbx,rbx
    0x21f4151: je     21f4165
    0x21f4153: mov    rsi,rbx
    0x21f4156: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f415b: mov    rdi,rbx
    0x21f415e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f4163: jmp    21f416c
    0x21f4165: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f416a: xor    eax,eax
    0x21f416c: mov    DWORD PTR [r14+0x18],eax
    0x21f4170: add    rsp,0x8
    0x21f4174: pop    rbx
    0x21f4175: pop    r14
    0x21f4177: ret
    */
    ::xp2::unimplemented(0x21f4140);
}

// XP2 pending 0x222db90
void DiplomaticVisibilitySource::Construct() {
    /* XP2 assembly
    0x222db90: push   rbp
    0x222db91: push   r15
    0x222db93: push   r14
    0x222db95: push   r13
    0x222db97: push   r12
    0x222db99: push   rbx
    0x222db9a: sub    rsp,0x18
    0x222db9e: mov    rbx,rdi
    0x222dba1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222dba6: mov    rax,QWORD PTR [rip+0x18f30f3]        # 3b20ca0 <vtable for GameCore::Definition::DiplomaticVisibilitySource+0xfc538>
    0x222dbad: add    rax,0x10
    0x222dbb1: mov    QWORD PTR [rbx],rax
    0x222dbb4: lea    r14,[rbx+0x20]
    0x222dbb8: mov    rdi,r14
    0x222dbbb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222dbc0: lea    rbp,[rbx+0x28]
    0x222dbc4: mov    rdi,rbp
    0x222dbc7: mov    QWORD PTR [rsp+0x10],r14
    0x222dbcc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222dbd1: lea    r12,[rbx+0x30]
    0x222dbd5: mov    rdi,r12
    0x222dbd8: mov    QWORD PTR [rsp+0x8],rbp
    0x222dbdd: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222dbe2: lea    r15,[rbx+0x38]
    0x222dbe6: mov    rdi,r15
    0x222dbe9: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222dbee: lea    r13,[rbx+0x40]
    0x222dbf2: mov    rdi,r13
    0x222dbf5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222dbfa: lea    r14,[rbx+0x50]
    0x222dbfe: mov    rdi,r14
    0x222dc01: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222dc06: lea    rdi,[rbx+0x60]
    0x222dc0a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222dc0f: add    rsp,0x18
    0x222dc13: pop    rbx
    0x222dc14: pop    r12
    0x222dc16: pop    r13
    0x222dc18: pop    r14
    0x222dc1a: pop    r15
    0x222dc1c: pop    rbp
    0x222dc1d: ret
    0x222dc1e: mov    rbp,rax
    0x222dc21: mov    rdi,r14
    0x222dc24: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222dc29: jmp    222dc2e
    0x222dc2b: mov    rbp,rax
    0x222dc2e: mov    rdi,r13
    0x222dc31: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222dc36: jmp    222dc3b
    0x222dc38: mov    rbp,rax
    0x222dc3b: mov    rdi,r15
    0x222dc3e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222dc43: jmp    222dc48
    0x222dc45: mov    rbp,rax
    0x222dc48: mov    rdi,r12
    0x222dc4b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222dc50: jmp    222dc55
    0x222dc52: mov    rbp,rax
    0x222dc55: mov    rdi,QWORD PTR [rsp+0x8]
    0x222dc5a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222dc5f: mov    rdi,QWORD PTR [rsp+0x10]
    0x222dc64: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222dc69: mov    rdi,rbx
    0x222dc6c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222dc71: mov    rdi,rbp
    0x222dc74: call   1f76d40 <_Unwind_Resume@plt>
    0x222dc79: mov    rbp,rax
    0x222dc7c: jmp    222dc5f
    0x222dc7e: mov    rbp,rax
    0x222dc81: jmp    222dc69
    */
    ::xp2::unimplemented(0x222db90);
}

// XP2 pending 0x222dc90
void DiplomaticVisibilitySource::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222dc90: mov    DWORD PTR [rdi+0x10],esi
    0x222dc93: ret
    */
    ::xp2::unimplemented(0x222dc90);
}

// XP2 pending 0x222dca0
void DiplomaticVisibilitySource::SetIsAlly(bool ally) {
    /* XP2 assembly
    0x222dca0: mov    al,BYTE PTR [rdi+0x70]
    0x222dca3: and    al,0xfe
    0x222dca5: or     al,sil
    0x222dca8: mov    BYTE PTR [rdi+0x70],al
    0x222dcab: ret
    */
    ::xp2::unimplemented(0x222dca0);
}

// XP2 pending 0x222dcb0
void DiplomaticVisibilitySource::SetIsDelegate(bool delegate) {
    /* XP2 assembly
    0x222dcb0: mov    al,BYTE PTR [rdi+0x70]
    0x222dcb3: add    sil,sil
    0x222dcb6: and    al,0xfd
    0x222dcb8: or     al,sil
    0x222dcbb: mov    BYTE PTR [rdi+0x70],al
    0x222dcbe: ret
    */
    ::xp2::unimplemented(0x222dcb0);
}

// XP2 pending 0x222dcc0
void DiplomaticVisibilitySource::SetIsFromCitizen(bool fromCitizen) {
    /* XP2 assembly
    0x222dcc0: mov    al,BYTE PTR [rdi+0x70]
    0x222dcc3: shl    sil,0x2
    0x222dcc7: and    al,0xfb
    0x222dcc9: or     al,sil
    0x222dccc: mov    BYTE PTR [rdi+0x70],al
    0x222dccf: ret
    */
    ::xp2::unimplemented(0x222dcc0);
}

// XP2 pending 0x222dcd0
void DiplomaticVisibilitySource::SetLevelRequired(int32_t levelRequired) {
    /* XP2 assembly
    0x222dcd0: mov    DWORD PTR [rdi+0x1c],esi
    0x222dcd3: ret
    */
    ::xp2::unimplemented(0x222dcd0);
}

// XP2 pending 0x222dce0
void DiplomaticVisibilitySource::SetIsSpy(bool spy) {
    /* XP2 assembly
    0x222dce0: mov    al,BYTE PTR [rdi+0x70]
    0x222dce3: shl    sil,0x3
    0x222dce7: and    al,0xf7
    0x222dce9: or     al,sil
    0x222dcec: mov    BYTE PTR [rdi+0x70],al
    0x222dcef: ret
    */
    ::xp2::unimplemented(0x222dce0);
}

// XP2 pending 0x222dcf0
void DiplomaticVisibilitySource::SetIsTrader(bool trader) {
    /* XP2 assembly
    0x222dcf0: mov    al,BYTE PTR [rdi+0x70]
    0x222dcf3: shl    sil,0x4
    0x222dcf7: and    al,0xef
    0x222dcf9: or     al,sil
    0x222dcfc: mov    BYTE PTR [rdi+0x70],al
    0x222dcff: ret
    */
    ::xp2::unimplemented(0x222dcf0);
}

// XP2 pending 0x227aae0
// XP2 pending 0x227ab40
void DiplomaticVisibilitySource::Destruct() {
    /* XP2 assembly
    0x227aae0: push   rbx
    0x227aae1: mov    rbx,rdi
    0x227aae4: mov    rax,QWORD PTR [rip+0x18a61b5]        # 3b20ca0 <vtable for GameCore::Definition::DiplomaticVisibilitySource+0xfc538>
    0x227aaeb: add    rax,0x10
    0x227aaef: mov    QWORD PTR [rbx],rax
    0x227aaf2: lea    rdi,[rbx+0x60]
    0x227aaf6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227aafb: lea    rdi,[rbx+0x50]
    0x227aaff: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ab04: lea    rdi,[rbx+0x40]
    0x227ab08: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ab0d: lea    rdi,[rbx+0x38]
    0x227ab11: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ab16: lea    rdi,[rbx+0x30]
    0x227ab1a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ab1f: lea    rdi,[rbx+0x28]
    0x227ab23: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ab28: lea    rdi,[rbx+0x20]
    0x227ab2c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ab31: mov    rdi,rbx
    0x227ab34: pop    rbx
    0x227ab35: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ab40: push   rbx
    0x227ab41: mov    rbx,rdi
    0x227ab44: call   1e2e640 <GameCore::Definition::DiplomaticVisibilitySource::~DiplomaticVisibilitySource()@plt>
    0x227ab49: mov    rdi,rbx
    0x227ab4c: pop    rbx
    0x227ab4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227aae0);
}

// XP2 pending 0x228cc70
int32_t DiplomaticVisibilitySource::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228cc70: mov    eax,DWORD PTR [rdi+0x10]
    0x228cc73: ret
    */
    ::xp2::unimplemented(0x228cc70);
}

// XP2 pending 0x228ccf0
void DiplomaticVisibilitySource::SetGreatPersonIndividualReference(const GameCore::Definition::GreatPersonIndividual * greatPersonIndividualReference) {
    /* XP2 assembly
    0x228ccf0: mov    QWORD PTR [rdi+0x78],rsi
    0x228ccf4: ret
    */
    ::xp2::unimplemented(0x228ccf0);
}

// XP2 pending 0x228cd20
void DiplomaticVisibilitySource::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x228cd20: mov    QWORD PTR [rdi+0x80],rsi
    0x228cd27: ret
    */
    ::xp2::unimplemented(0x228cd20);
}

// XP2 pending 0x228cd50
void DiplomaticVisibilitySource::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x228cd50: mov    QWORD PTR [rdi+0x88],rsi
    0x228cd57: ret
    */
    ::xp2::unimplemented(0x228cd50);
}

// XP2 pending 0x22c1310
void DiplomaticVisibilitySource::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c1310: mov    DWORD PTR [rdi+0x14],esi
    0x22c1313: ret
    */
    ::xp2::unimplemented(0x22c1310);
}

// XP2 pending 0x231b970
void DiplomaticVisibilitySource::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b970: push   r14
    0x231b972: push   rbx
    0x231b973: push   rax
    0x231b974: mov    r14,rsi
    0x231b977: mov    rbx,rdi
    0x231b97a: call   1f9fa40 <GameCore::Definition::DiplomaticVisibilitySource::GetTypeName() const@plt>
    0x231b97f: mov    rdi,rbx
    0x231b982: mov    rsi,r14
    0x231b985: mov    rdx,rax
    0x231b988: add    rsp,0x8
    0x231b98c: pop    rbx
    0x231b98d: pop    r14
    0x231b98f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b970);
}

// XP2 pending 0x29b36c0
const char * DiplomaticVisibilitySource::GetGossipString() const {
    /* XP2 assembly
    0x29b36c0: add    rdi,0x30
    0x29b36c4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x29b36c0);
}

// XP2 pending 0x29b36d0
bool DiplomaticVisibilitySource::IsFromCitizen() const {
    /* XP2 assembly
    0x29b36d0: mov    al,BYTE PTR [rdi+0x70]
    0x29b36d3: and    al,0x4
    0x29b36d5: shr    al,0x2
    0x29b36d8: ret
    */
    ::xp2::unimplemented(0x29b36d0);
}

} // namespace GameCore::Definition
