#include "xp2/GameCore/AI/DiplomaticActionHandler.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x206d990
bool DiplomaticActionHandler::IsInitialized() const {
    /* XP2 assembly
    0x206d990: cmp    DWORD PTR [rdi+0x10],0xffffffff
    0x206d994: je     206d99e
    0x206d996: cmp    DWORD PTR [rdi+0x14],0xffffffff
    0x206d99a: setne  al
    0x206d99d: ret
    0x206d99e: xor    eax,eax
    0x206d9a0: ret
    */
    xp2::unimplemented(0x206d990);
}

// XP2 pending 0x206de30
GameCore::PlayerTypes DiplomaticActionHandler::GetOpponent() const {
    /* XP2 assembly
    0x206de30: mov    eax,DWORD PTR [rdi+0x14]
    0x206de33: ret
    */
    xp2::unimplemented(0x206de30);
}

// XP2 pending 0x206f960
void DiplomaticActionHandler::ClearAction(GameCore::AI::DiplomaticActions action) {
    /* XP2 assembly
    0x206f960: push   rbp
    0x206f961: push   rbx
    0x206f962: push   rax
    0x206f963: mov    ebp,esi
    0x206f965: mov    rbx,rdi
    0x206f968: lea    rdi,[rbx+0x48]
    0x206f96c: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x206f971: xor    esi,esi
    0x206f973: mov    rdi,rax
    0x206f976: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x206f97b: add    rbx,0x68
    0x206f97f: mov    rdi,rbx
    0x206f982: mov    esi,ebp
    0x206f984: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x206f989: xor    esi,esi
    0x206f98b: mov    rdi,rax
    0x206f98e: add    rsp,0x8
    0x206f992: pop    rbx
    0x206f993: pop    rbp
    0x206f994: jmp    1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    */
    xp2::unimplemented(0x206f960);
}

// XP2 pending 0x20840e0
void DiplomaticActionHandler::Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent) {
    /* XP2 assembly
    0x20840e0: push   rbp
    0x20840e1: push   r15
    0x20840e3: push   r14
    0x20840e5: push   rbx
    0x20840e6: sub    rsp,0x18
    0x20840ea: mov    ebx,edx
    0x20840ec: mov    ebp,esi
    0x20840ee: mov    r14,rdi
    0x20840f1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20840f6: mov    rdi,rax
    0x20840f9: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20840fe: mov    rdi,rax
    0x2084101: call   1e46600 <GameCore::AI::GlobalAi::GetDiplomaticActionEvaluators()@plt>
    0x2084106: mov    QWORD PTR [r14+0x8],rax
    0x208410a: mov    DWORD PTR [r14+0x10],ebp
    0x208410e: mov    DWORD PTR [r14+0x14],ebx
    0x2084112: cmp    BYTE PTR [r14],0x0
    0x2084116: jne    2084179
    0x2084118: lea    rbx,[r14+0x48]
    0x208411c: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084121: mov    rdi,rax
    0x2084124: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084129: mov    ebp,eax
    0x208412b: lea    r15,[rsp+0x10]
    0x2084130: xor    esi,esi
    0x2084132: mov    rdi,r15
    0x2084135: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208413a: mov    rdi,rbx
    0x208413d: mov    esi,ebp
    0x208413f: mov    rdx,r15
    0x2084142: call   1f1e530 <eastl::vector<FixedPointT<8u>, eastl::allocator>::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2084147: lea    rbx,[r14+0x68]
    0x208414b: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084150: mov    rdi,rax
    0x2084153: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084158: mov    ebp,eax
    0x208415a: lea    r15,[rsp+0x8]
    0x208415f: mov    esi,0x3e8
    0x2084164: mov    rdi,r15
    0x2084167: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208416c: mov    rdi,rbx
    0x208416f: mov    esi,ebp
    0x2084171: mov    rdx,r15
    0x2084174: call   1f1e530 <eastl::vector<FixedPointT<8u>, eastl::allocator>::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2084179: lea    rbx,[r14+0x28]
    0x208417d: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084182: mov    rdi,rax
    0x2084185: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x208418a: mov    rdi,rbx
    0x208418d: mov    esi,eax
    0x208418f: call   1e18570 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::resize(unsigned int)@plt>
    0x2084194: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084199: mov    rdi,rax
    0x208419c: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x20841a1: test   eax,eax
    0x20841a3: je     20841db
    0x20841a5: xor    ebp,ebp
    0x20841a7: nop    WORD PTR [rax+rax*1+0x0]
    0x20841b0: mov    rdi,rbx
    0x20841b3: mov    esi,ebp
    0x20841b5: call   1f05e20 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::operator[](unsigned int)@plt>
    0x20841ba: mov    rdi,rax
    0x20841bd: mov    rsi,r14
    0x20841c0: mov    edx,ebp
    0x20841c2: call   1e3c6c0 <GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator::Initialize(GameCore::AI::DiplomaticActionHandler*, GameCore::AI::DiplomaticActions)@plt>
    0x20841c7: add    ebp,0x1
    0x20841ca: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x20841cf: mov    rdi,rax
    0x20841d2: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x20841d7: cmp    ebp,eax
    0x20841d9: jb     20841b0
    0x20841db: mov    BYTE PTR [r14],0x1
    0x20841df: add    rsp,0x18
    0x20841e3: pop    rbx
    0x20841e4: pop    r14
    0x20841e6: pop    r15
    0x20841e8: pop    rbp
    0x20841e9: ret
    */
    xp2::unimplemented(0x20840e0);
}

// XP2 pending 0x2084330
xp2::Type<"AutoVariableString"> DiplomaticActionHandler::toString() const {
    /* XP2 assembly
    0x2084330: push   rbp
    0x2084331: push   r15
    0x2084333: push   r14
    0x2084335: push   r12
    0x2084337: push   rbx
    0x2084338: sub    rsp,0x10
    0x208433c: mov    rbx,rsi
    0x208433f: mov    r14,rdi
    0x2084342: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2084347: mov    esi,0x80
    0x208434c: mov    rdi,r14
    0x208434f: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2084354: mov    r15d,DWORD PTR [rbx+0x10]
    0x2084358: mov    r12d,DWORD PTR [rbx+0x14]
    0x208435c: movzx  ebp,BYTE PTR [rbx]
    0x208435f: lea    rdi,[rbx+0x18]
    0x2084363: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2084368: cvtss2sd xmm0,xmm0
    0x208436c: movsd  QWORD PTR [rsp+0x8],xmm0
    0x2084372: lea    rdi,[rbx+0x1c]
    0x2084376: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x208437b: cvtss2sd xmm0,xmm0
    0x208437f: movsd  QWORD PTR [rsp],xmm0
    0x2084384: lea    rdi,[rbx+0x20]
    0x2084388: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x208438d: cvtss2sd xmm2,xmm0
    0x2084391: lea    rsi,[rip+0xd81fd3]        # 2e0636b <typeinfo name for GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))::{lambda(GameCore::PlayerTypes, int, int)#1}+0x7b>
    0x2084398: mov    al,0x3
    0x208439a: mov    rdi,r14
    0x208439d: mov    edx,r15d
    0x20843a0: mov    ecx,r12d
    0x20843a3: mov    r8d,ebp
    0x20843a6: movsd  xmm0,QWORD PTR [rsp+0x8]
    0x20843ac: movsd  xmm1,QWORD PTR [rsp]
    0x20843b1: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x20843b6: lea    rsi,[rbx+0x48]
    0x20843ba: mov    rdi,r14
    0x20843bd: call   1fad7e0 <AutoVariableString& operator<< <FixedPointT<8u>, eastl::allocator>(AutoVariableString&, eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20843c2: lea    rsi,[rip+0xd81ffa]        # 2e063c3 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))::{lambda(GameCore::PlayerTypes, int, int)#1}+0xd3>
    0x20843c9: mov    rdi,r14
    0x20843cc: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x20843d1: add    rbx,0x68
    0x20843d5: mov    rdi,r14
    0x20843d8: mov    rsi,rbx
    0x20843db: call   1fad7e0 <AutoVariableString& operator<< <FixedPointT<8u>, eastl::allocator>(AutoVariableString&, eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20843e0: mov    rax,r14
    0x20843e3: add    rsp,0x10
    0x20843e7: pop    rbx
    0x20843e8: pop    r12
    0x20843ea: pop    r14
    0x20843ec: pop    r15
    0x20843ee: pop    rbp
    0x20843ef: ret
    0x20843f0: mov    rbx,rax
    0x20843f3: mov    rdi,r14
    0x20843f6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20843fb: mov    rdi,rbx
    0x20843fe: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2084330);
}

// XP2 pending 0x2085820
DiplomaticActionHandler::DiplomaticActionHandler() {
    /* XP2 assembly
    0x2085820: push   r15
    0x2085822: push   r14
    0x2085824: push   rbx
    0x2085825: mov    rbx,rdi
    0x2085828: mov    BYTE PTR [rbx],0x0
    0x208582b: mov    QWORD PTR [rbx+0x8],0x0
    0x2085833: mov    QWORD PTR [rbx+0x10],0xffffffffffffffff
    0x208583b: lea    rdi,[rbx+0x18]
    0x208583f: xor    esi,esi
    0x2085841: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085846: lea    rdi,[rbx+0x1c]
    0x208584a: xor    esi,esi
    0x208584c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085851: lea    rdi,[rbx+0x20]
    0x2085855: xor    esi,esi
    0x2085857: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208585c: lea    r14,[rbx+0x28]
    0x2085860: mov    rdi,r14
    0x2085863: call   1f4b340 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::vector()@plt>
    0x2085868: lea    r15,[rbx+0x48]
    0x208586c: mov    rdi,r15
    0x208586f: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x2085874: add    rbx,0x68
    0x2085878: mov    rdi,rbx
    0x208587b: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x2085880: pop    rbx
    0x2085881: pop    r14
    0x2085883: pop    r15
    0x2085885: ret
    0x2085886: mov    rbx,rax
    0x2085889: mov    rdi,r15
    0x208588c: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2085891: jmp    2085896
    0x2085893: mov    rbx,rax
    0x2085896: mov    rdi,r14
    0x2085899: call   1f95940 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::~vector()@plt>
    0x208589e: mov    rdi,rbx
    0x20858a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2085820);
}

// XP2 pending 0x20858b0
DiplomaticActionHandler::~DiplomaticActionHandler() {
    /* XP2 assembly
    0x20858b0: push   rbx
    0x20858b1: mov    rbx,rdi
    0x20858b4: lea    rdi,[rbx+0x68]
    0x20858b8: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20858bd: lea    rdi,[rbx+0x48]
    0x20858c1: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20858c6: add    rbx,0x28
    0x20858ca: mov    rdi,rbx
    0x20858cd: pop    rbx
    0x20858ce: jmp    1f95940 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x20858b0);
}

// XP2 pending 0x20858e0
DiplomaticActionHandler::DiplomaticActionHandler(GameCore::AI::DiplomaticActionHandler && rhs) {
    /* XP2 assembly
    0x20858e0: push   r15
    0x20858e2: push   r14
    0x20858e4: push   r13
    0x20858e6: push   r12
    0x20858e8: push   rbx
    0x20858e9: mov    rbx,rdi
    0x20858ec: mov    BYTE PTR [rbx],0x0
    0x20858ef: mov    r15,rsi
    0x20858f2: mov    QWORD PTR [rbx+0x8],0x0
    0x20858fa: mov    QWORD PTR [rbx+0x10],0xffffffffffffffff
    0x2085902: lea    rdi,[rbx+0x18]
    0x2085906: xor    esi,esi
    0x2085908: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208590d: lea    rdi,[rbx+0x1c]
    0x2085911: xor    esi,esi
    0x2085913: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085918: lea    rdi,[rbx+0x20]
    0x208591c: xor    esi,esi
    0x208591e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085923: lea    r14,[rbx+0x28]
    0x2085927: mov    rdi,r14
    0x208592a: call   1f4b340 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::vector()@plt>
    0x208592f: lea    r12,[rbx+0x48]
    0x2085933: mov    rdi,r12
    0x2085936: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x208593b: lea    r13,[rbx+0x68]
    0x208593f: mov    rdi,r13
    0x2085942: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x2085947: mov    rdi,rbx
    0x208594a: mov    rsi,r15
    0x208594d: call   1e36dc0 <GameCore::AI::DiplomaticActionHandler::operator=(GameCore::AI::DiplomaticActionHandler&&)@plt>
    0x2085952: pop    rbx
    0x2085953: pop    r12
    0x2085955: pop    r13
    0x2085957: pop    r14
    0x2085959: pop    r15
    0x208595b: ret
    0x208595c: mov    rbx,rax
    0x208595f: mov    rdi,r13
    0x2085962: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2085967: jmp    208596c
    0x2085969: mov    rbx,rax
    0x208596c: mov    rdi,r12
    0x208596f: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2085974: jmp    2085979
    0x2085976: mov    rbx,rax
    0x2085979: mov    rdi,r14
    0x208597c: call   1f95940 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::~vector()@plt>
    0x2085981: mov    rdi,rbx
    0x2085984: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20858e0);
}

// XP2 pending 0x2085990
GameCore::AI::DiplomaticActionHandler & DiplomaticActionHandler::operator=(GameCore::AI::DiplomaticActionHandler && rhs) {
    /* XP2 assembly
    0x2085990: push   r15
    0x2085992: push   r14
    0x2085994: push   r13
    0x2085996: push   r12
    0x2085998: push   rbx
    0x2085999: sub    rsp,0x20
    0x208599d: mov    rbx,rsi
    0x20859a0: mov    r14,rdi
    0x20859a3: mov    al,BYTE PTR [r14]
    0x20859a6: mov    cl,BYTE PTR [rbx]
    0x20859a8: mov    BYTE PTR [r14],cl
    0x20859ab: mov    BYTE PTR [rbx],al
    0x20859ad: mov    rax,QWORD PTR [r14+0x8]
    0x20859b1: mov    rcx,QWORD PTR [rbx+0x8]
    0x20859b5: mov    QWORD PTR [r14+0x8],rcx
    0x20859b9: mov    QWORD PTR [rbx+0x8],rax
    0x20859bd: mov    eax,DWORD PTR [r14+0x10]
    0x20859c1: mov    ecx,DWORD PTR [rbx+0x10]
    0x20859c4: mov    DWORD PTR [r14+0x10],ecx
    0x20859c8: mov    DWORD PTR [rbx+0x10],eax
    0x20859cb: mov    eax,DWORD PTR [r14+0x14]
    0x20859cf: mov    ecx,DWORD PTR [rbx+0x14]
    0x20859d2: mov    DWORD PTR [r14+0x14],ecx
    0x20859d6: mov    DWORD PTR [rbx+0x14],eax
    0x20859d9: lea    r15,[r14+0x18]
    0x20859dd: lea    r12,[rbx+0x18]
    0x20859e1: lea    r13,[rsp+0x10]
    0x20859e6: mov    rdi,r13
    0x20859e9: mov    rsi,r15
    0x20859ec: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20859f1: mov    rdi,r15
    0x20859f4: mov    rsi,r12
    0x20859f7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20859fc: mov    rdi,r12
    0x20859ff: mov    rsi,r13
    0x2085a02: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a07: lea    r15,[r14+0x1c]
    0x2085a0b: lea    r12,[rbx+0x1c]
    0x2085a0f: lea    r13,[rsp+0x18]
    0x2085a14: mov    rdi,r13
    0x2085a17: mov    rsi,r15
    0x2085a1a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085a1f: mov    rdi,r15
    0x2085a22: mov    rsi,r12
    0x2085a25: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a2a: mov    rdi,r12
    0x2085a2d: mov    rsi,r13
    0x2085a30: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a35: lea    r15,[r14+0x20]
    0x2085a39: lea    r12,[rbx+0x20]
    0x2085a3d: lea    r13,[rsp+0x8]
    0x2085a42: mov    rdi,r13
    0x2085a45: mov    rsi,r15
    0x2085a48: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085a4d: mov    rdi,r15
    0x2085a50: mov    rsi,r12
    0x2085a53: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a58: mov    rdi,r12
    0x2085a5b: mov    rsi,r13
    0x2085a5e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a63: lea    rdi,[r14+0x28]
    0x2085a67: lea    rsi,[rbx+0x28]
    0x2085a6b: call   1e86c50 <void eastl::swap<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>(eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>&, eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>&)@plt>
    0x2085a70: lea    rdi,[r14+0x48]
    0x2085a74: lea    rsi,[rbx+0x48]
    0x2085a78: call   1fb7e60 <void eastl::swap<FixedPointT<8u>, eastl::allocator>(eastl::vector<FixedPointT<8u>, eastl::allocator>&, eastl::vector<FixedPointT<8u>, eastl::allocator>&)@plt>
    0x2085a7d: lea    rdi,[r14+0x68]
    0x2085a81: add    rbx,0x68
    0x2085a85: mov    rsi,rbx
    0x2085a88: call   1fb7e60 <void eastl::swap<FixedPointT<8u>, eastl::allocator>(eastl::vector<FixedPointT<8u>, eastl::allocator>&, eastl::vector<FixedPointT<8u>, eastl::allocator>&)@plt>
    0x2085a8d: mov    rax,r14
    0x2085a90: add    rsp,0x20
    0x2085a94: pop    rbx
    0x2085a95: pop    r12
    0x2085a97: pop    r13
    0x2085a99: pop    r14
    0x2085a9b: pop    r15
    0x2085a9d: ret
    */
    xp2::unimplemented(0x2085990);
}

// XP2 pending 0x2085ab0
void DiplomaticActionHandler::Uninitialize() {
    /* XP2 assembly
    0x2085ab0: mov    BYTE PTR [rdi],0x0
    0x2085ab3: mov    QWORD PTR [rdi+0x8],0x0
    0x2085abb: mov    QWORD PTR [rdi+0x10],0xffffffffffffffff
    0x2085ac3: add    rdi,0x28
    0x2085ac7: jmp    1f19eb0 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::clear()@plt>
    */
    xp2::unimplemented(0x2085ab0);
}

// XP2 pending 0x2085ad0
void DiplomaticActionHandler::Execute(const uint32_t nThreadID) {
    /* XP2 assembly
    0x2085ad0: push   r15
    0x2085ad2: push   r14
    0x2085ad4: push   r12
    0x2085ad6: push   rbx
    0x2085ad7: sub    rsp,0x28
    0x2085adb: mov    r15,rdi
    0x2085ade: mov    edi,DWORD PTR [r15+0x10]
    0x2085ae2: cmp    edi,0xffffffff
    0x2085ae5: je     2085bf1
    0x2085aeb: cmp    DWORD PTR [r15+0x14],0xffffffff
    0x2085af0: je     2085bf1
    0x2085af6: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2085afb: mov    r14,rax
    0x2085afe: mov    rdi,r14
    0x2085b01: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2085b06: lea    rbx,[rsp+0x20]
    0x2085b0b: mov    rdi,rbx
    0x2085b0e: mov    rsi,rax
    0x2085b11: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2085b16: mov    r8d,DWORD PTR [r15+0x14]
    0x2085b1a: lea    r12,[rsp+0x8]
    0x2085b1f: xor    edx,edx
    0x2085b21: mov    rdi,r12
    0x2085b24: mov    rsi,rbx
    0x2085b27: mov    rcx,r14
    0x2085b2a: call   1ebee00 <GameCore::AI::ValueManager::AllianceValue(FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)@plt>
    0x2085b2f: lea    rdi,[r15+0x18]
    0x2085b33: mov    rsi,r12
    0x2085b36: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085b3b: mov    rdi,r14
    0x2085b3e: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2085b43: lea    rbx,[rsp+0x18]
    0x2085b48: mov    rdi,rbx
    0x2085b4b: mov    rsi,rax
    0x2085b4e: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2085b53: mov    r8d,DWORD PTR [r15+0x14]
    0x2085b57: lea    r12,[rsp+0x8]
    0x2085b5c: xor    edx,edx
    0x2085b5e: mov    rdi,r12
    0x2085b61: mov    rsi,rbx
    0x2085b64: mov    rcx,r14
    0x2085b67: call   1e7f670 <GameCore::AI::ValueManager::WarValue(FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)@plt>
    0x2085b6c: lea    rdi,[r15+0x1c]
    0x2085b70: mov    rsi,r12
    0x2085b73: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085b78: mov    rdi,r14
    0x2085b7b: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2085b80: lea    rbx,[rsp+0x10]
    0x2085b85: mov    rdi,rbx
    0x2085b88: mov    rsi,rax
    0x2085b8b: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2085b90: mov    r8d,DWORD PTR [r15+0x14]
    0x2085b94: lea    r12,[rsp+0x8]
    0x2085b99: xor    edx,edx
    0x2085b9b: mov    rdi,r12
    0x2085b9e: mov    rsi,rbx
    0x2085ba1: mov    rcx,r14
    0x2085ba4: call   1fa0ef0 <GameCore::AI::ValueManager::WarCost(FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)@plt>
    0x2085ba9: lea    rdi,[r15+0x20]
    0x2085bad: mov    rsi,r12
    0x2085bb0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085bb5: add    r15,0x28
    0x2085bb9: mov    rdi,r15
    0x2085bbc: call   1e45cb0 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::begin()@plt>
    0x2085bc1: mov    rbx,rax
    0x2085bc4: mov    rdi,r15
    0x2085bc7: call   1f92880 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::end()@plt>
    0x2085bcc: mov    r14,rax
    0x2085bcf: cmp    rbx,r14
    0x2085bd2: je     2085bf1
    0x2085bd4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2085be0: mov    rdi,rbx
    0x2085be3: call   1e7fa40 <GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator::Evaluate()@plt>
    0x2085be8: add    rbx,0x10
    0x2085bec: cmp    r14,rbx
    0x2085bef: jne    2085be0
    0x2085bf1: add    rsp,0x28
    0x2085bf5: pop    rbx
    0x2085bf6: pop    r12
    0x2085bf8: pop    r14
    0x2085bfa: pop    r15
    0x2085bfc: ret
    */
    xp2::unimplemented(0x2085ad0);
}

// XP2 pending 0x2085cc0
void DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value) {
    /* XP2 assembly
    0x2085cc0: push   rbp
    0x2085cc1: push   r15
    0x2085cc3: push   r14
    0x2085cc5: push   rbx
    0x2085cc6: sub    rsp,0x58
    0x2085cca: mov    r14,rdx
    0x2085ccd: mov    ebp,esi
    0x2085ccf: mov    r15,rdi
    0x2085cd2: lea    rbx,[r15+0x48]
    0x2085cd6: mov    rdi,rbx
    0x2085cd9: call   1f9c750 <eastl::vector<FixedPointT<8u>, eastl::allocator>::size() const@plt>
    0x2085cde: test   ebp,ebp
    0x2085ce0: js     2085cfb
    0x2085ce2: cmp    eax,ebp
    0x2085ce4: jle    2085cfb
    0x2085ce6: mov    rdi,rbx
    0x2085ce9: mov    esi,ebp
    0x2085ceb: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x2085cf0: mov    rdi,rax
    0x2085cf3: mov    rsi,r14
    0x2085cf6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2085cfb: mov    rax,QWORD PTR [rip+0x1a865de]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x2085d02: cmp    DWORD PTR [rax],ebp
    0x2085d04: jne    2085eaa
    0x2085d0a: mov    rax,QWORD PTR [rip+0x1a8daff]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x2085d11: mov    ebx,DWORD PTR [rax]
    0x2085d13: lea    rbp,[rsp+0x50]
    0x2085d18: mov    rdi,rbp
    0x2085d1b: mov    rsi,r14
    0x2085d1e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085d23: mov    rdi,r15
    0x2085d26: mov    esi,ebx
    0x2085d28: mov    rdx,rbp
    0x2085d2b: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085d30: mov    rax,QWORD PTR [rip+0x1a8e521]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x2085d37: mov    ebx,DWORD PTR [rax]
    0x2085d39: lea    rbp,[rsp+0x48]
    0x2085d3e: mov    rdi,rbp
    0x2085d41: mov    rsi,r14
    0x2085d44: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085d49: mov    rdi,r15
    0x2085d4c: mov    esi,ebx
    0x2085d4e: mov    rdx,rbp
    0x2085d51: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085d56: mov    rax,QWORD PTR [rip+0x1a89d93]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x2085d5d: mov    ebx,DWORD PTR [rax]
    0x2085d5f: lea    rbp,[rsp+0x40]
    0x2085d64: mov    rdi,rbp
    0x2085d67: mov    rsi,r14
    0x2085d6a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085d6f: mov    rdi,r15
    0x2085d72: mov    esi,ebx
    0x2085d74: mov    rdx,rbp
    0x2085d77: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085d7c: mov    rax,QWORD PTR [rip+0x1a9c0ed]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x2085d83: mov    ebx,DWORD PTR [rax]
    0x2085d85: lea    rbp,[rsp+0x38]
    0x2085d8a: mov    rdi,rbp
    0x2085d8d: mov    rsi,r14
    0x2085d90: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085d95: mov    rdi,r15
    0x2085d98: mov    esi,ebx
    0x2085d9a: mov    rdx,rbp
    0x2085d9d: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085da2: mov    rax,QWORD PTR [rip+0x1a93627]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x2085da9: mov    ebx,DWORD PTR [rax]
    0x2085dab: lea    rbp,[rsp+0x30]
    0x2085db0: mov    rdi,rbp
    0x2085db3: mov    rsi,r14
    0x2085db6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085dbb: mov    rdi,r15
    0x2085dbe: mov    esi,ebx
    0x2085dc0: mov    rdx,rbp
    0x2085dc3: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085dc8: mov    rax,QWORD PTR [rip+0x1a84fe9]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x2085dcf: mov    ebx,DWORD PTR [rax]
    0x2085dd1: lea    rbp,[rsp+0x28]
    0x2085dd6: mov    rdi,rbp
    0x2085dd9: mov    rsi,r14
    0x2085ddc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085de1: mov    rdi,r15
    0x2085de4: mov    esi,ebx
    0x2085de6: mov    rdx,rbp
    0x2085de9: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085dee: mov    rax,QWORD PTR [rip+0x1a8ae03]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x2085df5: mov    ebx,DWORD PTR [rax]
    0x2085df7: lea    rbp,[rsp+0x20]
    0x2085dfc: mov    rdi,rbp
    0x2085dff: mov    rsi,r14
    0x2085e02: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085e07: mov    rdi,r15
    0x2085e0a: mov    esi,ebx
    0x2085e0c: mov    rdx,rbp
    0x2085e0f: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085e14: mov    rax,QWORD PTR [rip+0x1a80a6d]        # 3b06888 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV-0xfa140>
    0x2085e1b: mov    ebx,DWORD PTR [rax]
    0x2085e1d: lea    rbp,[rsp+0x18]
    0x2085e22: mov    rdi,rbp
    0x2085e25: mov    rsi,r14
    0x2085e28: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085e2d: mov    rdi,r15
    0x2085e30: mov    esi,ebx
    0x2085e32: mov    rdx,rbp
    0x2085e35: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085e3a: mov    rax,QWORD PTR [rip+0x1a80e5f]        # 3b06ca0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR-0xf9d4c>
    0x2085e41: mov    ebx,DWORD PTR [rax]
    0x2085e43: lea    rbp,[rsp+0x10]
    0x2085e48: mov    rdi,rbp
    0x2085e4b: mov    rsi,r14
    0x2085e4e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085e53: mov    rdi,r15
    0x2085e56: mov    esi,ebx
    0x2085e58: mov    rdx,rbp
    0x2085e5b: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085e60: mov    rax,QWORD PTR [rip+0x1a9b339]        # 3b211a0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION-0xdf850>
    0x2085e67: mov    ebx,DWORD PTR [rax]
    0x2085e69: lea    rbp,[rsp+0x8]
    0x2085e6e: mov    rdi,rbp
    0x2085e71: mov    rsi,r14
    0x2085e74: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085e79: mov    rdi,r15
    0x2085e7c: mov    esi,ebx
    0x2085e7e: mov    rdx,rbp
    0x2085e81: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085e86: mov    rax,QWORD PTR [rip+0x1a966d3]        # 3b1c560 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR-0xe4494>
    0x2085e8d: mov    ebx,DWORD PTR [rax]
    0x2085e8f: mov    rbp,rsp
    0x2085e92: mov    rdi,rbp
    0x2085e95: mov    rsi,r14
    0x2085e98: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085e9d: mov    rdi,r15
    0x2085ea0: mov    esi,ebx
    0x2085ea2: mov    rdx,rbp
    0x2085ea5: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085eaa: add    rsp,0x58
    0x2085eae: pop    rbx
    0x2085eaf: pop    r14
    0x2085eb1: pop    r15
    0x2085eb3: pop    rbp
    0x2085eb4: ret
    */
    xp2::unimplemented(0x2085cc0);
}

// XP2 pending 0x2085ec0
void DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value) {
    /* XP2 assembly
    0x2085ec0: push   rbp
    0x2085ec1: push   r15
    0x2085ec3: push   r14
    0x2085ec5: push   rbx
    0x2085ec6: sub    rsp,0x58
    0x2085eca: mov    r14,rdx
    0x2085ecd: mov    ebp,esi
    0x2085ecf: mov    r15,rdi
    0x2085ed2: lea    rbx,[r15+0x68]
    0x2085ed6: mov    rdi,rbx
    0x2085ed9: call   1f9c750 <eastl::vector<FixedPointT<8u>, eastl::allocator>::size() const@plt>
    0x2085ede: test   ebp,ebp
    0x2085ee0: js     2085efb
    0x2085ee2: cmp    eax,ebp
    0x2085ee4: jle    2085efb
    0x2085ee6: mov    rdi,rbx
    0x2085ee9: mov    esi,ebp
    0x2085eeb: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x2085ef0: mov    rdi,rax
    0x2085ef3: mov    rsi,r14
    0x2085ef6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2085efb: mov    rax,QWORD PTR [rip+0x1a863de]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x2085f02: cmp    DWORD PTR [rax],ebp
    0x2085f04: jne    20860aa
    0x2085f0a: mov    rax,QWORD PTR [rip+0x1a8d8ff]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x2085f11: mov    ebx,DWORD PTR [rax]
    0x2085f13: lea    rbp,[rsp+0x50]
    0x2085f18: mov    rdi,rbp
    0x2085f1b: mov    rsi,r14
    0x2085f1e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085f23: mov    rdi,r15
    0x2085f26: mov    esi,ebx
    0x2085f28: mov    rdx,rbp
    0x2085f2b: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085f30: mov    rax,QWORD PTR [rip+0x1a8e321]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x2085f37: mov    ebx,DWORD PTR [rax]
    0x2085f39: lea    rbp,[rsp+0x48]
    0x2085f3e: mov    rdi,rbp
    0x2085f41: mov    rsi,r14
    0x2085f44: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085f49: mov    rdi,r15
    0x2085f4c: mov    esi,ebx
    0x2085f4e: mov    rdx,rbp
    0x2085f51: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085f56: mov    rax,QWORD PTR [rip+0x1a89b93]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x2085f5d: mov    ebx,DWORD PTR [rax]
    0x2085f5f: lea    rbp,[rsp+0x40]
    0x2085f64: mov    rdi,rbp
    0x2085f67: mov    rsi,r14
    0x2085f6a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085f6f: mov    rdi,r15
    0x2085f72: mov    esi,ebx
    0x2085f74: mov    rdx,rbp
    0x2085f77: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085f7c: mov    rax,QWORD PTR [rip+0x1a9beed]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x2085f83: mov    ebx,DWORD PTR [rax]
    0x2085f85: lea    rbp,[rsp+0x38]
    0x2085f8a: mov    rdi,rbp
    0x2085f8d: mov    rsi,r14
    0x2085f90: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085f95: mov    rdi,r15
    0x2085f98: mov    esi,ebx
    0x2085f9a: mov    rdx,rbp
    0x2085f9d: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085fa2: mov    rax,QWORD PTR [rip+0x1a93427]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x2085fa9: mov    ebx,DWORD PTR [rax]
    0x2085fab: lea    rbp,[rsp+0x30]
    0x2085fb0: mov    rdi,rbp
    0x2085fb3: mov    rsi,r14
    0x2085fb6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085fbb: mov    rdi,r15
    0x2085fbe: mov    esi,ebx
    0x2085fc0: mov    rdx,rbp
    0x2085fc3: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085fc8: mov    rax,QWORD PTR [rip+0x1a84de9]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x2085fcf: mov    ebx,DWORD PTR [rax]
    0x2085fd1: lea    rbp,[rsp+0x28]
    0x2085fd6: mov    rdi,rbp
    0x2085fd9: mov    rsi,r14
    0x2085fdc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085fe1: mov    rdi,r15
    0x2085fe4: mov    esi,ebx
    0x2085fe6: mov    rdx,rbp
    0x2085fe9: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085fee: mov    rax,QWORD PTR [rip+0x1a8ac03]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x2085ff5: mov    ebx,DWORD PTR [rax]
    0x2085ff7: lea    rbp,[rsp+0x20]
    0x2085ffc: mov    rdi,rbp
    0x2085fff: mov    rsi,r14
    0x2086002: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2086007: mov    rdi,r15
    0x208600a: mov    esi,ebx
    0x208600c: mov    rdx,rbp
    0x208600f: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2086014: mov    rax,QWORD PTR [rip+0x1a8086d]        # 3b06888 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV-0xfa140>
    0x208601b: mov    ebx,DWORD PTR [rax]
    0x208601d: lea    rbp,[rsp+0x18]
    0x2086022: mov    rdi,rbp
    0x2086025: mov    rsi,r14
    0x2086028: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208602d: mov    rdi,r15
    0x2086030: mov    esi,ebx
    0x2086032: mov    rdx,rbp
    0x2086035: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x208603a: mov    rax,QWORD PTR [rip+0x1a80c5f]        # 3b06ca0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR-0xf9d4c>
    0x2086041: mov    ebx,DWORD PTR [rax]
    0x2086043: lea    rbp,[rsp+0x10]
    0x2086048: mov    rdi,rbp
    0x208604b: mov    rsi,r14
    0x208604e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2086053: mov    rdi,r15
    0x2086056: mov    esi,ebx
    0x2086058: mov    rdx,rbp
    0x208605b: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2086060: mov    rax,QWORD PTR [rip+0x1a9b139]        # 3b211a0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION-0xdf850>
    0x2086067: mov    ebx,DWORD PTR [rax]
    0x2086069: lea    rbp,[rsp+0x8]
    0x208606e: mov    rdi,rbp
    0x2086071: mov    rsi,r14
    0x2086074: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2086079: mov    rdi,r15
    0x208607c: mov    esi,ebx
    0x208607e: mov    rdx,rbp
    0x2086081: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2086086: mov    rax,QWORD PTR [rip+0x1a964d3]        # 3b1c560 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR-0xe4494>
    0x208608d: mov    ebx,DWORD PTR [rax]
    0x208608f: mov    rbp,rsp
    0x2086092: mov    rdi,rbp
    0x2086095: mov    rsi,r14
    0x2086098: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208609d: mov    rdi,r15
    0x20860a0: mov    esi,ebx
    0x20860a2: mov    rdx,rbp
    0x20860a5: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x20860aa: add    rsp,0x58
    0x20860ae: pop    rbx
    0x20860af: pop    r14
    0x20860b1: pop    r15
    0x20860b3: pop    rbp
    0x20860b4: ret
    */
    xp2::unimplemented(0x2085ec0);
}

// XP2 pending 0x20860c0
GameCore::FixedPoint DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions action, int * dealInfo, unsigned int * secondParam, GameCore::AI::DealDirection direction) const {
    /* XP2 assembly
    0x20860c0: push   rbp
    0x20860c1: push   r15
    0x20860c3: push   r14
    0x20860c5: push   r13
    0x20860c7: push   r12
    0x20860c9: push   rbx
    0x20860ca: sub    rsp,0x18
    0x20860ce: mov    r14d,r9d
    0x20860d1: mov    r12,r8
    0x20860d4: mov    r13,rcx
    0x20860d7: mov    ebp,edx
    0x20860d9: mov    rbx,rsi
    0x20860dc: mov    r15,rdi
    0x20860df: mov    rdi,rbx
    0x20860e2: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x20860e7: test   al,al
    0x20860e9: je     208611a
    0x20860eb: mov    rdi,QWORD PTR [rbx+0x8]
    0x20860ef: mov    esi,ebp
    0x20860f1: call   1e924d0 <GameCore::AI::DiplomaticActionEvaluators::MustReevaluate(GameCore::AI::DiplomaticActions) const@plt>
    0x20860f6: cmp    ebp,0xffffffff
    0x20860f9: je     2086126
    0x20860fb: test   al,al
    0x20860fd: jne    2086126
    0x20860ff: add    rbx,0x48
    0x2086103: mov    rdi,rbx
    0x2086106: mov    esi,ebp
    0x2086108: call   1f2c560 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x208610d: mov    rdi,r15
    0x2086110: mov    rsi,rax
    0x2086113: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2086118: jmp    2086181
    0x208611a: xor    esi,esi
    0x208611c: mov    rdi,r15
    0x208611f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086124: jmp    2086181
    0x2086126: mov    edi,DWORD PTR [rbx+0x10]
    0x2086129: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208612e: mov    QWORD PTR [rsp+0x10],rax
    0x2086133: mov    edi,DWORD PTR [rbx+0x14]
    0x2086136: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208613b: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2086143: test   r13,r13
    0x2086146: lea    r9,[rsp+0xc]
    0x208614b: cmovne r9,r13
    0x208614f: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x2086157: test   r12,r12
    0x208615a: lea    r10,[rsp+0x8]
    0x208615f: cmovne r10,r12
    0x2086163: mov    rsi,QWORD PTR [rbx+0x8]
    0x2086167: mov    rdi,r15
    0x208616a: mov    edx,ebp
    0x208616c: mov    rcx,QWORD PTR [rsp+0x10]
    0x2086171: mov    r8,rax
    0x2086174: push   r14
    0x2086176: push   r10
    0x2086178: call   1f79190 <GameCore::AI::DiplomaticActionEvaluators::EvaluateDeal(GameCore::AI::DiplomaticActions, GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection) const@plt>
    0x208617d: add    rsp,0x10
    0x2086181: mov    rax,r15
    0x2086184: add    rsp,0x18
    0x2086188: pop    rbx
    0x2086189: pop    r12
    0x208618b: pop    r13
    0x208618d: pop    r14
    0x208618f: pop    r15
    0x2086191: pop    rbp
    0x2086192: ret
    */
    xp2::unimplemented(0x20860c0);
}

// XP2 pending 0x20861a0
GameCore::FixedPoint DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions action, int * dealInfo, unsigned int * secondParam, GameCore::AI::DealDirection direction) const {
    /* XP2 assembly
    0x20861a0: push   rbp
    0x20861a1: push   r15
    0x20861a3: push   r14
    0x20861a5: push   r13
    0x20861a7: push   r12
    0x20861a9: push   rbx
    0x20861aa: sub    rsp,0x18
    0x20861ae: mov    r14d,r9d
    0x20861b1: mov    r12,r8
    0x20861b4: mov    r13,rcx
    0x20861b7: mov    ebp,edx
    0x20861b9: mov    rbx,rsi
    0x20861bc: mov    r15,rdi
    0x20861bf: mov    rdi,rbx
    0x20861c2: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x20861c7: test   al,al
    0x20861c9: je     20861fa
    0x20861cb: mov    rdi,QWORD PTR [rbx+0x8]
    0x20861cf: mov    esi,ebp
    0x20861d1: call   1e924d0 <GameCore::AI::DiplomaticActionEvaluators::MustReevaluate(GameCore::AI::DiplomaticActions) const@plt>
    0x20861d6: cmp    ebp,0xffffffff
    0x20861d9: je     2086206
    0x20861db: test   al,al
    0x20861dd: jne    2086206
    0x20861df: add    rbx,0x68
    0x20861e3: mov    rdi,rbx
    0x20861e6: mov    esi,ebp
    0x20861e8: call   1f2c560 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x20861ed: mov    rdi,r15
    0x20861f0: mov    rsi,rax
    0x20861f3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20861f8: jmp    2086261
    0x20861fa: xor    esi,esi
    0x20861fc: mov    rdi,r15
    0x20861ff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086204: jmp    2086261
    0x2086206: mov    edi,DWORD PTR [rbx+0x10]
    0x2086209: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208620e: mov    QWORD PTR [rsp+0x10],rax
    0x2086213: mov    edi,DWORD PTR [rbx+0x14]
    0x2086216: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208621b: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2086223: test   r13,r13
    0x2086226: lea    r9,[rsp+0xc]
    0x208622b: cmovne r9,r13
    0x208622f: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x2086237: test   r12,r12
    0x208623a: lea    r10,[rsp+0x8]
    0x208623f: cmovne r10,r12
    0x2086243: mov    rsi,QWORD PTR [rbx+0x8]
    0x2086247: mov    rdi,r15
    0x208624a: mov    edx,ebp
    0x208624c: mov    rcx,QWORD PTR [rsp+0x10]
    0x2086251: mov    r8,rax
    0x2086254: push   r14
    0x2086256: push   r10
    0x2086258: call   1f79190 <GameCore::AI::DiplomaticActionEvaluators::EvaluateDeal(GameCore::AI::DiplomaticActions, GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection) const@plt>
    0x208625d: add    rsp,0x10
    0x2086261: mov    rax,r15
    0x2086264: add    rsp,0x18
    0x2086268: pop    rbx
    0x2086269: pop    r12
    0x208626b: pop    r13
    0x208626d: pop    r14
    0x208626f: pop    r15
    0x2086271: pop    rbp
    0x2086272: ret
    */
    xp2::unimplemented(0x20861a0);
}

// XP2 pending 0x2086280
bool DiplomaticActionHandler::IsReady(GameCore::AI::DiplomaticActions action, bool isPrepped) const {
    /* XP2 assembly
    0x2086280: push   rbp
    0x2086281: push   r15
    0x2086283: push   r14
    0x2086285: push   r12
    0x2086287: push   rbx
    0x2086288: mov    r14d,edx
    0x208628b: mov    ebx,esi
    0x208628d: mov    rbp,rdi
    0x2086290: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x2086295: test   al,al
    0x2086297: je     20862c8
    0x2086299: mov    edi,DWORD PTR [rbp+0x10]
    0x208629c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20862a1: mov    r15,rax
    0x20862a4: mov    edi,DWORD PTR [rbp+0x14]
    0x20862a7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20862ac: mov    r12,rax
    0x20862af: mov    rdi,r15
    0x20862b2: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20862b7: mov    esi,DWORD PTR [rbp+0x14]
    0x20862ba: mov    rdi,rax
    0x20862bd: mov    edx,ebx
    0x20862bf: call   1e20400 <GameCore::AI::Diplomatic::GetPartnerActionClosed(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x20862c4: test   al,al
    0x20862c6: je     20862d3
    0x20862c8: xor    eax,eax
    0x20862ca: pop    rbx
    0x20862cb: pop    r12
    0x20862cd: pop    r14
    0x20862cf: pop    r15
    0x20862d1: pop    rbp
    0x20862d2: ret
    0x20862d3: mov    rdi,QWORD PTR [rbp+0x8]
    0x20862d7: movzx  r8d,r14b
    0x20862db: mov    esi,ebx
    0x20862dd: mov    rdx,r15
    0x20862e0: mov    rcx,r12
    0x20862e3: pop    rbx
    0x20862e4: pop    r12
    0x20862e6: pop    r14
    0x20862e8: pop    r15
    0x20862ea: pop    rbp
    0x20862eb: jmp    1f24100 <GameCore::AI::DiplomaticActionEvaluators::IsReady(GameCore::AI::DiplomaticActions, GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool) const@plt>
    */
    xp2::unimplemented(0x2086280);
}

// XP2 pending 0x20862f0
void DiplomaticActionHandler::PrepareForAction(GameCore::AI::DiplomaticActions action) {
    /* XP2 assembly
    0x20862f0: push   rbp
    0x20862f1: push   r14
    0x20862f3: push   rbx
    0x20862f4: mov    ebp,esi
    0x20862f6: mov    rbx,rdi
    0x20862f9: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x20862fe: test   al,al
    0x2086300: je     208632a
    0x2086302: mov    edi,DWORD PTR [rbx+0x10]
    0x2086305: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208630a: mov    r14,rax
    0x208630d: mov    edi,DWORD PTR [rbx+0x14]
    0x2086310: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2086315: mov    rdi,QWORD PTR [rbx+0x8]
    0x2086319: mov    esi,ebp
    0x208631b: mov    rdx,r14
    0x208631e: mov    rcx,rax
    0x2086321: pop    rbx
    0x2086322: pop    r14
    0x2086324: pop    rbp
    0x2086325: jmp    1e74b60 <GameCore::AI::DiplomaticActionEvaluators::PrepareForAction(GameCore::AI::DiplomaticActions, GameCore::Player::Instance&, GameCore::Player::Instance const&)@plt>
    0x208632a: pop    rbx
    0x208632b: pop    r14
    0x208632d: pop    rbp
    0x208632e: ret
    */
    xp2::unimplemented(0x20862f0);
}

// XP2 pending 0x2086330
void DiplomaticActionHandler::TakeAction(GameCore::AI::DiplomaticActions action) {
    /* XP2 assembly
    0x2086330: push   rbp
    0x2086331: push   r14
    0x2086333: push   rbx
    0x2086334: mov    ebp,esi
    0x2086336: mov    rbx,rdi
    0x2086339: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x208633e: test   al,al
    0x2086340: je     208636a
    0x2086342: mov    edi,DWORD PTR [rbx+0x10]
    0x2086345: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208634a: mov    r14,rax
    0x208634d: mov    edi,DWORD PTR [rbx+0x14]
    0x2086350: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2086355: mov    rdi,QWORD PTR [rbx+0x8]
    0x2086359: mov    esi,ebp
    0x208635b: mov    rdx,r14
    0x208635e: mov    rcx,rax
    0x2086361: pop    rbx
    0x2086362: pop    r14
    0x2086364: pop    rbp
    0x2086365: jmp    1e5cc20 <GameCore::AI::DiplomaticActionEvaluators::TakeAction(GameCore::AI::DiplomaticActions, GameCore::Player::Instance&, GameCore::Player::Instance const&)@plt>
    0x208636a: pop    rbx
    0x208636b: pop    r14
    0x208636d: pop    rbp
    0x208636e: ret
    */
    xp2::unimplemented(0x2086330);
}

// XP2 pending 0x208e8f0
GameCore::FixedPoint DiplomaticActionHandler::GetWarValue() const {
    /* XP2 assembly
    0x208e8f0: push   rbx
    0x208e8f1: mov    rbx,rdi
    0x208e8f4: add    rsi,0x1c
    0x208e8f8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208e8fd: mov    rax,rbx
    0x208e900: pop    rbx
    0x208e901: ret
    */
    xp2::unimplemented(0x208e8f0);
}

// XP2 pending 0x208e910
GameCore::FixedPoint DiplomaticActionHandler::GetWarCost() const {
    /* XP2 assembly
    0x208e910: push   rbx
    0x208e911: mov    rbx,rdi
    0x208e914: add    rsi,0x20
    0x208e918: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208e91d: mov    rax,rbx
    0x208e920: pop    rbx
    0x208e921: ret
    */
    xp2::unimplemented(0x208e910);
}

// XP2 pending 0x208eb90
GameCore::FixedPoint DiplomaticActionHandler::GetAllianceValue() const {
    /* XP2 assembly
    0x208eb90: push   rbx
    0x208eb91: mov    rbx,rdi
    0x208eb94: add    rsi,0x18
    0x208eb98: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208eb9d: mov    rax,rbx
    0x208eba0: pop    rbx
    0x208eba1: ret
    */
    xp2::unimplemented(0x208eb90);
}

// XP2 pending 0x2085aa0
void DiplomaticActionHandler::DesirabilityEvaluator::Initialize(GameCore::AI::DiplomaticActionHandler * parent, GameCore::AI::DiplomaticActions action) {
    /* XP2 assembly
    0x2085aa0: mov    QWORD PTR [rdi],rsi
    0x2085aa3: mov    DWORD PTR [rdi+0x8],edx
    0x2085aa6: ret
    */
    xp2::unimplemented(0x2085aa0);
}

// XP2 pending 0x2085c00
void DiplomaticActionHandler::DesirabilityEvaluator::Evaluate() {
    /* XP2 assembly
    0x2085c00: push   r15
    0x2085c02: push   r14
    0x2085c04: push   r13
    0x2085c06: push   r12
    0x2085c08: push   rbx
    0x2085c09: sub    rsp,0x10
    0x2085c0d: mov    rbx,rdi
    0x2085c10: mov    rax,QWORD PTR [rbx]
    0x2085c13: mov    edi,DWORD PTR [rax+0x10]
    0x2085c16: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2085c1b: mov    r14,rax
    0x2085c1e: mov    rax,QWORD PTR [rbx]
    0x2085c21: mov    edi,DWORD PTR [rax+0x14]
    0x2085c24: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2085c29: mov    r15,rax
    0x2085c2c: mov    rdi,r14
    0x2085c2f: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x2085c34: mov    r12,rax
    0x2085c37: mov    rax,QWORD PTR [rbx]
    0x2085c3a: mov    rsi,QWORD PTR [rax+0x8]
    0x2085c3e: mov    edx,DWORD PTR [rbx+0x8]
    0x2085c41: lea    r13,[rsp+0x8]
    0x2085c46: mov    rdi,r13
    0x2085c49: mov    rcx,r14
    0x2085c4c: mov    r8,r15
    0x2085c4f: mov    r9,r12
    0x2085c52: call   1fac4f0 <GameCore::AI::DiplomaticActionEvaluators::Cost(GameCore::AI::DiplomaticActions, GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*) const@plt>
    0x2085c57: mov    rdi,QWORD PTR [rbx]
    0x2085c5a: add    rdi,0x68
    0x2085c5e: mov    esi,DWORD PTR [rbx+0x8]
    0x2085c61: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x2085c66: mov    rdi,rax
    0x2085c69: mov    rsi,r13
    0x2085c6c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085c71: mov    rax,QWORD PTR [rbx]
    0x2085c74: mov    rsi,QWORD PTR [rax+0x8]
    0x2085c78: mov    edx,DWORD PTR [rbx+0x8]
    0x2085c7b: mov    r13,rsp
    0x2085c7e: mov    rdi,r13
    0x2085c81: mov    rcx,r14
    0x2085c84: mov    r8,r15
    0x2085c87: mov    r9,r12
    0x2085c8a: call   1e74dd0 <GameCore::AI::DiplomaticActionEvaluators::Desirability(GameCore::AI::DiplomaticActions, GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*) const@plt>
    0x2085c8f: mov    rdi,QWORD PTR [rbx]
    0x2085c92: add    rdi,0x48
    0x2085c96: mov    esi,DWORD PTR [rbx+0x8]
    0x2085c99: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x2085c9e: mov    rdi,rax
    0x2085ca1: mov    rsi,r13
    0x2085ca4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085ca9: add    rsp,0x10
    0x2085cad: pop    rbx
    0x2085cae: pop    r12
    0x2085cb0: pop    r13
    0x2085cb2: pop    r14
    0x2085cb4: pop    r15
    0x2085cb6: ret
    */
    xp2::unimplemented(0x2085c00);
}

// XP2 pending 0x2086370
DiplomaticActionHandler::DesirabilityEvaluator::DesirabilityEvaluator() {
    /* XP2 assembly
    0x2086370: mov    QWORD PTR [rdi],0x0
    0x2086377: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x208637e: ret
    */
    xp2::unimplemented(0x2086370);
}

} // namespace xp2::GameCore::AI
