#include "GameCore/Definition/emergency_buff.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f65b0
void EmergencyBuff::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f65b0: push   r14
    0x21f65b2: push   rbx
    0x21f65b3: push   rax
    0x21f65b4: mov    rbx,rdi
    0x21f65b7: test   rsi,rsi
    0x21f65ba: je     21f65e6
    0x21f65bc: mov    r14,rsp
    0x21f65bf: mov    rdi,r14
    0x21f65c2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f65c7: add    rbx,0x30
    0x21f65cb: mov    rdi,rbx
    0x21f65ce: mov    rsi,r14
    0x21f65d1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f65d6: mov    rdi,rsp
    0x21f65d9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f65de: add    rsp,0x8
    0x21f65e2: pop    rbx
    0x21f65e3: pop    r14
    0x21f65e5: ret
    0x21f65e6: add    rbx,0x30
    0x21f65ea: mov    rdi,rbx
    0x21f65ed: add    rsp,0x8
    0x21f65f1: pop    rbx
    0x21f65f2: pop    r14
    0x21f65f4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f65f9: mov    rbx,rax
    0x21f65fc: mov    rdi,rsp
    0x21f65ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f6604: mov    rdi,rbx
    0x21f6607: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f65b0);
}

// XP2 pending 0x21f6610
void EmergencyBuff::SetEmergencyType(const char * emergencyType) {
    /* XP2 assembly
    0x21f6610: push   r14
    0x21f6612: push   rbx
    0x21f6613: push   rax
    0x21f6614: mov    rbx,rsi
    0x21f6617: mov    r14,rdi
    0x21f661a: lea    rdi,[r14+0x20]
    0x21f661e: test   rbx,rbx
    0x21f6621: je     21f6635
    0x21f6623: mov    rsi,rbx
    0x21f6626: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f662b: mov    rdi,rbx
    0x21f662e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f6633: jmp    21f663c
    0x21f6635: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f663a: xor    eax,eax
    0x21f663c: mov    DWORD PTR [r14+0x18],eax
    0x21f6640: add    rsp,0x8
    0x21f6644: pop    rbx
    0x21f6645: pop    r14
    0x21f6647: ret
    */
    ::xp2::unimplemented(0x21f6610);
}

// XP2 pending 0x21f6650
void EmergencyBuff::SetModifierID(const char * modifierID) {
    /* XP2 assembly
    0x21f6650: push   r14
    0x21f6652: push   rbx
    0x21f6653: push   rax
    0x21f6654: mov    rbx,rsi
    0x21f6657: mov    r14,rdi
    0x21f665a: lea    rdi,[r14+0x28]
    0x21f665e: test   rbx,rbx
    0x21f6661: je     21f6675
    0x21f6663: mov    rsi,rbx
    0x21f6666: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f666b: mov    rdi,rbx
    0x21f666e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f6673: jmp    21f667c
    0x21f6675: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f667a: xor    eax,eax
    0x21f667c: mov    DWORD PTR [r14+0x1c],eax
    0x21f6680: add    rsp,0x8
    0x21f6684: pop    rbx
    0x21f6685: pop    r14
    0x21f6687: ret
    */
    ::xp2::unimplemented(0x21f6650);
}

// XP2 pending 0x2231980
void EmergencyBuff::Construct() {
    /* XP2 assembly
    0x2231980: push   r15
    0x2231982: push   r14
    0x2231984: push   r12
    0x2231986: push   rbx
    0x2231987: push   rax
    0x2231988: mov    rbx,rdi
    0x223198b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2231990: mov    rax,QWORD PTR [rip+0x18e3c21]        # 3b155b8 <vtable for GameCore::Definition::EmergencyBuff+0xf0ad0>
    0x2231997: add    rax,0x10
    0x223199b: mov    QWORD PTR [rbx],rax
    0x223199e: lea    r14,[rbx+0x20]
    0x22319a2: mov    rdi,r14
    0x22319a5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22319aa: lea    r12,[rbx+0x28]
    0x22319ae: mov    rdi,r12
    0x22319b1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22319b6: lea    rdi,[rbx+0x30]
    0x22319ba: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22319bf: add    rsp,0x8
    0x22319c3: pop    rbx
    0x22319c4: pop    r12
    0x22319c6: pop    r14
    0x22319c8: pop    r15
    0x22319ca: ret
    0x22319cb: mov    r15,rax
    0x22319ce: mov    rdi,r12
    0x22319d1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22319d6: jmp    22319db
    0x22319d8: mov    r15,rax
    0x22319db: mov    rdi,r14
    0x22319de: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22319e3: jmp    22319e8
    0x22319e5: mov    r15,rax
    0x22319e8: mov    rdi,rbx
    0x22319eb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22319f0: mov    rdi,r15
    0x22319f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2231980);
}

// XP2 pending 0x2231a00
void EmergencyBuff::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2231a00: mov    DWORD PTR [rdi+0x10],esi
    0x2231a03: ret
    */
    ::xp2::unimplemented(0x2231a00);
}

// XP2 pending 0x227b530
// XP2 pending 0x227b570
void EmergencyBuff::Destruct() {
    /* XP2 assembly
    0x227b530: push   rbx
    0x227b531: mov    rbx,rdi
    0x227b534: mov    rax,QWORD PTR [rip+0x189a07d]        # 3b155b8 <vtable for GameCore::Definition::EmergencyBuff+0xf0ad0>
    0x227b53b: add    rax,0x10
    0x227b53f: mov    QWORD PTR [rbx],rax
    0x227b542: lea    rdi,[rbx+0x30]
    0x227b546: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b54b: lea    rdi,[rbx+0x28]
    0x227b54f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b554: lea    rdi,[rbx+0x20]
    0x227b558: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b55d: mov    rdi,rbx
    0x227b560: pop    rbx
    0x227b561: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b570: push   rbx
    0x227b571: mov    rbx,rdi
    0x227b574: call   1f4ae80 <GameCore::Definition::EmergencyBuff::~EmergencyBuff()@plt>
    0x227b579: mov    rdi,rbx
    0x227b57c: pop    rbx
    0x227b57d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b530);
}

// XP2 pending 0x228fd70
int32_t EmergencyBuff::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228fd70: mov    eax,DWORD PTR [rdi+0x10]
    0x228fd73: ret
    */
    ::xp2::unimplemented(0x228fd70);
}

// XP2 pending 0x2290c30
void EmergencyBuff::SetEmergencyRef(const GameCore::Definition::EmergencyAlliance * emergencyRef) {
    /* XP2 assembly
    0x2290c30: mov    QWORD PTR [rdi+0x40],rsi
    0x2290c34: ret
    */
    ::xp2::unimplemented(0x2290c30);
}

// XP2 pending 0x22c65e0
void EmergencyBuff::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c65e0: mov    DWORD PTR [rdi+0x14],esi
    0x22c65e3: ret
    */
    ::xp2::unimplemented(0x22c65e0);
}

// XP2 pending 0x231bc20
void EmergencyBuff::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bc20: ret
    */
    ::xp2::unimplemented(0x231bc20);
}

// XP2 pending 0x272e920
const char * EmergencyBuff::GetDescription() const {
    /* XP2 assembly
    0x272e920: push   rbx
    0x272e921: mov    rbx,rdi
    0x272e924: add    rbx,0x30
    0x272e928: mov    rdi,rbx
    0x272e92b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272e930: test   al,al
    0x272e932: je     272e945
    0x272e934: mov    rdi,rbx
    0x272e937: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272e93c: mov    rdi,rax
    0x272e93f: pop    rbx
    0x272e940: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272e945: xor    eax,eax
    0x272e947: pop    rbx
    0x272e948: ret
    */
    ::xp2::unimplemented(0x272e920);
}

} // namespace GameCore::Definition
