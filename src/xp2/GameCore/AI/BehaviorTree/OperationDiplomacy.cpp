#include "xp2/GameCore/AI/BehaviorTree/OperationDiplomacy.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26fe4c0
GameCore::AI::BehaviorTree::ACTION_STATE OperationDiplomacy::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26fe4c0: push   rbp
    0x26fe4c1: push   r15
    0x26fe4c3: push   r14
    0x26fe4c5: push   r12
    0x26fe4c7: push   rbx
    0x26fe4c8: mov    r14,rsi
    0x26fe4cb: mov    rbx,rdi
    0x26fe4ce: mov    rdi,rdx
    0x26fe4d1: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26fe4d6: mov    rbp,rax
    0x26fe4d9: mov    r12d,0x4
    0x26fe4df: test   rbp,rbp
    0x26fe4e2: je     26fe642
    0x26fe4e8: mov    rdi,rbx
    0x26fe4eb: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe4f0: test   rax,rax
    0x26fe4f3: jne    26fe523
    0x26fe4f5: lea    rdi,[rbx+0x10]
    0x26fe4f9: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe4fe: test   rax,rax
    0x26fe501: jne    26fe523
    0x26fe503: lea    rdi,[rbx+0x20]
    0x26fe507: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe50c: test   rax,rax
    0x26fe50f: jne    26fe523
    0x26fe511: lea    rdi,[rbx+0x30]
    0x26fe515: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe51a: test   rax,rax
    0x26fe51d: je     26fe642
    0x26fe523: mov    rdi,rbp
    0x26fe526: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26fe52b: mov    r15d,eax
    0x26fe52e: cmp    r15d,0xffffffff
    0x26fe532: je     26fe642
    0x26fe538: lea    rbp,[rbx+0x10]
    0x26fe53c: mov    rdi,rbp
    0x26fe53f: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe544: test   rax,rax
    0x26fe547: je     26fe577
    0x26fe549: mov    rdi,rbp
    0x26fe54c: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe551: cmp    BYTE PTR [rax],0x0
    0x26fe554: je     26fe577
    0x26fe556: mov    rdi,r14
    0x26fe559: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe55e: mov    rdi,rax
    0x26fe561: mov    esi,r15d
    0x26fe564: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x26fe569: mov    r12d,0x1
    0x26fe56f: test   al,al
    0x26fe571: je     26fe642
    0x26fe577: lea    rbp,[rbx+0x30]
    0x26fe57b: mov    rdi,rbp
    0x26fe57e: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe583: test   rax,rax
    0x26fe586: je     26fe5b6
    0x26fe588: mov    rdi,rbp
    0x26fe58b: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe590: cmp    BYTE PTR [rax],0x0
    0x26fe593: je     26fe5b6
    0x26fe595: mov    rdi,r14
    0x26fe598: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe59d: mov    rdi,rax
    0x26fe5a0: mov    esi,r15d
    0x26fe5a3: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26fe5a8: mov    r12d,0x3
    0x26fe5ae: test   al,al
    0x26fe5b0: je     26fe642
    0x26fe5b6: lea    rdi,[rbx+0x50]
    0x26fe5ba: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26fe5bf: mov    r12d,0x1
    0x26fe5c5: test   rax,rax
    0x26fe5c8: je     26fe642
    0x26fe5ca: mov    rdi,rbx
    0x26fe5cd: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe5d2: test   rax,rax
    0x26fe5d5: je     26fe60d
    0x26fe5d7: mov    rdi,rbx
    0x26fe5da: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe5df: cmp    BYTE PTR [rax],0x0
    0x26fe5e2: je     26fe60d
    0x26fe5e4: mov    rdi,r14
    0x26fe5e7: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe5ec: mov    rdi,rax
    0x26fe5ef: mov    esi,r15d
    0x26fe5f2: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x26fe5f7: test   al,al
    0x26fe5f9: jne    26fe642
    0x26fe5fb: mov    rdi,r14
    0x26fe5fe: mov    esi,r15d
    0x26fe601: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26fe606: mov    eax,0x1
    0x26fe60b: jmp    26fe645
    0x26fe60d: add    rbx,0x20
    0x26fe611: mov    rdi,rbx
    0x26fe614: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe619: test   rax,rax
    0x26fe61c: je     26fe642
    0x26fe61e: mov    rdi,rbx
    0x26fe621: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe626: cmp    BYTE PTR [rax],0x0
    0x26fe629: je     26fe642
    0x26fe62b: mov    rdi,r14
    0x26fe62e: mov    esi,r15d
    0x26fe631: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26fe636: movzx  eax,al
    0x26fe639: mov    r12d,0x2
    0x26fe63f: sub    r12d,eax
    0x26fe642: mov    eax,r12d
    0x26fe645: pop    rbx
    0x26fe646: pop    r12
    0x26fe648: pop    r14
    0x26fe64a: pop    r15
    0x26fe64c: pop    rbp
    0x26fe64d: ret
    */
    xp2::unimplemented(0x26fe4c0);
}

// XP2 pending 0x26fe650
const char * OperationDiplomacy::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fe650: push   rbp
    0x26fe651: push   r15
    0x26fe653: push   r14
    0x26fe655: push   rbx
    0x26fe656: push   rax
    0x26fe657: mov    r14,rcx
    0x26fe65a: mov    ebp,esi
    0x26fe65c: mov    rdi,rdx
    0x26fe65f: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26fe664: mov    rbx,rax
    0x26fe667: cmp    ebp,0x4
    0x26fe66a: je     26fe6aa
    0x26fe66c: test   rbx,rbx
    0x26fe66f: je     26fe6aa
    0x26fe671: mov    rdi,rbx
    0x26fe674: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26fe679: mov    ebp,eax
    0x26fe67b: mov    rdi,rbx
    0x26fe67e: call   1e4a730 <GameCore::AI::Operation::Operation::GetOwner() const@plt>
    0x26fe683: mov    rbx,rax
    0x26fe686: cmp    ebp,0xffffffff
    0x26fe689: je     26fe6bc
    0x26fe68b: mov    rdi,rbx
    0x26fe68e: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe693: mov    rdi,rax
    0x26fe696: mov    esi,ebp
    0x26fe698: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x26fe69d: test   al,al
    0x26fe69f: je     26fe6cd
    0x26fe6a1: lea    r15,[rip+0x7311ea]        # 2e2f892 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x202>
    0x26fe6a8: jmp    26fe6f3
    0x26fe6aa: lea    rax,[rip+0x6fe6a1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26fe6b1: add    rsp,0x8
    0x26fe6b5: pop    rbx
    0x26fe6b6: pop    r14
    0x26fe6b8: pop    r15
    0x26fe6ba: pop    rbp
    0x26fe6bb: ret
    0x26fe6bc: lea    rsi,[rip+0x808d66]        # 2f07429 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x429>
    0x26fe6c3: mov    rdi,r14
    0x26fe6c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26fe6cb: jmp    26fe72f
    0x26fe6cd: mov    rdi,rbx
    0x26fe6d0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe6d5: mov    rdi,rax
    0x26fe6d8: mov    esi,ebp
    0x26fe6da: call   1e083b0 <GameCore::Player::Diplomacy::HasBeenDenouncedBy(GameCore::PlayerTypes) const@plt>
    0x26fe6df: lea    rcx,[rip+0x7311ac]        # 2e2f892 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x202>
    0x26fe6e6: lea    r15,[rip+0x6ff5cb]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x26fe6ed: test   al,al
    0x26fe6ef: cmovne r15,rcx
    0x26fe6f3: mov    rdi,rbx
    0x26fe6f6: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe6fb: mov    rdi,rax
    0x26fe6fe: mov    esi,ebp
    0x26fe700: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26fe705: lea    rcx,[rip+0x6ff4d4]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x26fe70c: lea    r8,[rip+0x6ff5a5]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x26fe713: test   al,al
    0x26fe715: cmovne r8,rcx
    0x26fe719: lea    rsi,[rip+0x808d1f]        # 2f0743f <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x43f>
    0x26fe720: xor    eax,eax
    0x26fe722: mov    rdi,r14
    0x26fe725: mov    edx,ebp
    0x26fe727: mov    rcx,r15
    0x26fe72a: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fe72f: mov    rdi,r14
    0x26fe732: add    rsp,0x8
    0x26fe736: pop    rbx
    0x26fe737: pop    r14
    0x26fe739: pop    r15
    0x26fe73b: pop    rbp
    0x26fe73c: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26fe650);
}

// XP2 pending 0x26fe750
void OperationDiplomacy::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26fe750: push   rbp
    0x26fe751: push   r15
    0x26fe753: push   r14
    0x26fe755: push   r13
    0x26fe757: push   r12
    0x26fe759: push   rbx
    0x26fe75a: sub    rsp,0x48
    0x26fe75e: mov    r15,rcx
    0x26fe761: mov    r14,rsi
    0x26fe764: mov    rbx,rdi
    0x26fe767: mov    rdi,r14
    0x26fe76a: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26fe76f: mov    r12,rax
    0x26fe772: mov    rdi,r12
    0x26fe775: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26fe77a: mov    ebp,eax
    0x26fe77c: mov    rdi,r15
    0x26fe77f: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26fe784: test   al,al
    0x26fe786: je     26fe797
    0x26fe788: add    rsp,0x48
    0x26fe78c: pop    rbx
    0x26fe78d: pop    r12
    0x26fe78f: pop    r13
    0x26fe791: pop    r14
    0x26fe793: pop    r15
    0x26fe795: pop    rbp
    0x26fe796: ret
    0x26fe797: mov    rdi,rbx
    0x26fe79a: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe79f: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x26fe7a7: test   rax,rax
    0x26fe7aa: je     26fe7f2
    0x26fe7ac: mov    rdi,rbx
    0x26fe7af: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe7b4: cmp    BYTE PTR [rax],0x0
    0x26fe7b7: je     26fe7f2
    0x26fe7b9: mov    rdi,r15
    0x26fe7bc: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe7c1: mov    rdi,rax
    0x26fe7c4: mov    esi,ebp
    0x26fe7c6: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x26fe7cb: test   al,al
    0x26fe7cd: jne    26fe788
    0x26fe7cf: mov    rdi,r15
    0x26fe7d2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe7d7: mov    rdi,rax
    0x26fe7da: mov    esi,ebp
    0x26fe7dc: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26fe7e1: test   al,al
    0x26fe7e3: jne    26fe788
    0x26fe7e5: mov    rax,QWORD PTR [rip+0x141312c]        # 3b11918 <GameCore::AI::INDEX_DIPLOACTION_DENOUNCE-0xef06c>
    0x26fe7ec: mov    eax,DWORD PTR [rax]
    0x26fe7ee: mov    DWORD PTR [rsp+0x14],eax
    0x26fe7f2: lea    r13,[rbx+0x20]
    0x26fe7f6: mov    rdi,r13
    0x26fe7f9: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe7fe: test   rax,rax
    0x26fe801: je     26fe844
    0x26fe803: mov    rdi,r13
    0x26fe806: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe80b: cmp    BYTE PTR [rax],0x0
    0x26fe80e: je     26fe844
    0x26fe810: mov    esi,0x1
    0x26fe815: mov    rdi,r12
    0x26fe818: call   1eb62a0 <GameCore::AI::Operation::Operation::SetWarReady(bool)@plt>
    0x26fe81d: mov    rdi,r15
    0x26fe820: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe825: mov    rdi,rax
    0x26fe828: mov    esi,ebp
    0x26fe82a: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26fe82f: test   al,al
    0x26fe831: jne    26fe788
    0x26fe837: mov    rax,QWORD PTR [rip+0x140daa2]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x26fe83e: mov    eax,DWORD PTR [rax]
    0x26fe840: mov    DWORD PTR [rsp+0x14],eax
    0x26fe844: cmp    DWORD PTR [rsp+0x14],0xffffffff
    0x26fe849: je     26fe788
    0x26fe84f: lea    r13,[rbx+0x50]
    0x26fe853: mov    rdi,r13
    0x26fe856: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26fe85b: test   rax,rax
    0x26fe85e: je     26fe898
    0x26fe860: mov    rdi,r13
    0x26fe863: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26fe868: mov    edx,DWORD PTR [rax]
    0x26fe86a: lea    rbp,[rsp+0x18]
    0x26fe86f: mov    rdi,rbp
    0x26fe872: mov    rsi,r14
    0x26fe875: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26fe87a: mov    rdi,rbp
    0x26fe87d: call   1ed4010 <GameCore::AI::Control::DiplomaticActionContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::DiplomaticActionContract>()@plt>
    0x26fe882: mov    rbp,rax
    0x26fe885: lea    rdi,[rsp+0x18]
    0x26fe88a: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26fe88f: test   rbp,rbp
    0x26fe892: jne    26fe788
    0x26fe898: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fe89d: mov    rdi,rax
    0x26fe8a0: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26fe8a5: mov    rdi,rax
    0x26fe8a8: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x26fe8ad: lea    rbp,[rsp+0x18]
    0x26fe8b2: mov    edx,0x4
    0x26fe8b7: mov    rdi,rbp
    0x26fe8ba: mov    rsi,rax
    0x26fe8bd: call   1f5f720 <GameCore::AI::Control::Factory::CreateContract(GameCore::AI::Control::ContractType)@plt>
    0x26fe8c2: mov    rdi,rbp
    0x26fe8c5: call   1ed4010 <GameCore::AI::Control::DiplomaticActionContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::DiplomaticActionContract>()@plt>
    0x26fe8ca: test   rax,rax
    0x26fe8cd: je     26fe99c
    0x26fe8d3: mov    QWORD PTR [rsp+0x28],rax
    0x26fe8d8: add    rbx,0x40
    0x26fe8dc: mov    rdi,rbx
    0x26fe8df: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fe8e4: test   rax,rax
    0x26fe8e7: mov    QWORD PTR [rsp+0x30],r13
    0x26fe8ec: je     26fe8fb
    0x26fe8ee: mov    rdi,rbx
    0x26fe8f1: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fe8f6: mov    r13d,DWORD PTR [rax]
    0x26fe8f9: jmp    26fe8fe
    0x26fe8fb: xor    r13d,r13d
    0x26fe8fe: mov    rdi,r15
    0x26fe901: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fe906: mov    ebx,eax
    0x26fe908: mov    rdi,r12
    0x26fe90b: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26fe910: mov    ebp,eax
    0x26fe912: mov    rdi,r14
    0x26fe915: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26fe91a: mov    DWORD PTR [rsp],r13d
    0x26fe91e: lea    rdi,[rsp+0x38]
    0x26fe923: mov    rsi,QWORD PTR [rsp+0x28]
    0x26fe928: mov    edx,ebx
    0x26fe92a: mov    ecx,ebp
    0x26fe92c: mov    r8d,DWORD PTR [rsp+0x14]
    0x26fe931: mov    r9d,eax
    0x26fe934: call   1e66590 <GameCore::AI::Control::DiplomaticActionContract::Initialize(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, unsigned int, int)@plt>
    0x26fe939: lea    rdi,[rsp+0x18]
    0x26fe93e: lea    rsi,[rsp+0x38]
    0x26fe943: call   1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x26fe948: lea    rdi,[rsp+0x38]
    0x26fe94d: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26fe952: mov    rdi,r15
    0x26fe955: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26fe95a: lea    rsi,[rsp+0x18]
    0x26fe95f: mov    rdi,rax
    0x26fe962: call   1e4d8a0 <GameCore::AI::Control::Manager::SubmitContract(GameCore::AI::Control::Handle&)@plt>
    0x26fe967: mov    rbp,QWORD PTR [rsp+0x30]
    0x26fe96c: lea    rsi,[rsp+0x18]
    0x26fe971: mov    rdi,r14
    0x26fe974: call   1f436b0 <GameCore::AI::BehaviorTree::BehaviorTree::ManageContract(GameCore::AI::Control::Handle&)@plt>
    0x26fe979: mov    rdi,rbp
    0x26fe97c: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26fe981: test   rax,rax
    0x26fe984: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fe989: je     26fe99c
    0x26fe98b: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26fe990: mov    ebx,eax
    0x26fe992: mov    rdi,rbp
    0x26fe995: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26fe99a: mov    DWORD PTR [rax],ebx
    0x26fe99c: lea    rdi,[rsp+0x18]
    0x26fe9a1: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26fe9a6: jmp    26fe788
    0x26fe9ab: mov    rbx,rax
    0x26fe9ae: lea    rdi,[rsp+0x38]
    0x26fe9b3: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26fe9b8: jmp    26fe9c3
    0x26fe9ba: jmp    26fe9c0
    0x26fe9bc: jmp    26fe9c0
    0x26fe9be: jmp    26fe9c0
    0x26fe9c0: mov    rbx,rax
    0x26fe9c3: lea    rdi,[rsp+0x18]
    0x26fe9c8: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26fe9cd: mov    rdi,rbx
    0x26fe9d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26fe750);
}

} // namespace xp2::GameCore::AI::BehaviorTree
