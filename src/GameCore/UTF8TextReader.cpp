#include "GameCore/UTF8TextReader.hpp"

namespace GameCore {

// XP2 pending 0x2d32630
UTF8TextReader::UTF8TextReader(Platform::Allocator & kAllocator) : m_kMemoryBuffer(&kAllocator, 0), m_nFileSize(0), m_bIsOpen(false) {
    /* XP2 assembly
    0x2d32630: push   r14
    0x2d32632: push   rbx
    0x2d32633: push   rax
    0x2d32634: mov    r14,rsi
    0x2d32637: mov    rbx,rdi
    0x2d3263a: call   1ea4d30 <Platform::HeapAllocator<19, 0>::HeapAllocator()@plt>
    0x2d3263f: lea    rdi,[rbx+0x8]
    0x2d32643: xor    edx,edx
    0x2d32645: mov    rsi,r14
    0x2d32648: call   1e9d620 <Platform::MemoryBuffer::MemoryBuffer(Platform::Allocator*, unsigned long)@plt>
    0x2d3264d: mov    QWORD PTR [rbx+0x28],0x0
    0x2d32655: mov    BYTE PTR [rbx+0x30],0x0
    0x2d32659: add    rsp,0x8
    0x2d3265d: pop    rbx
    0x2d3265e: pop    r14
    0x2d32660: ret
    */
    xp2::unimplemented(0x2d32630);
}

// XP2 pending 0x2d32670
bool UTF8TextReader::Open(const ::Types::IOPath * szFilename) {
    /* XP2 assembly
    0x2d32670: push   rbp
    0x2d32671: push   r15
    0x2d32673: push   r14
    0x2d32675: push   r12
    0x2d32677: push   rbx
    0x2d32678: sub    rsp,0x30
    0x2d3267c: mov    rbx,rsi
    0x2d3267f: mov    r14,rdi
    0x2d32682: call   1f20db0 <GameCore::UTF8TextReader::Close()@plt>
    0x2d32687: mov    rbp,rsp
    0x2d3268a: mov    rdi,rbp
    0x2d3268d: call   1dff1e0 <Platform::FileData::FileData()@plt>
    0x2d32692: or     BYTE PTR [rsp+0x8],0x1
    0x2d32697: mov    rdi,rbx
    0x2d3269a: mov    rsi,rbp
    0x2d3269d: call   1fb7b10 <Platform::OpenFile(wchar_t const*, Platform::FileData&)@plt>
    0x2d326a2: test   eax,eax
    0x2d326a4: je     2d326b7
    0x2d326a6: xor    ebp,ebp
    0x2d326a8: mov    eax,ebp
    0x2d326aa: add    rsp,0x30
    0x2d326ae: pop    rbx
    0x2d326af: pop    r12
    0x2d326b1: pop    r14
    0x2d326b3: pop    r15
    0x2d326b5: pop    rbp
    0x2d326b6: ret
    0x2d326b7: cmp    QWORD PTR [rsp+0x18],0x0
    0x2d326bd: je     2d3279d
    0x2d326c3: lea    r12,[r14+0x8]
    0x2d326c7: xor    esi,esi
    0x2d326c9: mov    rdi,r12
    0x2d326cc: call   1ebae30 <Platform::MemoryBuffer::SetOffset(unsigned long)@plt>
    0x2d326d1: mov    rsi,QWORD PTR [rsp+0x18]
    0x2d326d6: add    rsi,0x1
    0x2d326da: mov    rdi,r12
    0x2d326dd: call   1f6b920 <Platform::MemoryBuffer::GrowToFit(unsigned long)@plt>
    0x2d326e2: mov    r15,rsp
    0x2d326e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d326f0: mov    rbp,QWORD PTR [rsp+0x10]
    0x2d326f5: mov    rbx,QWORD PTR [rsp+0x18]
    0x2d326fa: mov    rdi,r12
    0x2d326fd: call   1e52ac0 <Platform::MemoryBuffer::GetOffset() const@plt>
    0x2d32702: sub    rbx,rax
    0x2d32705: mov    rdi,r15
    0x2d32708: mov    rsi,rbp
    0x2d3270b: mov    rdx,rbx
    0x2d3270e: mov    rcx,r12
    0x2d32711: call   1edb240 <Platform::ReadFileAt(Platform::FileData&, unsigned long, unsigned long, Platform::MemoryBuffer&)@plt>
    0x2d32716: mov    rdi,r12
    0x2d32719: call   1e52ac0 <Platform::MemoryBuffer::GetOffset() const@plt>
    0x2d3271e: cmp    rax,QWORD PTR [rsp+0x18]
    0x2d32723: jb     2d326f0
    0x2d32725: mov    rdi,rsp
    0x2d32728: call   1e59850 <Platform::CloseFile(Platform::FileData&)@plt>
    0x2d3272d: mov    esi,0x1
    0x2d32732: mov    rdi,r12
    0x2d32735: call   1f2b5b0 <Platform::MemoryBuffer::AppendZeros(unsigned long)@plt>
    0x2d3273a: mov    rdi,r12
    0x2d3273d: call   1e52ac0 <Platform::MemoryBuffer::GetOffset() const@plt>
    0x2d32742: mov    QWORD PTR [r14+0x28],rax
    0x2d32746: mov    BYTE PTR [r14+0x30],0x1
    0x2d3274b: xor    esi,esi
    0x2d3274d: mov    rdi,r12
    0x2d32750: call   1ebae30 <Platform::MemoryBuffer::SetOffset(unsigned long)@plt>
    0x2d32755: mov    bpl,0x1
    0x2d32758: cmp    QWORD PTR [r14+0x28],0x3
    0x2d3275d: jbe    2d326a8
    0x2d32763: mov    rdi,r12
    0x2d32766: call   1e60f10 <Platform::MemoryBuffer::GetBytes()@plt>
    0x2d3276b: movzx  ecx,WORD PTR [rax]
    0x2d3276e: cmp    ecx,0xbbef
    0x2d32774: jne    2d3277e
    0x2d32776: xor    ecx,ecx
    0x2d32778: cmp    BYTE PTR [rax+0x2],0xbf
    0x2d3277c: je     2d32783
    0x2d3277e: mov    ecx,0x1
    0x2d32783: test   ecx,ecx
    0x2d32785: jne    2d326a8
    0x2d3278b: mov    esi,0x3
    0x2d32790: mov    rdi,r12
    0x2d32793: call   1ebae30 <Platform::MemoryBuffer::SetOffset(unsigned long)@plt>
    0x2d32798: jmp    2d326a8
    0x2d3279d: mov    QWORD PTR [r14+0x28],0x0
    0x2d327a5: mov    BYTE PTR [r14+0x30],0x1
    0x2d327aa: mov    bpl,0x1
    0x2d327ad: jmp    2d326a8
    */
    xp2::unimplemented(0x2d32670);
}

// XP2 pending 0x2d327c0
char * UTF8TextReader::GetText() {
    /* XP2 assembly
    0x2d327c0: push   r14
    0x2d327c2: push   rbx
    0x2d327c3: push   rax
    0x2d327c4: mov    rbx,rdi
    0x2d327c7: add    rbx,0x8
    0x2d327cb: mov    rdi,rbx
    0x2d327ce: call   1e60f10 <Platform::MemoryBuffer::GetBytes()@plt>
    0x2d327d3: mov    r14,rax
    0x2d327d6: mov    rdi,rbx
    0x2d327d9: call   1e52ac0 <Platform::MemoryBuffer::GetOffset() const@plt>
    0x2d327de: add    rax,r14
    0x2d327e1: add    rsp,0x8
    0x2d327e5: pop    rbx
    0x2d327e6: pop    r14
    0x2d327e8: ret
    */
    xp2::unimplemented(0x2d327c0);
}

// XP2 pending 0x2d32890
void UTF8TextReader::Close() {
    /* XP2 assembly
    0x2d32890: mov    QWORD PTR [rdi+0x28],0x0
    0x2d32898: mov    BYTE PTR [rdi+0x30],0x0
    0x2d3289c: ret
    */
    xp2::unimplemented(0x2d32890);
}

// XP2 pending 0x2d737c0
UTF8TextReader::~UTF8TextReader() {
    /* XP2 assembly
    0x2d737c0: add    rdi,0x8
    0x2d737c4: jmp    1f5b550 <Platform::MemoryBuffer::~MemoryBuffer()@plt>
    */
    xp2::unimplemented(0x2d737c0);
}

} // namespace GameCore
