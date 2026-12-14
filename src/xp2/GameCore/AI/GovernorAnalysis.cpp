#include "xp2/GameCore/AI/GovernorAnalysis.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2116130
xp2::Type<"AutoVariableString"> GovernorAnalysis::toString() const {
    /* XP2 assembly
    0x2116130: push   r14
    0x2116132: push   rbx
    0x2116133: push   rax
    0x2116134: mov    r14,rsi
    0x2116137: mov    rbx,rdi
    0x211613a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x211613f: mov    esi,0x40
    0x2116144: mov    rdi,rbx
    0x2116147: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x211614c: mov    edx,DWORD PTR [r14+0x8]
    0x2116150: lea    rsi,[rip+0xd116f0]        # 2e27847 <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x37>
    0x2116157: xor    eax,eax
    0x2116159: mov    rdi,rbx
    0x211615c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2116161: lea    rsi,[rip+0xd116fd]        # 2e27865 <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x55>
    0x2116168: mov    rdi,rbx
    0x211616b: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2116170: lea    rsi,[r14+0x10]
    0x2116174: mov    rdi,rbx
    0x2116177: call   1ed8340 <AutoVariableString& operator<< <GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211617c: lea    rsi,[rip+0xd116ee]        # 2e27871 <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x61>
    0x2116183: mov    rdi,rbx
    0x2116186: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x211618b: add    r14,0x28
    0x211618f: mov    rdi,rbx
    0x2116192: mov    rsi,r14
    0x2116195: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211619a: mov    rax,rbx
    0x211619d: add    rsp,0x8
    0x21161a1: pop    rbx
    0x21161a2: pop    r14
    0x21161a4: ret
    0x21161a5: mov    r14,rax
    0x21161a8: mov    rdi,rbx
    0x21161ab: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21161b0: mov    rdi,r14
    0x21161b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2116130);
}

// XP2 pending 0x2116270
GovernorAnalysis::GovernorAnalysis() {
    /* XP2 assembly
    0x2116270: push   r14
    0x2116272: push   rbx
    0x2116273: push   rax
    0x2116274: mov    rbx,rdi
    0x2116277: mov    QWORD PTR [rbx],0x0
    0x211627e: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x2116285: lea    r14,[rbx+0x10]
    0x2116289: mov    rdi,r14
    0x211628c: call   1e0b7e0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2116291: add    rbx,0x28
    0x2116295: mov    rdi,rbx
    0x2116298: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x211629d: add    rsp,0x8
    0x21162a1: pop    rbx
    0x21162a2: pop    r14
    0x21162a4: ret
    0x21162a5: mov    rbx,rax
    0x21162a8: mov    rdi,r14
    0x21162ab: call   1f6ae50 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21162b0: mov    rdi,rbx
    0x21162b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2116270);
}

// XP2 pending 0x21162c0
void GovernorAnalysis::Initialize(GameCore::GovernorTypes governor, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21162c0: push   rbx
    0x21162c1: mov    rbx,rdi
    0x21162c4: mov    QWORD PTR [rbx],rdx
    0x21162c7: mov    DWORD PTR [rbx+0x8],esi
    0x21162ca: lea    rdi,[rbx+0x10]
    0x21162ce: call   1fb4560 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21162d3: add    rbx,0x28
    0x21162d7: mov    rdi,rbx
    0x21162da: pop    rbx
    0x21162db: jmp    1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x21162c0);
}

// XP2 pending 0x21162e0
void GovernorAnalysis::Evaluate() {
    /* XP2 assembly
    0x21162e0: push   rbp
    0x21162e1: push   r15
    0x21162e3: push   r14
    0x21162e5: push   r13
    0x21162e7: push   r12
    0x21162e9: push   rbx
    0x21162ea: sub    rsp,0x78
    0x21162ee: mov    rbp,rdi
    0x21162f1: cmp    DWORD PTR [rbp+0x8],0xffffffff
    0x21162f5: je     21167a0
    0x21162fb: mov    rdi,QWORD PTR [rbp+0x0]
    0x21162ff: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2116304: lea    rdi,[rsp+0x10]
    0x2116309: mov    rsi,rax
    0x211630c: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2116311: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2116316: mov    rdi,rax
    0x2116319: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x211631e: mov    rdi,rax
    0x2116321: call   1f0f620 <GameCore::AI::GlobalAi::GetGovernorModifierAnalyzers() const@plt>
    0x2116326: mov    QWORD PTR [rsp+0x38],rax
    0x211632b: mov    rdi,QWORD PTR [rbp+0x0]
    0x211632f: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2116334: mov    QWORD PTR [rsp+0x20],rax
    0x2116339: mov    rdi,rax
    0x211633c: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x2116341: mov    ebx,eax
    0x2116343: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2116348: mov    rdi,rax
    0x211634b: call   1fb8b70 <GameCore::Player::Manager::GetAliveMinorsCount() const@plt>
    0x2116350: lea    r12d,[rbx+rax*1]
    0x2116354: add    r12d,0x1
    0x2116358: lea    r15,[rbp+0x10]
    0x211635c: lea    r14,[rsp+0x8]
    0x2116361: mov    esi,0xffffffff
    0x2116366: mov    edx,0xffffffff
    0x211636b: mov    rdi,r14
    0x211636e: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2116373: mov    rdi,r15
    0x2116376: mov    esi,r12d
    0x2116379: mov    rdx,r14
    0x211637c: call   1ea21d0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::Player::CityID const&)@plt>
    0x2116381: lea    rbx,[rbp+0x28]
    0x2116385: lea    r14,[rsp+0x8]
    0x211638a: xor    esi,esi
    0x211638c: mov    rdi,r14
    0x211638f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2116394: mov    QWORD PTR [rsp+0x30],rbx
    0x2116399: mov    rdi,rbx
    0x211639c: mov    esi,r12d
    0x211639f: mov    rdx,r14
    0x21163a2: mov    r14,r15
    0x21163a5: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x21163aa: mov    rdi,QWORD PTR [rbp+0x0]
    0x21163ae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21163b3: mov    edi,eax
    0x21163b5: call   1fa9db0 <GameCore::Player::Governors::Get(GameCore::PlayerTypes)@plt>
    0x21163ba: mov    rbx,rax
    0x21163bd: mov    QWORD PTR [rsp+0x18],rbp
    0x21163c2: mov    esi,DWORD PTR [rbp+0x8]
    0x21163c5: mov    rdi,rbx
    0x21163c8: call   1efa200 <GameCore::Player::Governors::HasGovernor(GameCore::GovernorTypes) const@plt>
    0x21163cd: test   al,al
    0x21163cf: jne    21163e9
    0x21163d1: mov    rax,QWORD PTR [rsp+0x18]
    0x21163d6: mov    esi,DWORD PTR [rax+0x8]
    0x21163d9: mov    rdi,rbx
    0x21163dc: call   1f16770 <GameCore::Player::Governors::CanEverAppointGovernor(GameCore::GovernorTypes) const@plt>
    0x21163e1: test   al,al
    0x21163e3: je     21167a0
    0x21163e9: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x21163ee: mov    rcx,QWORD PTR [rsp+0x18]
    0x21163f3: mov    esi,DWORD PTR [rcx+0x8]
    0x21163f6: mov    rdi,rax
    0x21163f9: call   1e401e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::At(unsigned int) const@plt>
    0x21163fe: mov    r13,rax
    0x2116401: mov    rdi,r13
    0x2116404: call   1e550e0 <GameCore::Definition::Governor::GetSecretSocietyCollection() const@plt>
    0x2116409: mov    rbx,rax
    0x211640c: mov    rdi,rbx
    0x211640f: call   1e45860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::begin() const@plt>
    0x2116414: mov    rbp,rax
    0x2116417: mov    rdi,rbx
    0x211641a: call   1f1dd40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::end() const@plt>
    0x211641f: mov    r15,rax
    0x2116422: mov    r12d,0x1
    0x2116428: cmp    rbp,r15
    0x211642b: je     2116491
    0x211642d: nop    DWORD PTR [rax]
    0x2116430: cmp    QWORD PTR [rbp+0x0],0x0
    0x2116435: je     2116488
    0x2116437: call   1e8ff20 <GameCore::Game::SecretSocietyManager::Get()@plt>
    0x211643c: mov    rbx,rax
    0x211643f: mov    rdi,QWORD PTR [rbp+0x0]
    0x2116443: call   1eeb9b0 <GameCore::Definition::SecretSociety::GetCollectionIndex() const@plt>
    0x2116448: mov    rdi,rbx
    0x211644b: mov    esi,eax
    0x211644d: call   1f9c350 <GameCore::Game::SecretSocietyManager::GetNumPlayersInSociety(GameCore::SecretSocietyTypes) const@plt>
    0x2116452: mov    r12d,eax
    0x2116455: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x211645a: mov    rdi,rax
    0x211645d: call   1fb95c0 <GameCore::Player::Manager::GetWasEverAliveMajorsCount() const@plt>
    0x2116462: mov    ebx,eax
    0x2116464: call   1e87d90 <GameCore::Definitions::GetSecretSocietyDefinitions()@plt>
    0x2116469: mov    rdi,rax
    0x211646c: call   1f539c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::GetCount() const@plt>
    0x2116471: mov    ecx,eax
    0x2116473: mov    eax,ebx
    0x2116475: cdq
    0x2116476: idiv   ecx
    0x2116478: add    eax,0x1
    0x211647b: cmp    r12d,eax
    0x211647e: jg     21167a0
    0x2116484: add    r12d,0x1
    0x2116488: add    rbp,0x8
    0x211648c: cmp    r15,rbp
    0x211648f: jne    2116430
    0x2116491: mov    QWORD PTR [rsp+0x50],r13
    0x2116496: lea    rbx,[rsp+0x8]
    0x211649b: mov    rdi,rbx
    0x211649e: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x21164a3: xor    esi,esi
    0x21164a5: mov    QWORD PTR [rsp+0x28],r14
    0x21164aa: mov    rdi,r14
    0x21164ad: call   1f3c550 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21164b2: mov    rdi,rax
    0x21164b5: mov    rsi,rbx
    0x21164b8: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x21164bd: mov    rbx,QWORD PTR [rsp+0x18]
    0x21164c2: mov    r13d,DWORD PTR [rbx+0x8]
    0x21164c6: lea    r15,[rsp+0x70]
    0x21164cb: lea    rsi,[rsp+0x10]
    0x21164d0: mov    rdi,r15
    0x21164d3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21164d8: mov    rbp,QWORD PTR [rbx]
    0x21164db: movsxd rsi,DWORD PTR [rbx+0x8]
    0x21164df: mov    rdi,QWORD PTR [rsp+0x38]
    0x21164e4: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21164e9: lea    r14,[rsp+0x68]
    0x21164ee: mov    ecx,0x0
    0x21164f3: mov    r8d,0x64
    0x21164f9: mov    rdi,r14
    0x21164fc: mov    esi,r13d
    0x21164ff: mov    rdx,r15
    0x2116502: mov    r9,rbp
    0x2116505: push   rax
    0x2116506: push   0x0
    0x2116508: call   1e743a0 <GameCore::AI::ValueManager::Value(GameCore::GovernorTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const*, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x211650d: add    rsp,0x10
    0x2116511: lea    rbx,[rsp+0x48]
    0x2116516: mov    rdi,rbx
    0x2116519: mov    esi,r12d
    0x211651c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2116521: lea    rbp,[rsp+0x8]
    0x2116526: mov    rdi,rbp
    0x2116529: mov    rsi,r14
    0x211652c: mov    rdx,rbx
    0x211652f: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2116534: xor    esi,esi
    0x2116536: mov    rbx,QWORD PTR [rsp+0x30]
    0x211653b: mov    rdi,rbx
    0x211653e: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2116543: mov    rdi,rax
    0x2116546: mov    rsi,rbp
    0x2116549: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x211654e: mov    rbp,QWORD PTR [rsp+0x20]
    0x2116553: mov    rdi,rbp
    0x2116556: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x211655b: mov    QWORD PTR [rsp+0x8],rax
    0x2116560: mov    rdi,rbp
    0x2116563: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2116568: mov    QWORD PTR [rsp+0x48],rax
    0x211656d: lea    rdi,[rsp+0x8]
    0x2116572: lea    rsi,[rsp+0x48]
    0x2116577: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x211657c: test   al,al
    0x211657e: je     2116660
    0x2116584: mov    ebx,0x1
    0x2116589: nop    DWORD PTR [rax+0x0]
    0x2116590: lea    rbp,[rsp+0x8]
    0x2116595: mov    rdi,rbp
    0x2116598: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x211659d: mov    r12,rax
    0x21165a0: lea    rbp,[rsp+0x60]
    0x21165a5: mov    rdi,rbp
    0x21165a8: mov    rsi,r12
    0x21165ab: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21165b0: mov    rdi,QWORD PTR [rsp+0x28]
    0x21165b5: mov    rsi,rbx
    0x21165b8: call   1f3c550 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21165bd: mov    rdi,rax
    0x21165c0: mov    rsi,rbp
    0x21165c3: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x21165c8: mov    rbp,QWORD PTR [rsp+0x18]
    0x21165cd: mov    r13d,DWORD PTR [rbp+0x8]
    0x21165d1: lea    r15,[rsp+0x58]
    0x21165d6: mov    rdi,r15
    0x21165d9: lea    rsi,[rsp+0x10]
    0x21165de: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21165e3: mov    r14,QWORD PTR [rbp+0x0]
    0x21165e7: movsxd rsi,DWORD PTR [rbp+0x8]
    0x21165eb: mov    rdi,QWORD PTR [rsp+0x38]
    0x21165f0: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21165f5: mov    ecx,0x0
    0x21165fa: mov    r8d,0x64
    0x2116600: lea    rbp,[rsp+0x60]
    0x2116605: mov    rdi,rbp
    0x2116608: mov    esi,r13d
    0x211660b: mov    rdx,r15
    0x211660e: mov    r9,r14
    0x2116611: push   rax
    0x2116612: push   r12
    0x2116614: call   1e743a0 <GameCore::AI::ValueManager::Value(GameCore::GovernorTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const*, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x2116619: add    rsp,0x10
    0x211661d: mov    rdi,QWORD PTR [rsp+0x30]
    0x2116622: mov    rsi,rbx
    0x2116625: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x211662a: mov    rdi,rax
    0x211662d: mov    rsi,rbp
    0x2116630: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2116635: add    rbx,0x1
    0x2116639: lea    rbp,[rsp+0x8]
    0x211663e: mov    rdi,rbp
    0x2116641: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2116646: mov    rdi,rbp
    0x2116649: lea    rsi,[rsp+0x48]
    0x211664e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2116653: test   al,al
    0x2116655: jne    2116590
    0x211665b: mov    r13d,ebx
    0x211665e: jmp    2116666
    0x2116660: mov    r13d,0x1
    0x2116666: mov    rdi,QWORD PTR [rsp+0x50]
    0x211666b: call   1f1dd80 <GameCore::Definition::Governor::IsAssignCityState() const@plt>
    0x2116670: test   al,al
    0x2116672: je     21167a0
    0x2116678: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x211667d: mov    rdi,rax
    0x2116680: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x2116685: mov    r14,rax
    0x2116688: mov    rdi,r14
    0x211668b: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2116690: mov    rbx,rax
    0x2116693: mov    rdi,r14
    0x2116696: mov    r14,QWORD PTR [rsp+0x28]
    0x211669b: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21166a0: mov    QWORD PTR [rsp+0x20],rax
    0x21166a5: cmp    rbx,rax
    0x21166a8: je     21167a0
    0x21166ae: xchg   ax,ax
    0x21166b0: mov    rdi,QWORD PTR [rbx]
    0x21166b3: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21166b8: mov    rdi,rax
    0x21166bb: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x21166c0: mov    r12,rax
    0x21166c3: test   r12,r12
    0x21166c6: je     211678d
    0x21166cc: mov    rax,QWORD PTR [rsp+0x18]
    0x21166d1: mov    rdi,QWORD PTR [rax]
    0x21166d4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21166d9: mov    rbp,rax
    0x21166dc: mov    rdi,QWORD PTR [rbx]
    0x21166df: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21166e4: mov    rdi,rbp
    0x21166e7: mov    esi,eax
    0x21166e9: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x21166ee: test   al,al
    0x21166f0: je     211678d
    0x21166f6: lea    rbp,[rsp+0x8]
    0x21166fb: mov    rdi,rbp
    0x21166fe: mov    rsi,r12
    0x2116701: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2116706: mov    rdi,r14
    0x2116709: mov    rsi,r13
    0x211670c: call   1f3c550 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2116711: mov    rdi,rax
    0x2116714: mov    rsi,rbp
    0x2116717: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x211671c: mov    r14,QWORD PTR [rsp+0x18]
    0x2116721: mov    ebp,DWORD PTR [r14+0x8]
    0x2116725: lea    rax,[rsp+0x40]
    0x211672a: mov    rdi,rax
    0x211672d: lea    rsi,[rsp+0x10]
    0x2116732: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2116737: mov    r15,QWORD PTR [r14]
    0x211673a: movsxd rsi,DWORD PTR [r14+0x8]
    0x211673e: mov    r14,QWORD PTR [rsp+0x28]
    0x2116743: mov    rdi,QWORD PTR [rsp+0x38]
    0x2116748: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x211674d: mov    ecx,0x0
    0x2116752: mov    r8d,0x64
    0x2116758: lea    rdi,[rsp+0x8]
    0x211675d: mov    esi,ebp
    0x211675f: lea    rdx,[rsp+0x40]
    0x2116764: mov    r9,r15
    0x2116767: push   rax
    0x2116768: push   r12
    0x211676a: call   1e743a0 <GameCore::AI::ValueManager::Value(GameCore::GovernorTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const*, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x211676f: add    rsp,0x10
    0x2116773: mov    rdi,QWORD PTR [rsp+0x30]
    0x2116778: mov    rsi,r13
    0x211677b: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2116780: mov    rdi,rax
    0x2116783: lea    rsi,[rsp+0x8]
    0x2116788: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x211678d: add    r13,0x1
    0x2116791: add    rbx,0x8
    0x2116795: cmp    QWORD PTR [rsp+0x20],rbx
    0x211679a: jne    21166b0
    0x21167a0: add    rsp,0x78
    0x21167a4: pop    rbx
    0x21167a5: pop    r12
    0x21167a7: pop    r13
    0x21167a9: pop    r14
    0x21167ab: pop    r15
    0x21167ad: pop    rbp
    0x21167ae: ret
    */
    xp2::unimplemented(0x21162e0);
}

// XP2 pending 0x21167b0
GameCore::FixedPoint GovernorAnalysis::Value() const {
    /* XP2 assembly
    0x21167b0: push   r15
    0x21167b2: push   r14
    0x21167b4: push   r12
    0x21167b6: push   rbx
    0x21167b7: push   rax
    0x21167b8: mov    r12,rsi
    0x21167bb: mov    r14,rdi
    0x21167be: add    r12,0x28
    0x21167c2: mov    rdi,r12
    0x21167c5: call   1e8d860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21167ca: mov    rbx,rax
    0x21167cd: mov    r15,rbx
    0x21167d0: mov    rdi,r12
    0x21167d3: call   1e5c480 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21167d8: mov    r12,rax
    0x21167db: cmp    rbx,r12
    0x21167de: je     2116820
    0x21167e0: add    rbx,0x4
    0x21167e4: cmp    rbx,r12
    0x21167e7: je     2116820
    0x21167e9: nop    DWORD PTR [rax+0x0]
    0x21167f0: mov    rdi,r15
    0x21167f3: mov    rsi,rbx
    0x21167f6: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21167fb: mov    rsi,rbx
    0x21167fe: test   al,al
    0x2116800: jne    2116805
    0x2116802: mov    rsi,r15
    0x2116805: add    rbx,0x4
    0x2116809: mov    r15,rsi
    0x211680c: cmp    r12,rbx
    0x211680f: jne    21167f0
    0x2116811: test   rsi,rsi
    0x2116814: je     2116828
    0x2116816: mov    rdi,r14
    0x2116819: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x211681e: jmp    2116835
    0x2116820: mov    rsi,r15
    0x2116823: test   rsi,rsi
    0x2116826: jne    2116816
    0x2116828: mov    esi,0xffffffff
    0x211682d: mov    rdi,r14
    0x2116830: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2116835: mov    rax,r14
    0x2116838: add    rsp,0x8
    0x211683c: pop    rbx
    0x211683d: pop    r12
    0x211683f: pop    r14
    0x2116841: pop    r15
    0x2116843: ret
    */
    xp2::unimplemented(0x21167b0);
}

// XP2 pending 0x2116850
GameCore::FixedPoint GovernorAnalysis::Value(GameCore::Player::CityID cityId) const {
    /* XP2 assembly
    0x2116850: push   r15
    0x2116852: push   r14
    0x2116854: push   r13
    0x2116856: push   r12
    0x2116858: push   rbx
    0x2116859: mov    r12,rdx
    0x211685c: mov    r15,rsi
    0x211685f: mov    r14,rdi
    0x2116862: lea    r13,[r15+0x10]
    0x2116866: mov    rdi,r13
    0x2116869: call   1e740c0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x211686e: mov    ebx,eax
    0x2116870: add    r15,0x28
    0x2116874: mov    rdi,r15
    0x2116877: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x211687c: cmp    ebx,eax
    0x211687e: jne    21168bd
    0x2116880: mov    rdi,r13
    0x2116883: call   1e740c0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2116888: test   eax,eax
    0x211688a: je     21168bd
    0x211688c: xor    ebx,ebx
    0x211688e: xchg   ax,ax
    0x2116890: mov    rdi,r13
    0x2116893: mov    rsi,rbx
    0x2116896: call   1e0f130 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x211689b: mov    rdi,rax
    0x211689e: mov    rsi,r12
    0x21168a1: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x21168a6: test   al,al
    0x21168a8: jne    21168d7
    0x21168aa: add    rbx,0x1
    0x21168ae: mov    rdi,r13
    0x21168b1: call   1e740c0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21168b6: mov    eax,eax
    0x21168b8: cmp    rbx,rax
    0x21168bb: jb     2116890
    0x21168bd: mov    esi,0xffffffff
    0x21168c2: mov    rdi,r14
    0x21168c5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21168ca: mov    rax,r14
    0x21168cd: pop    rbx
    0x21168ce: pop    r12
    0x21168d0: pop    r13
    0x21168d2: pop    r14
    0x21168d4: pop    r15
    0x21168d6: ret
    0x21168d7: mov    rdi,r15
    0x21168da: mov    rsi,rbx
    0x21168dd: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21168e2: mov    rdi,r14
    0x21168e5: mov    rsi,rax
    0x21168e8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21168ed: jmp    21168ca
    */
    xp2::unimplemented(0x2116850);
}

// XP2 pending 0x211c280
GovernorAnalysis::~GovernorAnalysis() {
    /* XP2 assembly
    0x211c280: push   rbx
    0x211c281: mov    rbx,rdi
    0x211c284: lea    rdi,[rbx+0x28]
    0x211c288: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211c28d: add    rbx,0x10
    0x211c291: mov    rdi,rbx
    0x211c294: pop    rbx
    0x211c295: jmp    1f6ae50 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x211c280);
}

// XP2 pending 0x211c6f0
GameCore::AI::GovernorAnalysis & GovernorAnalysis::operator=(GameCore::AI::GovernorAnalysis &&) {
    /* XP2 assembly
    0x211c6f0: push   r14
    0x211c6f2: push   rbx
    0x211c6f3: push   rax
    0x211c6f4: mov    rbx,rsi
    0x211c6f7: mov    r14,rdi
    0x211c6fa: mov    eax,DWORD PTR [rbx+0x8]
    0x211c6fd: mov    DWORD PTR [r14+0x8],eax
    0x211c701: mov    rax,QWORD PTR [rbx]
    0x211c704: mov    QWORD PTR [r14],rax
    0x211c707: lea    rdi,[r14+0x10]
    0x211c70b: lea    rsi,[rbx+0x10]
    0x211c70f: call   1e21330 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x211c714: lea    rdi,[r14+0x28]
    0x211c718: add    rbx,0x28
    0x211c71c: mov    rsi,rbx
    0x211c71f: call   1fb4650 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x211c724: mov    rax,r14
    0x211c727: add    rsp,0x8
    0x211c72b: pop    rbx
    0x211c72c: pop    r14
    0x211c72e: ret
    */
    xp2::unimplemented(0x211c6f0);
}

// XP2 pending 0x211c8e0
GovernorAnalysis::GovernorAnalysis(GameCore::AI::GovernorAnalysis &&) {
    /* XP2 assembly
    0x211c8e0: push   r15
    0x211c8e2: push   r14
    0x211c8e4: push   rbx
    0x211c8e5: mov    r15,rsi
    0x211c8e8: mov    rbx,rdi
    0x211c8eb: mov    eax,DWORD PTR [r15+0x8]
    0x211c8ef: mov    DWORD PTR [rbx+0x8],eax
    0x211c8f2: mov    rax,QWORD PTR [r15]
    0x211c8f5: mov    QWORD PTR [rbx],rax
    0x211c8f8: lea    r14,[rbx+0x10]
    0x211c8fc: lea    rsi,[r15+0x10]
    0x211c900: mov    rdi,r14
    0x211c903: call   1f6db80 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x211c908: add    rbx,0x28
    0x211c90c: add    r15,0x28
    0x211c910: mov    rdi,rbx
    0x211c913: mov    rsi,r15
    0x211c916: call   1e332d0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x211c91b: pop    rbx
    0x211c91c: pop    r14
    0x211c91e: pop    r15
    0x211c920: ret
    0x211c921: mov    rbx,rax
    0x211c924: mov    rdi,r14
    0x211c927: call   1f6ae50 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211c92c: mov    rdi,rbx
    0x211c92f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x211c8e0);
}

// XP2 pending 0x211def0
GameCore::AI::GovernorAnalysis & GovernorAnalysis::operator=(const GameCore::AI::GovernorAnalysis &) {
    /* XP2 assembly
    0x211def0: push   r14
    0x211def2: push   rbx
    0x211def3: push   rax
    0x211def4: mov    rbx,rsi
    0x211def7: mov    r14,rdi
    0x211defa: mov    eax,DWORD PTR [rbx+0x8]
    0x211defd: mov    DWORD PTR [r14+0x8],eax
    0x211df01: mov    rax,QWORD PTR [rbx]
    0x211df04: mov    QWORD PTR [r14],rax
    0x211df07: lea    rdi,[r14+0x10]
    0x211df0b: lea    rsi,[rbx+0x10]
    0x211df0f: call   1eab500 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211df14: lea    rdi,[r14+0x28]
    0x211df18: add    rbx,0x28
    0x211df1c: mov    rsi,rbx
    0x211df1f: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211df24: mov    rax,r14
    0x211df27: add    rsp,0x8
    0x211df2b: pop    rbx
    0x211df2c: pop    r14
    0x211df2e: ret
    */
    xp2::unimplemented(0x211def0);
}

// XP2 pending 0x211df30
GovernorAnalysis::GovernorAnalysis(const GameCore::AI::GovernorAnalysis &) {
    /* XP2 assembly
    0x211df30: push   r15
    0x211df32: push   r14
    0x211df34: push   rbx
    0x211df35: mov    r15,rsi
    0x211df38: mov    rbx,rdi
    0x211df3b: mov    eax,DWORD PTR [r15+0x8]
    0x211df3f: mov    DWORD PTR [rbx+0x8],eax
    0x211df42: mov    rax,QWORD PTR [r15]
    0x211df45: mov    QWORD PTR [rbx],rax
    0x211df48: lea    r14,[rbx+0x10]
    0x211df4c: lea    rsi,[r15+0x10]
    0x211df50: mov    rdi,r14
    0x211df53: call   1f5fee0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211df58: add    rbx,0x28
    0x211df5c: add    r15,0x28
    0x211df60: mov    rdi,rbx
    0x211df63: mov    rsi,r15
    0x211df66: call   1e2a0f0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211df6b: pop    rbx
    0x211df6c: pop    r14
    0x211df6e: pop    r15
    0x211df70: ret
    0x211df71: mov    rbx,rax
    0x211df74: mov    rdi,r14
    0x211df77: call   1f6ae50 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211df7c: mov    rdi,rbx
    0x211df7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x211df30);
}

} // namespace xp2::GameCore::AI
