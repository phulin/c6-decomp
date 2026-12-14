#include "xp2/GameCore/AI/Lists/functions.hpp"

namespace xp2::GameCore::AI::Lists {

// XP2 pending 0x21c2e40
bool GetQueryVal(Database::IDatabaseQuery1 * query, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x21c2e40: mov    rax,QWORD PTR [rdi]
    0x21c2e43: mov    rax,QWORD PTR [rax+0xf0]
    0x21c2e4a: mov    esi,0x2
    0x21c2e4f: jmp    rax
    */
    xp2::unimplemented(0x21c2e40);
}

// XP2 pending 0x21c2e60
int GetQueryVal(Database::IDatabaseQuery1 * query, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x21c2e60: mov    rax,QWORD PTR [rdi]
    0x21c2e63: mov    rax,QWORD PTR [rax+0xf8]
    0x21c2e6a: mov    esi,0x3
    0x21c2e6f: jmp    rax
    */
    xp2::unimplemented(0x21c2e60);
}

// XP2 pending 0x21c2e80
String::Basic GetQueryVal(Database::IDatabaseQuery1 * query, xp2::Specialization<"String::BasicT<String::BasicStringAlloc, ASCII> ">) {
    /* XP2 assembly
    0x21c2e80: push   rbx
    0x21c2e81: mov    rax,rsi
    0x21c2e84: mov    rbx,rdi
    0x21c2e87: mov    rcx,QWORD PTR [rax]
    0x21c2e8a: mov    esi,0x4
    0x21c2e8f: mov    rdi,rax
    0x21c2e92: call   QWORD PTR [rcx+0xe8]
    0x21c2e98: mov    rdi,rbx
    0x21c2e9b: mov    rsi,rax
    0x21c2e9e: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21c2ea3: mov    rax,rbx
    0x21c2ea6: pop    rbx
    0x21c2ea7: ret
    */
    xp2::unimplemented(0x21c2e80);
}

// XP2 pending 0x21c2eb0
String::Basic GetTooltipString(Database::IDatabaseQuery1 * query) {
    /* XP2 assembly
    0x21c2eb0: push   rbx
    0x21c2eb1: mov    rax,rsi
    0x21c2eb4: mov    rbx,rdi
    0x21c2eb7: mov    rcx,QWORD PTR [rax]
    0x21c2eba: mov    esi,0x8
    0x21c2ebf: mov    rdi,rax
    0x21c2ec2: call   QWORD PTR [rcx+0xe8]
    0x21c2ec8: mov    rdi,rbx
    0x21c2ecb: mov    rsi,rax
    0x21c2ece: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21c2ed3: mov    rax,rbx
    0x21c2ed6: pop    rbx
    0x21c2ed7: ret
    */
    xp2::unimplemented(0x21c2eb0);
}

} // namespace xp2::GameCore::AI::Lists
