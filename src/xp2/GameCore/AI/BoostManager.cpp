#include "xp2/GameCore/AI/BoostManager.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fc9700
void BoostManager::Initialize(GameCore::Player::Instance * player, unsigned int allowedActiveBoosts) {
    /* XP2 assembly
    0x1fc9700: push   rbp
    0x1fc9701: push   r15
    0x1fc9703: push   r14
    0x1fc9705: push   r12
    0x1fc9707: push   rbx
    0x1fc9708: mov    rbx,rdi
    0x1fc970b: mov    QWORD PTR [rbx],rsi
    0x1fc970e: mov    DWORD PTR [rbx+0x38],edx
    0x1fc9711: lea    rdi,[rbx+0x8]
    0x1fc9715: mov    esi,edx
    0x1fc9717: call   1fb4ca0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x1fc971c: mov    rdi,QWORD PTR [rbx]
    0x1fc971f: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x1fc9724: test   al,al
    0x1fc9726: je     1fc97c2
    0x1fc972c: mov    rdi,QWORD PTR [rbx]
    0x1fc972f: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x1fc9734: mov    ebp,eax
    0x1fc9736: cmp    ebp,0xffffffff
    0x1fc9739: je     1fc9796
    0x1fc973b: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x1fc9740: mov    rdi,rax
    0x1fc9743: mov    esi,ebp
    0x1fc9745: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x1fc974a: mov    rdi,rax
    0x1fc974d: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x1fc9752: mov    r14,rax
    0x1fc9755: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fc975a: mov    rdi,rax
    0x1fc975d: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fc9762: mov    rdi,rax
    0x1fc9765: call   1e20b40 <GameCore::AI::GlobalAi::GetTechBoostHandler()@plt>
    0x1fc976a: mov    r12,rax
    0x1fc976d: lea    r15,[rbx+0x20]
    0x1fc9771: mov    rdi,QWORD PTR [rbx]
    0x1fc9774: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x1fc9779: mov    ebp,eax
    0x1fc977b: mov    rdi,QWORD PTR [rbx]
    0x1fc977e: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x1fc9783: mov    rdi,r12
    0x1fc9786: mov    rsi,r15
    0x1fc9789: mov    rdx,r14
    0x1fc978c: mov    ecx,ebp
    0x1fc978e: mov    r8d,eax
    0x1fc9791: call   1eb7d70 <GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::ExecuteLeaderQuery(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x1fc9796: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fc979b: mov    rdi,rax
    0x1fc979e: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fc97a3: mov    rdi,rax
    0x1fc97a6: call   1f89b50 <GameCore::AI::GlobalAi::GetBoostSupport()@plt>
    0x1fc97ab: add    rbx,0x20
    0x1fc97af: mov    rdi,rax
    0x1fc97b2: mov    rsi,rbx
    0x1fc97b5: pop    rbx
    0x1fc97b6: pop    r12
    0x1fc97b8: pop    r14
    0x1fc97ba: pop    r15
    0x1fc97bc: pop    rbp
    0x1fc97bd: jmp    1e70450 <GameCore::AI::BoostSupportFunctions::SetUpFunctions(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1fc97c2: pop    rbx
    0x1fc97c3: pop    r12
    0x1fc97c5: pop    r14
    0x1fc97c7: pop    r15
    0x1fc97c9: pop    rbp
    0x1fc97ca: ret
    */
    xp2::unimplemented(0x1fc9700);
}

// XP2 pending 0x1fc9820
xp2::Type<"AutoVariableString"> BoostManager::toString() const {
    /* XP2 assembly
    0x1fc9820: push   r14
    0x1fc9822: push   rbx
    0x1fc9823: push   rax
    0x1fc9824: mov    rbx,rsi
    0x1fc9827: mov    r14,rdi
    0x1fc982a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1fc982f: lea    rdi,[rbx+0x8]
    0x1fc9833: call   1f860f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fc9838: mov    DWORD PTR [rsp+0x4],eax
    0x1fc983c: lea    rsi,[rsp+0x4]
    0x1fc9841: mov    rdi,r14
    0x1fc9844: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x1fc9849: lea    rsi,[rip+0xe31420]        # 2dfac70 <_fini+0xc9c>
    0x1fc9850: mov    rdi,r14
    0x1fc9853: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x1fc9858: add    rbx,0x38
    0x1fc985c: mov    rdi,r14
    0x1fc985f: mov    rsi,rbx
    0x1fc9862: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x1fc9867: lea    rsi,[rip+0xe31407]        # 2dfac75 <_fini+0xca1>
    0x1fc986e: mov    rdi,r14
    0x1fc9871: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x1fc9876: mov    rax,r14
    0x1fc9879: add    rsp,0x8
    0x1fc987d: pop    rbx
    0x1fc987e: pop    r14
    0x1fc9880: ret
    0x1fc9881: jmp    1fc9883
    0x1fc9883: mov    rbx,rax
    0x1fc9886: mov    rdi,r14
    0x1fc9889: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fc988e: mov    rdi,rbx
    0x1fc9891: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fc9820);
}

// XP2 pending 0x1fc98a0
BoostManager::BoostManager() {
    /* XP2 assembly
    0x1fc98a0: push   r14
    0x1fc98a2: push   rbx
    0x1fc98a3: push   rax
    0x1fc98a4: mov    rbx,rdi
    0x1fc98a7: lea    r14,[rbx+0x8]
    0x1fc98ab: mov    rdi,r14
    0x1fc98ae: call   1e91fc0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fc98b3: lea    rdi,[rbx+0x20]
    0x1fc98b7: call   1e59280 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fc98bc: mov    DWORD PTR [rbx+0x38],0x0
    0x1fc98c3: add    rsp,0x8
    0x1fc98c7: pop    rbx
    0x1fc98c8: pop    r14
    0x1fc98ca: ret
    0x1fc98cb: mov    rbx,rax
    0x1fc98ce: mov    rdi,r14
    0x1fc98d1: call   1fa0630 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fc98d6: mov    rdi,rbx
    0x1fc98d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fc98a0);
}

// XP2 pending 0x1fc9940
void BoostManager::Uninitialize() {
    /* XP2 assembly
    0x1fc9940: push   rbx
    0x1fc9941: mov    rbx,rdi
    0x1fc9944: lea    rdi,[rbx+0x8]
    0x1fc9948: call   1f0cce0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fc994d: lea    rdi,[rbx+0x20]
    0x1fc9951: call   1e77580 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fc9956: mov    DWORD PTR [rbx+0x38],0x0
    0x1fc995d: mov    QWORD PTR [rbx],0x0
    0x1fc9964: pop    rbx
    0x1fc9965: ret
    */
    xp2::unimplemented(0x1fc9940);
}

// XP2 pending 0x1fc9970
void BoostManager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x1fc9970: push   rbp
    0x1fc9971: push   r14
    0x1fc9973: push   rbx
    0x1fc9974: mov    r14d,esi
    0x1fc9977: mov    rbx,rdi
    0x1fc997a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fc997f: mov    rdi,rax
    0x1fc9982: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fc9987: mov    rdi,rax
    0x1fc998a: call   1e20b40 <GameCore::AI::GlobalAi::GetTechBoostHandler()@plt>
    0x1fc998f: mov    rbp,rax
    0x1fc9992: mov    rdi,QWORD PTR [rbx]
    0x1fc9995: lea    rbx,[rbx+0x20]
    0x1fc9999: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x1fc999e: mov    rdi,rbp
    0x1fc99a1: mov    rsi,rbx
    0x1fc99a4: mov    edx,r14d
    0x1fc99a7: mov    ecx,eax
    0x1fc99a9: pop    rbx
    0x1fc99aa: pop    r14
    0x1fc99ac: pop    rbp
    0x1fc99ad: jmp    1ea6c60 <GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::ExecuteAgendaQuery(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    */
    xp2::unimplemented(0x1fc9970);
}

// XP2 pending 0x1fc99c0
void BoostManager::ManageBoosts(const xp2::Type<"Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1, 0> >"> & desiredCivics, const char * systemName) {
    /* XP2 assembly
    0x1fc99c0: push   rbp
    0x1fc99c1: push   r15
    0x1fc99c3: push   r14
    0x1fc99c5: push   r13
    0x1fc99c7: push   r12
    0x1fc99c9: push   rbx
    0x1fc99ca: sub    rsp,0xb8
    0x1fc99d1: mov    r14,rdx
    0x1fc99d4: mov    rbp,rsi
    0x1fc99d7: mov    r15,rdi
    0x1fc99da: lea    rbx,[rsp+0x28]
    0x1fc99df: mov    rdi,rbx
    0x1fc99e2: call   1e706a0 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fc99e7: mov    rdi,rbp
    0x1fc99ea: call   1f6dc60 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fc99ef: lea    esi,[rax+rax*1]
    0x1fc99f2: mov    rdi,rbx
    0x1fc99f5: call   1f94a80 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x1fc99fa: mov    rdi,rbp
    0x1fc99fd: call   1f22be0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fc9a02: mov    rbx,rax
    0x1fc9a05: mov    rdi,rbp
    0x1fc9a08: call   1e3e060 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fc9a0d: mov    r12,rax
    0x1fc9a10: cmp    rbx,r12
    0x1fc9a13: je     1fc9a45
    0x1fc9a15: lea    r13,[rsp+0x28]
    0x1fc9a1a: lea    rbp,[rsp+0x20]
    0x1fc9a1f: nop
    0x1fc9a20: mov    esi,DWORD PTR [rbx]
    0x1fc9a22: call   1f34580 <GameCore::AI::BoostManager::GetBoostPtr(GameCore::CivicTypes)@plt>
    0x1fc9a27: mov    QWORD PTR [rsp+0x20],rax
    0x1fc9a2c: test   rax,rax
    0x1fc9a2f: je     1fc9a3c
    0x1fc9a31: mov    rdi,r13
    0x1fc9a34: mov    rsi,rbp
    0x1fc9a37: call   1e71830 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Definition::Boost const* const&)@plt>
    0x1fc9a3c: add    rbx,0x4
    0x1fc9a40: cmp    r12,rbx
    0x1fc9a43: jne    1fc9a20
    0x1fc9a45: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x1fc9a4a: mov    rbx,rax
    0x1fc9a4d: mov    rdi,QWORD PTR [r15]
    0x1fc9a50: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x1fc9a55: mov    rdi,rbx
    0x1fc9a58: mov    esi,eax
    0x1fc9a5a: call   1f55590 <GameCore::Game::Eras::GetPlayerEraScorePerCivicBoost(GameCore::PlayerTypes) const@plt>
    0x1fc9a5f: lea    rdi,[rsp+0x18]
    0x1fc9a64: mov    esi,eax
    0x1fc9a66: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fc9a6b: mov    rax,QWORD PTR [rip+0x1b56c46]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x1fc9a72: mov    edx,DWORD PTR [rax]
    0x1fc9a74: mov    rcx,QWORD PTR [r15]
    0x1fc9a77: lea    rdi,[rsp+0x20]
    0x1fc9a7c: lea    rsi,[rsp+0x18]
    0x1fc9a81: mov    r8d,0xffffffff
    0x1fc9a87: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x1fc9a8c: lea    rdi,[rsp+0x8]
    0x1fc9a91: lea    rsi,[rsp+0x20]
    0x1fc9a96: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fc9a9b: mov    rdi,QWORD PTR [r15]
    0x1fc9a9e: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x1fc9aa3: mov    rdi,rsp
    0x1fc9aa6: mov    rsi,rax
    0x1fc9aa9: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x1fc9aae: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fc9ab3: mov    rdi,rax
    0x1fc9ab6: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fc9abb: mov    esi,0x1
    0x1fc9ac0: mov    rdi,rax
    0x1fc9ac3: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x1fc9ac8: lea    rdi,[rsp+0x10]
    0x1fc9acd: lea    rsi,[rsp+0x8]
    0x1fc9ad2: mov    rdx,rsp
    0x1fc9ad5: xor    ecx,ecx
    0x1fc9ad7: mov    r8d,eax
    0x1fc9ada: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x1fc9adf: mov    QWORD PTR [rsp+0x40],r15
    0x1fc9ae4: lea    rdi,[rsp+0x48]
    0x1fc9ae9: lea    rsi,[rsp+0x10]
    0x1fc9aee: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fc9af3: lea    rdi,[rsp+0x50]
    0x1fc9af8: lea    rsi,[rsp+0x40]
    0x1fc9afd: call   1fca230 <std::__1::function<FixedPointT<8u> (int)>::function<GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_0, void>(GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_0)>
    0x1fc9b02: lea    rbx,[rsp+0x80]
    0x1fc9b0a: mov    rdi,rbx
    0x1fc9b0d: mov    rsi,r14
    0x1fc9b10: call   1fca290 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>::function<GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_1, void>(GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_1)>
    0x1fc9b15: lea    rsi,[rsp+0x28]
    0x1fc9b1a: lea    rdx,[rsp+0x50]
    0x1fc9b1f: mov    rdi,r15
    0x1fc9b22: mov    rcx,rbx
    0x1fc9b25: call   1f70210 <GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> > const&, std::__1::function<FixedPointT<8u> (int)>, std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>)@plt>
    0x1fc9b2a: lea    rdi,[rsp+0x80]
    0x1fc9b32: call   1e4d000 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>::~function()@plt>
    0x1fc9b37: lea    rdi,[rsp+0x50]
    0x1fc9b3c: call   1ea3e90 <std::__1::function<FixedPointT<8u> (int)>::~function()@plt>
    0x1fc9b41: lea    rdi,[rsp+0x28]
    0x1fc9b46: call   1f82190 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fc9b4b: add    rsp,0xb8
    0x1fc9b52: pop    rbx
    0x1fc9b53: pop    r12
    0x1fc9b55: pop    r13
    0x1fc9b57: pop    r14
    0x1fc9b59: pop    r15
    0x1fc9b5b: pop    rbp
    0x1fc9b5c: ret
    0x1fc9b5d: mov    rbx,rax
    0x1fc9b60: lea    rdi,[rsp+0x80]
    0x1fc9b68: call   1e4d000 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>::~function()@plt>
    0x1fc9b6d: lea    rdi,[rsp+0x50]
    0x1fc9b72: call   1ea3e90 <std::__1::function<FixedPointT<8u> (int)>::~function()@plt>
    0x1fc9b77: jmp    1fc9b86
    0x1fc9b79: jmp    1fc9b83
    0x1fc9b7b: jmp    1fc9b83
    0x1fc9b7d: jmp    1fc9b83
    0x1fc9b7f: jmp    1fc9b83
    0x1fc9b81: jmp    1fc9b83
    0x1fc9b83: mov    rbx,rax
    0x1fc9b86: lea    rdi,[rsp+0x28]
    0x1fc9b8b: call   1f82190 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fc9b90: mov    rdi,rbx
    0x1fc9b93: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fc99c0);
}

// XP2 pending 0x1fc9ba0
const GameCore::Definition::Boost * BoostManager::GetBoostPtr(GameCore::CivicTypes civic) {
    /* XP2 assembly
    0x1fc9ba0: push   rbx
    0x1fc9ba1: mov    ebx,esi
    0x1fc9ba3: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x1fc9ba8: mov    rdi,rax
    0x1fc9bab: mov    esi,ebx
    0x1fc9bad: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x1fc9bb2: mov    rdi,rax
    0x1fc9bb5: call   1efcb70 <GameCore::Definition::Civic::GetBoostCollectionRef() const@plt>
    0x1fc9bba: mov    rbx,rax
    0x1fc9bbd: mov    rdi,rbx
    0x1fc9bc0: call   1ef0830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::GetCount() const@plt>
    0x1fc9bc5: test   eax,eax
    0x1fc9bc7: je     1fc9bd4
    0x1fc9bc9: xor    esi,esi
    0x1fc9bcb: mov    rdi,rbx
    0x1fc9bce: pop    rbx
    0x1fc9bcf: jmp    1f44880 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::At(unsigned int) const@plt>
    0x1fc9bd4: xor    eax,eax
    0x1fc9bd6: pop    rbx
    0x1fc9bd7: ret
    */
    xp2::unimplemented(0x1fc9ba0);
}

// XP2 pending 0x1fc9be0
void BoostManager::ManageBoosts(const xp2::Type<"Types::Vector<const GameCore::Definition::Boost *, Types::LinearAlloc::Default<1, 0> >"> & desiredBoosts, xp2::Type<"GameCore::AI::BoostManager::BoostPresentValue"> valueFcn, xp2::Type<"GameCore::AI::BoostManager::TreeSystemName"> nameFcn) {
    /* XP2 assembly
    0x1fc9be0: push   rbp
    0x1fc9be1: push   r15
    0x1fc9be3: push   r14
    0x1fc9be5: push   r13
    0x1fc9be7: push   r12
    0x1fc9be9: push   rbx
    0x1fc9bea: sub    rsp,0x138
    0x1fc9bf1: mov    QWORD PTR [rsp+0x40],rcx
    0x1fc9bf6: mov    QWORD PTR [rsp+0x28],rdx
    0x1fc9bfb: mov    r14,rsi
    0x1fc9bfe: mov    r12,rdi
    0x1fc9c01: mov    rdi,QWORD PTR [r12]
    0x1fc9c05: test   rdi,rdi
    0x1fc9c08: je     1fca1b4
    0x1fc9c0e: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x1fc9c13: test   al,al
    0x1fc9c15: jne    1fca1b4
    0x1fc9c1b: lea    rbx,[r12+0x8]
    0x1fc9c20: mov    rdi,rbx
    0x1fc9c23: call   1ee7400 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fc9c28: mov    rbp,rax
    0x1fc9c2b: mov    QWORD PTR [rsp+0x10],rbx
    0x1fc9c30: mov    rdi,rbx
    0x1fc9c33: call   1f3a4f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fc9c38: mov    rbx,rax
    0x1fc9c3b: cmp    rbp,rbx
    0x1fc9c3e: je     1fc9c69
    0x1fc9c40: mov    rdi,QWORD PTR [r12]
    0x1fc9c44: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x1fc9c49: mov    esi,DWORD PTR [rbp+0x0]
    0x1fc9c4c: mov    rdi,rax
    0x1fc9c4f: call   1e870d0 <GameCore::AI::Control::Manager::Find(unsigned int)@plt>
    0x1fc9c54: test   rax,rax
    0x1fc9c57: jne    1fc9c60
    0x1fc9c59: mov    DWORD PTR [rbp+0x0],0xffffffff
    0x1fc9c60: add    rbp,0x8
    0x1fc9c64: cmp    rbx,rbp
    0x1fc9c67: jne    1fc9c40
    0x1fc9c69: mov    rbp,QWORD PTR [rsp+0x10]
    0x1fc9c6e: mov    rdi,rbp
    0x1fc9c71: call   1ee7400 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fc9c76: mov    rbx,rax
    0x1fc9c79: mov    rdi,rbp
    0x1fc9c7c: call   1f3a4f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fc9c81: mov    rdi,rbx
    0x1fc9c84: mov    rsi,rax
    0x1fc9c87: call   1fca550 <GameCore::AI::BoostManager::BoostManagement* std::__1::remove_if<GameCore::AI::BoostManager::BoostManagement*, GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> > const&, std::__1::function<FixedPointT<8u> (int)>, std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>)::$_4>(GameCore::AI::BoostManager::BoostManagement*, GameCore::AI::BoostManager::BoostManagement*, GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> > const&, std::__1::function<FixedPointT<8u> (int)>, std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>)::$_4)>
    0x1fc9c8c: mov    rbx,rax
    0x1fc9c8f: mov    rdi,rbp
    0x1fc9c92: call   1f3a4f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fc9c97: mov    rdi,rbp
    0x1fc9c9a: mov    rsi,rbx
    0x1fc9c9d: mov    rdx,rax
    0x1fc9ca0: call   1f8f9a0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::BoostManager::BoostManagement*, GameCore::AI::BoostManager::BoostManagement*)@plt>
    0x1fc9ca5: mov    rdi,rbp
    0x1fc9ca8: call   1f860f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fc9cad: cmp    eax,DWORD PTR [r12+0x38]
    0x1fc9cb2: jae    1fca1b4
    0x1fc9cb8: mov    rdi,r14
    0x1fc9cbb: call   1ef3800 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fc9cc0: mov    r13,rax
    0x1fc9cc3: mov    rdi,r14
    0x1fc9cc6: call   1f0bf70 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fc9ccb: mov    r14,rax
    0x1fc9cce: cmp    r13,r14
    0x1fc9cd1: je     1fca1b4
    0x1fc9cd7: lea    rax,[r12+0x20]
    0x1fc9cdc: mov    QWORD PTR [rsp+0x38],rax
    0x1fc9ce1: mov    QWORD PTR [rsp+0x18],r14
    0x1fc9ce6: jmp    1fc9d00
    0x1fc9ce8: mov    r14d,0xffffffff
    0x1fc9cee: jmp    1fc9fa4
    0x1fc9cf3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fc9d00: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9d04: call   1e96500 <GameCore::Definition::Boost::GetBoostReference() const@plt>
    0x1fc9d09: mov    rdi,rax
    0x1fc9d0c: call   1ed2af0 <GameCore::Definition::BoostName::GetBoostValue() const@plt>
    0x1fc9d11: movsxd rsi,eax
    0x1fc9d14: mov    rdi,QWORD PTR [rsp+0x38]
    0x1fc9d19: call   1ed4d10 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fc9d1e: mov    r15,rax
    0x1fc9d21: mov    rdi,r15
    0x1fc9d24: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x1fc9d29: test   al,al
    0x1fc9d2b: je     1fc9d38
    0x1fc9d2d: cmp    DWORD PTR [r15+0x8],0xffffffff
    0x1fc9d32: je     1fca1a7
    0x1fc9d38: cmp    QWORD PTR [r15+0x40],0x0
    0x1fc9d3d: je     1fc9d5b
    0x1fc9d3f: mov    rdi,r15
    0x1fc9d42: add    rdi,0x20
    0x1fc9d46: mov    rsi,QWORD PTR [r13+0x0]
    0x1fc9d4a: mov    rdx,QWORD PTR [r12]
    0x1fc9d4e: call   1f450d0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator()(GameCore::Definition::Boost const&, GameCore::Player::Instance const&) const@plt>
    0x1fc9d53: test   al,al
    0x1fc9d55: jne    1fca1a7
    0x1fc9d5b: cmp    DWORD PTR [r15+0xc],0xffffffff
    0x1fc9d60: je     1fc9db2
    0x1fc9d62: mov    rbx,QWORD PTR [rsp+0x10]
    0x1fc9d67: mov    rdi,rbx
    0x1fc9d6a: call   1ee7400 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fc9d6f: mov    rbp,rax
    0x1fc9d72: mov    rdi,rbx
    0x1fc9d75: call   1f3a4f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fc9d7a: cmp    rbp,rax
    0x1fc9d7d: je     1fc9db2
    0x1fc9d7f: mov    ecx,DWORD PTR [r15+0xc]
    0x1fc9d83: add    rbp,0x8
    0x1fc9d87: xor    edx,edx
    0x1fc9d89: nop    DWORD PTR [rax+0x0]
    0x1fc9d90: lea    rsi,[rbp+0x8]
    0x1fc9d94: cmp    DWORD PTR [rbp-0x4],ecx
    0x1fc9d97: mov    bl,0x1
    0x1fc9d99: je     1fc9d9d
    0x1fc9d9b: mov    ebx,edx
    0x1fc9d9d: je     1fc9da9
    0x1fc9d9f: cmp    rax,rbp
    0x1fc9da2: mov    rbp,rsi
    0x1fc9da5: mov    edx,ebx
    0x1fc9da7: jne    1fc9d90
    0x1fc9da9: test   bl,0x1
    0x1fc9dac: jne    1fca1a7
    0x1fc9db2: lea    rdi,[rsp+0x58]
    0x1fc9db7: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x1fc9dbc: mov    DWORD PTR [rsp+0x110],0x32
    0x1fc9dc7: mov    rdi,QWORD PTR [r12]
    0x1fc9dcb: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fc9dd0: mov    rbx,rax
    0x1fc9dd3: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9dd7: call   1ea42c0 <GameCore::Definition::Boost::GetBuildingReference() const@plt>
    0x1fc9ddc: test   rax,rax
    0x1fc9ddf: je     1fc9df6
    0x1fc9de1: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9de5: call   1ea42c0 <GameCore::Definition::Boost::GetBuildingReference() const@plt>
    0x1fc9dea: mov    rdi,rax
    0x1fc9ded: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fc9df2: mov    esi,eax
    0x1fc9df4: jmp    1fc9dfb
    0x1fc9df6: mov    esi,0xffffffff
    0x1fc9dfb: mov    rdi,rbx
    0x1fc9dfe: call   1f3ba00 <GameCore::Player::Cities::GetBuildBuilding(GameCore::BuildingTypes) const@plt>
    0x1fc9e03: mov    DWORD PTR [rsp+0x5c],eax
    0x1fc9e07: mov    rdi,QWORD PTR [r12]
    0x1fc9e0b: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x1fc9e10: mov    rbx,rax
    0x1fc9e13: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9e17: call   1e965c0 <GameCore::Definition::Boost::GetUnit1Reference() const@plt>
    0x1fc9e1c: test   rax,rax
    0x1fc9e1f: je     1fc9e36
    0x1fc9e21: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9e25: call   1e965c0 <GameCore::Definition::Boost::GetUnit1Reference() const@plt>
    0x1fc9e2a: mov    rdi,rax
    0x1fc9e2d: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x1fc9e32: mov    esi,eax
    0x1fc9e34: jmp    1fc9e3b
    0x1fc9e36: mov    esi,0xffffffff
    0x1fc9e3b: mov    rdi,rbx
    0x1fc9e3e: call   1e77590 <GameCore::Player::Units::GetBuildUnit(GameCore::UnitTypes) const@plt>
    0x1fc9e43: mov    DWORD PTR [rsp+0xb4],eax
    0x1fc9e4a: mov    rdi,QWORD PTR [r12]
    0x1fc9e4e: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x1fc9e53: mov    rbx,rax
    0x1fc9e56: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9e5a: call   1e69470 <GameCore::Definition::Boost::GetUnit2Reference() const@plt>
    0x1fc9e5f: test   rax,rax
    0x1fc9e62: je     1fc9e79
    0x1fc9e64: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9e68: call   1e69470 <GameCore::Definition::Boost::GetUnit2Reference() const@plt>
    0x1fc9e6d: mov    rdi,rax
    0x1fc9e70: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x1fc9e75: mov    esi,eax
    0x1fc9e77: jmp    1fc9e7e
    0x1fc9e79: mov    esi,0xffffffff
    0x1fc9e7e: mov    rdi,rbx
    0x1fc9e81: call   1e77590 <GameCore::Player::Units::GetBuildUnit(GameCore::UnitTypes) const@plt>
    0x1fc9e86: mov    DWORD PTR [rsp+0xb8],eax
    0x1fc9e8d: mov    rdi,QWORD PTR [r12]
    0x1fc9e91: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x1fc9e96: mov    rbx,rax
    0x1fc9e99: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9e9d: call   1f39ff0 <GameCore::Definition::Boost::GetDistrictReference() const@plt>
    0x1fc9ea2: test   rax,rax
    0x1fc9ea5: je     1fc9ebc
    0x1fc9ea7: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9eab: call   1f39ff0 <GameCore::Definition::Boost::GetDistrictReference() const@plt>
    0x1fc9eb0: mov    rdi,rax
    0x1fc9eb3: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x1fc9eb8: mov    esi,eax
    0x1fc9eba: jmp    1fc9ec1
    0x1fc9ebc: mov    esi,0xffffffff
    0x1fc9ec1: mov    rdi,rbx
    0x1fc9ec4: call   1f30da0 <GameCore::Player::Districts::GetBuildDistrict(GameCore::DistrictTypes) const@plt>
    0x1fc9ec9: mov    DWORD PTR [rsp+0x74],eax
    0x1fc9ecd: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9ed1: call   1e3f2c0 <GameCore::Definition::Boost::GetImprovementReference() const@plt>
    0x1fc9ed6: mov    rcx,rax
    0x1fc9ed9: mov    ebp,0xffffffff
    0x1fc9ede: mov    eax,0xffffffff
    0x1fc9ee3: test   rcx,rcx
    0x1fc9ee6: je     1fc9ef9
    0x1fc9ee8: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9eec: call   1e3f2c0 <GameCore::Definition::Boost::GetImprovementReference() const@plt>
    0x1fc9ef1: mov    rdi,rax
    0x1fc9ef4: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x1fc9ef9: mov    DWORD PTR [rsp+0x90],eax
    0x1fc9f00: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9f04: call   1e3cf20 <GameCore::Definition::Boost::GetBoostingTechReference() const@plt>
    0x1fc9f09: test   rax,rax
    0x1fc9f0c: lea    rbx,[rsp+0x20]
    0x1fc9f11: je     1fc9f26
    0x1fc9f13: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9f17: call   1e3cf20 <GameCore::Definition::Boost::GetBoostingTechReference() const@plt>
    0x1fc9f1c: mov    rdi,rax
    0x1fc9f1f: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x1fc9f24: mov    ebp,eax
    0x1fc9f26: mov    DWORD PTR [rsp+0xa8],ebp
    0x1fc9f2d: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9f31: call   1f4e2b0 <GameCore::Definition::Boost::GetTechnologyReference() const@plt>
    0x1fc9f36: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9f3a: test   rax,rax
    0x1fc9f3d: je     1fc9f61
    0x1fc9f3f: call   1f4e2b0 <GameCore::Definition::Boost::GetTechnologyReference() const@plt>
    0x1fc9f44: mov    rdi,rax
    0x1fc9f47: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x1fc9f4c: mov    r14d,eax
    0x1fc9f4f: mov    rdi,rbx
    0x1fc9f52: mov    rsi,QWORD PTR [rsp+0x28]
    0x1fc9f57: mov    edx,r14d
    0x1fc9f5a: call   1f3ad40 <std::__1::function<FixedPointT<8u> (int)>::operator()(int) const@plt>
    0x1fc9f5f: jmp    1fc9f93
    0x1fc9f61: call   1e90230 <GameCore::Definition::Boost::GetCivicReference() const@plt>
    0x1fc9f66: test   rax,rax
    0x1fc9f69: je     1fc9ce8
    0x1fc9f6f: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9f73: call   1e90230 <GameCore::Definition::Boost::GetCivicReference() const@plt>
    0x1fc9f78: mov    rdi,rax
    0x1fc9f7b: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x1fc9f80: mov    r14d,eax
    0x1fc9f83: mov    rdi,rbx
    0x1fc9f86: mov    rsi,QWORD PTR [rsp+0x28]
    0x1fc9f8b: mov    edx,r14d
    0x1fc9f8e: call   1f3ad40 <std::__1::function<FixedPointT<8u> (int)>::operator()(int) const@plt>
    0x1fc9f93: mov    rdi,rbx
    0x1fc9f96: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1fc9f9b: sar    eax,1
    0x1fc9f9d: mov    DWORD PTR [rsp+0x118],eax
    0x1fc9fa4: mov    rdi,r15
    0x1fc9fa7: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x1fc9fac: test   al,al
    0x1fc9fae: je     1fca06d
    0x1fc9fb4: cmp    DWORD PTR [r15+0x8],0xffffffff
    0x1fc9fb9: mov    r14,QWORD PTR [rsp+0x18]
    0x1fc9fbe: je     1fca188
    0x1fc9fc4: mov    rdi,QWORD PTR [r12]
    0x1fc9fc8: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x1fc9fcd: mov    rbx,rax
    0x1fc9fd0: mov    ebp,DWORD PTR [r15+0x8]
    0x1fc9fd4: lea    rdi,[rsp+0x48]
    0x1fc9fd9: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1fc9fde: mov    ecx,0x1
    0x1fc9fe3: mov    rdi,rbx
    0x1fc9fe6: mov    esi,ebp
    0x1fc9fe8: lea    rdx,[rsp+0x48]
    0x1fc9fed: call   1f5b0d0 <GameCore::AI::Military::StartMilitaryOperation(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x1fc9ff2: mov    rbp,rax
    0x1fc9ff5: test   rbp,rbp
    0x1fc9ff8: je     1fca188
    0x1fc9ffe: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fca003: call   1eaee50 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x1fca008: mov    rdi,rbp
    0x1fca00b: call   1ef1700 <GameCore::AI::Operation::Operation::GetTreeControlId() const@plt>
    0x1fca010: mov    ebx,eax
    0x1fca012: mov    r14,QWORD PTR [rsp+0x10]
    0x1fca017: mov    rdi,r14
    0x1fca01a: call   1f588e0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1fca01f: mov    DWORD PTR [rax],ebx
    0x1fca021: mov    ebx,DWORD PTR [r15+0xc]
    0x1fca025: mov    rdi,r14
    0x1fca028: mov    r14,QWORD PTR [rsp+0x18]
    0x1fca02d: call   1f588e0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1fca032: mov    DWORD PTR [rax+0x4],ebx
    0x1fca035: mov    rdi,rbp
    0x1fca038: call   1e654a0 <GameCore::AI::Operation::Operation::GetTreeManagerId() const@plt>
    0x1fca03d: mov    ebx,eax
    0x1fca03f: mov    rdi,QWORD PTR [r12]
    0x1fca043: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x1fca048: mov    rdi,rax
    0x1fca04b: mov    esi,ebx
    0x1fca04d: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x1fca052: test   rax,rax
    0x1fca055: je     1fca188
    0x1fca05b: mov    rdi,rax
    0x1fca05e: lea    rsi,[rsp+0x58]
    0x1fca063: call   1e487e0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignTrigger(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x1fca068: jmp    1fca188
    0x1fca06d: mov    rdi,QWORD PTR [r12]
    0x1fca071: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x1fca076: mov    rbp,rax
    0x1fca079: mov    rdi,r15
    0x1fca07c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x1fca081: mov    rdi,rbx
    0x1fca084: mov    rsi,rax
    0x1fca087: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x1fca08c: test   r14d,r14d
    0x1fca08f: js     1fca0bb
    0x1fca091: lea    rbx,[rsp+0x30]
    0x1fca096: mov    rdi,rbx
    0x1fca099: mov    rsi,QWORD PTR [rsp+0x40]
    0x1fca09e: mov    edx,r14d
    0x1fca0a1: call   1e380c0 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>::operator()(int) const@plt>
    0x1fca0a6: mov    rdi,rbx
    0x1fca0a9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x1fca0ae: mov    r14,QWORD PTR [rsp+0x18]
    0x1fca0b3: mov    cl,0x1
    0x1fca0b5: mov    DWORD PTR [rsp+0xc],ecx
    0x1fca0b9: jmp    1fca0cf
    0x1fca0bb: mov    DWORD PTR [rsp+0xc],0x0
    0x1fca0c3: lea    rax,[rip+0xf44ab7]        # 2f0eb81 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x291>
    0x1fca0ca: mov    r14,QWORD PTR [rsp+0x18]
    0x1fca0cf: lea    rbx,[rsp+0x50]
    0x1fca0d4: mov    rdi,rbx
    0x1fca0d7: mov    rsi,rax
    0x1fca0da: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x1fca0df: mov    rdi,rbp
    0x1fca0e2: lea    rsi,[rsp+0x20]
    0x1fca0e7: mov    rdx,rbx
    0x1fca0ea: call   1e0c530 <GameCore::AI::BehaviorTree::Manager::CreateOneUseBehaviorTree(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x1fca0ef: mov    rbp,rax
    0x1fca0f2: mov    rdi,rbx
    0x1fca0f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fca0fa: cmp    BYTE PTR [rsp+0xc],0x0
    0x1fca0ff: je     1fca10b
    0x1fca101: lea    rdi,[rsp+0x30]
    0x1fca106: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fca10b: lea    rdi,[rsp+0x20]
    0x1fca110: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fca115: test   rbp,rbp
    0x1fca118: je     1fca188
    0x1fca11a: mov    rsi,QWORD PTR [r12]
    0x1fca11e: mov    edx,0x2
    0x1fca123: mov    rdi,rbp
    0x1fca126: call   1ecda90 <GameCore::AI::BehaviorTree::BehaviorTree::AddToAiControl(GameCore::Player::Instance&, GameCore::AI::Control::ControlPriority)@plt>
    0x1fca12b: mov    rdi,QWORD PTR [r13+0x0]
    0x1fca12f: call   1e96500 <GameCore::Definition::Boost::GetBoostReference() const@plt>
    0x1fca134: mov    rdi,rax
    0x1fca137: call   1ed2af0 <GameCore::Definition::BoostName::GetBoostValue() const@plt>
    0x1fca13c: cmp    eax,0xc
    0x1fca13f: jne    1fca149
    0x1fca141: mov    BYTE PTR [rsp+0x108],0x1
    0x1fca149: mov    rdi,rbp
    0x1fca14c: lea    rsi,[rsp+0x58]
    0x1fca151: call   1e487e0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignTrigger(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x1fca156: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fca15b: call   1eaee50 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x1fca160: mov    rdi,rbp
    0x1fca163: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x1fca168: mov    ebx,eax
    0x1fca16a: mov    rbp,QWORD PTR [rsp+0x10]
    0x1fca16f: mov    rdi,rbp
    0x1fca172: call   1f588e0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1fca177: mov    DWORD PTR [rax],ebx
    0x1fca179: mov    ebx,DWORD PTR [r15+0xc]
    0x1fca17d: mov    rdi,rbp
    0x1fca180: call   1f588e0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1fca185: mov    DWORD PTR [rax+0x4],ebx
    0x1fca188: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fca18d: call   1f860f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fca192: mov    ebx,eax
    0x1fca194: mov    ebp,DWORD PTR [r12+0x38]
    0x1fca199: lea    rdi,[rsp+0x58]
    0x1fca19e: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x1fca1a3: cmp    ebx,ebp
    0x1fca1a5: jae    1fca1b4
    0x1fca1a7: add    r13,0x8
    0x1fca1ab: cmp    r13,r14
    0x1fca1ae: jne    1fc9d00
    0x1fca1b4: add    rsp,0x138
    0x1fca1bb: pop    rbx
    0x1fca1bc: pop    r12
    0x1fca1be: pop    r13
    0x1fca1c0: pop    r14
    0x1fca1c2: pop    r15
    0x1fca1c4: pop    rbp
    0x1fca1c5: ret
    0x1fca1c6: jmp    1fca214
    0x1fca1c8: jmp    1fca214
    0x1fca1ca: mov    rbp,rax
    0x1fca1cd: jmp    1fca1f4
    0x1fca1cf: mov    rbp,rax
    0x1fca1d2: jmp    1fca1fe
    0x1fca1d4: mov    rbp,rax
    0x1fca1d7: lea    rdi,[rsp+0x50]
    0x1fca1dc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fca1e1: cmp    BYTE PTR [rsp+0xc],0x0
    0x1fca1e6: jne    1fca1f4
    0x1fca1e8: jmp    1fca1fe
    0x1fca1ea: mov    rbp,rax
    0x1fca1ed: cmp    BYTE PTR [rsp+0xc],0x0
    0x1fca1f2: je     1fca1fe
    0x1fca1f4: lea    rdi,[rsp+0x30]
    0x1fca1f9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fca1fe: lea    rdi,[rsp+0x20]
    0x1fca203: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fca208: jmp    1fca217
    0x1fca20a: jmp    1fca214
    0x1fca20c: jmp    1fca214
    0x1fca20e: jmp    1fca214
    0x1fca210: jmp    1fca214
    0x1fca212: jmp    1fca214
    0x1fca214: mov    rbp,rax
    0x1fca217: lea    rdi,[rsp+0x58]
    0x1fca21c: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x1fca221: mov    rdi,rbp
    0x1fca224: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fc9be0);
}

// XP2 pending 0x1fca2b0
void BoostManager::ManageBoosts(const xp2::Type<"Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1, 0> >"> & desiredTechs, const char * systemName) {
    /* XP2 assembly
    0x1fca2b0: push   rbp
    0x1fca2b1: push   r15
    0x1fca2b3: push   r14
    0x1fca2b5: push   r13
    0x1fca2b7: push   r12
    0x1fca2b9: push   rbx
    0x1fca2ba: sub    rsp,0xb8
    0x1fca2c1: mov    r14,rdx
    0x1fca2c4: mov    rbp,rsi
    0x1fca2c7: mov    r15,rdi
    0x1fca2ca: lea    rbx,[rsp+0x28]
    0x1fca2cf: mov    rdi,rbx
    0x1fca2d2: call   1e706a0 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fca2d7: mov    rdi,rbp
    0x1fca2da: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fca2df: lea    esi,[rax+rax*1]
    0x1fca2e2: mov    rdi,rbx
    0x1fca2e5: call   1f94a80 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x1fca2ea: mov    rdi,rbp
    0x1fca2ed: call   1f64a30 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fca2f2: mov    rbx,rax
    0x1fca2f5: mov    rdi,rbp
    0x1fca2f8: call   1eb3d60 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fca2fd: mov    r12,rax
    0x1fca300: cmp    rbx,r12
    0x1fca303: je     1fca335
    0x1fca305: lea    r13,[rsp+0x28]
    0x1fca30a: lea    rbp,[rsp+0x20]
    0x1fca30f: nop
    0x1fca310: mov    esi,DWORD PTR [rbx]
    0x1fca312: call   1f8f260 <GameCore::AI::BoostManager::GetBoostPtr(GameCore::TechTypes)@plt>
    0x1fca317: mov    QWORD PTR [rsp+0x20],rax
    0x1fca31c: test   rax,rax
    0x1fca31f: je     1fca32c
    0x1fca321: mov    rdi,r13
    0x1fca324: mov    rsi,rbp
    0x1fca327: call   1e71830 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Definition::Boost const* const&)@plt>
    0x1fca32c: add    rbx,0x4
    0x1fca330: cmp    r12,rbx
    0x1fca333: jne    1fca310
    0x1fca335: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x1fca33a: mov    rbx,rax
    0x1fca33d: mov    rdi,QWORD PTR [r15]
    0x1fca340: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x1fca345: mov    rdi,rbx
    0x1fca348: mov    esi,eax
    0x1fca34a: call   1e0af10 <GameCore::Game::Eras::GetPlayerEraScorePerTechBoost(GameCore::PlayerTypes) const@plt>
    0x1fca34f: lea    rdi,[rsp+0x18]
    0x1fca354: mov    esi,eax
    0x1fca356: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fca35b: mov    rax,QWORD PTR [rip+0x1b56356]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x1fca362: mov    edx,DWORD PTR [rax]
    0x1fca364: mov    rcx,QWORD PTR [r15]
    0x1fca367: lea    rdi,[rsp+0x20]
    0x1fca36c: lea    rsi,[rsp+0x18]
    0x1fca371: mov    r8d,0xffffffff
    0x1fca377: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x1fca37c: lea    rdi,[rsp+0x8]
    0x1fca381: lea    rsi,[rsp+0x20]
    0x1fca386: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fca38b: mov    rdi,QWORD PTR [r15]
    0x1fca38e: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x1fca393: mov    rdi,rsp
    0x1fca396: mov    rsi,rax
    0x1fca399: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x1fca39e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fca3a3: mov    rdi,rax
    0x1fca3a6: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fca3ab: mov    esi,0x1
    0x1fca3b0: mov    rdi,rax
    0x1fca3b3: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x1fca3b8: lea    rdi,[rsp+0x10]
    0x1fca3bd: lea    rsi,[rsp+0x8]
    0x1fca3c2: mov    rdx,rsp
    0x1fca3c5: xor    ecx,ecx
    0x1fca3c7: mov    r8d,eax
    0x1fca3ca: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x1fca3cf: mov    QWORD PTR [rsp+0x40],r15
    0x1fca3d4: lea    rdi,[rsp+0x48]
    0x1fca3d9: lea    rsi,[rsp+0x10]
    0x1fca3de: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fca3e3: lea    rdi,[rsp+0x50]
    0x1fca3e8: lea    rsi,[rsp+0x40]
    0x1fca3ed: call   1fca4d0 <std::__1::function<FixedPointT<8u> (int)>::function<GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_2, void>(GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_2)>
    0x1fca3f2: lea    rbx,[rsp+0x80]
    0x1fca3fa: mov    rdi,rbx
    0x1fca3fd: mov    rsi,r14
    0x1fca400: call   1fca530 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>::function<GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_3, void>(GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_3)>
    0x1fca405: lea    rsi,[rsp+0x28]
    0x1fca40a: lea    rdx,[rsp+0x50]
    0x1fca40f: mov    rdi,r15
    0x1fca412: mov    rcx,rbx
    0x1fca415: call   1f70210 <GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> > const&, std::__1::function<FixedPointT<8u> (int)>, std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>)@plt>
    0x1fca41a: lea    rdi,[rsp+0x80]
    0x1fca422: call   1e4d000 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>::~function()@plt>
    0x1fca427: lea    rdi,[rsp+0x50]
    0x1fca42c: call   1ea3e90 <std::__1::function<FixedPointT<8u> (int)>::~function()@plt>
    0x1fca431: lea    rdi,[rsp+0x28]
    0x1fca436: call   1f82190 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fca43b: add    rsp,0xb8
    0x1fca442: pop    rbx
    0x1fca443: pop    r12
    0x1fca445: pop    r13
    0x1fca447: pop    r14
    0x1fca449: pop    r15
    0x1fca44b: pop    rbp
    0x1fca44c: ret
    0x1fca44d: mov    rbx,rax
    0x1fca450: lea    rdi,[rsp+0x80]
    0x1fca458: call   1e4d000 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>::~function()@plt>
    0x1fca45d: lea    rdi,[rsp+0x50]
    0x1fca462: call   1ea3e90 <std::__1::function<FixedPointT<8u> (int)>::~function()@plt>
    0x1fca467: jmp    1fca476
    0x1fca469: jmp    1fca473
    0x1fca46b: jmp    1fca473
    0x1fca46d: jmp    1fca473
    0x1fca46f: jmp    1fca473
    0x1fca471: jmp    1fca473
    0x1fca473: mov    rbx,rax
    0x1fca476: lea    rdi,[rsp+0x28]
    0x1fca47b: call   1f82190 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fca480: mov    rdi,rbx
    0x1fca483: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fca2b0);
}

// XP2 pending 0x1fca490
const GameCore::Definition::Boost * BoostManager::GetBoostPtr(GameCore::TechTypes tech) {
    /* XP2 assembly
    0x1fca490: push   rbx
    0x1fca491: mov    ebx,esi
    0x1fca493: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x1fca498: mov    rdi,rax
    0x1fca49b: mov    esi,ebx
    0x1fca49d: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x1fca4a2: mov    rdi,rax
    0x1fca4a5: call   1fb7340 <GameCore::Definition::Technology::GetBoostCollectionReference() const@plt>
    0x1fca4aa: mov    rbx,rax
    0x1fca4ad: mov    rdi,rbx
    0x1fca4b0: call   1ef0830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::GetCount() const@plt>
    0x1fca4b5: test   eax,eax
    0x1fca4b7: je     1fca4c4
    0x1fca4b9: xor    esi,esi
    0x1fca4bb: mov    rdi,rbx
    0x1fca4be: pop    rbx
    0x1fca4bf: jmp    1f44880 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::At(unsigned int) const@plt>
    0x1fca4c4: xor    eax,eax
    0x1fca4c6: pop    rbx
    0x1fca4c7: ret
    */
    xp2::unimplemented(0x1fca490);
}

// XP2 pending 0x2043a50
BoostManager::~BoostManager() {
    /* XP2 assembly
    0x2043a50: push   rbx
    0x2043a51: mov    rbx,rdi
    0x2043a54: lea    rdi,[rbx+0x20]
    0x2043a58: call   1ea49b0 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2043a5d: add    rbx,0x8
    0x2043a61: mov    rdi,rbx
    0x2043a64: pop    rbx
    0x2043a65: jmp    1fa0630 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2043a50);
}

// XP2 pending 0x2043ab0
GameCore::AI::BoostManager & BoostManager::operator=(GameCore::AI::BoostManager &&) {
    /* XP2 assembly
    0x2043ab0: push   r14
    0x2043ab2: push   rbx
    0x2043ab3: push   rax
    0x2043ab4: mov    r14,rsi
    0x2043ab7: mov    rbx,rdi
    0x2043aba: mov    rax,QWORD PTR [r14]
    0x2043abd: mov    QWORD PTR [rbx],rax
    0x2043ac0: lea    rdi,[rbx+0x8]
    0x2043ac4: lea    rsi,[r14+0x8]
    0x2043ac8: call   1f38190 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2043acd: lea    rdi,[rbx+0x20]
    0x2043ad1: lea    rsi,[r14+0x20]
    0x2043ad5: call   1f97ce0 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2043ada: mov    eax,DWORD PTR [r14+0x38]
    0x2043ade: mov    DWORD PTR [rbx+0x38],eax
    0x2043ae1: mov    rax,rbx
    0x2043ae4: add    rsp,0x8
    0x2043ae8: pop    rbx
    0x2043ae9: pop    r14
    0x2043aeb: ret
    */
    xp2::unimplemented(0x2043ab0);
}

} // namespace xp2::GameCore::AI
