#include "GameCore/GameGreatPeople/Reflection/TimelineEntry1.hpp"

namespace GameCore::GameGreatPeople::Reflection {

// XP2 pending 0x27583f0
bool TimelineEntry1::operator!=(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 & rhs) const {
    /* XP2 assembly
    0x27583f0: push   rax
    0x27583f1: call   1ea4820 <GameCore::GameGreatPeople::Reflection::TimelineEntry1::operator==(GameCore::GameGreatPeople::Reflection::TimelineEntry1 const&) const@plt>
    0x27583f6: xor    al,0x1
    0x27583f8: pop    rcx
    0x27583f9: ret
    */
    xp2::unimplemented(0x27583f0);
}

// XP2 pending 0x27585a0
bool TimelineEntry1::operator==(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 & rhs) const {
    /* XP2 assembly
    0x27585a0: push   r14
    0x27585a2: push   rbx
    0x27585a3: push   rax
    0x27585a4: mov    r14,rsi
    0x27585a7: mov    rbx,rdi
    0x27585aa: mov    eax,DWORD PTR [rbx]
    0x27585ac: cmp    eax,DWORD PTR [r14]
    0x27585af: jne    2758644
    0x27585b5: mov    eax,DWORD PTR [rbx+0x4]
    0x27585b8: cmp    eax,DWORD PTR [r14+0x4]
    0x27585bc: jne    2758644
    0x27585c2: mov    eax,DWORD PTR [rbx+0x8]
    0x27585c5: cmp    eax,DWORD PTR [r14+0x8]
    0x27585c9: jne    2758644
    0x27585cb: mov    eax,DWORD PTR [rbx+0xc]
    0x27585ce: cmp    eax,DWORD PTR [r14+0xc]
    0x27585d2: jne    2758644
    0x27585d4: mov    eax,DWORD PTR [rbx+0x10]
    0x27585d7: cmp    eax,DWORD PTR [r14+0x10]
    0x27585db: jne    2758644
    0x27585dd: mov    eax,DWORD PTR [rbx+0x14]
    0x27585e0: cmp    eax,DWORD PTR [r14+0x14]
    0x27585e4: jne    2758644
    0x27585e6: lea    rdi,[rbx+0x18]
    0x27585ea: lea    rsi,[r14+0x18]
    0x27585ee: call   1f4ec60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&) const@plt>
    0x27585f3: test   al,al
    0x27585f5: je     2758644
    0x27585f7: lea    rdi,[rbx+0x20]
    0x27585fb: lea    rsi,[r14+0x20]
    0x27585ff: call   1f4ec60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&) const@plt>
    0x2758604: test   al,al
    0x2758606: je     2758644
    0x2758608: lea    rdi,[rbx+0x28]
    0x275860c: lea    rsi,[r14+0x28]
    0x2758610: call   1f4ec60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&) const@plt>
    0x2758615: test   al,al
    0x2758617: je     2758644
    0x2758619: lea    rdi,[rbx+0x30]
    0x275861d: lea    rsi,[r14+0x30]
    0x2758621: call   1f4ec60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&) const@plt>
    0x2758626: test   al,al
    0x2758628: je     2758644
    0x275862a: add    rbx,0x38
    0x275862e: add    r14,0x38
    0x2758632: mov    rdi,rbx
    0x2758635: mov    rsi,r14
    0x2758638: add    rsp,0x8
    0x275863c: pop    rbx
    0x275863d: pop    r14
    0x275863f: jmp    1f4ec60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&) const@plt>
    0x2758644: xor    eax,eax
    0x2758646: add    rsp,0x8
    0x275864a: pop    rbx
    0x275864b: pop    r14
    0x275864d: ret
    */
    xp2::unimplemented(0x27585a0);
}

} // namespace GameCore::GameGreatPeople::Reflection
