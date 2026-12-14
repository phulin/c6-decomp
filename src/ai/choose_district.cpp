
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::CityAttackUnitsNode
// XP2 pending 0x26ddd40
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::CityAttackUnitsNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26ddd40: push   rbp
    0x26ddd41: push   r15
    0x26ddd43: push   r14
    0x26ddd45: push   rbx
    0x26ddd46: sub    rsp,0x18
    0x26ddd4a: mov    r15,rdx
    0x26ddd4d: mov    r14,rsi
    0x26ddd50: mov    rbx,rdi
    0x26ddd53: cmp    DWORD PTR [rbx+0x10],0x0
    0x26ddd57: jne    26dddb6
    0x26ddd59: mov    rdi,rbx
    0x26ddd5c: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26ddd61: mov    ebp,0xffffffff
    0x26ddd66: test   rax,rax
    0x26ddd69: je     26dddb3
    0x26ddd6b: mov    rdi,rbx
    0x26ddd6e: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26ddd73: mov    rdi,rax
    0x26ddd76: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x26ddd7b: test   al,al
    0x26ddd7d: jne    26dddb3
    0x26ddd7f: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x26ddd84: mov    rbp,rax
    0x26ddd87: mov    rdi,rbx
    0x26ddd8a: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26ddd8f: mov    rdi,rax
    0x26ddd92: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26ddd97: mov    rdi,rax
    0x26ddd9a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26ddd9f: mov    rdi,rbp
    0x26ddda2: mov    esi,eax
    0x26ddda4: call   1f5bfa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::Find(unsigned int) const@plt>
    0x26ddda9: mov    rdi,rax
    0x26dddac: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x26dddb1: mov    ebp,eax
    0x26dddb3: mov    DWORD PTR [rbx+0x10],ebp
    0x26dddb6: mov    DWORD PTR [rbx+0x14],0xffffffff
    0x26dddbd: mov    rdi,rsp
    0x26dddc0: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26dddc5: mov    rdi,r14
    0x26dddc8: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26dddcd: mov    rbx,rax
    0x26dddd0: mov    rdi,r15
    0x26dddd3: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26dddd8: mov    rdx,rsp
    0x26ddddb: mov    rdi,rbx
    0x26dddde: mov    esi,eax
    0x26ddde0: call   1fad720 <GameCore::AI::Control::Manager::GetMyCities(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26ddde5: mov    rdi,rsp
    0x26ddde8: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26ddded: test   eax,eax
    0x26dddef: je     26dde9c
    0x26dddf5: mov    rdi,rsp
    0x26dddf8: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dddfd: mov    ebx,0x4
    0x26dde02: cmp    eax,0x1
    0x26dde05: ja     26ddea1
    0x26dde0b: mov    rdi,r14
    0x26dde0e: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26dde13: mov    rbp,rax
    0x26dde16: mov    rdi,rsp
    0x26dde19: xor    esi,esi
    0x26dde1b: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26dde20: mov    esi,DWORD PTR [rax]
    0x26dde22: mov    rdi,rbp
    0x26dde25: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x26dde2a: mov    rbp,rax
    0x26dde2d: test   rbp,rbp
    0x26dde30: je     26ddea1
    0x26dde32: mov    rdi,rbp
    0x26dde35: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x26dde3a: test   al,al
    0x26dde3c: jne    26dde9c
    0x26dde3e: mov    rdi,rbp
    0x26dde41: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x26dde46: mov    rbp,rax
    0x26dde49: mov    rdi,rbp
    0x26dde4c: call   1eb71e0 <GameCore::City::Districts::begin() const@plt>
    0x26dde51: mov    rbx,rax
    0x26dde54: mov    rdi,rbp
    0x26dde57: call   1e63320 <GameCore::City::Districts::end() const@plt>
    0x26dde5c: mov    r15,rax
    0x26dde5f: cmp    rbx,r15
    0x26dde62: je     26dde9c
    0x26dde64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26dde70: mov    rdi,r14
    0x26dde73: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x26dde78: mov    esi,DWORD PTR [rbx]
    0x26dde7a: mov    rdi,rax
    0x26dde7d: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x26dde82: test   rax,rax
    0x26dde85: je     26dde93
    0x26dde87: mov    rdi,rax
    0x26dde8a: call   1f72090 <GameCore::District::Instance::CanAttack() const@plt>
    0x26dde8f: test   al,al
    0x26dde91: jne    26ddeb6
    0x26dde93: add    rbx,0x4
    0x26dde97: cmp    r15,rbx
    0x26dde9a: jne    26dde70
    0x26dde9c: mov    ebx,0x3
    0x26ddea1: mov    rdi,rsp
    0x26ddea4: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26ddea9: mov    eax,ebx
    0x26ddeab: add    rsp,0x18
    0x26ddeaf: pop    rbx
    0x26ddeb0: pop    r14
    0x26ddeb2: pop    r15
    0x26ddeb4: pop    rbp
    0x26ddeb5: ret
    0x26ddeb6: mov    ebx,0x1
    0x26ddebb: jmp    26ddea1
    0x26ddebd: jmp    26ddec7
    0x26ddebf: jmp    26ddec7
    0x26ddec1: jmp    26ddec7
    0x26ddec3: jmp    26ddec7
    0x26ddec5: jmp    26ddec7
    0x26ddec7: mov    rbx,rax
    0x26ddeca: mov    rdi,rsp
    0x26ddecd: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26dded2: mov    rdi,rbx
    0x26dded5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26ddd40";
}
// XP2 pending 0x26ddee0
const char * GameCore::AI::BehaviorTree::CityAttackUnitsNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26ddee0: push   r14
    0x26ddee2: push   rbx
    0x26ddee3: push   rax
    0x26ddee4: mov    r14,rcx
    0x26ddee7: mov    rbx,rdi
    0x26ddeea: cmp    esi,0x3
    0x26ddeed: jne    26ddef8
    0x26ddeef: lea    rsi,[rip+0x8271a7]        # 2f0509d <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x1dd>
    0x26ddef6: jmp    26ddf36
    0x26ddef8: cmp    DWORD PTR [rbx+0x14],0xffffffff
    0x26ddefc: je     26ddf2f
    0x26ddefe: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26ddf03: mov    esi,DWORD PTR [rbx+0x14]
    0x26ddf06: mov    rdi,rax
    0x26ddf09: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26ddf0e: mov    rdi,rax
    0x26ddf11: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26ddf16: mov    rcx,rax
    0x26ddf19: lea    rsi,[rip+0x8271a3]        # 2f050c3 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x203>
    0x26ddf20: xor    eax,eax
    0x26ddf22: mov    rdi,r14
    0x26ddf25: mov    rdx,rcx
    0x26ddf28: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26ddf2d: jmp    26ddf3e
    0x26ddf2f: lea    rsi,[rip+0x827175]        # 2f050ab <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x1eb>
    0x26ddf36: mov    rdi,r14
    0x26ddf39: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26ddf3e: mov    rdi,r14
    0x26ddf41: add    rsp,0x8
    0x26ddf45: pop    rbx
    0x26ddf46: pop    r14
    0x26ddf48: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26ddee0";
}
// XP2 pending 0x26ddf50
void GameCore::AI::BehaviorTree::CityAttackUnitsNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26ddf50: push   rbp
    0x26ddf51: push   r15
    0x26ddf53: push   r14
    0x26ddf55: push   r13
    0x26ddf57: push   r12
    0x26ddf59: push   rbx
    0x26ddf5a: sub    rsp,0x1068
    0x26ddf61: mov    r12,rcx
    0x26ddf64: mov    rbp,rsi
    0x26ddf67: mov    r15,rdi
    0x26ddf6a: mov    rdi,r12
    0x26ddf6d: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26ddf72: test   al,al
    0x26ddf74: jne    26de3a6
    0x26ddf7a: lea    rdi,[rsp+0x70]
    0x26ddf7f: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26ddf84: mov    rdi,r12
    0x26ddf87: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26ddf8c: mov    rbx,rax
    0x26ddf8f: mov    rdi,rbp
    0x26ddf92: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26ddf97: lea    rdx,[rsp+0x70]
    0x26ddf9c: mov    rdi,rbx
    0x26ddf9f: mov    esi,eax
    0x26ddfa1: call   1fad720 <GameCore::AI::Control::Manager::GetMyCities(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26ddfa6: mov    rdi,r12
    0x26ddfa9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26ddfae: mov    rbx,rax
    0x26ddfb1: lea    rdi,[rsp+0x70]
    0x26ddfb6: xor    esi,esi
    0x26ddfb8: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26ddfbd: mov    esi,DWORD PTR [rax]
    0x26ddfbf: mov    rdi,rbx
    0x26ddfc2: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x26ddfc7: mov    r14,rax
    0x26ddfca: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26ddfcf: mov    QWORD PTR [rsp+0x60],rax
    0x26ddfd4: mov    rdi,r12
    0x26ddfd7: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26ddfdc: mov    QWORD PTR [rsp+0x68],rax
    0x26ddfe1: mov    rdi,r14
    0x26ddfe4: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x26ddfe9: mov    rbx,rax
    0x26ddfec: mov    rdi,rbx
    0x26ddfef: call   1eb71e0 <GameCore::City::Districts::begin() const@plt>
    0x26ddff4: mov    rbp,rax
    0x26ddff7: mov    QWORD PTR [rsp+0x58],r14
    0x26ddffc: mov    rdi,rbx
    0x26ddfff: call   1e63320 <GameCore::City::Districts::end() const@plt>
    0x26de004: mov    r14,rax
    0x26de007: jmp    26de014
    0x26de009: nop    DWORD PTR [rax+0x0]
    0x26de010: add    rbp,0x4
    0x26de014: cmp    rbp,r14
    0x26de017: je     26de39c
    0x26de01d: mov    rdi,r12
    0x26de020: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x26de025: mov    esi,DWORD PTR [rbp+0x0]
    0x26de028: mov    rdi,rax
    0x26de02b: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x26de030: mov    r13,rax
    0x26de033: test   r13,r13
    0x26de036: je     26de010
    0x26de038: mov    rdi,r13
    0x26de03b: call   1e78370 <GameCore::District::Instance::IsMarkedForDelete() const@plt>
    0x26de040: test   al,al
    0x26de042: jne    26de010
    0x26de044: mov    rdi,r13
    0x26de047: call   1f72090 <GameCore::District::Instance::CanAttack() const@plt>
    0x26de04c: test   al,al
    0x26de04e: je     26de010
    0x26de050: mov    rdi,r13
    0x26de053: call   1f497f0 <GameCore::District::Instance::GetAttackRange() const@plt>
    0x26de058: mov    DWORD PTR [rsp+0xc],eax
    0x26de05c: mov    rdi,r13
    0x26de05f: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x26de064: lea    rdi,[rsp+0x48]
    0x26de069: mov    rsi,rax
    0x26de06c: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26de071: lea    rdi,[rsp+0x40]
    0x26de076: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26de07b: mov    rdi,QWORD PTR [rsp+0x68]
    0x26de080: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x26de085: mov    rbx,rax
    0x26de088: mov    rax,QWORD PTR [rsp+0x60]
    0x26de08d: mov    QWORD PTR [rsp+0x88],rax
    0x26de095: mov    eax,DWORD PTR [rsp+0xc]
    0x26de099: mov    DWORD PTR [rsp+0x90],eax
    0x26de0a0: lea    rdi,[rsp+0x94]
    0x26de0a8: lea    rsi,[rsp+0x48]
    0x26de0ad: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26de0b2: lea    rdi,[rsp+0xa0]
    0x26de0ba: mov    rsi,rbx
    0x26de0bd: lea    rdx,[rsp+0x88]
    0x26de0c5: call   26de430 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::CityAttackUnitsNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0>(GameCore::AI::BehaviorTree::CityAttackUnitsNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0) const>
    0x26de0ca: mov    QWORD PTR [rsp+0x50],r14
    0x26de0cf: lea    rbx,[rsp+0xa0]
    0x26de0d7: mov    rdi,rbx
    0x26de0da: call   1f71bf0 <GameCore::AI::TargetList::begin()@plt>
    0x26de0df: mov    r14,rax
    0x26de0e2: mov    QWORD PTR [rsp+0x10],r15
    0x26de0e7: mov    rdi,rbx
    0x26de0ea: call   1f72130 <GameCore::AI::TargetList::end()@plt>
    0x26de0ef: mov    r15,rax
    0x26de0f2: cmp    r14,r15
    0x26de0f5: je     26de385
    0x26de0fb: mov    QWORD PTR [rsp+0x20],r12
    0x26de100: sub    r15,r14
    0x26de103: add    r14,0x10
    0x26de107: mov    DWORD PTR [rsp+0x8],0x0
    0x26de10f: mov    DWORD PTR [rsp+0x4],0x0
    0x26de117: xor    eax,eax
    0x26de119: mov    QWORD PTR [rsp+0x18],rax
    0x26de11e: xor    eax,eax
    0x26de120: mov    QWORD PTR [rsp+0x38],rax
    0x26de125: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26de130: mov    rdi,r14
    0x26de133: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x26de138: mov    r12,rax
    0x26de13b: test   r12,r12
    0x26de13e: je     26de2f0
    0x26de144: mov    rdi,r12
    0x26de147: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26de14c: test   al,al
    0x26de14e: jne    26de2f0
    0x26de154: mov    rax,QWORD PTR [rsp+0x10]
    0x26de159: cmp    DWORD PTR [rax+0x10],0xffffffff
    0x26de15d: je     26de18d
    0x26de15f: mov    rdi,QWORD PTR [rsp+0x20]
    0x26de164: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x26de169: mov    rdi,rax
    0x26de16c: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x26de171: mov    rdi,r12
    0x26de174: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26de179: mov    rcx,QWORD PTR [rsp+0x10]
    0x26de17e: mov    esi,DWORD PTR [rcx+0x10]
    0x26de181: mov    edi,eax
    0x26de183: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x26de188: mov    DWORD PTR [rsp],eax
    0x26de18b: jmp    26de194
    0x26de18d: mov    DWORD PTR [rsp],0x0
    0x26de194: mov    eax,DWORD PTR [rsp+0x8]
    0x26de198: and    al,0x1
    0x26de19a: je     26de1ab
    0x26de19c: movzx  ecx,BYTE PTR [rsp]
    0x26de1a0: movzx  eax,al
    0x26de1a3: cmp    ecx,eax
    0x26de1a5: jne    26de2f0
    0x26de1ab: mov    rdi,QWORD PTR [rsp+0x20]
    0x26de1b0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26de1b5: lea    r8,[r14-0xc]
    0x26de1b9: xor    edi,edi
    0x26de1bb: mov    esi,eax
    0x26de1bd: mov    edx,DWORD PTR [rsp+0xc]
    0x26de1c1: lea    rcx,[rsp+0x48]
    0x26de1c6: call   1faa5d0 <GameCore::Unit::Sight::Manager::CanSeePlot(GameCore::Unit::Instance const*, GameCore::PlayerTypes, int, GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x26de1cb: test   al,al
    0x26de1cd: je     26de2f0
    0x26de1d3: lea    rbx,[rsp+0xc0]
    0x26de1db: mov    rdi,rbx
    0x26de1de: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x26de1e3: mov    esi,0x2ec4ce4d
    0x26de1e8: mov    rdi,rbx
    0x26de1eb: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x26de1f0: xor    esi,esi
    0x26de1f2: mov    rdi,rbx
    0x26de1f5: mov    rdx,r13
    0x26de1f8: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x26de1fd: mov    esi,0x1
    0x26de202: mov    rdi,rbx
    0x26de205: mov    rdx,r12
    0x26de208: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x26de20d: mov    rdi,r12
    0x26de210: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26de215: mov    rdi,rbx
    0x26de218: mov    rsi,rax
    0x26de21b: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x26de220: mov    esi,0x1
    0x26de225: mov    edx,0x1
    0x26de22a: mov    rdi,rbx
    0x26de22d: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x26de232: mov    esi,0x1
    0x26de237: mov    rdi,rbx
    0x26de23a: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x26de23f: mov    QWORD PTR [rsp+0x30],rax
    0x26de244: mov    rdi,r12
    0x26de247: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26de24c: mov    QWORD PTR [rsp+0x28],rax
    0x26de251: mov    rdi,r12
    0x26de254: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26de259: mov    ebx,eax
    0x26de25b: mov    rdi,r12
    0x26de25e: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x26de263: mov    rcx,QWORD PTR [rsp+0x30]
    0x26de268: add    ebx,ecx
    0x26de26a: cmp    ebx,eax
    0x26de26c: setge  sil
    0x26de270: test   BYTE PTR [rsp+0x4],0x1
    0x26de275: je     26de27b
    0x26de277: cmp    ebx,eax
    0x26de279: jl     26de2d7
    0x26de27b: mov    rax,QWORD PTR [rsp+0x28]
    0x26de280: lea    eax,[rax+rcx*1]
    0x26de283: mov    rcx,QWORD PTR [rsp+0x18]
    0x26de288: mov    rdx,QWORD PTR [rsp+0x38]
    0x26de28d: lea    ecx,[rcx+rdx*1]
    0x26de290: cmp    eax,ecx
    0x26de292: jle    26de2d7
    0x26de294: mov    ebx,esi
    0x26de296: mov    rdi,r12
    0x26de299: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26de29e: mov    rax,QWORD PTR [rax]
    0x26de2a1: mov    QWORD PTR [rsp+0x40],rax
    0x26de2a6: mov    rdi,r12
    0x26de2a9: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26de2ae: mov    rcx,QWORD PTR [rsp+0x10]
    0x26de2b3: mov    DWORD PTR [rcx+0x14],eax
    0x26de2b6: mov    rax,QWORD PTR [rsp+0x28]
    0x26de2bb: mov    QWORD PTR [rsp+0x38],rax
    0x26de2c0: mov    rax,QWORD PTR [rsp+0x30]
    0x26de2c5: mov    QWORD PTR [rsp+0x18],rax
    0x26de2ca: mov    eax,ebx
    0x26de2cc: mov    DWORD PTR [rsp+0x4],eax
    0x26de2d0: mov    eax,DWORD PTR [rsp]
    0x26de2d3: mov    DWORD PTR [rsp+0x8],eax
    0x26de2d7: lea    rdi,[rsp+0xc0]
    0x26de2df: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x26de2e4: lea    rbx,[rsp+0xa0]
    0x26de2ec: nop    DWORD PTR [rax+0x0]
    0x26de2f0: add    r14,0x28
    0x26de2f4: add    r15,0xffffffffffffffd8
    0x26de2f8: jne    26de130
    0x26de2fe: cmp    DWORD PTR [rsp+0x18],0x0
    0x26de303: mov    r12,QWORD PTR [rsp+0x20]
    0x26de308: jle    26de385
    0x26de30a: lea    rbx,[rsp+0xc0]
    0x26de312: mov    rdi,rbx
    0x26de315: call   1eeea20 <GameCore::City::Commands::Request::Request()@plt>
    0x26de31a: lea    rdi,[rsp+0x40]
    0x26de31f: mov    rsi,rbx
    0x26de322: call   1f96de0 <GameCore::City::Commands::RangeAttack::MakeRequest(GameCore::PlotCoord const&, GameCore::City::Commands::Request*)@plt>
    0x26de327: mov    rbx,QWORD PTR [rsp+0x58]
    0x26de32c: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x26de331: mov    r10,QWORD PTR [rax]
    0x26de334: xor    r8d,r8d
    0x26de337: xor    r9d,r9d
    0x26de33a: mov    rdi,rax
    0x26de33d: mov    rsi,rbx
    0x26de340: mov    rdx,r13
    0x26de343: lea    rcx,[rsp+0xc0]
    0x26de34b: call   QWORD PTR [r10+0x50]
    0x26de34f: test   al,al
    0x26de351: je     26de370
    0x26de353: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x26de358: mov    r8,QWORD PTR [rax]
    0x26de35b: mov    rdi,rax
    0x26de35e: mov    rsi,rbx
    0x26de361: mov    rdx,r13
    0x26de364: lea    rcx,[rsp+0xc0]
    0x26de36c: call   QWORD PTR [r8+0x58]
    0x26de370: lea    rdi,[rsp+0xc0]
    0x26de378: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x26de37d: lea    rbx,[rsp+0xa0]
    0x26de385: mov    rdi,rbx
    0x26de388: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26de38d: mov    r15,QWORD PTR [rsp+0x10]
    0x26de392: mov    r14,QWORD PTR [rsp+0x50]
    0x26de397: jmp    26de010
    0x26de39c: lea    rdi,[rsp+0x70]
    0x26de3a1: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26de3a6: add    rsp,0x1068
    0x26de3ad: pop    rbx
    0x26de3ae: pop    r12
    0x26de3b0: pop    r13
    0x26de3b2: pop    r14
    0x26de3b4: pop    r15
    0x26de3b6: pop    rbp
    0x26de3b7: ret
    0x26de3b8: jmp    26de410
    0x26de3ba: jmp    26de410
    0x26de3bc: jmp    26de410
    0x26de3be: jmp    26de410
    0x26de3c0: jmp    26de410
    0x26de3c2: jmp    26de410
    0x26de3c4: jmp    26de3fe
    0x26de3c6: jmp    26de3e6
    0x26de3c8: jmp    26de3e6
    0x26de3ca: mov    rbx,rax
    0x26de3cd: lea    rdi,[rsp+0xc0]
    0x26de3d5: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x26de3da: jmp    26de401
    0x26de3dc: jmp    26de3fe
    0x26de3de: jmp    26de3e6
    0x26de3e0: jmp    26de3fe
    0x26de3e2: jmp    26de3fe
    0x26de3e4: jmp    26de410
    0x26de3e6: mov    rbx,rax
    0x26de3e9: lea    rdi,[rsp+0xc0]
    0x26de3f1: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x26de3f6: jmp    26de401
    0x26de3f8: jmp    26de410
    0x26de3fa: jmp    26de410
    0x26de3fc: jmp    26de3fe
    0x26de3fe: mov    rbx,rax
    0x26de401: lea    rdi,[rsp+0xa0]
    0x26de409: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26de40e: jmp    26de413
    0x26de410: mov    rbx,rax
    0x26de413: lea    rdi,[rsp+0x70]
    0x26de418: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26de41d: mov    rdi,rbx
    0x26de420: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26ddf50";
}
#endif // XP2 scaffold
