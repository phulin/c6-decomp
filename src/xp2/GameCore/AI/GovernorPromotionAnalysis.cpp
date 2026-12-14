#include "xp2/GameCore/AI/GovernorPromotionAnalysis.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2116210
xp2::Type<"AutoVariableString"> GovernorPromotionAnalysis::toString() const {
    /* XP2 assembly
    0x2116210: push   rbp
    0x2116211: push   r14
    0x2116213: push   rbx
    0x2116214: mov    rbx,rsi
    0x2116217: mov    r14,rdi
    0x211621a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x211621f: mov    esi,0x40
    0x2116224: mov    rdi,r14
    0x2116227: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x211622c: mov    ebp,DWORD PTR [rbx+0x8]
    0x211622f: add    rbx,0x30
    0x2116233: mov    rdi,rbx
    0x2116236: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x211623b: mov    ecx,eax
    0x211623d: lea    rsi,[rip+0xd11639]        # 2e2787d <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x6d>
    0x2116244: xor    eax,eax
    0x2116246: mov    rdi,r14
    0x2116249: mov    edx,ebp
    0x211624b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2116250: mov    rax,r14
    0x2116253: pop    rbx
    0x2116254: pop    r14
    0x2116256: pop    rbp
    0x2116257: ret
    0x2116258: mov    rbx,rax
    0x211625b: mov    rdi,r14
    0x211625e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2116263: mov    rdi,rbx
    0x2116266: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2116210);
}

// XP2 pending 0x21168f0
GovernorPromotionAnalysis::GovernorPromotionAnalysis() {
    /* XP2 assembly
    0x21168f0: push   r14
    0x21168f2: push   rbx
    0x21168f3: push   rax
    0x21168f4: mov    rbx,rdi
    0x21168f7: mov    QWORD PTR [rbx],0x0
    0x21168fe: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x2116905: lea    r14,[rbx+0x10]
    0x2116909: mov    rdi,r14
    0x211690c: call   1e5f580 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::vector()@plt>
    0x2116911: add    rbx,0x30
    0x2116915: xor    esi,esi
    0x2116917: mov    rdi,rbx
    0x211691a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211691f: add    rsp,0x8
    0x2116923: pop    rbx
    0x2116924: pop    r14
    0x2116926: ret
    0x2116927: mov    rbx,rax
    0x211692a: mov    rdi,r14
    0x211692d: call   1e8b640 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::~vector()@plt>
    0x2116932: mov    rdi,rbx
    0x2116935: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21168f0);
}

// XP2 pending 0x2116940
void GovernorPromotionAnalysis::Initialize(GameCore::GovernorPromotionTypes promotion, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2116940: push   rbp
    0x2116941: push   r15
    0x2116943: push   r14
    0x2116945: push   r13
    0x2116947: push   r12
    0x2116949: push   rbx
    0x211694a: push   rax
    0x211694b: mov    rbp,rdx
    0x211694e: mov    r14,rdi
    0x2116951: mov    QWORD PTR [r14],rbp
    0x2116954: mov    r15d,esi
    0x2116957: mov    DWORD PTR [r14+0x8],r15d
    0x211695b: add    r14,0x10
    0x211695f: mov    rdi,r14
    0x2116962: call   1e976a0 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::clear()@plt>
    0x2116967: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x211696c: mov    rbx,rax
    0x211696f: mov    rdi,rbp
    0x2116972: call   1e0edc0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const*)@plt>
    0x2116977: mov    r12,rax
    0x211697a: mov    rdi,rbx
    0x211697d: call   1e22e40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::begin() const@plt>
    0x2116982: mov    rbp,rax
    0x2116985: mov    rdi,rbx
    0x2116988: call   1e50360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::end() const@plt>
    0x211698d: mov    rbx,rax
    0x2116990: cmp    rbp,rbx
    0x2116993: je     21169df
    0x2116995: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21169a0: mov    r13,QWORD PTR [rbp+0x0]
    0x21169a4: mov    rdi,r13
    0x21169a7: call   1f3e4f0 <GameCore::Definition::Governor::GetCollectionIndex() const@plt>
    0x21169ac: mov    rdi,r12
    0x21169af: mov    esi,eax
    0x21169b1: mov    edx,r15d
    0x21169b4: call   1f66e50 <GameCore::Player::Governors::CanEverEarnPromotion(GameCore::GovernorTypes, GameCore::GovernorPromotionTypes) const@plt>
    0x21169b9: test   al,al
    0x21169bb: je     21169d6
    0x21169bd: mov    rdi,r13
    0x21169c0: call   1f3e4f0 <GameCore::Definition::Governor::GetCollectionIndex() const@plt>
    0x21169c5: mov    DWORD PTR [rsp+0x4],eax
    0x21169c9: mov    rdi,r14
    0x21169cc: lea    rsi,[rsp+0x4]
    0x21169d1: call   1f84d80 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::push_back(GameCore::GovernorTypes&&)@plt>
    0x21169d6: add    rbp,0x8
    0x21169da: cmp    rbx,rbp
    0x21169dd: jne    21169a0
    0x21169df: add    rsp,0x8
    0x21169e3: pop    rbx
    0x21169e4: pop    r12
    0x21169e6: pop    r13
    0x21169e8: pop    r14
    0x21169ea: pop    r15
    0x21169ec: pop    rbp
    0x21169ed: ret
    */
    xp2::unimplemented(0x2116940);
}

// XP2 pending 0x21169f0
void GovernorPromotionAnalysis::Evaluate() {
    /* XP2 assembly
    0x21169f0: push   rbp
    0x21169f1: push   r15
    0x21169f3: push   r14
    0x21169f5: push   r13
    0x21169f7: push   r12
    0x21169f9: push   rbx
    0x21169fa: sub    rsp,0x28
    0x21169fe: mov    rbx,rdi
    0x2116a01: cmp    DWORD PTR [rbx+0x8],0xffffffff
    0x2116a05: je     2116ab2
    0x2116a0b: mov    rdi,QWORD PTR [rbx]
    0x2116a0e: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2116a13: lea    r14,[rsp+0x20]
    0x2116a18: mov    rdi,r14
    0x2116a1b: mov    rsi,rax
    0x2116a1e: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2116a23: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2116a28: mov    rdi,rax
    0x2116a2b: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2116a30: mov    rdi,rax
    0x2116a33: call   1ef3d30 <GameCore::AI::GlobalAi::GetGovernorPromotionModifierAnalyzers() const@plt>
    0x2116a38: mov    r15,rax
    0x2116a3b: mov    r13d,DWORD PTR [rbx+0x8]
    0x2116a3f: lea    r12,[rsp+0x10]
    0x2116a44: mov    rdi,r12
    0x2116a47: mov    rsi,r14
    0x2116a4a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2116a4f: mov    r14,QWORD PTR [rbx]
    0x2116a52: movsxd rsi,DWORD PTR [rbx+0x8]
    0x2116a56: mov    rdi,r15
    0x2116a59: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2116a5e: mov    QWORD PTR [rsp],rax
    0x2116a62: lea    rbp,[rsp+0x18]
    0x2116a67: xor    ecx,ecx
    0x2116a69: mov    r8d,0x64
    0x2116a6f: mov    esi,r13d
    0x2116a72: mov    rdi,rbp
    0x2116a75: mov    rdx,r12
    0x2116a78: mov    r9,r14
    0x2116a7b: call   1e1e660 <GameCore::AI::ValueManager::Value(GameCore::GovernorPromotionTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x2116a80: lea    r14,[rsp+0x8]
    0x2116a85: mov    esi,0xa
    0x2116a8a: mov    rdi,r14
    0x2116a8d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2116a92: mov    rdi,rbp
    0x2116a95: mov    rsi,r14
    0x2116a98: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2116a9d: test   al,al
    0x2116a9f: cmovne rbp,r14
    0x2116aa3: add    rbx,0x30
    0x2116aa7: mov    rdi,rbx
    0x2116aaa: mov    rsi,rbp
    0x2116aad: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2116ab2: add    rsp,0x28
    0x2116ab6: pop    rbx
    0x2116ab7: pop    r12
    0x2116ab9: pop    r13
    0x2116abb: pop    r14
    0x2116abd: pop    r15
    0x2116abf: pop    rbp
    0x2116ac0: ret
    */
    xp2::unimplemented(0x21169f0);
}

// XP2 pending 0x2118030
bool GovernorPromotionAnalysis::HasGovernor(GameCore::GovernorTypes eGovernor) const {
    /* XP2 assembly
    0x2118030: push   rbp
    0x2118031: push   r14
    0x2118033: push   rbx
    0x2118034: mov    ebp,esi
    0x2118036: mov    r14,rdi
    0x2118039: add    r14,0x10
    0x211803d: mov    rdi,r14
    0x2118040: call   1e9a930 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::begin() const@plt>
    0x2118045: mov    rbx,rax
    0x2118048: mov    rdi,r14
    0x211804b: call   1e8f0c0 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::end() const@plt>
    0x2118050: cmp    rbx,rax
    0x2118053: je     211806d
    0x2118055: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2118060: cmp    DWORD PTR [rbx],ebp
    0x2118062: je     2118071
    0x2118064: add    rbx,0x4
    0x2118068: cmp    rax,rbx
    0x211806b: jne    2118060
    0x211806d: xor    eax,eax
    0x211806f: jmp    2118073
    0x2118071: mov    al,0x1
    0x2118073: pop    rbx
    0x2118074: pop    r14
    0x2118076: pop    rbp
    0x2118077: ret
    */
    xp2::unimplemented(0x2118030);
}

// XP2 pending 0x2119370
GameCore::FixedPoint GovernorPromotionAnalysis::Value() const {
    /* XP2 assembly
    0x2119370: push   rbx
    0x2119371: mov    rbx,rdi
    0x2119374: add    rsi,0x30
    0x2119378: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x211937d: mov    rax,rbx
    0x2119380: pop    rbx
    0x2119381: ret
    */
    xp2::unimplemented(0x2119370);
}

// XP2 pending 0x211a090
GameCore::AI::GovernorPromotionAnalysis & GovernorPromotionAnalysis::operator=(GameCore::AI::GovernorPromotionAnalysis &&) {
    /* XP2 assembly
    0x211a090: push   r14
    0x211a092: push   rbx
    0x211a093: push   rax
    0x211a094: mov    rbx,rsi
    0x211a097: mov    r14,rdi
    0x211a09a: mov    eax,DWORD PTR [rbx+0x8]
    0x211a09d: mov    DWORD PTR [r14+0x8],eax
    0x211a0a1: mov    rax,QWORD PTR [rbx]
    0x211a0a4: mov    QWORD PTR [r14],rax
    0x211a0a7: lea    rdi,[r14+0x10]
    0x211a0ab: lea    rsi,[rbx+0x10]
    0x211a0af: call   1e9f650 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::operator=(eastl::vector<GameCore::GovernorTypes, eastl::allocator>&&)@plt>
    0x211a0b4: lea    rdi,[r14+0x30]
    0x211a0b8: add    rbx,0x30
    0x211a0bc: mov    rsi,rbx
    0x211a0bf: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x211a0c4: mov    rax,r14
    0x211a0c7: add    rsp,0x8
    0x211a0cb: pop    rbx
    0x211a0cc: pop    r14
    0x211a0ce: ret
    */
    xp2::unimplemented(0x211a090);
}

// XP2 pending 0x211a0d0
GovernorPromotionAnalysis::~GovernorPromotionAnalysis() {
    /* XP2 assembly
    0x211a0d0: add    rdi,0x10
    0x211a0d4: jmp    1e8b640 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x211a0d0);
}

// XP2 pending 0x211a520
GovernorPromotionAnalysis::GovernorPromotionAnalysis(GameCore::AI::GovernorPromotionAnalysis &&) {
    /* XP2 assembly
    0x211a520: push   r15
    0x211a522: push   r14
    0x211a524: push   rbx
    0x211a525: mov    r15,rsi
    0x211a528: mov    rbx,rdi
    0x211a52b: mov    eax,DWORD PTR [r15+0x8]
    0x211a52f: mov    DWORD PTR [rbx+0x8],eax
    0x211a532: mov    rax,QWORD PTR [r15]
    0x211a535: mov    QWORD PTR [rbx],rax
    0x211a538: lea    r14,[rbx+0x10]
    0x211a53c: lea    rsi,[r15+0x10]
    0x211a540: mov    rdi,r14
    0x211a543: call   1e65780 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::vector(eastl::vector<GameCore::GovernorTypes, eastl::allocator>&&)@plt>
    0x211a548: add    rbx,0x30
    0x211a54c: add    r15,0x30
    0x211a550: mov    rdi,rbx
    0x211a553: mov    rsi,r15
    0x211a556: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x211a55b: pop    rbx
    0x211a55c: pop    r14
    0x211a55e: pop    r15
    0x211a560: ret
    0x211a561: mov    rbx,rax
    0x211a564: mov    rdi,r14
    0x211a567: call   1e8b640 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::~vector()@plt>
    0x211a56c: mov    rdi,rbx
    0x211a56f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x211a520);
}

// XP2 pending 0x211a690
GameCore::AI::GovernorPromotionAnalysis & GovernorPromotionAnalysis::operator=(const GameCore::AI::GovernorPromotionAnalysis &) {
    /* XP2 assembly
    0x211a690: push   r14
    0x211a692: push   rbx
    0x211a693: push   rax
    0x211a694: mov    rbx,rsi
    0x211a697: mov    r14,rdi
    0x211a69a: mov    eax,DWORD PTR [rbx+0x8]
    0x211a69d: mov    DWORD PTR [r14+0x8],eax
    0x211a6a1: mov    rax,QWORD PTR [rbx]
    0x211a6a4: mov    QWORD PTR [r14],rax
    0x211a6a7: lea    rdi,[r14+0x10]
    0x211a6ab: lea    rsi,[rbx+0x10]
    0x211a6af: call   1e4adf0 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::operator=(eastl::vector<GameCore::GovernorTypes, eastl::allocator> const&)@plt>
    0x211a6b4: lea    rdi,[r14+0x30]
    0x211a6b8: add    rbx,0x30
    0x211a6bc: mov    rsi,rbx
    0x211a6bf: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x211a6c4: mov    rax,r14
    0x211a6c7: add    rsp,0x8
    0x211a6cb: pop    rbx
    0x211a6cc: pop    r14
    0x211a6ce: ret
    */
    xp2::unimplemented(0x211a690);
}

// XP2 pending 0x211a6d0
GovernorPromotionAnalysis::GovernorPromotionAnalysis(const GameCore::AI::GovernorPromotionAnalysis &) {
    /* XP2 assembly
    0x211a6d0: push   r15
    0x211a6d2: push   r14
    0x211a6d4: push   rbx
    0x211a6d5: mov    r15,rsi
    0x211a6d8: mov    rbx,rdi
    0x211a6db: mov    eax,DWORD PTR [r15+0x8]
    0x211a6df: mov    DWORD PTR [rbx+0x8],eax
    0x211a6e2: mov    rax,QWORD PTR [r15]
    0x211a6e5: mov    QWORD PTR [rbx],rax
    0x211a6e8: lea    r14,[rbx+0x10]
    0x211a6ec: lea    rsi,[r15+0x10]
    0x211a6f0: mov    rdi,r14
    0x211a6f3: call   1e418b0 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::vector(eastl::vector<GameCore::GovernorTypes, eastl::allocator> const&)@plt>
    0x211a6f8: add    rbx,0x30
    0x211a6fc: add    r15,0x30
    0x211a700: mov    rdi,rbx
    0x211a703: mov    rsi,r15
    0x211a706: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x211a70b: pop    rbx
    0x211a70c: pop    r14
    0x211a70e: pop    r15
    0x211a710: ret
    0x211a711: mov    rbx,rax
    0x211a714: mov    rdi,r14
    0x211a717: call   1e8b640 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::~vector()@plt>
    0x211a71c: mov    rdi,rbx
    0x211a71f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x211a6d0);
}

} // namespace xp2::GameCore::AI
