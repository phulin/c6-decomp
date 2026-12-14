#include "GameCore/Definition/unit_operation_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221d820
void UnitOperation_XP2::SetOperationType(const char* operationType) {
    m_OperationType = operationType ? operationType : "";
    m_OperationTypeHash = operationType ? c6::initialization::MakeHash(operationType) : 0;
}

// XP2 pending 0x2276150
void UnitOperation_XP2::Construct() {
    /* XP2 assembly
    0x2276150: push   r14
    0x2276152: push   rbx
    0x2276153: push   rax
    0x2276154: mov    rbx,rdi
    0x2276157: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227615c: mov    rax,QWORD PTR [rip+0x18a03dd]        # 3b16540 <vtable for GameCore::Definition::UnitOperation_XP2+0xee558>
    0x2276163: add    rax,0x10
    0x2276167: mov    QWORD PTR [rbx],rax
    0x227616a: lea    rdi,[rbx+0x20]
    0x227616e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276173: add    rsp,0x8
    0x2276177: pop    rbx
    0x2276178: pop    r14
    0x227617a: ret
    0x227617b: mov    r14,rax
    0x227617e: mov    rdi,rbx
    0x2276181: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276186: mov    rdi,r14
    0x2276189: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2276150);
}

// XP2 pending 0x2281790
// XP2 pending 0x22817c0
void UnitOperation_XP2::Destruct() {
    /* XP2 assembly
    0x2281790: push   rbx
    0x2281791: mov    rbx,rdi
    0x2281794: mov    rax,QWORD PTR [rip+0x1894da5]        # 3b16540 <vtable for GameCore::Definition::UnitOperation_XP2+0xee558>
    0x228179b: add    rax,0x10
    0x228179f: mov    QWORD PTR [rbx],rax
    0x22817a2: lea    rdi,[rbx+0x20]
    0x22817a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22817ab: mov    rdi,rbx
    0x22817ae: pop    rbx
    0x22817af: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22817c0: push   rbx
    0x22817c1: mov    rbx,rdi
    0x22817c4: call   1eb15c0 <GameCore::Definition::UnitOperation_XP2::~UnitOperation_XP2()@plt>
    0x22817c9: mov    rdi,rbx
    0x22817cc: pop    rbx
    0x22817cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281790);
}

// XP2 pending 0x231f060
void UnitOperation_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f060: push   r14
    0x231f062: push   rbx
    0x231f063: push   rax
    0x231f064: mov    r14,rsi
    0x231f067: mov    rbx,rdi
    0x231f06a: call   1f3c000 <GameCore::Definition::UnitOperation_XP2::GetTypeName() const@plt>
    0x231f06f: mov    rdi,rbx
    0x231f072: mov    rsi,r14
    0x231f075: mov    rdx,rax
    0x231f078: add    rsp,0x8
    0x231f07c: pop    rbx
    0x231f07d: pop    r14
    0x231f07f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231f060);
}

// Linux XP2 RVA 0x231f090
const char* UnitOperation_XP2::GetTypeName() const {
    return m_OperationType.c_str();
}

} // namespace GameCore::Definition
