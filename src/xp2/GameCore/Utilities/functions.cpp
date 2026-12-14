#include "xp2/GameCore/Utilities/functions.hpp"

namespace xp2::GameCore::Utilities {

// XP2 pending 0x2165f30
int LoadSortedList(xp2::Type<"xp2::Types::Vector<GameCore::AI::Operation::OperationDef, xp2::Types::LinearAlloc::Default<1, 0> >"> & list, const char * listName, xp2::Specialization<"xp2::Types::Vector<GameCore::AI::Operation::OperationDef, xp2::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Operation::OperationsListReader">) {
    /* XP2 assembly
    0x2165f30: push   rbp
    0x2165f31: push   r15
    0x2165f33: push   r14
    0x2165f35: push   r13
    0x2165f37: push   r12
    0x2165f39: push   rbx
    0x2165f3a: push   rax
    0x2165f3b: mov    r12,rsi
    0x2165f3e: mov    rbp,rdi
    0x2165f41: call   1f17480 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::capacity() const@plt>
    0x2165f46: mov    ebx,eax
    0x2165f48: call   1e273b0 <GameCore::Context::Globals::GetGameplayDatabase()@plt>
    0x2165f4d: mov    r13,rax
    0x2165f50: call   1e76710 <GameCore::AI::Operation::OperationsListReader::GetListSizeQuery()@plt>
    0x2165f55: mov    rcx,QWORD PTR [r13+0x0]
    0x2165f59: mov    edx,0xffffffff
    0x2165f5e: mov    rdi,r13
    0x2165f61: mov    rsi,rax
    0x2165f64: call   QWORD PTR [rcx+0x18]
    0x2165f67: mov    r14,rax
    0x2165f6a: test   r14,r14
    0x2165f6d: je     2165fac
    0x2165f6f: mov    rax,QWORD PTR [r14]
    0x2165f72: mov    esi,0x1
    0x2165f77: mov    ecx,0xffffffff
    0x2165f7c: mov    rdi,r14
    0x2165f7f: mov    rdx,r12
    0x2165f82: call   QWORD PTR [rax+0x90]
    0x2165f88: mov    rax,QWORD PTR [r14]
    0x2165f8b: mov    rdi,r14
    0x2165f8e: call   QWORD PTR [rax+0x20]
    0x2165f91: mov    rax,QWORD PTR [r14]
    0x2165f94: xor    esi,esi
    0x2165f96: mov    rdi,r14
    0x2165f99: call   QWORD PTR [rax+0xf8]
    0x2165f9f: add    eax,ebx
    0x2165fa1: movsxd rsi,eax
    0x2165fa4: mov    rdi,rbp
    0x2165fa7: call   1fb3c40 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2165fac: call   1e7e7a0 <GameCore::AI::Operation::OperationsListReader::GetBaseListQuery()@plt>
    0x2165fb1: mov    rcx,QWORD PTR [r13+0x0]
    0x2165fb5: mov    edx,0xffffffff
    0x2165fba: mov    rdi,r13
    0x2165fbd: mov    rsi,rax
    0x2165fc0: call   QWORD PTR [rcx+0x18]
    0x2165fc3: mov    r15,rax
    0x2165fc6: test   r15,r15
    0x2165fc9: je     216600b
    0x2165fcb: mov    rax,QWORD PTR [r15]
    0x2165fce: mov    esi,0x1
    0x2165fd3: mov    ecx,0xffffffff
    0x2165fd8: mov    rdi,r15
    0x2165fdb: mov    rdx,r12
    0x2165fde: call   QWORD PTR [rax+0x90]
    0x2165fe4: mov    rax,QWORD PTR [r15]
    0x2165fe7: mov    rdi,r15
    0x2165fea: call   QWORD PTR [rax+0x20]
    0x2165fed: mov    rax,QWORD PTR [r15]
    0x2165ff0: xor    esi,esi
    0x2165ff2: mov    rdi,r15
    0x2165ff5: call   QWORD PTR [rax+0xe8]
    0x2165ffb: test   rax,rax
    0x2165ffe: je     216600b
    0x2166000: mov    rdi,rbp
    0x2166003: mov    rsi,rax
    0x2166006: call   1e06ee0 <int GameCore::Utilities::LoadSortedList<Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::OperationsListReader>(Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&, char const*)@plt>
    0x216600b: mov    rdi,rbp
    0x216600e: call   1f17480 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::capacity() const@plt>
    0x2166013: test   eax,eax
    0x2166015: je     216606a
    0x2166017: call   1e9c9c0 <GameCore::AI::Operation::OperationsListReader::GetValueQuery()@plt>
    0x216601c: mov    rcx,QWORD PTR [r13+0x0]
    0x2166020: mov    edx,0xffffffff
    0x2166025: mov    rdi,r13
    0x2166028: mov    rsi,rax
    0x216602b: call   QWORD PTR [rcx+0x18]
    0x216602e: mov    rbx,rax
    0x2166031: test   rbx,rbx
    0x2166034: je     2166097
    0x2166036: mov    rax,QWORD PTR [rbx]
    0x2166039: mov    esi,0x1
    0x216603e: mov    ecx,0xffffffff
    0x2166043: mov    rdi,rbx
    0x2166046: mov    rdx,r12
    0x2166049: call   QWORD PTR [rax+0x90]
    0x216604f: nop
    0x2166050: mov    rax,QWORD PTR [rbx]
    0x2166053: mov    rdi,rbx
    0x2166056: call   QWORD PTR [rax+0x20]
    0x2166059: test   al,al
    0x216605b: je     21660a8
    0x216605d: mov    rdi,rbx
    0x2166060: mov    rsi,rbp
    0x2166063: call   1e356b0 <GameCore::AI::Operation::OperationsListReader::Apply(Database::IDatabaseQuery1*, Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2166068: jmp    2166050
    0x216606a: xor    ebp,ebp
    0x216606c: test   r15,r15
    0x216606f: je     2166079
    0x2166071: mov    rdi,r15
    0x2166074: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2166079: test   r14,r14
    0x216607c: je     2166086
    0x216607e: mov    rdi,r14
    0x2166081: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2166086: mov    eax,ebp
    0x2166088: add    rsp,0x8
    0x216608c: pop    rbx
    0x216608d: pop    r12
    0x216608f: pop    r13
    0x2166091: pop    r14
    0x2166093: pop    r15
    0x2166095: pop    rbp
    0x2166096: ret
    0x2166097: mov    rdi,rbp
    0x216609a: call   1f8ead0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x216609f: mov    ebp,eax
    0x21660a1: test   r15,r15
    0x21660a4: jne    2166071
    0x21660a6: jmp    2166079
    0x21660a8: mov    rdi,rbp
    0x21660ab: call   1f8ead0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21660b0: mov    ebp,eax
    0x21660b2: mov    rdi,rbx
    0x21660b5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21660ba: test   r15,r15
    0x21660bd: jne    2166071
    0x21660bf: jmp    2166079
    0x21660c1: jmp    21660eb
    0x21660c3: mov    rbp,rax
    0x21660c6: test   r15,r15
    0x21660c9: jne    21660fb
    0x21660cb: jmp    2166103
    0x21660cd: mov    rbp,rax
    0x21660d0: jmp    21660fb
    0x21660d2: mov    rbp,rax
    0x21660d5: test   r14,r14
    0x21660d8: je     2166108
    0x21660da: jmp    2166110
    0x21660dc: mov    rbp,rax
    0x21660df: jmp    21660fb
    0x21660e1: mov    rbp,rax
    0x21660e4: jmp    2166110
    0x21660e6: mov    rbp,rax
    0x21660e9: jmp    2166110
    0x21660eb: mov    rbp,rax
    0x21660ee: mov    rdi,rbx
    0x21660f1: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21660f6: test   r15,r15
    0x21660f9: je     2166103
    0x21660fb: mov    rdi,r15
    0x21660fe: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2166103: test   r14,r14
    0x2166106: jne    2166110
    0x2166108: mov    rdi,rbp
    0x216610b: call   1f76d40 <_Unwind_Resume@plt>
    0x2166110: mov    rdi,r14
    0x2166113: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2166118: mov    rdi,rbp
    0x216611b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2165f30);
}

// XP2 pending 0x2166120
int ModifySortedList(xp2::Type<"xp2::Types::Vector<GameCore::AI::Operation::OperationDef, xp2::Types::LinearAlloc::Default<1, 0> >"> & list, const char * listName, xp2::Specialization<"xp2::Types::Vector<GameCore::AI::Operation::OperationDef, xp2::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Operation::OperationsListReader">) {
    /* XP2 assembly
    0x2166120: push   rbp
    0x2166121: push   r15
    0x2166123: push   r14
    0x2166125: push   r13
    0x2166127: push   r12
    0x2166129: push   rbx
    0x216612a: push   rax
    0x216612b: mov    r12,rsi
    0x216612e: mov    rbp,rdi
    0x2166131: call   1f17480 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::capacity() const@plt>
    0x2166136: mov    ebx,eax
    0x2166138: call   1e273b0 <GameCore::Context::Globals::GetGameplayDatabase()@plt>
    0x216613d: mov    r13,rax
    0x2166140: call   1e76710 <GameCore::AI::Operation::OperationsListReader::GetListSizeQuery()@plt>
    0x2166145: mov    rcx,QWORD PTR [r13+0x0]
    0x2166149: mov    edx,0xffffffff
    0x216614e: mov    rdi,r13
    0x2166151: mov    rsi,rax
    0x2166154: call   QWORD PTR [rcx+0x18]
    0x2166157: mov    r14,rax
    0x216615a: test   r14,r14
    0x216615d: je     216619c
    0x216615f: mov    rax,QWORD PTR [r14]
    0x2166162: mov    esi,0x1
    0x2166167: mov    ecx,0xffffffff
    0x216616c: mov    rdi,r14
    0x216616f: mov    rdx,r12
    0x2166172: call   QWORD PTR [rax+0x90]
    0x2166178: mov    rax,QWORD PTR [r14]
    0x216617b: mov    rdi,r14
    0x216617e: call   QWORD PTR [rax+0x20]
    0x2166181: mov    rax,QWORD PTR [r14]
    0x2166184: xor    esi,esi
    0x2166186: mov    rdi,r14
    0x2166189: call   QWORD PTR [rax+0xf8]
    0x216618f: add    eax,ebx
    0x2166191: movsxd rsi,eax
    0x2166194: mov    rdi,rbp
    0x2166197: call   1fb3c40 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x216619c: call   1e7e7a0 <GameCore::AI::Operation::OperationsListReader::GetBaseListQuery()@plt>
    0x21661a1: mov    rcx,QWORD PTR [r13+0x0]
    0x21661a5: mov    edx,0xffffffff
    0x21661aa: mov    rdi,r13
    0x21661ad: mov    rsi,rax
    0x21661b0: call   QWORD PTR [rcx+0x18]
    0x21661b3: mov    r15,rax
    0x21661b6: test   r15,r15
    0x21661b9: je     21661fb
    0x21661bb: mov    rax,QWORD PTR [r15]
    0x21661be: mov    esi,0x1
    0x21661c3: mov    ecx,0xffffffff
    0x21661c8: mov    rdi,r15
    0x21661cb: mov    rdx,r12
    0x21661ce: call   QWORD PTR [rax+0x90]
    0x21661d4: mov    rax,QWORD PTR [r15]
    0x21661d7: mov    rdi,r15
    0x21661da: call   QWORD PTR [rax+0x20]
    0x21661dd: mov    rax,QWORD PTR [r15]
    0x21661e0: xor    esi,esi
    0x21661e2: mov    rdi,r15
    0x21661e5: call   QWORD PTR [rax+0xe8]
    0x21661eb: test   rax,rax
    0x21661ee: je     21661fb
    0x21661f0: mov    rdi,rbp
    0x21661f3: mov    rsi,rax
    0x21661f6: call   1f7c210 <int GameCore::Utilities::ModifySortedList<Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::OperationsListReader>(Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&, char const*)@plt>
    0x21661fb: mov    rdi,rbp
    0x21661fe: call   1f17480 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::capacity() const@plt>
    0x2166203: test   eax,eax
    0x2166205: je     216625a
    0x2166207: call   1e9c9c0 <GameCore::AI::Operation::OperationsListReader::GetValueQuery()@plt>
    0x216620c: mov    rcx,QWORD PTR [r13+0x0]
    0x2166210: mov    edx,0xffffffff
    0x2166215: mov    rdi,r13
    0x2166218: mov    rsi,rax
    0x216621b: call   QWORD PTR [rcx+0x18]
    0x216621e: mov    rbx,rax
    0x2166221: test   rbx,rbx
    0x2166224: je     2166287
    0x2166226: mov    rax,QWORD PTR [rbx]
    0x2166229: mov    esi,0x1
    0x216622e: mov    ecx,0xffffffff
    0x2166233: mov    rdi,rbx
    0x2166236: mov    rdx,r12
    0x2166239: call   QWORD PTR [rax+0x90]
    0x216623f: nop
    0x2166240: mov    rax,QWORD PTR [rbx]
    0x2166243: mov    rdi,rbx
    0x2166246: call   QWORD PTR [rax+0x20]
    0x2166249: test   al,al
    0x216624b: je     2166298
    0x216624d: mov    rdi,rbx
    0x2166250: mov    rsi,rbp
    0x2166253: call   1e356b0 <GameCore::AI::Operation::OperationsListReader::Apply(Database::IDatabaseQuery1*, Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2166258: jmp    2166240
    0x216625a: xor    ebp,ebp
    0x216625c: test   r15,r15
    0x216625f: je     2166269
    0x2166261: mov    rdi,r15
    0x2166264: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2166269: test   r14,r14
    0x216626c: je     2166276
    0x216626e: mov    rdi,r14
    0x2166271: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2166276: mov    eax,ebp
    0x2166278: add    rsp,0x8
    0x216627c: pop    rbx
    0x216627d: pop    r12
    0x216627f: pop    r13
    0x2166281: pop    r14
    0x2166283: pop    r15
    0x2166285: pop    rbp
    0x2166286: ret
    0x2166287: mov    rdi,rbp
    0x216628a: call   1f8ead0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x216628f: mov    ebp,eax
    0x2166291: test   r15,r15
    0x2166294: jne    2166261
    0x2166296: jmp    2166269
    0x2166298: mov    rdi,rbp
    0x216629b: call   1f8ead0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21662a0: mov    ebp,eax
    0x21662a2: mov    rdi,rbx
    0x21662a5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21662aa: test   r15,r15
    0x21662ad: jne    2166261
    0x21662af: jmp    2166269
    0x21662b1: jmp    21662db
    0x21662b3: mov    rbp,rax
    0x21662b6: test   r15,r15
    0x21662b9: jne    21662eb
    0x21662bb: jmp    21662f3
    0x21662bd: mov    rbp,rax
    0x21662c0: jmp    21662eb
    0x21662c2: mov    rbp,rax
    0x21662c5: test   r14,r14
    0x21662c8: je     21662f8
    0x21662ca: jmp    2166300
    0x21662cc: mov    rbp,rax
    0x21662cf: jmp    21662eb
    0x21662d1: mov    rbp,rax
    0x21662d4: jmp    2166300
    0x21662d6: mov    rbp,rax
    0x21662d9: jmp    2166300
    0x21662db: mov    rbp,rax
    0x21662de: mov    rdi,rbx
    0x21662e1: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21662e6: test   r15,r15
    0x21662e9: je     21662f3
    0x21662eb: mov    rdi,r15
    0x21662ee: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21662f3: test   r14,r14
    0x21662f6: jne    2166300
    0x21662f8: mov    rdi,rbp
    0x21662fb: call   1f76d40 <_Unwind_Resume@plt>
    0x2166300: mov    rdi,r14
    0x2166303: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2166308: mov    rdi,rbp
    0x216630b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2166120);
}

// XP2 pending 0x2d577e0
unsigned int MakeHash(const xp2::Type<"char16"> * pszString) {
    /* XP2 assembly
    0x2d577e0: push   rbx
    0x2d577e1: mov    rbx,rdi
    0x2d577e4: call   1ee7dc0 <GameCore::Utilities::GetLazyHasher()@plt>
    0x2d577e9: mov    edx,0xffffffff
    0x2d577ee: mov    rdi,rax
    0x2d577f1: mov    rsi,rbx
    0x2d577f4: pop    rbx
    0x2d577f5: jmp    1e10960 <Crypto::CRC::CalcString(unsigned short const*, unsigned int) const@plt>
    */
    xp2::unimplemented(0x2d577e0);
}

// XP2 pending 0x2d57800
unsigned int MakeHash(const xp2::Type<"wchar_t"> * pszString) {
    /* XP2 assembly
    0x2d57800: push   rbx
    0x2d57801: mov    rbx,rdi
    0x2d57804: call   1ee7dc0 <GameCore::Utilities::GetLazyHasher()@plt>
    0x2d57809: mov    edx,0xffffffff
    0x2d5780e: mov    rdi,rax
    0x2d57811: mov    rsi,rbx
    0x2d57814: pop    rbx
    0x2d57815: jmp    1ebcc70 <Crypto::CRC::CalcString(unsigned int const*, unsigned int) const@plt>
    */
    xp2::unimplemented(0x2d57800);
}

// XP2 pending 0x2d57860
unsigned int MakeChecksum(const void * pvData, unsigned int uiSize) {
    /* XP2 assembly
    0x2d57860: push   rbp
    0x2d57861: push   rbx
    0x2d57862: push   rax
    0x2d57863: mov    ebp,esi
    0x2d57865: mov    rbx,rdi
    0x2d57868: call   1ee7dc0 <GameCore::Utilities::GetLazyHasher()@plt>
    0x2d5786d: mov    ecx,0xffffffff
    0x2d57872: mov    rdi,rax
    0x2d57875: mov    rsi,rbx
    0x2d57878: mov    edx,ebp
    0x2d5787a: add    rsp,0x8
    0x2d5787e: pop    rbx
    0x2d5787f: pop    rbp
    0x2d57880: jmp    1f5a170 <Crypto::CRC::Calc(void const*, int, unsigned int) const@plt>
    */
    xp2::unimplemented(0x2d57860);
}

// XP2 pending 0x2d578d0
float Range(float fNum, float fLow, float fHigh) {
    /* XP2 assembly
    0x2d578d0: minss  xmm2,xmm0
    0x2d578d4: cmpltss xmm0,xmm1
    0x2d578d9: movaps xmm3,xmm0
    0x2d578dc: andnps xmm3,xmm2
    0x2d578df: andps  xmm0,xmm1
    0x2d578e2: orps   xmm0,xmm3
    0x2d578e5: ret
    */
    xp2::unimplemented(0x2d578d0);
}

// XP2 pending 0x2d57910
int ClampToPositveInt(int64_t iNum) {
    /* XP2 assembly
    0x2d57910: cmp    rdi,0x7fffffff
    0x2d57917: jle    2d5791f
    0x2d57919: mov    eax,0x7fffffff
    0x2d5791e: ret
    0x2d5791f: xor    eax,eax
    0x2d57921: test   rdi,rdi
    0x2d57924: cmovle edi,eax
    0x2d57927: mov    eax,edi
    0x2d57929: ret
    */
    xp2::unimplemented(0x2d57910);
}

// XP2 pending 0x2d57970
int ScaleByPercentageInvertedClamped(int iNum, int iDivisor) {
    /* XP2 assembly
    0x2d57970: movsxd rdi,edi
    0x2d57973: test   esi,esi
    0x2d57975: je     2d57986
    0x2d57977: imul   rax,rdi,0x64
    0x2d5797b: movsxd rcx,esi
    0x2d5797e: cqo
    0x2d57980: idiv   rcx
    0x2d57983: mov    rdi,rax
    0x2d57986: jmp    1e22d30 <GameCore::Utilities::ClampToInt(long)@plt>
    */
    xp2::unimplemented(0x2d57970);
}

// XP2 pending 0x2d57b40
const xp2::Type<"Data::TypedVariant"> * FindVariant(const xp2::Type<"Data::TypedVariantKeyedContainer"> & kParameters, unsigned int uiParamType, unsigned int uiParamTypeAlias) {
    /* XP2 assembly
    0x2d57b40: push   rbp
    0x2d57b41: push   rbx
    0x2d57b42: push   rax
    0x2d57b43: mov    ebp,edx
    0x2d57b45: mov    rbx,rdi
    0x2d57b48: mov    rax,QWORD PTR [rbx]
    0x2d57b4b: call   QWORD PTR [rax+0x60]
    0x2d57b4e: test   rax,rax
    0x2d57b51: je     2d57b5a
    0x2d57b53: add    rsp,0x8
    0x2d57b57: pop    rbx
    0x2d57b58: pop    rbp
    0x2d57b59: ret
    0x2d57b5a: mov    rax,QWORD PTR [rbx]
    0x2d57b5d: mov    rax,QWORD PTR [rax+0x60]
    0x2d57b61: mov    rdi,rbx
    0x2d57b64: mov    esi,ebp
    0x2d57b66: add    rsp,0x8
    0x2d57b6a: pop    rbx
    0x2d57b6b: pop    rbp
    0x2d57b6c: jmp    rax
    */
    xp2::unimplemented(0x2d57b40);
}

// XP2 pending 0x2d57c60
void RegisterAlias(unsigned int uiParamType, unsigned int uiParamAlias) {
    /* XP2 assembly
    0x2d57c60: push   r15
    0x2d57c62: push   r14
    0x2d57c64: push   rbx
    0x2d57c65: sub    rsp,0x30
    0x2d57c69: mov    DWORD PTR [rsp+0x4],edi
    0x2d57c6d: mov    DWORD PTR [rsp],esi
    0x2d57c70: mov    r15,QWORD PTR [rip+0xdc95b1]        # 3b21228 <GameCore::Utilities::ms_KeyAliasMap-0xe6740>
    0x2d57c77: lea    r14,[rsp+0x8]
    0x2d57c7c: lea    rdx,[rsp+0x4]
    0x2d57c81: mov    rdi,r14
    0x2d57c84: mov    rsi,r15
    0x2d57c87: call   1f9ba40 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&)@plt>
    0x2d57c8c: lea    rbx,[rsp+0x18]
    0x2d57c91: mov    rdi,rbx
    0x2d57c94: mov    rsi,r15
    0x2d57c97: call   1f6f450 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x2d57c9c: mov    rdi,r14
    0x2d57c9f: mov    rsi,rbx
    0x2d57ca2: call   1f0da80 <bool eastl::operator!=<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false>(eastl::hashtable_iterator_base<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false> const&)@plt>
    0x2d57ca7: test   al,al
    0x2d57ca9: je     2d57cf4
    0x2d57cab: lea    rdi,[rsp+0x8]
    0x2d57cb0: call   1e44660 <eastl::hashtable_iterator<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false, false>::operator*() const@plt>
    0x2d57cb5: mov    r14,rax
    0x2d57cb8: add    r14,0x8
    0x2d57cbc: mov    rdi,r14
    0x2d57cbf: call   1e275e0 <eastl::vector<unsigned int, eastl::allocator>::begin()@plt>
    0x2d57cc4: mov    rbx,rax
    0x2d57cc7: mov    rdi,r14
    0x2d57cca: call   1ef15f0 <eastl::vector<unsigned int, eastl::allocator>::end()@plt>
    0x2d57ccf: cmp    rbx,rax
    0x2d57cd2: je     2d57ced
    0x2d57cd4: mov    ecx,DWORD PTR [rsp]
    0x2d57cd7: nop    WORD PTR [rax+rax*1+0x0]
    0x2d57ce0: cmp    DWORD PTR [rbx],ecx
    0x2d57ce2: je     2d57d21
    0x2d57ce4: add    rbx,0x4
    0x2d57ce8: cmp    rax,rbx
    0x2d57ceb: jne    2d57ce0
    0x2d57ced: lea    rdi,[rsp+0x8]
    0x2d57cf2: jmp    2d57d10
    0x2d57cf4: mov    rsi,QWORD PTR [rip+0xdc952d]        # 3b21228 <GameCore::Utilities::ms_KeyAliasMap-0xe6740>
    0x2d57cfb: lea    rbx,[rsp+0x18]
    0x2d57d00: lea    rdx,[rsp+0x4]
    0x2d57d05: mov    rdi,rbx
    0x2d57d08: call   1f9e330 <eastl::hash_map<unsigned int, eastl::vector<unsigned int, eastl::allocator>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::insert(unsigned int const&)@plt>
    0x2d57d0d: mov    rdi,rbx
    0x2d57d10: call   1e44660 <eastl::hashtable_iterator<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false, false>::operator*() const@plt>
    0x2d57d15: lea    rdi,[rax+0x8]
    0x2d57d19: mov    rsi,rsp
    0x2d57d1c: call   1f83d20 <eastl::vector<unsigned int, eastl::allocator>::push_back(unsigned int const&)@plt>
    0x2d57d21: add    rsp,0x30
    0x2d57d25: pop    rbx
    0x2d57d26: pop    r14
    0x2d57d28: pop    r15
    0x2d57d2a: ret
    */
    xp2::unimplemented(0x2d57c60);
}

// XP2 pending 0x2d57d30
unsigned int GetAlias(unsigned int uiParamType) {
    /* XP2 assembly
    0x2d57d30: push   r15
    0x2d57d32: push   r14
    0x2d57d34: push   rbx
    0x2d57d35: sub    rsp,0x30
    0x2d57d39: mov    DWORD PTR [rsp+0xc],edi
    0x2d57d3d: mov    r15,QWORD PTR [rip+0xdc94e4]        # 3b21228 <GameCore::Utilities::ms_KeyAliasMap-0xe6740>
    0x2d57d44: lea    r14,[rsp+0x10]
    0x2d57d49: lea    rdx,[rsp+0xc]
    0x2d57d4e: mov    rdi,r14
    0x2d57d51: mov    rsi,r15
    0x2d57d54: call   1f9ba40 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&)@plt>
    0x2d57d59: lea    rbx,[rsp+0x20]
    0x2d57d5e: mov    rdi,rbx
    0x2d57d61: mov    rsi,r15
    0x2d57d64: call   1f6f450 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x2d57d69: mov    rdi,r14
    0x2d57d6c: mov    rsi,rbx
    0x2d57d6f: call   1f0da80 <bool eastl::operator!=<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false>(eastl::hashtable_iterator_base<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false> const&)@plt>
    0x2d57d74: xor    ebx,ebx
    0x2d57d76: test   al,al
    0x2d57d78: je     2d57da6
    0x2d57d7a: lea    rdi,[rsp+0x10]
    0x2d57d7f: call   1e44660 <eastl::hashtable_iterator<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false, false>::operator*() const@plt>
    0x2d57d84: lea    rdi,[rax+0x8]
    0x2d57d88: call   1ee34e0 <eastl::vector<unsigned int, eastl::allocator>::size() const@plt>
    0x2d57d8d: test   eax,eax
    0x2d57d8f: je     2d57da6
    0x2d57d91: lea    rdi,[rsp+0x10]
    0x2d57d96: call   1e44660 <eastl::hashtable_iterator<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false, false>::operator*() const@plt>
    0x2d57d9b: lea    rdi,[rax+0x8]
    0x2d57d9f: call   1e8c920 <eastl::vector<unsigned int, eastl::allocator>::front()@plt>
    0x2d57da4: mov    ebx,DWORD PTR [rax]
    0x2d57da6: mov    eax,ebx
    0x2d57da8: add    rsp,0x30
    0x2d57dac: pop    rbx
    0x2d57dad: pop    r14
    0x2d57daf: pop    r15
    0x2d57db1: ret
    */
    xp2::unimplemented(0x2d57d30);
}

} // namespace xp2::GameCore::Utilities
