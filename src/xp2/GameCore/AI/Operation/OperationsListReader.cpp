#include "xp2/GameCore/AI/Operation/OperationsListReader.hpp"

namespace xp2::GameCore::AI::Operation {

// XP2 pending 0x2169380
const char * OperationsListReader::GetListSizeQuery() {
    /* XP2 assembly
    0x2169380: lea    rax,[rip+0xcc36a2]        # 2e2ca29 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x5c9>
    0x2169387: ret
    */
    xp2::unimplemented(0x2169380);
}

// XP2 pending 0x21693b0
const char * OperationsListReader::GetBaseListQuery() {
    /* XP2 assembly
    0x21693b0: lea    rax,[rip+0xcc36bd]        # 2e2ca74 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x614>
    0x21693b7: ret
    */
    xp2::unimplemented(0x21693b0);
}

// XP2 pending 0x21693c0
const char * OperationsListReader::GetValueQuery() {
    /* XP2 assembly
    0x21693c0: lea    rax,[rip+0xcc36e6]        # 2e2caad <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x64d>
    0x21693c7: ret
    */
    xp2::unimplemented(0x21693c0);
}

// XP2 pending 0x21693d0
void OperationsListReader::Apply(Database::IDatabaseQuery1 * query, GameCore::AI::Operation::OperationDefList & curList) {
    /* XP2 assembly
    0x21693d0: push   rbp
    0x21693d1: push   r15
    0x21693d3: push   r14
    0x21693d5: push   r13
    0x21693d7: push   r12
    0x21693d9: push   rbx
    0x21693da: sub    rsp,0x88
    0x21693e1: mov    r14,rsi
    0x21693e4: mov    rbx,rdi
    0x21693e7: mov    rax,QWORD PTR [rbx]
    0x21693ea: xor    esi,esi
    0x21693ec: call   QWORD PTR [rax+0xe8]
    0x21693f2: mov    rdi,rax
    0x21693f5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21693fa: mov    DWORD PTR [rsp],eax
    0x21693fd: mov    rax,QWORD PTR [rbx]
    0x2169400: mov    esi,0x1
    0x2169405: mov    rdi,rbx
    0x2169408: call   QWORD PTR [rax+0xf0]
    0x216940e: test   al,al
    0x2169410: je     2169479
    0x2169412: mov    rdi,r14
    0x2169415: call   1f23ad0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x216941a: mov    rbx,rax
    0x216941d: mov    rdi,r14
    0x2169420: call   1ee66f0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2169425: mov    rbp,rax
    0x2169428: mov    rax,rsp
    0x216942b: mov    QWORD PTR [rsp+0x8],rax
    0x2169430: cmp    rbx,rbp
    0x2169433: je     2169458
    0x2169435: lea    r15,[rsp+0x8]
    0x216943a: nop    WORD PTR [rax+rax*1+0x0]
    0x2169440: mov    rdi,r15
    0x2169443: mov    rsi,rbx
    0x2169446: call   1e19470 <GameCore::AI::Operation::OperationsListReader::Apply(Database::IDatabaseQuery1*, Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&)::{lambda(GameCore::AI::Operation::OperationDef const&)#1}::operator()(GameCore::AI::Operation::OperationDef const&) const@plt>
    0x216944b: test   al,al
    0x216944d: jne    2169458
    0x216944f: sub    rbx,0xffffffffffffff80
    0x2169453: cmp    rbp,rbx
    0x2169456: jne    2169440
    0x2169458: mov    rdi,r14
    0x216945b: call   1ee66f0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2169460: cmp    rbx,rax
    0x2169463: je     216975b
    0x2169469: mov    rdi,r14
    0x216946c: mov    rsi,rbx
    0x216946f: call   1f09f60 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Operation::OperationDef*)@plt>
    0x2169474: jmp    216975b
    0x2169479: call   1f5b490 <GameCore::Definitions::GetTargetTypeDefinitions()@plt>
    0x216947e: mov    rbp,rax
    0x2169481: mov    rax,QWORD PTR [rbx]
    0x2169484: mov    esi,0x2
    0x2169489: mov    rdi,rbx
    0x216948c: call   QWORD PTR [rax+0xe8]
    0x2169492: mov    rdi,rax
    0x2169495: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x216949a: mov    rdi,rbp
    0x216949d: mov    esi,eax
    0x216949f: call   1f67350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::Find(unsigned int) const@plt>
    0x21694a4: test   rax,rax
    0x21694a7: je     21694b6
    0x21694a9: mov    rdi,rax
    0x21694ac: call   1eb1ca0 <GameCore::Definition::TargetType::GetCollectionIndex() const@plt>
    0x21694b1: mov    r15d,eax
    0x21694b4: jmp    21694bc
    0x21694b6: mov    r15d,0xffffffff
    0x21694bc: mov    rax,QWORD PTR [rbx]
    0x21694bf: xor    esi,esi
    0x21694c1: mov    rdi,rbx
    0x21694c4: call   QWORD PTR [rax+0xe8]
    0x21694ca: mov    rbp,rax
    0x21694cd: mov    r12d,DWORD PTR [rsp]
    0x21694d1: mov    rax,QWORD PTR [rbx]
    0x21694d4: mov    esi,0x3
    0x21694d9: mov    rdi,rbx
    0x21694dc: call   QWORD PTR [rax+0xe8]
    0x21694e2: lea    r13,[rsp+0x8]
    0x21694e7: mov    rdi,r13
    0x21694ea: mov    rsi,rbp
    0x21694ed: mov    edx,r12d
    0x21694f0: mov    ecx,r15d
    0x21694f3: mov    r8,rax
    0x21694f6: call   1f0cd70 <GameCore::AI::Operation::OperationDef::OperationDef(char const*, int, GameCore::AI::AiTargetType, char const*)@plt>
    0x21694fb: mov    rdi,r14
    0x21694fe: mov    rsi,r13
    0x2169501: call   1e79a40 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Operation::OperationDef&&)@plt>
    0x2169506: lea    rdi,[rsp+0x8]
    0x216950b: call   1f590a0 <GameCore::AI::Operation::OperationDef::~OperationDef()@plt>
    0x2169510: mov    rax,QWORD PTR [rbx]
    0x2169513: mov    esi,0x4
    0x2169518: mov    rdi,rbx
    0x216951b: call   QWORD PTR [rax+0xf8]
    0x2169521: mov    ebp,eax
    0x2169523: mov    rdi,r14
    0x2169526: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x216952b: mov    DWORD PTR [rax+0x40],ebp
    0x216952e: mov    rax,QWORD PTR [rbx]
    0x2169531: mov    esi,0x5
    0x2169536: mov    rdi,rbx
    0x2169539: call   QWORD PTR [rax+0xf8]
    0x216953f: mov    ebp,eax
    0x2169541: mov    rdi,r14
    0x2169544: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2169549: mov    DWORD PTR [rax+0x60],ebp
    0x216954c: mov    rax,QWORD PTR [rbx]
    0x216954f: mov    esi,0x6
    0x2169554: mov    rdi,rbx
    0x2169557: call   QWORD PTR [rax+0xf8]
    0x216955d: mov    ebp,eax
    0x216955f: mov    rdi,r14
    0x2169562: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2169567: mov    DWORD PTR [rax+0x64],ebp
    0x216956a: mov    rax,QWORD PTR [rbx]
    0x216956d: mov    esi,0x7
    0x2169572: mov    rdi,rbx
    0x2169575: call   QWORD PTR [rax+0xf8]
    0x216957b: mov    ebp,eax
    0x216957d: mov    rdi,r14
    0x2169580: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2169585: mov    DWORD PTR [rax+0x68],ebp
    0x2169588: mov    rax,QWORD PTR [rbx]
    0x216958b: mov    esi,0x8
    0x2169590: mov    rdi,rbx
    0x2169593: call   QWORD PTR [rax+0xf8]
    0x2169599: mov    ebp,eax
    0x216959b: mov    rdi,r14
    0x216959e: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21695a3: mov    DWORD PTR [rax+0x6c],ebp
    0x21695a6: mov    rax,QWORD PTR [rbx]
    0x21695a9: mov    esi,0x9
    0x21695ae: mov    rdi,rbx
    0x21695b1: call   QWORD PTR [rax+0xf8]
    0x21695b7: mov    ebp,eax
    0x21695b9: mov    rdi,r14
    0x21695bc: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21695c1: mov    DWORD PTR [rax+0x70],ebp
    0x21695c4: mov    rax,QWORD PTR [rbx]
    0x21695c7: mov    esi,0xa
    0x21695cc: mov    rdi,rbx
    0x21695cf: call   QWORD PTR [rax+0x108]
    0x21695d5: cvtsd2ss xmm0,xmm0
    0x21695d9: movss  DWORD PTR [rsp+0x4],xmm0
    0x21695df: mov    rdi,r14
    0x21695e2: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21695e7: movss  xmm0,DWORD PTR [rsp+0x4]
    0x21695ed: movss  DWORD PTR [rax+0x74],xmm0
    0x21695f2: mov    rax,QWORD PTR [rbx]
    0x21695f5: mov    esi,0xb
    0x21695fa: mov    rdi,rbx
    0x21695fd: call   QWORD PTR [rax+0xf0]
    0x2169603: mov    ebp,eax
    0x2169605: mov    rdi,r14
    0x2169608: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x216960d: mov    BYTE PTR [rax+0x78],bpl
    0x2169611: mov    rax,QWORD PTR [rbx]
    0x2169614: mov    esi,0xc
    0x2169619: mov    rdi,rbx
    0x216961c: call   QWORD PTR [rax+0xd0]
    0x2169622: mov    ebp,0xffffffff
    0x2169627: cmp    eax,0x5
    0x216962a: je     216963f
    0x216962c: mov    rax,QWORD PTR [rbx]
    0x216962f: mov    esi,0xc
    0x2169634: mov    rdi,rbx
    0x2169637: call   QWORD PTR [rax+0xf8]
    0x216963d: mov    ebp,eax
    0x216963f: mov    rdi,r14
    0x2169642: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2169647: mov    DWORD PTR [rax+0x24],ebp
    0x216964a: mov    rax,QWORD PTR [rbx]
    0x216964d: mov    esi,0xd
    0x2169652: mov    rdi,rbx
    0x2169655: call   QWORD PTR [rax+0xf8]
    0x216965b: mov    ebp,eax
    0x216965d: mov    rdi,r14
    0x2169660: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2169665: mov    DWORD PTR [rax+0x2c],ebp
    0x2169668: mov    rax,QWORD PTR [rbx]
    0x216966b: mov    esi,0xe
    0x2169670: mov    rdi,rbx
    0x2169673: call   QWORD PTR [rax+0xf0]
    0x2169679: mov    ebp,eax
    0x216967b: mov    rdi,r14
    0x216967e: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2169683: mov    BYTE PTR [rax+0x30],bpl
    0x2169687: mov    rax,QWORD PTR [rbx]
    0x216968a: mov    esi,0xf
    0x216968f: mov    rdi,rbx
    0x2169692: call   QWORD PTR [rax+0xf0]
    0x2169698: mov    ebp,eax
    0x216969a: mov    rdi,r14
    0x216969d: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21696a2: mov    BYTE PTR [rax+0x79],bpl
    0x21696a6: mov    rax,QWORD PTR [rbx]
    0x21696a9: mov    esi,0x10
    0x21696ae: mov    rdi,rbx
    0x21696b1: call   QWORD PTR [rax+0xf0]
    0x21696b7: mov    ebp,eax
    0x21696b9: mov    rdi,r14
    0x21696bc: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21696c1: mov    BYTE PTR [rax+0x7a],bpl
    0x21696c5: mov    rax,QWORD PTR [rbx]
    0x21696c8: mov    esi,0x11
    0x21696cd: mov    rdi,rbx
    0x21696d0: call   QWORD PTR [rax+0xf8]
    0x21696d6: mov    ebp,eax
    0x21696d8: mov    rdi,r14
    0x21696db: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21696e0: mov    DWORD PTR [rax+0x7c],ebp
    0x21696e3: mov    rax,QWORD PTR [rbx]
    0x21696e6: mov    esi,0x12
    0x21696eb: mov    rdi,rbx
    0x21696ee: call   QWORD PTR [rax+0xe8]
    0x21696f4: mov    rbp,rax
    0x21696f7: mov    rdi,r14
    0x21696fa: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21696ff: lea    rdi,[rax+0x8]
    0x2169703: mov    rsi,rbp
    0x2169706: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x216970b: mov    rax,QWORD PTR [rbx]
    0x216970e: mov    esi,0x13
    0x2169713: mov    rdi,rbx
    0x2169716: call   QWORD PTR [rax+0xe8]
    0x216971c: mov    rbp,rax
    0x216971f: mov    rdi,r14
    0x2169722: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2169727: lea    rdi,[rax+0x10]
    0x216972b: mov    rsi,rbp
    0x216972e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2169733: mov    rax,QWORD PTR [rbx]
    0x2169736: mov    esi,0x14
    0x216973b: mov    rdi,rbx
    0x216973e: call   QWORD PTR [rax+0xe8]
    0x2169744: mov    rbx,rax
    0x2169747: mov    rdi,r14
    0x216974a: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x216974f: lea    rdi,[rax+0x18]
    0x2169753: mov    rsi,rbx
    0x2169756: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x216975b: add    rsp,0x88
    0x2169762: pop    rbx
    0x2169763: pop    r12
    0x2169765: pop    r13
    0x2169767: pop    r14
    0x2169769: pop    r15
    0x216976b: pop    rbp
    0x216976c: ret
    0x216976d: mov    rbx,rax
    0x2169770: lea    rdi,[rsp+0x8]
    0x2169775: call   1f590a0 <GameCore::AI::Operation::OperationDef::~OperationDef()@plt>
    0x216977a: mov    rdi,rbx
    0x216977d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21693d0);
}

} // namespace xp2::GameCore::AI::Operation
