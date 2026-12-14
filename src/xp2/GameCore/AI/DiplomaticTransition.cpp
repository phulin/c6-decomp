#include "xp2/GameCore/AI/DiplomaticTransition.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2095400
DiplomaticTransition::DiplomaticTransition() {
    /* XP2 assembly
    0x2095400: push   r15
    0x2095402: push   r14
    0x2095404: push   r12
    0x2095406: push   rbx
    0x2095407: push   rax
    0x2095408: mov    rbx,rdi
    0x209540b: mov    QWORD PTR [rbx],0x0
    0x2095412: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x2095419: lea    rdi,[rbx+0xc]
    0x209541d: xor    esi,esi
    0x209541f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2095424: mov    DWORD PTR [rbx+0x10],0xffffffff
    0x209542b: lea    r14,[rbx+0x18]
    0x209542f: mov    rdi,r14
    0x2095432: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2095437: mov    DWORD PTR [rbx+0x20],0xffffffff
    0x209543e: mov    BYTE PTR [rbx+0x24],0x0
    0x2095442: mov    DWORD PTR [rbx+0x28],0xffffffff
    0x2095449: mov    BYTE PTR [rbx+0x2c],0x0
    0x209544d: mov    DWORD PTR [rbx+0x30],0xffffffff
    0x2095454: mov    BYTE PTR [rbx+0x34],0x0
    0x2095458: mov    DWORD PTR [rbx+0x38],0xffffffff
    0x209545f: mov    BYTE PTR [rbx+0x3c],0x0
    0x2095463: mov    DWORD PTR [rbx+0x40],0xffffffff
    0x209546a: mov    BYTE PTR [rbx+0x44],0x0
    0x209546e: lea    rdi,[rbx+0x48]
    0x2095472: xor    esi,esi
    0x2095474: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2095479: mov    DWORD PTR [rbx+0x4c],0xffffffff
    0x2095480: lea    r15,[rbx+0x68]
    0x2095484: xorps  xmm0,xmm0
    0x2095487: movups XMMWORD PTR [rbx+0x58],xmm0
    0x209548b: mov    rdi,r15
    0x209548e: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x2095493: lea    r12,[rbx+0x88]
    0x209549a: mov    rdi,r12
    0x209549d: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x20954a2: add    rbx,0xa8
    0x20954a9: mov    rdi,rbx
    0x20954ac: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x20954b1: add    rsp,0x8
    0x20954b5: pop    rbx
    0x20954b6: pop    r12
    0x20954b8: pop    r14
    0x20954ba: pop    r15
    0x20954bc: ret
    0x20954bd: mov    rbx,rax
    0x20954c0: mov    rdi,r12
    0x20954c3: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x20954c8: jmp    20954cd
    0x20954ca: mov    rbx,rax
    0x20954cd: mov    rdi,r15
    0x20954d0: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x20954d5: jmp    20954da
    0x20954d7: mov    rbx,rax
    0x20954da: mov    rdi,r14
    0x20954dd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20954e2: mov    rdi,rbx
    0x20954e5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2095400);
}

// XP2 pending 0x20954f0
DiplomaticTransition::~DiplomaticTransition() {
    /* XP2 assembly
    0x20954f0: push   rbx
    0x20954f1: mov    rbx,rdi
    0x20954f4: lea    rdi,[rbx+0xa8]
    0x20954fb: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095500: lea    rdi,[rbx+0x88]
    0x2095507: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x209550c: lea    rdi,[rbx+0x68]
    0x2095510: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095515: add    rbx,0x18
    0x2095519: mov    rdi,rbx
    0x209551c: pop    rbx
    0x209551d: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x20954f0);
}

// XP2 pending 0x2095530
void DiplomaticTransition::Initialize(int transitionIndex, const GameCore::AI::ActionList & actions) {
    /* XP2 assembly
    0x2095530: push   rbp
    0x2095531: push   r15
    0x2095533: push   r14
    0x2095535: push   r13
    0x2095537: push   r12
    0x2095539: push   rbx
    0x209553a: sub    rsp,0x38
    0x209553e: mov    rbp,rdx
    0x2095541: mov    ebx,esi
    0x2095543: mov    r15,rdi
    0x2095546: call   1f800c0 <GameCore::Definitions::GetDiplomaticStateTransitionDefinitions()@plt>
    0x209554b: mov    rdi,rax
    0x209554e: mov    esi,ebx
    0x2095550: call   1e04e30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::At(unsigned int) const@plt>
    0x2095555: mov    r12,rax
    0x2095558: mov    DWORD PTR [r15+0x10],ebx
    0x209555c: mov    rdi,r12
    0x209555f: call   1f0df00 <GameCore::Definition::DiplomaticStateTransition::GetTransitionState() const@plt>
    0x2095564: lea    rdi,[r15+0x18]
    0x2095568: mov    rsi,rax
    0x209556b: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2095570: mov    rdi,r12
    0x2095573: call   1ec11b0 <GameCore::Definition::DiplomaticStateTransition::GetTransitionStateReference() const@plt>
    0x2095578: mov    rdi,rax
    0x209557b: call   1ec8b40 <GameCore::Definition::DiplomaticState::GetCollectionIndex() const@plt>
    0x2095580: mov    DWORD PTR [r15+0x20],eax
    0x2095584: lea    rbx,[rsp+0x10]
    0x2095589: mov    rdi,rbx
    0x209558c: mov    rsi,r12
    0x209558f: call   1f5e1d0 <GameCore::Definition::DiplomaticStateTransition::GetRequireTransitionMax() const@plt>
    0x2095594: mov    rdi,rbx
    0x2095597: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x209559c: mov    BYTE PTR [r15+0x2c],al
    0x20955a0: test   al,al
    0x20955a2: je     20955c2
    0x20955a4: lea    rbx,[rsp+0x10]
    0x20955a9: mov    rdi,rbx
    0x20955ac: mov    rsi,r12
    0x20955af: call   1f5e1d0 <GameCore::Definition::DiplomaticStateTransition::GetRequireTransitionMax() const@plt>
    0x20955b4: mov    rdi,rbx
    0x20955b7: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x20955bc: mov    eax,DWORD PTR [rax]
    0x20955be: mov    DWORD PTR [r15+0x30],eax
    0x20955c2: lea    rbx,[rsp+0x10]
    0x20955c7: mov    rdi,rbx
    0x20955ca: mov    rsi,r12
    0x20955cd: call   1e07e00 <GameCore::Definition::DiplomaticStateTransition::GetRequireTransitionMin() const@plt>
    0x20955d2: mov    rdi,rbx
    0x20955d5: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x20955da: mov    BYTE PTR [r15+0x24],al
    0x20955de: test   al,al
    0x20955e0: je     2095600
    0x20955e2: lea    rbx,[rsp+0x10]
    0x20955e7: mov    rdi,rbx
    0x20955ea: mov    rsi,r12
    0x20955ed: call   1e07e00 <GameCore::Definition::DiplomaticStateTransition::GetRequireTransitionMin() const@plt>
    0x20955f2: mov    rdi,rbx
    0x20955f5: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x20955fa: mov    eax,DWORD PTR [rax]
    0x20955fc: mov    DWORD PTR [r15+0x28],eax
    0x2095600: lea    rbx,[rsp+0x10]
    0x2095605: mov    rdi,rbx
    0x2095608: mov    rsi,r12
    0x209560b: call   1e96a50 <GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionMax() const@plt>
    0x2095610: mov    rdi,rbx
    0x2095613: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x2095618: mov    BYTE PTR [r15+0x3c],al
    0x209561c: test   al,al
    0x209561e: je     209563e
    0x2095620: lea    rbx,[rsp+0x10]
    0x2095625: mov    rdi,rbx
    0x2095628: mov    rsi,r12
    0x209562b: call   1e96a50 <GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionMax() const@plt>
    0x2095630: mov    rdi,rbx
    0x2095633: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x2095638: mov    eax,DWORD PTR [rax]
    0x209563a: mov    DWORD PTR [r15+0x40],eax
    0x209563e: lea    rbx,[rsp+0x10]
    0x2095643: mov    rdi,rbx
    0x2095646: mov    rsi,r12
    0x2095649: call   1e3fae0 <GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionMin() const@plt>
    0x209564e: mov    rdi,rbx
    0x2095651: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x2095656: mov    BYTE PTR [r15+0x34],al
    0x209565a: test   al,al
    0x209565c: je     209567c
    0x209565e: lea    rbx,[rsp+0x10]
    0x2095663: mov    rdi,rbx
    0x2095666: mov    rsi,r12
    0x2095669: call   1e3fae0 <GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionMin() const@plt>
    0x209566e: mov    rdi,rbx
    0x2095671: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x2095676: mov    eax,DWORD PTR [rax]
    0x2095678: mov    DWORD PTR [r15+0x38],eax
    0x209567c: mov    rdi,r12
    0x209567f: call   1e4e8d0 <GameCore::Definition::DiplomaticStateTransition::GetThrottleTurns() const@plt>
    0x2095684: mov    DWORD PTR [r15+0x4c],eax
    0x2095688: mov    DWORD PTR [r15+0x50],0xffffffff
    0x2095690: mov    rdi,r12
    0x2095693: call   1e69890 <GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionCheck() const@plt>
    0x2095698: test   rax,rax
    0x209569b: je     20956a9
    0x209569d: mov    rdi,r12
    0x20956a0: call   1e1b420 <GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionCheckHash() const@plt>
    0x20956a5: mov    DWORD PTR [r15+0x50],eax
    0x20956a9: mov    QWORD PTR [rsp+0x30],rbp
    0x20956ae: mov    DWORD PTR [r15+0x54],0xffffffff
    0x20956b6: mov    rdi,r12
    0x20956b9: call   1efafd0 <GameCore::Definition::DiplomaticStateTransition::GetOnTransitionAction() const@plt>
    0x20956be: test   rax,rax
    0x20956c1: je     20956cf
    0x20956c3: mov    rdi,r12
    0x20956c6: call   1ea2be0 <GameCore::Definition::DiplomaticStateTransition::GetOnTransitionActionHash() const@plt>
    0x20956cb: mov    DWORD PTR [r15+0x54],eax
    0x20956cf: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20956d4: mov    rdi,rax
    0x20956d7: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20956dc: mov    rdi,rax
    0x20956df: call   1f69d00 <GameCore::AI::GlobalAi::GetDiplomaticSupport() const@plt>
    0x20956e4: mov    rdi,rax
    0x20956e7: mov    rsi,r15
    0x20956ea: call   1f33120 <GameCore::AI::DiplomaticSupport::SetupFunctions(GameCore::AI::DiplomaticTransition&) const@plt>
    0x20956ef: lea    rdi,[rsp+0x10]
    0x20956f4: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x20956f9: mov    rdi,r12
    0x20956fc: call   1ec11b0 <GameCore::Definition::DiplomaticStateTransition::GetTransitionStateReference() const@plt>
    0x2095701: mov    rdi,rax
    0x2095704: call   1e14e50 <GameCore::Definition::DiplomaticState::GetValidActions() const@plt>
    0x2095709: mov    rbp,rax
    0x209570c: mov    rdi,rbp
    0x209570f: call   1fb0c10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::begin() const@plt>
    0x2095714: mov    rbx,rax
    0x2095717: mov    rdi,rbp
    0x209571a: call   1f03860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::end() const@plt>
    0x209571f: mov    r13,rax
    0x2095722: cmp    rbx,r13
    0x2095725: je     2095799
    0x2095727: lea    rbp,[rsp+0x10]
    0x209572c: lea    r14,[rsp+0x8]
    0x2095731: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2095740: mov    rdi,QWORD PTR [rbx]
    0x2095743: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x2095748: test   rax,rax
    0x209574b: je     2095790
    0x209574d: mov    rdi,QWORD PTR [rbx]
    0x2095750: call   1f58d50 <GameCore::Definition::DiplomaticStateAction::IsAiAllowed() const@plt>
    0x2095755: test   al,al
    0x2095757: je     2095790
    0x2095759: mov    rdi,QWORD PTR [rbx]
    0x209575c: call   1e7dd20 <GameCore::Definition::DiplomaticStateAction::GetTransitionStateReference() const@plt>
    0x2095761: test   rax,rax
    0x2095764: jne    2095790
    0x2095766: mov    rdi,QWORD PTR [rbx]
    0x2095769: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x209576e: mov    rdi,rax
    0x2095771: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2095776: mov    DWORD PTR [rsp+0x8],eax
    0x209577a: mov    rdi,rbp
    0x209577d: mov    rsi,r14
    0x2095780: call   1f632e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::push_back(GameCore::AI::DiplomaticActions&&)@plt>
    0x2095785: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2095790: add    rbx,0x8
    0x2095794: cmp    r13,rbx
    0x2095797: jne    2095740
    0x2095799: lea    rbx,[rsp+0x10]
    0x209579e: mov    rdi,rbx
    0x20957a1: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x20957a6: mov    rbp,rax
    0x20957a9: mov    rdi,rbx
    0x20957ac: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x20957b1: mov    rdi,rbp
    0x20957b4: mov    rsi,rax
    0x20957b7: call   1f84350 <void ASL::StdLib::Sort::sort<GameCore::AI::DiplomaticActions*>(GameCore::AI::DiplomaticActions*, GameCore::AI::DiplomaticActions*)@plt>
    0x20957bc: mov    r13,QWORD PTR [rsp+0x30]
    0x20957c1: lea    r14,[r15+0x68]
    0x20957c5: mov    rdi,r14
    0x20957c8: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x20957cd: mov    rdi,r12
    0x20957d0: call   1ec11b0 <GameCore::Definition::DiplomaticStateTransition::GetTransitionStateReference() const@plt>
    0x20957d5: mov    rdi,rax
    0x20957d8: call   1f42730 <GameCore::Definition::DiplomaticState::GetTransitionActionCollection() const@plt>
    0x20957dd: mov    rbx,rax
    0x20957e0: mov    rdi,rbx
    0x20957e3: call   1fb0c10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::begin() const@plt>
    0x20957e8: mov    rbp,rax
    0x20957eb: mov    rdi,rbx
    0x20957ee: call   1f03860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::end() const@plt>
    0x20957f3: mov    rbx,rax
    0x20957f6: cmp    rbp,rbx
    0x20957f9: je     209582e
    0x20957fb: lea    r12,[rsp+0x8]
    0x2095800: mov    rdi,QWORD PTR [rbp+0x0]
    0x2095804: test   rdi,rdi
    0x2095807: je     2095825
    0x2095809: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x209580e: mov    rdi,rax
    0x2095811: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2095816: mov    DWORD PTR [rsp+0x8],eax
    0x209581a: mov    rdi,r14
    0x209581d: mov    rsi,r12
    0x2095820: call   1f632e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::push_back(GameCore::AI::DiplomaticActions&&)@plt>
    0x2095825: add    rbp,0x8
    0x2095829: cmp    rbx,rbp
    0x209582c: jne    2095800
    0x209582e: lea    rbx,[r15+0x88]
    0x2095835: mov    rdi,rbx
    0x2095838: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x209583d: lea    rbp,[rsp+0x10]
    0x2095842: mov    rdi,rbp
    0x2095845: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x209584a: mov    r14,rax
    0x209584d: mov    rdi,rbp
    0x2095850: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x2095855: mov    r12,rax
    0x2095858: mov    rdi,r13
    0x209585b: call   1e57dd0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin() const@plt>
    0x2095860: mov    rbp,rax
    0x2095863: mov    rdi,r13
    0x2095866: call   1ebb940 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end() const@plt>
    0x209586b: lea    r9,[rsp+0x8]
    0x2095870: mov    rdi,r14
    0x2095873: mov    rsi,r12
    0x2095876: mov    rdx,rbp
    0x2095879: mov    rcx,rax
    0x209587c: mov    r8,rbx
    0x209587f: call   1f53ad0 <std::__1::back_insert_iterator<eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> > std::__1::__set_difference<std::__1::__less<GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticActions>&, GameCore::AI::DiplomaticActions*, GameCore::AI::DiplomaticActions const*, std::__1::back_insert_iterator<eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> > >(GameCore::AI::DiplomaticActions*, GameCore::AI::DiplomaticActions*, GameCore::AI::DiplomaticActions const*, GameCore::AI::DiplomaticActions const*, std::__1::back_insert_iterator<eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> >, std::__1::__less<GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticActions>&)@plt>
    0x2095884: add    r15,0xa8
    0x209588b: mov    rdi,r15
    0x209588e: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x2095893: mov    rdi,r13
    0x2095896: call   1e57dd0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin() const@plt>
    0x209589b: mov    r14,rax
    0x209589e: mov    rdi,r13
    0x20958a1: call   1ebb940 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end() const@plt>
    0x20958a6: mov    rbp,rax
    0x20958a9: lea    r12,[rsp+0x10]
    0x20958ae: mov    rdi,r12
    0x20958b1: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x20958b6: mov    rbx,rax
    0x20958b9: mov    rdi,r12
    0x20958bc: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x20958c1: lea    r9,[rsp+0x8]
    0x20958c6: mov    rdi,r14
    0x20958c9: mov    rsi,rbp
    0x20958cc: mov    rdx,rbx
    0x20958cf: mov    rcx,rax
    0x20958d2: mov    r8,r15
    0x20958d5: call   1e29580 <std::__1::back_insert_iterator<eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> > std::__1::__set_difference<std::__1::__less<GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticActions>&, GameCore::AI::DiplomaticActions const*, GameCore::AI::DiplomaticActions*, std::__1::back_insert_iterator<eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> > >(GameCore::AI::DiplomaticActions const*, GameCore::AI::DiplomaticActions const*, GameCore::AI::DiplomaticActions*, GameCore::AI::DiplomaticActions*, std::__1::back_insert_iterator<eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> >, std::__1::__less<GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticActions>&)@plt>
    0x20958da: lea    rdi,[rsp+0x10]
    0x20958df: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x20958e4: add    rsp,0x38
    0x20958e8: pop    rbx
    0x20958e9: pop    r12
    0x20958eb: pop    r13
    0x20958ed: pop    r14
    0x20958ef: pop    r15
    0x20958f1: pop    rbp
    0x20958f2: ret
    0x20958f3: jmp    20958f7
    0x20958f5: jmp    20958f7
    0x20958f7: mov    rbx,rax
    0x20958fa: lea    rdi,[rsp+0x10]
    0x20958ff: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095904: mov    rdi,rbx
    0x2095907: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2095530);
}

// XP2 pending 0x2095910
void DiplomaticTransition::Setup(const GameCore::AI::Diplomatic * ownerDiplomacy, GameCore::PlayerTypes opponent, GameCore::FixedPoint diploScore) {
    /* XP2 assembly
    0x2095910: mov    QWORD PTR [rdi],rsi
    0x2095913: mov    DWORD PTR [rdi+0x8],edx
    0x2095916: add    rdi,0xc
    0x209591a: mov    rsi,rcx
    0x209591d: jmp    1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2095910);
}

// XP2 pending 0x2095930
void DiplomaticTransition::EvaluateTransition() {
    /* XP2 assembly
    0x2095930: push   rbp
    0x2095931: push   r15
    0x2095933: push   r14
    0x2095935: push   r13
    0x2095937: push   r12
    0x2095939: push   rbx
    0x209593a: sub    rsp,0x38
    0x209593e: mov    rbx,rdi
    0x2095941: lea    r13,[rbx+0x48]
    0x2095945: xor    esi,esi
    0x2095947: mov    rdi,r13
    0x209594a: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x209594f: cmp    DWORD PTR [rbx+0x8],0xffffffff
    0x2095953: je     2095ba5
    0x2095959: cmp    BYTE PTR [rbx+0x2c],0x0
    0x209595d: je     2095978
    0x209595f: lea    r14,[rbx+0x44]
    0x2095963: mov    BYTE PTR [rbx+0x44],0x1
    0x2095967: lea    rdi,[rbx+0xc]
    0x209596b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2095970: cmp    eax,DWORD PTR [rbx+0x30]
    0x2095973: setge  al
    0x2095976: jmp    20959a4
    0x2095978: mov    al,0x1
    0x209597a: cmp    BYTE PTR [rbx+0x24],0x0
    0x209597e: jne    2095988
    0x2095980: cmp    QWORD PTR [rbx+0x58],0x0
    0x2095985: setne  al
    0x2095988: lea    r14,[rbx+0x44]
    0x209598c: mov    BYTE PTR [rbx+0x44],al
    0x209598f: cmp    BYTE PTR [rbx+0x24],0x0
    0x2095993: je     20959a7
    0x2095995: lea    rdi,[rbx+0xc]
    0x2095999: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x209599e: cmp    eax,DWORD PTR [rbx+0x28]
    0x20959a1: setle  al
    0x20959a4: and    BYTE PTR [r14],al
    0x20959a7: cmp    QWORD PTR [rbx+0x58],0x0
    0x20959ac: je     20959e5
    0x20959ae: mov    rdi,QWORD PTR [rbx]
    0x20959b1: call   1f48050 <GameCore::AI::Diplomatic::GetPlayerId() const@plt>
    0x20959b6: mov    edi,eax
    0x20959b8: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20959bd: mov    rbp,rax
    0x20959c0: mov    edi,DWORD PTR [rbx+0x8]
    0x20959c3: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20959c8: mov    rdi,QWORD PTR [rbx+0x58]
    0x20959cc: mov    rsi,rbp
    0x20959cf: mov    rdx,rax
    0x20959d2: call   1ee4140 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::operator()(GameCore::Player::Instance const&, GameCore::Player::Instance const&) const@plt>
    0x20959d7: and    BYTE PTR [rbx+0x44],al
    0x20959da: xor    al,0x1
    0x20959dc: test   al,al
    0x20959de: je     20959ef
    0x20959e0: jmp    2095ba5
    0x20959e5: xor    eax,eax
    0x20959e7: test   al,al
    0x20959e9: jne    2095ba5
    0x20959ef: mov    al,BYTE PTR [r14]
    0x20959f2: test   al,al
    0x20959f4: jne    2095ba5
    0x20959fa: cmp    BYTE PTR [rbx+0x3c],0x0
    0x20959fe: je     2095a12
    0x2095a00: lea    rdi,[rbx+0xc]
    0x2095a04: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2095a09: cmp    eax,DWORD PTR [rbx+0x40]
    0x2095a0c: jg     2095ba5
    0x2095a12: cmp    BYTE PTR [rbx+0x34],0x0
    0x2095a16: je     2095a2a
    0x2095a18: lea    rdi,[rbx+0xc]
    0x2095a1c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2095a21: cmp    eax,DWORD PTR [rbx+0x38]
    0x2095a24: jl     2095ba5
    0x2095a2a: lea    r14,[rbx+0x88]
    0x2095a31: mov    rdi,r14
    0x2095a34: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x2095a39: mov    rbp,rax
    0x2095a3c: mov    rdi,r14
    0x2095a3f: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x2095a44: mov    r14,rax
    0x2095a47: cmp    rbp,r14
    0x2095a4a: je     2095a9e
    0x2095a4c: lea    r15,[rsp+0x8]
    0x2095a51: lea    r12,[rsp+0x10]
    0x2095a56: cs nop WORD PTR [rax+rax*1+0x0]
    0x2095a60: mov    rsi,QWORD PTR [rbx]
    0x2095a63: mov    edx,DWORD PTR [rbp+0x0]
    0x2095a66: mov    ecx,DWORD PTR [rbx+0x8]
    0x2095a69: mov    rdi,r15
    0x2095a6c: call   1eb2780 <GameCore::AI::Diplomatic::DealValue(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes) const@plt>
    0x2095a71: xor    esi,esi
    0x2095a73: mov    rdi,r12
    0x2095a76: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2095a7b: mov    rdi,r15
    0x2095a7e: mov    rsi,r12
    0x2095a81: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2095a86: test   al,al
    0x2095a88: je     2095a95
    0x2095a8a: mov    rdi,r13
    0x2095a8d: mov    rsi,r15
    0x2095a90: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2095a95: add    rbp,0x4
    0x2095a99: cmp    r14,rbp
    0x2095a9c: jne    2095a60
    0x2095a9e: lea    rbp,[rbx+0xa8]
    0x2095aa5: mov    rdi,rbp
    0x2095aa8: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x2095aad: mov    r15,rax
    0x2095ab0: mov    rdi,rbp
    0x2095ab3: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x2095ab8: mov    QWORD PTR [rsp+0x28],rax
    0x2095abd: cmp    r15,rax
    0x2095ac0: je     2095ba5
    0x2095ac6: lea    rax,[rbx+0x68]
    0x2095aca: mov    QWORD PTR [rsp+0x18],rax
    0x2095acf: lea    r14,[rsp+0x10]
    0x2095ad4: lea    r12,[rsp+0x30]
    0x2095ad9: mov    QWORD PTR [rsp+0x20],r13
    0x2095ade: xchg   ax,ax
    0x2095ae0: mov    rsi,QWORD PTR [rbx]
    0x2095ae3: mov    edx,DWORD PTR [r15]
    0x2095ae6: mov    ecx,DWORD PTR [rbx+0x8]
    0x2095ae9: lea    rbp,[rsp+0x8]
    0x2095aee: mov    rdi,rbp
    0x2095af1: call   1eb2780 <GameCore::AI::Diplomatic::DealValue(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes) const@plt>
    0x2095af6: xor    esi,esi
    0x2095af8: mov    rdi,r14
    0x2095afb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2095b00: mov    rdi,rbp
    0x2095b03: mov    rsi,r14
    0x2095b06: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2095b0b: test   al,al
    0x2095b0d: je     2095b1c
    0x2095b0f: mov    rdi,r13
    0x2095b12: lea    rsi,[rsp+0x8]
    0x2095b17: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2095b1c: xor    esi,esi
    0x2095b1e: mov    rdi,r14
    0x2095b21: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2095b26: mov    r13,QWORD PTR [rsp+0x18]
    0x2095b2b: mov    rdi,r13
    0x2095b2e: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x2095b33: mov    rbp,rax
    0x2095b36: mov    rdi,r13
    0x2095b39: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x2095b3e: mov    r13,rax
    0x2095b41: cmp    rbp,r13
    0x2095b44: je     2095b86
    0x2095b46: cs nop WORD PTR [rax+rax*1+0x0]
    0x2095b50: mov    rsi,QWORD PTR [rbx]
    0x2095b53: mov    edx,DWORD PTR [rbp+0x0]
    0x2095b56: mov    ecx,DWORD PTR [rbx+0x8]
    0x2095b59: mov    rdi,r12
    0x2095b5c: call   1eb2780 <GameCore::AI::Diplomatic::DealValue(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes) const@plt>
    0x2095b61: mov    rdi,r14
    0x2095b64: mov    rsi,r12
    0x2095b67: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2095b6c: test   al,al
    0x2095b6e: mov    rsi,r14
    0x2095b71: cmovne rsi,r12
    0x2095b75: mov    rdi,r14
    0x2095b78: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2095b7d: add    rbp,0x4
    0x2095b81: cmp    r13,rbp
    0x2095b84: jne    2095b50
    0x2095b86: mov    r13,QWORD PTR [rsp+0x20]
    0x2095b8b: mov    rdi,r13
    0x2095b8e: mov    rsi,r14
    0x2095b91: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2095b96: add    r15,0x4
    0x2095b9a: cmp    r15,QWORD PTR [rsp+0x28]
    0x2095b9f: jne    2095ae0
    0x2095ba5: add    rsp,0x38
    0x2095ba9: pop    rbx
    0x2095baa: pop    r12
    0x2095bac: pop    r13
    0x2095bae: pop    r14
    0x2095bb0: pop    r15
    0x2095bb2: pop    rbp
    0x2095bb3: ret
    */
    xp2::unimplemented(0x2095930);
}

// XP2 pending 0x2095bc0
bool DiplomaticTransition::RunTransitionScript() {
    /* XP2 assembly
    0x2095bc0: push   r15
    0x2095bc2: push   r14
    0x2095bc4: push   rbx
    0x2095bc5: mov    rbx,rdi
    0x2095bc8: mov    rdi,QWORD PTR [rbx]
    0x2095bcb: test   rdi,rdi
    0x2095bce: je     2095bfd
    0x2095bd0: call   1f48050 <GameCore::AI::Diplomatic::GetPlayerId() const@plt>
    0x2095bd5: mov    edi,eax
    0x2095bd7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2095bdc: mov    r14,rax
    0x2095bdf: mov    edi,DWORD PTR [rbx+0x8]
    0x2095be2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2095be7: mov    r15,rax
    0x2095bea: cmp    QWORD PTR [rbx+0x60],0x0
    0x2095bef: je     2095c01
    0x2095bf1: mov    rdi,r14
    0x2095bf4: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2095bf9: test   al,al
    0x2095bfb: je     2095c09
    0x2095bfd: xor    eax,eax
    0x2095bff: jmp    2095c03
    0x2095c01: mov    al,0x1
    0x2095c03: pop    rbx
    0x2095c04: pop    r14
    0x2095c06: pop    r15
    0x2095c08: ret
    0x2095c09: mov    rdi,QWORD PTR [rbx+0x60]
    0x2095c0d: mov    rsi,r14
    0x2095c10: mov    rdx,r15
    0x2095c13: pop    rbx
    0x2095c14: pop    r14
    0x2095c16: pop    r15
    0x2095c18: jmp    1e95e90 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator()(GameCore::Player::Instance&, GameCore::Player::Instance const&) const@plt>
    */
    xp2::unimplemented(0x2095bc0);
}

// XP2 pending 0x2096ee0
bool DiplomaticTransition::MustTransition() const {
    /* XP2 assembly
    0x2096ee0: mov    al,BYTE PTR [rdi+0x44]
    0x2096ee3: ret
    */
    xp2::unimplemented(0x2096ee0);
}

// XP2 pending 0x2096ef0
int DiplomaticTransition::GetStateIndex() const {
    /* XP2 assembly
    0x2096ef0: mov    eax,DWORD PTR [rdi+0x20]
    0x2096ef3: ret
    */
    xp2::unimplemented(0x2096ef0);
}

// XP2 pending 0x2096f00
bool DiplomaticTransition::WantsTransition() const {
    /* XP2 assembly
    0x2096f00: push   r14
    0x2096f02: push   rbx
    0x2096f03: push   rax
    0x2096f04: mov    rbx,rdi
    0x2096f07: add    rbx,0x48
    0x2096f0b: mov    r14,rsp
    0x2096f0e: xor    esi,esi
    0x2096f10: mov    rdi,r14
    0x2096f13: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2096f18: mov    rdi,rbx
    0x2096f1b: mov    rsi,r14
    0x2096f1e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2096f23: add    rsp,0x8
    0x2096f27: pop    rbx
    0x2096f28: pop    r14
    0x2096f2a: ret
    */
    xp2::unimplemented(0x2096f00);
}

// XP2 pending 0x2096f60
int DiplomaticTransition::GetTransitionIndex() const {
    /* XP2 assembly
    0x2096f60: mov    eax,DWORD PTR [rdi+0x10]
    0x2096f63: ret
    */
    xp2::unimplemented(0x2096f60);
}

// XP2 pending 0x2096f70
GameCore::FixedPoint DiplomaticTransition::TransitionScore() const {
    /* XP2 assembly
    0x2096f70: push   rbx
    0x2096f71: mov    rbx,rdi
    0x2096f74: add    rsi,0x48
    0x2096f78: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2096f7d: mov    rax,rbx
    0x2096f80: pop    rbx
    0x2096f81: ret
    */
    xp2::unimplemented(0x2096f70);
}

// XP2 pending 0x20985c0
GameCore::AI::DiplomaticTransition & DiplomaticTransition::operator=(const GameCore::AI::DiplomaticTransition &) {
    /* XP2 assembly
    0x20985c0: push   r14
    0x20985c2: push   rbx
    0x20985c3: push   rax
    0x20985c4: mov    rbx,rsi
    0x20985c7: mov    r14,rdi
    0x20985ca: mov    eax,DWORD PTR [rbx+0x8]
    0x20985cd: mov    DWORD PTR [r14+0x8],eax
    0x20985d1: mov    rax,QWORD PTR [rbx]
    0x20985d4: mov    QWORD PTR [r14],rax
    0x20985d7: lea    rdi,[r14+0xc]
    0x20985db: lea    rsi,[rbx+0xc]
    0x20985df: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20985e4: mov    eax,DWORD PTR [rbx+0x10]
    0x20985e7: mov    DWORD PTR [r14+0x10],eax
    0x20985eb: lea    rdi,[r14+0x18]
    0x20985ef: lea    rsi,[rbx+0x18]
    0x20985f3: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20985f8: movups xmm0,XMMWORD PTR [rbx+0x20]
    0x20985fc: movups xmm1,XMMWORD PTR [rbx+0x30]
    0x2098600: movups XMMWORD PTR [r14+0x20],xmm0
    0x2098605: movups XMMWORD PTR [r14+0x30],xmm1
    0x209860a: mov    rax,QWORD PTR [rbx+0x3d]
    0x209860e: mov    QWORD PTR [r14+0x3d],rax
    0x2098612: lea    rdi,[r14+0x48]
    0x2098616: lea    rsi,[rbx+0x48]
    0x209861a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x209861f: movups xmm0,XMMWORD PTR [rbx+0x4c]
    0x2098623: movups xmm1,XMMWORD PTR [rbx+0x58]
    0x2098627: movups XMMWORD PTR [r14+0x4c],xmm0
    0x209862c: movups XMMWORD PTR [r14+0x58],xmm1
    0x2098631: lea    rdi,[r14+0x68]
    0x2098635: lea    rsi,[rbx+0x68]
    0x2098639: call   1f0d790 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::operator=(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x209863e: lea    rdi,[r14+0x88]
    0x2098645: lea    rsi,[rbx+0x88]
    0x209864c: call   1f0d790 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::operator=(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x2098651: lea    rdi,[r14+0xa8]
    0x2098658: add    rbx,0xa8
    0x209865f: mov    rsi,rbx
    0x2098662: call   1f0d790 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::operator=(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x2098667: mov    rax,r14
    0x209866a: add    rsp,0x8
    0x209866e: pop    rbx
    0x209866f: pop    r14
    0x2098671: ret
    */
    xp2::unimplemented(0x20985c0);
}

// XP2 pending 0x2098770
DiplomaticTransition::DiplomaticTransition(const GameCore::AI::DiplomaticTransition &) {
    /* XP2 assembly
    0x2098770: push   r15
    0x2098772: push   r14
    0x2098774: push   r13
    0x2098776: push   r12
    0x2098778: push   rbx
    0x2098779: mov    r15,rsi
    0x209877c: mov    rbx,rdi
    0x209877f: mov    eax,DWORD PTR [r15+0x8]
    0x2098783: mov    DWORD PTR [rbx+0x8],eax
    0x2098786: mov    rax,QWORD PTR [r15]
    0x2098789: mov    QWORD PTR [rbx],rax
    0x209878c: lea    rdi,[rbx+0xc]
    0x2098790: lea    rsi,[r15+0xc]
    0x2098794: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2098799: mov    eax,DWORD PTR [r15+0x10]
    0x209879d: mov    DWORD PTR [rbx+0x10],eax
    0x20987a0: lea    r14,[rbx+0x18]
    0x20987a4: lea    rsi,[r15+0x18]
    0x20987a8: mov    rdi,r14
    0x20987ab: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20987b0: mov    rax,QWORD PTR [r15+0x3d]
    0x20987b4: mov    QWORD PTR [rbx+0x3d],rax
    0x20987b8: movups xmm0,XMMWORD PTR [r15+0x20]
    0x20987bd: movups xmm1,XMMWORD PTR [r15+0x30]
    0x20987c2: movups XMMWORD PTR [rbx+0x30],xmm1
    0x20987c6: movups XMMWORD PTR [rbx+0x20],xmm0
    0x20987ca: lea    rdi,[rbx+0x48]
    0x20987ce: lea    rsi,[r15+0x48]
    0x20987d2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20987d7: movups xmm0,XMMWORD PTR [r15+0x4c]
    0x20987dc: movups xmm1,XMMWORD PTR [r15+0x58]
    0x20987e1: movups XMMWORD PTR [rbx+0x58],xmm1
    0x20987e5: movups XMMWORD PTR [rbx+0x4c],xmm0
    0x20987e9: lea    r12,[rbx+0x68]
    0x20987ed: lea    rsi,[r15+0x68]
    0x20987f1: mov    rdi,r12
    0x20987f4: call   1f035c0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x20987f9: lea    r13,[rbx+0x88]
    0x2098800: lea    rsi,[r15+0x88]
    0x2098807: mov    rdi,r13
    0x209880a: call   1f035c0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x209880f: add    rbx,0xa8
    0x2098816: add    r15,0xa8
    0x209881d: mov    rdi,rbx
    0x2098820: mov    rsi,r15
    0x2098823: call   1f035c0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x2098828: pop    rbx
    0x2098829: pop    r12
    0x209882b: pop    r13
    0x209882d: pop    r14
    0x209882f: pop    r15
    0x2098831: ret
    0x2098832: mov    rbx,rax
    0x2098835: mov    rdi,r13
    0x2098838: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x209883d: jmp    2098842
    0x209883f: mov    rbx,rax
    0x2098842: mov    rdi,r12
    0x2098845: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x209884a: jmp    209884f
    0x209884c: mov    rbx,rax
    0x209884f: mov    rdi,r14
    0x2098852: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2098857: mov    rdi,rbx
    0x209885a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2098770);
}

} // namespace xp2::GameCore::AI
