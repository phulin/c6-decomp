#include "xp2/GameCore/Cache/Unit/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::Unit::EventStream {

// XP2 pending 0x27ffae0
Entry::Entry() {
    /* XP2 assembly
    0x27ffae0: push   r14
    0x27ffae2: push   rbx
    0x27ffae3: push   rax
    0x27ffae4: mov    rbx,rdi
    0x27ffae7: lea    r14,[rbx+0x10]
    0x27ffaeb: mov    rdi,r14
    0x27ffaee: call   1e1ed60 <GameCore::Unit::Reflection::Variants1::Variants1()@plt>
    0x27ffaf3: add    rbx,0xc8
    0x27ffafa: mov    rdi,rbx
    0x27ffafd: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27ffb02: add    rsp,0x8
    0x27ffb06: pop    rbx
    0x27ffb07: pop    r14
    0x27ffb09: ret
    0x27ffb0a: mov    rbx,rax
    0x27ffb0d: mov    rdi,r14
    0x27ffb10: call   1f9a620 <GameCore::Unit::Reflection::Variants1::~Variants1()@plt>
    0x27ffb15: mov    rdi,rbx
    0x27ffb18: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27ffae0);
}

// XP2 pending 0x27ffb90
Entry::~Entry() {
    /* XP2 assembly
    0x27ffb90: push   rbx
    0x27ffb91: mov    rbx,rdi
    0x27ffb94: lea    rdi,[rbx+0xc8]
    0x27ffb9b: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27ffba0: add    rbx,0x10
    0x27ffba4: mov    rdi,rbx
    0x27ffba7: pop    rbx
    0x27ffba8: jmp    1f9a620 <GameCore::Unit::Reflection::Variants1::~Variants1()@plt>
    */
    xp2::unimplemented(0x27ffb90);
}

// XP2 pending 0x2800130
Entry::Entry(GameCore::Cache::Unit::EventStream::Entry &&) {
    /* XP2 assembly
    0x2800130: push   r15
    0x2800132: push   r14
    0x2800134: push   rbx
    0x2800135: mov    r14,rsi
    0x2800138: mov    rbx,rdi
    0x280013b: movups xmm0,XMMWORD PTR [r14]
    0x280013f: movups XMMWORD PTR [rbx],xmm0
    0x2800142: lea    r15,[rbx+0x10]
    0x2800146: lea    rsi,[r14+0x10]
    0x280014a: mov    rdi,r15
    0x280014d: call   1e44d70 <GameCore::Unit::Reflection::Variants1::Variants1(GameCore::Unit::Reflection::Variants1&&)@plt>
    0x2800152: lea    rdi,[rbx+0xc8]
    0x2800159: lea    rsi,[r14+0xc8]
    0x2800160: call   1e5fb10 <Data::TypedVariantMap::TypedVariantMap(Data::TypedVariantMap&&)@plt>
    0x2800165: mov    eax,DWORD PTR [r14+0x120]
    0x280016c: mov    DWORD PTR [rbx+0x120],eax
    0x2800172: pop    rbx
    0x2800173: pop    r14
    0x2800175: pop    r15
    0x2800177: ret
    0x2800178: mov    rbx,rax
    0x280017b: mov    rdi,r15
    0x280017e: call   1f9a620 <GameCore::Unit::Reflection::Variants1::~Variants1()@plt>
    0x2800183: mov    rdi,rbx
    0x2800186: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2800130);
}

// XP2 pending 0x2800830
Entry::Entry(const GameCore::Cache::Unit::EventStream::Entry &) {
    /* XP2 assembly
    0x2800830: push   r15
    0x2800832: push   r14
    0x2800834: push   rbx
    0x2800835: mov    r14,rsi
    0x2800838: mov    rbx,rdi
    0x280083b: movups xmm0,XMMWORD PTR [r14]
    0x280083f: movups XMMWORD PTR [rbx],xmm0
    0x2800842: lea    r15,[rbx+0x10]
    0x2800846: lea    rsi,[r14+0x10]
    0x280084a: mov    rdi,r15
    0x280084d: call   1f78830 <GameCore::Unit::Reflection::Variants1::Variants1(GameCore::Unit::Reflection::Variants1 const&)@plt>
    0x2800852: lea    rdi,[rbx+0xc8]
    0x2800859: lea    rsi,[r14+0xc8]
    0x2800860: call   1f01330 <Data::TypedVariantMap::TypedVariantMap(Data::TypedVariantMap const&)@plt>
    0x2800865: mov    eax,DWORD PTR [r14+0x120]
    0x280086c: mov    DWORD PTR [rbx+0x120],eax
    0x2800872: pop    rbx
    0x2800873: pop    r14
    0x2800875: pop    r15
    0x2800877: ret
    0x2800878: mov    rbx,rax
    0x280087b: mov    rdi,r15
    0x280087e: call   1f9a620 <GameCore::Unit::Reflection::Variants1::~Variants1()@plt>
    0x2800883: mov    rdi,rbx
    0x2800886: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2800830);
}

} // namespace xp2::GameCore::Cache::Unit::EventStream
