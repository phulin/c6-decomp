#include "xp2/GameCore/AI/BehaviorTree/SpyDoOperationNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x2703e30
GameCore::AI::BehaviorTree::ACTION_STATE SpyDoOperationNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x2703e30: push   rbp
    0x2703e31: push   r15
    0x2703e33: push   r14
    0x2703e35: push   r13
    0x2703e37: push   r12
    0x2703e39: push   rbx
    0x2703e3a: sub    rsp,0x78
    0x2703e3e: mov    rbx,rdx
    0x2703e41: mov    r12,rsi
    0x2703e44: mov    r13,rdi
    0x2703e47: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x2703e4c: test   rax,rax
    0x2703e4f: je     2703ee3
    0x2703e55: mov    rdi,r13
    0x2703e58: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x2703e5d: mov    eax,DWORD PTR [rax]
    0x2703e5f: cmp    eax,0xffffffff
    0x2703e62: je     2703eed
    0x2703e68: mov    DWORD PTR [rsp+0x18],eax
    0x2703e6c: lea    rdi,[rsp+0x60]
    0x2703e71: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2703e76: mov    rdi,r12
    0x2703e79: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x2703e7e: mov    rbp,rax
    0x2703e81: mov    rdi,rbx
    0x2703e84: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x2703e89: lea    rdx,[rsp+0x60]
    0x2703e8e: mov    rdi,rbp
    0x2703e91: mov    esi,eax
    0x2703e93: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2703e98: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2703e9d: mov    rcx,QWORD PTR [rax]
    0x2703ea0: mov    esi,0x20100190
    0x2703ea5: mov    rdi,rax
    0x2703ea8: call   QWORD PTR [rcx+0x48]
    0x2703eab: mov    r15,rax
    0x2703eae: lea    rbp,[rsp+0x60]
    0x2703eb3: mov    rdi,rbp
    0x2703eb6: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2703ebb: mov    rbx,rax
    0x2703ebe: mov    rdi,rbp
    0x2703ec1: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2703ec6: mov    r14,rax
    0x2703ec9: cmp    rbx,r14
    0x2703ecc: je     2703ef7
    0x2703ece: mov    QWORD PTR [rsp+0x20],r15
    0x2703ed3: lea    rax,[r13+0x20]
    0x2703ed7: mov    QWORD PTR [rsp+0x40],rax
    0x2703edc: xor    ebp,ebp
    0x2703ede: jmp    2703fe0
    0x2703ee3: mov    ebx,0x4
    0x2703ee8: jmp    270409c
    0x2703eed: mov    ebx,0x1
    0x2703ef2: jmp    270409c
    0x2703ef7: xor    ebp,ebp
    0x2703ef9: jmp    2704086
    0x2703efe: mov    rdi,QWORD PTR [rsp+0x40]
    0x2703f03: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x2703f08: test   rax,rax
    0x2703f0b: je     2704076
    0x2703f11: mov    edi,DWORD PTR [rsp+0x18]
    0x2703f15: call   1f342b0 <GameCore::AI::Espionage::GetUnitOperationType(GameCore::AI::EspionageAct)@plt>
    0x2703f1a: mov    ebp,eax
    0x2703f1c: mov    QWORD PTR [rsp+0x38],r12
    0x2703f21: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2703f26: mov    r12,rax
    0x2703f29: mov    rdi,r15
    0x2703f2c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2703f31: mov    QWORD PTR [rsp],rax
    0x2703f35: mov    edx,0x4
    0x2703f3a: xor    r9d,r9d
    0x2703f3d: lea    rdi,[rsp+0x28]
    0x2703f42: mov    rsi,r12
    0x2703f45: mov    ecx,ebp
    0x2703f47: mov    r8,r15
    0x2703f4a: call   1f49db0 <GameCore::Rules::Espionage::Instance::GetResultProbability(GameCore::Rules::EspionageResultTypes, GameCore::UnitOperationTypes, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord const&)@plt>
    0x2703f4f: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2703f54: mov    r12,rax
    0x2703f57: mov    rdi,r15
    0x2703f5a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2703f5f: mov    QWORD PTR [rsp],rax
    0x2703f63: mov    edx,0x5
    0x2703f68: xor    r9d,r9d
    0x2703f6b: lea    rdi,[rsp+0x10]
    0x2703f70: mov    rsi,r12
    0x2703f73: mov    ecx,ebp
    0x2703f75: mov    r8,r15
    0x2703f78: call   1f49db0 <GameCore::Rules::Espionage::Instance::GetResultProbability(GameCore::Rules::EspionageResultTypes, GameCore::UnitOperationTypes, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord const&)@plt>
    0x2703f7d: lea    rdi,[rsp+0x30]
    0x2703f82: lea    rsi,[rsp+0x28]
    0x2703f87: lea    rdx,[rsp+0x10]
    0x2703f8c: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2703f91: mov    esi,0x64
    0x2703f96: lea    rbp,[rsp+0x58]
    0x2703f9b: mov    rdi,rbp
    0x2703f9e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2703fa3: lea    rdi,[rsp+0x10]
    0x2703fa8: lea    rsi,[rsp+0x30]
    0x2703fad: mov    rdx,rbp
    0x2703fb0: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2703fb5: lea    rdi,[rsp+0x10]
    0x2703fba: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2703fbf: mov    ebp,eax
    0x2703fc1: mov    rdi,QWORD PTR [rsp+0x40]
    0x2703fc6: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x2703fcb: cmp    ebp,DWORD PTR [rax]
    0x2703fcd: jl     2704198
    0x2703fd3: mov    r12,QWORD PTR [rsp+0x38]
    0x2703fd8: jmp    2704076
    0x2703fdd: nop    DWORD PTR [rax]
    0x2703fe0: mov    rdi,r12
    0x2703fe3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2703fe8: mov    esi,DWORD PTR [rbx]
    0x2703fea: mov    rdi,rax
    0x2703fed: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2703ff2: mov    r15,rax
    0x2703ff5: mov    rdi,r15
    0x2703ff8: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2703ffd: mov    rdi,rax
    0x2704000: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x2704005: test   al,al
    0x2704007: je     2704079
    0x2704009: mov    rdi,r15
    0x270400c: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2704011: mov    rcx,QWORD PTR [rax]
    0x2704014: mov    rdi,rax
    0x2704017: call   QWORD PTR [rcx+0x38]
    0x270401a: lea    rdi,[rsp+0x48]
    0x270401f: mov    rsi,rax
    0x2704022: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2704027: lea    rdi,[rsp+0x48]
    0x270402c: call   1e1d680 <GameCore::Player::ComponentID::IsInvalid() const@plt>
    0x2704031: test   al,al
    0x2704033: jne    2704079
    0x2704035: cmp    BYTE PTR [r13+0x31],0x0
    0x270403a: je     2704064
    0x270403c: mov    rdi,r15
    0x270403f: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x2704044: mov    rdi,rax
    0x2704047: call   1e694d0 <GameCore::Unit::Espionage::GetOperationEndTurn() const@plt>
    0x270404c: mov    ebp,eax
    0x270404e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2704053: mov    rdi,rax
    0x2704056: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x270405b: cmp    ebp,eax
    0x270405d: jg     2704064
    0x270405f: mov    BYTE PTR [r13+0x31],0x0
    0x2704064: cmp    BYTE PTR [r13+0x30],0x0
    0x2704069: jne    27040ad
    0x270406b: cmp    BYTE PTR [r13+0x31],0x0
    0x2704070: je     2703efe
    0x2704076: mov    bpl,0x1
    0x2704079: add    rbx,0x4
    0x270407d: cmp    r14,rbx
    0x2704080: jne    2703fe0
    0x2704086: and    bpl,0x1
    0x270408a: xor    bpl,0x3
    0x270408e: movzx  ebx,bpl
    0x2704092: lea    rdi,[rsp+0x60]
    0x2704097: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270409c: mov    eax,ebx
    0x270409e: add    rsp,0x78
    0x27040a2: pop    rbx
    0x27040a3: pop    r12
    0x27040a5: pop    r13
    0x27040a7: pop    r14
    0x27040a9: pop    r15
    0x27040ab: pop    rbp
    0x27040ac: ret
    0x27040ad: mov    rdi,r15
    0x27040b0: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x27040b5: mov    rdi,rax
    0x27040b8: call   1e694d0 <GameCore::Unit::Espionage::GetOperationEndTurn() const@plt>
    0x27040bd: mov    r14d,eax
    0x27040c0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x27040c5: mov    rdi,rax
    0x27040c8: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x27040cd: mov    ebx,0x2
    0x27040d2: cmp    r14d,eax
    0x27040d5: jg     2704092
    0x27040d7: mov    rbp,r12
    0x27040da: cmp    QWORD PTR [rsp+0x20],0x0
    0x27040e0: je     270417a
    0x27040e6: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x27040eb: mov    rbx,rax
    0x27040ee: mov    edi,DWORD PTR [rsp+0x18]
    0x27040f2: call   1f342b0 <GameCore::AI::Espionage::GetUnitOperationType(GameCore::AI::EspionageAct)@plt>
    0x27040f7: mov    rdi,rbx
    0x27040fa: mov    esi,eax
    0x27040fc: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2704101: mov    rdi,rax
    0x2704104: call   1e8c290 <GameCore::Definition::UnitOperation::GetOperationType() const@plt>
    0x2704109: mov    QWORD PTR [rsp+0x18],rax
    0x270410e: mov    rax,QWORD PTR [rsp+0x20]
    0x2704113: mov    rax,QWORD PTR [rax]
    0x2704116: mov    r13,QWORD PTR [rax+0x10]
    0x270411a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x270411f: mov    rdi,rax
    0x2704122: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2704127: mov    r12d,eax
    0x270412a: mov    rdi,rbp
    0x270412d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2704132: mov    ebp,eax
    0x2704134: mov    rdi,r15
    0x2704137: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x270413c: mov    ebx,eax
    0x270413e: mov    rdi,r15
    0x2704141: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2704146: mov    r14d,DWORD PTR [rax]
    0x2704149: mov    rdi,r15
    0x270414c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2704151: mov    eax,DWORD PTR [rax+0x4]
    0x2704154: mov    DWORD PTR [rsp+0x8],eax
    0x2704158: mov    DWORD PTR [rsp],r14d
    0x270415c: lea    rsi,[rip+0x803434]        # 2f07597 <typeinfo name for GameCore::AI::BehaviorTree::NavalEscortEvaluator+0xf7>
    0x2704163: xor    eax,eax
    0x2704165: mov    rdi,QWORD PTR [rsp+0x20]
    0x270416a: mov    edx,r12d
    0x270416d: mov    ecx,ebp
    0x270416f: mov    r8d,ebx
    0x2704172: mov    r9,QWORD PTR [rsp+0x18]
    0x2704177: call   r13
    0x270417a: mov    rdi,r15
    0x270417d: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x2704182: mov    rdi,rax
    0x2704185: call   1ed0500 <GameCore::Unit::Espionage::IsEscapingSpy() const@plt>
    0x270418a: movzx  eax,al
    0x270418d: lea    ebx,[rax+rax*1]
    0x2704190: add    ebx,0x1
    0x2704193: jmp    2704092
    0x2704198: lea    rbx,[r13+0x10]
    0x270419c: mov    rdi,rbx
    0x270419f: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x27041a4: mov    rbp,QWORD PTR [rsp+0x38]
    0x27041a9: test   rax,rax
    0x27041ac: je     27041bb
    0x27041ae: mov    rdi,rbx
    0x27041b1: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x27041b6: cmp    BYTE PTR [rax],0x0
    0x27041b9: je     27041fe
    0x27041bb: mov    rdi,rbp
    0x27041be: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x27041c3: mov    rbx,rax
    0x27041c6: lea    rdi,[rsp+0x50]
    0x27041cb: lea    rsi,[rsp+0x48]
    0x27041d0: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27041d5: lea    rsi,[rsp+0x50]
    0x27041da: mov    rdi,rbx
    0x27041dd: call   1edc580 <GameCore::Player::Espionage::IsCityWithSources(GameCore::Player::CityID) const@plt>
    0x27041e2: mov    ebx,0x3
    0x27041e7: test   al,al
    0x27041e9: jne    2704092
    0x27041ef: mov    BYTE PTR [r13+0x31],0x1
    0x27041f4: mov    ebx,0x2
    0x27041f9: jmp    2704092
    0x27041fe: mov    ebx,0x3
    0x2704203: jmp    2704092
    0x2704208: jmp    270421e
    0x270420a: jmp    270421e
    0x270420c: jmp    270421e
    0x270420e: jmp    270421e
    0x2704210: jmp    270421e
    0x2704212: jmp    270421e
    0x2704214: jmp    270421e
    0x2704216: jmp    270421e
    0x2704218: jmp    270421e
    0x270421a: jmp    270421e
    0x270421c: jmp    270421e
    0x270421e: mov    rbx,rax
    0x2704221: lea    rdi,[rsp+0x60]
    0x2704226: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270422b: mov    rdi,rbx
    0x270422e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2703e30);
}

// XP2 pending 0x2704240
const char * SpyDoOperationNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x2704240: push   r14
    0x2704242: push   rbx
    0x2704243: push   rax
    0x2704244: mov    r14,rcx
    0x2704247: mov    rbx,rdi
    0x270424a: cmp    esi,0x4
    0x270424d: je     2704287
    0x270424f: mov    rdi,rbx
    0x2704252: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x2704257: cmp    BYTE PTR [rbx+0x30],0x0
    0x270425b: je     2704272
    0x270425d: mov    edx,DWORD PTR [rax]
    0x270425f: lea    rsi,[rip+0x803351]        # 2f075b7 <typeinfo name for GameCore::AI::BehaviorTree::NavalEscortEvaluator+0x117>
    0x2704266: xor    eax,eax
    0x2704268: mov    rdi,r14
    0x270426b: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2704270: jmp    2704287
    0x2704272: cmp    BYTE PTR [rbx+0x31],0x0
    0x2704276: je     2704287
    0x2704278: lea    rsi,[rip+0x80334d]        # 2f075cc <typeinfo name for GameCore::AI::BehaviorTree::NavalEscortEvaluator+0x12c>
    0x270427f: mov    rdi,r14
    0x2704282: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2704287: mov    rdi,r14
    0x270428a: add    rsp,0x8
    0x270428e: pop    rbx
    0x270428f: pop    r14
    0x2704291: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x2704240);
}

// XP2 pending 0x27042a0
void SpyDoOperationNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x27042a0: push   rbp
    0x27042a1: push   r15
    0x27042a3: push   r14
    0x27042a5: push   r13
    0x27042a7: push   r12
    0x27042a9: push   rbx
    0x27042aa: sub    rsp,0x78
    0x27042ae: mov    r15,rcx
    0x27042b1: mov    rbp,rsi
    0x27042b4: mov    r14,rdi
    0x27042b7: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x27042bc: mov    ebx,DWORD PTR [rax]
    0x27042be: mov    rdi,r15
    0x27042c1: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x27042c6: test   al,al
    0x27042c8: jne    27045c4
    0x27042ce: mov    DWORD PTR [rsp+0x14],ebx
    0x27042d2: lea    rdi,[rsp+0x60]
    0x27042d7: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27042dc: mov    rdi,r15
    0x27042df: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x27042e4: mov    rbx,rax
    0x27042e7: mov    rdi,rbp
    0x27042ea: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x27042ef: lea    rdx,[rsp+0x60]
    0x27042f4: mov    rdi,rbx
    0x27042f7: mov    esi,eax
    0x27042f9: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27042fe: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2704303: mov    rcx,QWORD PTR [rax]
    0x2704306: mov    esi,0x20100190
    0x270430b: mov    rdi,rax
    0x270430e: call   QWORD PTR [rcx+0x48]
    0x2704311: mov    QWORD PTR [rsp+0x8],rax
    0x2704316: lea    rbx,[rsp+0x60]
    0x270431b: mov    rdi,rbx
    0x270431e: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2704323: mov    rbp,rax
    0x2704326: mov    rdi,rbx
    0x2704329: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x270432e: mov    r13,rax
    0x2704331: cmp    rbp,r13
    0x2704334: je     27045ba
    0x270433a: nop    WORD PTR [rax+rax*1+0x0]
    0x2704340: mov    rdi,r15
    0x2704343: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2704348: mov    esi,DWORD PTR [rbp+0x0]
    0x270434b: mov    rdi,rax
    0x270434e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2704353: mov    r12,rax
    0x2704356: mov    rdi,r12
    0x2704359: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x270435e: mov    rdi,rax
    0x2704361: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x2704366: test   al,al
    0x2704368: je     27045ad
    0x270436e: mov    rdi,r12
    0x2704371: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2704376: mov    rcx,QWORD PTR [rax]
    0x2704379: mov    rdi,rax
    0x270437c: call   QWORD PTR [rcx+0x38]
    0x270437f: lea    rdi,[rsp+0x30]
    0x2704384: mov    rsi,rax
    0x2704387: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x270438c: lea    rdi,[rsp+0x30]
    0x2704391: call   1e1d680 <GameCore::Player::ComponentID::IsInvalid() const@plt>
    0x2704396: test   al,al
    0x2704398: jne    27045ad
    0x270439e: cmp    BYTE PTR [r14+0x30],0x0
    0x27043a3: jne    27045a0
    0x27043a9: mov    rdi,r12
    0x27043ac: call   1e43a20 <GameCore::Unit::Instance::GetOperationQueue() const@plt>
    0x27043b1: mov    rdi,rax
    0x27043b4: call   1ef0750 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::IsEmpty() const@plt>
    0x27043b9: test   al,al
    0x27043bb: je     27045a0
    0x27043c1: cmp    BYTE PTR [r14+0x31],0x0
    0x27043c6: je     27043f7
    0x27043c8: mov    rdi,r15
    0x27043cb: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x27043d0: mov    rbx,rax
    0x27043d3: lea    rdi,[rsp+0x58]
    0x27043d8: lea    rsi,[rsp+0x30]
    0x27043dd: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27043e2: mov    rdi,rbx
    0x27043e5: lea    rsi,[rsp+0x58]
    0x27043ea: call   1edc580 <GameCore::Player::Espionage::IsCityWithSources(GameCore::Player::CityID) const@plt>
    0x27043ef: test   al,al
    0x27043f1: je     27044de
    0x27043f7: mov    edi,DWORD PTR [rsp+0x14]
    0x27043fb: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x2704400: lea    rdi,[rsp+0x38]
    0x2704405: mov    esi,eax
    0x2704407: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x270440c: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2704411: mov    rbx,QWORD PTR [rax]
    0x2704414: xor    ecx,ecx
    0x2704416: mov    rdi,rax
    0x2704419: mov    rsi,r12
    0x270441c: lea    rdx,[rsp+0x38]
    0x2704421: call   QWORD PTR [rbx+0x68]
    0x2704424: mov    BYTE PTR [r14+0x30],0x1
    0x2704429: cmp    QWORD PTR [rsp+0x8],0x0
    0x270442f: je     27044d9
    0x2704435: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x270443a: mov    rbx,rax
    0x270443d: mov    edi,DWORD PTR [rsp+0x14]
    0x2704441: call   1f342b0 <GameCore::AI::Espionage::GetUnitOperationType(GameCore::AI::EspionageAct)@plt>
    0x2704446: mov    rdi,rbx
    0x2704449: mov    esi,eax
    0x270444b: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2704450: mov    rdi,rax
    0x2704453: call   1e8c290 <GameCore::Definition::UnitOperation::GetOperationType() const@plt>
    0x2704458: mov    QWORD PTR [rsp+0x20],rax
    0x270445d: mov    rax,QWORD PTR [rsp+0x8]
    0x2704462: mov    rax,QWORD PTR [rax]
    0x2704465: mov    rax,QWORD PTR [rax+0x10]
    0x2704469: mov    QWORD PTR [rsp+0x18],rax
    0x270446e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2704473: mov    rdi,rax
    0x2704476: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x270447b: mov    DWORD PTR [rsp+0x4],eax
    0x270447f: mov    rdi,r15
    0x2704482: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2704487: mov    DWORD PTR [rsp],eax
    0x270448a: mov    rdi,r12
    0x270448d: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2704492: mov    DWORD PTR [rsp+0x2c],eax
    0x2704496: mov    rdi,r12
    0x2704499: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x270449e: mov    ebx,DWORD PTR [rax]
    0x27044a0: mov    rdi,r12
    0x27044a3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x27044a8: mov    r10d,DWORD PTR [rax+0x4]
    0x27044ac: mov    eax,0x0
    0x27044b1: mov    rdi,QWORD PTR [rsp+0x8]
    0x27044b6: lea    rsi,[rip+0x803146]        # 2f07603 <typeinfo name for GameCore::AI::BehaviorTree::NavalEscortEvaluator+0x163>
    0x27044bd: mov    edx,DWORD PTR [rsp+0x4]
    0x27044c1: mov    ecx,DWORD PTR [rsp]
    0x27044c4: mov    r8d,DWORD PTR [rsp+0x2c]
    0x27044c9: mov    r9,QWORD PTR [rsp+0x20]
    0x27044ce: push   r10
    0x27044d0: push   rbx
    0x27044d1: call   QWORD PTR [rsp+0x28]
    0x27044d5: add    rsp,0x10
    0x27044d9: jmp    270458b
    0x27044de: call   1e7d6f0 <GameCore::Unit::Operations::SpyGainSources::GetOperationType()@plt>
    0x27044e3: lea    rdi,[rsp+0x38]
    0x27044e8: mov    esi,eax
    0x27044ea: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x27044ef: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x27044f4: mov    rbx,QWORD PTR [rax]
    0x27044f7: xor    ecx,ecx
    0x27044f9: mov    rdi,rax
    0x27044fc: mov    rsi,r12
    0x27044ff: lea    rdx,[rsp+0x38]
    0x2704504: call   QWORD PTR [rbx+0x68]
    0x2704507: cmp    QWORD PTR [rsp+0x8],0x0
    0x270450d: je     270458b
    0x270450f: mov    rax,QWORD PTR [rsp+0x8]
    0x2704514: mov    rax,QWORD PTR [rax]
    0x2704517: mov    rbx,QWORD PTR [rax+0x10]
    0x270451b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2704520: mov    rdi,rax
    0x2704523: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2704528: mov    DWORD PTR [rsp+0x20],eax
    0x270452c: mov    rdi,r15
    0x270452f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2704534: mov    DWORD PTR [rsp+0x18],eax
    0x2704538: mov    rdi,r12
    0x270453b: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2704540: mov    DWORD PTR [rsp+0x4],eax
    0x2704544: mov    rdi,r12
    0x2704547: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x270454c: mov    eax,DWORD PTR [rax]
    0x270454e: mov    DWORD PTR [rsp],eax
    0x2704551: mov    rdi,r12
    0x2704554: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2704559: mov    r10,rbx
    0x270455c: mov    ebx,DWORD PTR [rax+0x4]
    0x270455f: sub    rsp,0x8
    0x2704563: xor    eax,eax
    0x2704565: mov    rdi,QWORD PTR [rsp+0x10]
    0x270456a: lea    rsi,[rip+0x80306b]        # 2f075dc <typeinfo name for GameCore::AI::BehaviorTree::NavalEscortEvaluator+0x13c>
    0x2704571: mov    edx,DWORD PTR [rsp+0x28]
    0x2704575: mov    ecx,DWORD PTR [rsp+0x20]
    0x2704579: mov    r8d,DWORD PTR [rsp+0xc]
    0x270457e: mov    r9d,DWORD PTR [rsp+0x8]
    0x2704583: push   rbx
    0x2704584: call   r10
    0x2704587: add    rsp,0x10
    0x270458b: lea    rdi,[rsp+0x38]
    0x2704590: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2704595: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27045a0: mov    esi,0x1
    0x27045a5: mov    rdi,r12
    0x27045a8: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x27045ad: add    rbp,0x4
    0x27045b1: cmp    r13,rbp
    0x27045b4: jne    2704340
    0x27045ba: lea    rdi,[rsp+0x60]
    0x27045bf: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27045c4: add    rsp,0x78
    0x27045c8: pop    rbx
    0x27045c9: pop    r12
    0x27045cb: pop    r13
    0x27045cd: pop    r14
    0x27045cf: pop    r15
    0x27045d1: pop    rbp
    0x27045d2: ret
    0x27045d3: jmp    27045f5
    0x27045d5: jmp    27045f5
    0x27045d7: jmp    27045f5
    0x27045d9: jmp    27045e4
    0x27045db: jmp    27045f5
    0x27045dd: jmp    27045e4
    0x27045df: mov    rbx,rax
    0x27045e2: jmp    27045e7
    0x27045e4: mov    rbx,rax
    0x27045e7: lea    rdi,[rsp+0x38]
    0x27045ec: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x27045f1: jmp    27045f8
    0x27045f3: jmp    27045f5
    0x27045f5: mov    rbx,rax
    0x27045f8: lea    rdi,[rsp+0x60]
    0x27045fd: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2704602: mov    rdi,rbx
    0x2704605: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27042a0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
