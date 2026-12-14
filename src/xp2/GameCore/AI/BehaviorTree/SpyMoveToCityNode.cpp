#include "xp2/GameCore/AI/BehaviorTree/SpyMoveToCityNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x2703440
GameCore::AI::BehaviorTree::ACTION_STATE SpyMoveToCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x2703440: push   rbp
    0x2703441: push   r15
    0x2703443: push   r14
    0x2703445: push   r13
    0x2703447: push   r12
    0x2703449: push   rbx
    0x270344a: sub    rsp,0x58
    0x270344e: mov    rbp,rdx
    0x2703451: mov    r15,rsi
    0x2703454: mov    r12,rdi
    0x2703457: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x270345c: test   rax,rax
    0x270345f: jne    2703474
    0x2703461: lea    rdi,[r12+0x10]
    0x2703466: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x270346b: test   rax,rax
    0x270346e: je     270362f
    0x2703474: mov    rdi,r12
    0x2703477: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x270347c: test   rax,rax
    0x270347f: je     270348b
    0x2703481: mov    rdi,r12
    0x2703484: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x2703489: jmp    27034bc
    0x270348b: mov    rdi,r15
    0x270348e: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2703493: mov    rdi,rax
    0x2703496: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x270349b: test   rax,rax
    0x270349e: je     270363a
    0x27034a4: mov    rdi,r15
    0x27034a7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x27034ac: mov    rdi,rax
    0x27034af: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x27034b4: mov    rdi,rax
    0x27034b7: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x27034bc: lea    rdi,[rsp+0x18]
    0x27034c1: mov    rsi,rax
    0x27034c4: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x27034c9: lea    rdi,[rsp+0x18]
    0x27034ce: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x27034d3: mov    r13d,0x3
    0x27034d9: test   al,al
    0x27034db: je     2703727
    0x27034e1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x27034e6: mov    rcx,QWORD PTR [rax]
    0x27034e9: lea    rsi,[rsp+0x18]
    0x27034ee: mov    rdi,rax
    0x27034f1: call   QWORD PTR [rcx+0x78]
    0x27034f4: mov    rcx,QWORD PTR [rax]
    0x27034f7: mov    rdi,rax
    0x27034fa: call   QWORD PTR [rcx+0x38]
    0x27034fd: mov    rdi,rax
    0x2703500: call   1efa070 <GameCore::Map::Plot::CityAttributes::IsCity() const@plt>
    0x2703505: test   al,al
    0x2703507: je     2703727
    0x270350d: lea    rdi,[rsp+0x30]
    0x2703512: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2703517: mov    rdi,r15
    0x270351a: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x270351f: mov    rbx,rax
    0x2703522: mov    QWORD PTR [rsp+0x10],rbp
    0x2703527: mov    rdi,rbp
    0x270352a: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x270352f: lea    rdx,[rsp+0x30]
    0x2703534: mov    rdi,rbx
    0x2703537: mov    esi,eax
    0x2703539: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x270353e: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2703543: mov    rcx,QWORD PTR [rax]
    0x2703546: mov    esi,0x20100190
    0x270354b: mov    rdi,rax
    0x270354e: call   QWORD PTR [rcx+0x48]
    0x2703551: mov    r14,rax
    0x2703554: lea    rbp,[rsp+0x30]
    0x2703559: mov    rdi,rbp
    0x270355c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2703561: mov    rbx,rax
    0x2703564: mov    rdi,rbp
    0x2703567: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x270356c: mov    r13,rax
    0x270356f: cmp    rbx,r13
    0x2703572: je     2703649
    0x2703578: mov    QWORD PTR [rsp+0x20],r14
    0x270357d: xor    r14d,r14d
    0x2703580: mov    rdi,r15
    0x2703583: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2703588: mov    esi,DWORD PTR [rbx]
    0x270358a: mov    rdi,rax
    0x270358d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2703592: mov    rbp,rax
    0x2703595: mov    rdi,rbp
    0x2703598: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x270359d: mov    rdi,rax
    0x27035a0: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x27035a5: test   al,al
    0x27035a7: je     2703615
    0x27035a9: mov    rdi,rbp
    0x27035ac: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x27035b1: lea    rdi,[rsp+0x48]
    0x27035b6: mov    rsi,rax
    0x27035b9: call   1fa9d50 <GameCore::Unit::Espionage::GetOperationEndDestination() const@plt>
    0x27035be: lea    rdi,[rsp+0x48]
    0x27035c3: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x27035c8: test   al,al
    0x27035ca: je     27035f5
    0x27035cc: mov    rdi,rbp
    0x27035cf: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x27035d4: mov    rdi,rax
    0x27035d7: call   1e694d0 <GameCore::Unit::Espionage::GetOperationEndTurn() const@plt>
    0x27035dc: mov    r14d,eax
    0x27035df: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x27035e4: mov    rdi,rax
    0x27035e7: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x27035ec: cmp    r14d,eax
    0x27035ef: jge    27037b6
    0x27035f5: mov    rdi,rbp
    0x27035f8: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x27035fd: mov    rdi,rax
    0x2703600: lea    rsi,[rsp+0x18]
    0x2703605: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x270360a: mov    r14b,0x1
    0x270360d: test   al,al
    0x270360f: jne    2703739
    0x2703615: add    rbx,0x4
    0x2703619: cmp    r13,rbx
    0x270361c: jne    2703580
    0x2703622: cmp    DWORD PTR [r12+0x20],0x0
    0x2703628: jg     2703658
    0x270362a: jmp    2703711
    0x270362f: mov    r13d,0x4
    0x2703635: jmp    2703727
    0x270363a: lea    rdi,[rsp+0x18]
    0x270363f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2703644: jmp    27034c9
    0x2703649: xor    r14d,r14d
    0x270364c: cmp    DWORD PTR [r12+0x20],0x0
    0x2703652: jle    2703711
    0x2703658: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x270365d: mov    rdi,rax
    0x2703660: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2703665: mov    r13d,0x2
    0x270366b: cmp    eax,DWORD PTR [r12+0x20]
    0x2703670: jl     270371d
    0x2703676: lea    rdi,[rsp+0x48]
    0x270367b: lea    rsi,[rsp+0x18]
    0x2703680: call   1e42c10 <GameCore::AI::BehaviorTree::SpyAtCityEvaluator::SpyAtCityEvaluator(GameCore::PlotCoord const&)@plt>
    0x2703685: mov    rbp,QWORD PTR [rsp+0x10]
    0x270368a: mov    rdi,r15
    0x270368d: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x2703692: mov    r12,rax
    0x2703695: mov    rdi,rbp
    0x2703698: call   1e5edf0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRecruitPriority() const@plt>
    0x270369d: mov    r13d,eax
    0x27036a0: mov    rdi,rbp
    0x27036a3: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x27036a8: mov    ebx,eax
    0x27036aa: lea    rdi,[rsp+0x28]
    0x27036af: mov    rsi,rbp
    0x27036b2: call   1ebc330 <GameCore::AI::BehaviorTree::BehaviorTree::GetPresentValue() const@plt>
    0x27036b7: lea    rdi,[rsp+0x28]
    0x27036bc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x27036c1: lea    rcx,[rsp+0x48]
    0x27036c6: xor    r9d,r9d
    0x27036c9: mov    rdi,r12
    0x27036cc: mov    esi,r13d
    0x27036cf: mov    edx,ebx
    0x27036d1: mov    r8d,eax
    0x27036d4: call   1e4f5a0 <GameCore::AI::Control::Manager::RecruitUnits(GameCore::AI::Control::ControlPriority, unsigned int, GameCore::AI::Control::UnitEvaluator*, int, bool) const@plt>
    0x27036d9: mov    rdi,r15
    0x27036dc: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x27036e1: mov    rbx,rax
    0x27036e4: mov    rdi,QWORD PTR [rsp+0x10]
    0x27036e9: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x27036ee: lea    rdx,[rsp+0x30]
    0x27036f3: mov    rdi,rbx
    0x27036f6: mov    esi,eax
    0x27036f8: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27036fd: lea    rdi,[rsp+0x30]
    0x2703702: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2703707: mov    r13d,0x1
    0x270370d: test   eax,eax
    0x270370f: jne    270371d
    0x2703711: and    r14b,0x1
    0x2703715: xor    r14b,0x3
    0x2703719: movzx  r13d,r14b
    0x270371d: lea    rdi,[rsp+0x30]
    0x2703722: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2703727: mov    eax,r13d
    0x270372a: add    rsp,0x58
    0x270372e: pop    rbx
    0x270372f: pop    r12
    0x2703731: pop    r13
    0x2703733: pop    r14
    0x2703735: pop    r15
    0x2703737: pop    rbp
    0x2703738: ret
    0x2703739: mov    r13d,0x1
    0x270373f: mov    rax,QWORD PTR [rsp+0x20]
    0x2703744: test   rax,rax
    0x2703747: je     270371d
    0x2703749: mov    rax,QWORD PTR [rax]
    0x270374c: mov    rax,QWORD PTR [rax+0x10]
    0x2703750: mov    QWORD PTR [rsp+0x10],rax
    0x2703755: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x270375a: mov    rdi,rax
    0x270375d: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2703762: mov    r14d,eax
    0x2703765: mov    rdi,r15
    0x2703768: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x270376d: mov    r15d,eax
    0x2703770: mov    rdi,rbp
    0x2703773: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2703778: mov    r12d,eax
    0x270377b: mov    rdi,rbp
    0x270377e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2703783: mov    ebx,DWORD PTR [rax]
    0x2703785: mov    rdi,rbp
    0x2703788: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x270378d: mov    eax,DWORD PTR [rax+0x4]
    0x2703790: mov    DWORD PTR [rsp],eax
    0x2703793: lea    rsi,[rip+0x803d63]        # 2f074fd <typeinfo name for GameCore::AI::BehaviorTree::NavalEscortEvaluator+0x5d>
    0x270379a: xor    eax,eax
    0x270379c: mov    rdi,QWORD PTR [rsp+0x20]
    0x27037a1: mov    edx,r14d
    0x27037a4: mov    ecx,r15d
    0x27037a7: mov    r8d,r12d
    0x27037aa: mov    r9d,ebx
    0x27037ad: call   QWORD PTR [rsp+0x10]
    0x27037b1: jmp    270371d
    0x27037b6: mov    r13d,0x1
    0x27037bc: mov    rax,QWORD PTR [rsp+0x20]
    0x27037c1: test   rax,rax
    0x27037c4: je     270371d
    0x27037ca: mov    rax,QWORD PTR [rax]
    0x27037cd: mov    rax,QWORD PTR [rax+0x10]
    0x27037d1: mov    QWORD PTR [rsp+0x10],rax
    0x27037d6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x27037db: mov    rdi,rax
    0x27037de: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x27037e3: mov    r14d,eax
    0x27037e6: mov    rdi,r15
    0x27037e9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27037ee: mov    r15d,eax
    0x27037f1: mov    rdi,rbp
    0x27037f4: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x27037f9: mov    r12d,eax
    0x27037fc: mov    rdi,rbp
    0x27037ff: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2703804: mov    ebx,DWORD PTR [rax]
    0x2703806: mov    rdi,rbp
    0x2703809: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x270380e: mov    eax,DWORD PTR [rax+0x4]
    0x2703811: mov    DWORD PTR [rsp],eax
    0x2703814: lea    rsi,[rip+0x803cb8]        # 2f074d3 <typeinfo name for GameCore::AI::BehaviorTree::NavalEscortEvaluator+0x33>
    0x270381b: xor    eax,eax
    0x270381d: mov    rdi,QWORD PTR [rsp+0x20]
    0x2703822: mov    edx,r14d
    0x2703825: mov    ecx,r15d
    0x2703828: mov    r8d,r12d
    0x270382b: mov    r9d,ebx
    0x270382e: call   QWORD PTR [rsp+0x10]
    0x2703832: jmp    270371d
    0x2703837: jmp    2703843
    0x2703839: jmp    2703843
    0x270383b: jmp    2703843
    0x270383d: jmp    2703843
    0x270383f: jmp    2703843
    0x2703841: jmp    2703843
    0x2703843: mov    rbx,rax
    0x2703846: lea    rdi,[rsp+0x30]
    0x270384b: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2703850: mov    rdi,rbx
    0x2703853: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2703440);
}

// XP2 pending 0x2703860
const char * SpyMoveToCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x2703860: push   r14
    0x2703862: push   rbx
    0x2703863: push   rax
    0x2703864: mov    r14,rcx
    0x2703867: mov    rbx,rdi
    0x270386a: cmp    esi,0x4
    0x270386d: je     27038b8
    0x270386f: mov    rdi,rbx
    0x2703872: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x2703877: test   rax,rax
    0x270387a: je     27038a9
    0x270387c: mov    rdi,rbx
    0x270387f: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x2703884: mov    rdi,rsp
    0x2703887: mov    rsi,rax
    0x270388a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x270388f: mov    edx,DWORD PTR [rsp]
    0x2703892: mov    ecx,DWORD PTR [rsp+0x4]
    0x2703896: lea    rsi,[rip+0x803c9a]        # 2f07537 <typeinfo name for GameCore::AI::BehaviorTree::NavalEscortEvaluator+0x97>
    0x270389d: xor    eax,eax
    0x270389f: mov    rdi,r14
    0x27038a2: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x27038a7: jmp    27038b8
    0x27038a9: lea    rsi,[rip+0x803c97]        # 2f07547 <typeinfo name for GameCore::AI::BehaviorTree::NavalEscortEvaluator+0xa7>
    0x27038b0: mov    rdi,r14
    0x27038b3: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x27038b8: mov    rdi,r14
    0x27038bb: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27038c0: add    rsp,0x8
    0x27038c4: pop    rbx
    0x27038c5: pop    r14
    0x27038c7: ret
    */
    xp2::unimplemented(0x2703860);
}

// XP2 pending 0x27038d0
void SpyMoveToCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x27038d0: push   rbp
    0x27038d1: push   r15
    0x27038d3: push   r14
    0x27038d5: push   r13
    0x27038d7: push   r12
    0x27038d9: push   rbx
    0x27038da: sub    rsp,0x1a8
    0x27038e1: mov    r14,rcx
    0x27038e4: mov    r15,rsi
    0x27038e7: mov    rbx,rdi
    0x27038ea: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x27038ef: test   rax,rax
    0x27038f2: je     27038fe
    0x27038f4: mov    rdi,rbx
    0x27038f7: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x27038fc: jmp    2703916
    0x27038fe: mov    rdi,r14
    0x2703901: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2703906: mov    rdi,rax
    0x2703909: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x270390e: mov    rdi,rax
    0x2703911: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2703916: lea    rdi,[rsp+0x8]
    0x270391b: mov    rsi,rax
    0x270391e: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2703923: mov    rdi,r14
    0x2703926: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x270392b: test   al,al
    0x270392d: jne    2703a4b
    0x2703933: lea    rdi,[rsp+0x40]
    0x2703938: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270393d: mov    rdi,r14
    0x2703940: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2703945: mov    rbp,rax
    0x2703948: mov    rdi,r15
    0x270394b: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x2703950: lea    rdx,[rsp+0x40]
    0x2703955: mov    rdi,rbp
    0x2703958: mov    esi,eax
    0x270395a: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x270395f: mov    QWORD PTR [rsp+0x38],rbx
    0x2703964: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2703969: mov    rcx,QWORD PTR [rax]
    0x270396c: mov    esi,0x20100190
    0x2703971: mov    rdi,rax
    0x2703974: call   QWORD PTR [rcx+0x48]
    0x2703977: mov    QWORD PTR [rsp+0x10],rax
    0x270397c: lea    rbx,[rsp+0x40]
    0x2703981: mov    rdi,rbx
    0x2703984: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2703989: mov    rbp,rax
    0x270398c: mov    rdi,rbx
    0x270398f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2703994: mov    r13,rax
    0x2703997: cmp    rbp,r13
    0x270399a: je     2703a41
    0x27039a0: lea    r12,[rsp+0x58]
    0x27039a5: lea    r15,[rsp+0x8]
    0x27039aa: nop    WORD PTR [rax+rax*1+0x0]
    0x27039b0: mov    rdi,r14
    0x27039b3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x27039b8: mov    esi,DWORD PTR [rbp+0x0]
    0x27039bb: mov    rdi,rax
    0x27039be: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x27039c3: mov    rbx,rax
    0x27039c6: mov    rdi,rbx
    0x27039c9: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x27039ce: mov    rdi,rax
    0x27039d1: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x27039d6: test   al,al
    0x27039d8: je     2703a34
    0x27039da: mov    rdi,rbx
    0x27039dd: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x27039e2: mov    rdi,r12
    0x27039e5: mov    rsi,rax
    0x27039e8: call   1fa9d50 <GameCore::Unit::Espionage::GetOperationEndDestination() const@plt>
    0x27039ed: mov    rdi,r12
    0x27039f0: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x27039f5: test   al,al
    0x27039f7: jne    2703a10
    0x27039f9: mov    rdi,rbx
    0x27039fc: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2703a01: mov    rdi,rax
    0x2703a04: mov    rsi,r15
    0x2703a07: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2703a0c: test   al,al
    0x2703a0e: jne    2703a5d
    0x2703a10: mov    rdi,rbx
    0x2703a13: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2703a18: mov    rdi,rax
    0x2703a1b: mov    rsi,r15
    0x2703a1e: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2703a23: test   al,al
    0x2703a25: je     2703a34
    0x2703a27: mov    esi,0x1
    0x2703a2c: mov    rdi,rbx
    0x2703a2f: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x2703a34: add    rbp,0x4
    0x2703a38: cmp    r13,rbp
    0x2703a3b: jne    27039b0
    0x2703a41: lea    rdi,[rsp+0x40]
    0x2703a46: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2703a4b: add    rsp,0x1a8
    0x2703a52: pop    rbx
    0x2703a53: pop    r12
    0x2703a55: pop    r13
    0x2703a57: pop    r14
    0x2703a59: pop    r15
    0x2703a5b: pop    rbp
    0x2703a5c: ret
    0x2703a5d: mov    rdi,rbx
    0x2703a60: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x2703a65: mov    rdi,rax
    0x2703a68: call   1ed0500 <GameCore::Unit::Espionage::IsEscapingSpy() const@plt>
    0x2703a6d: test   al,al
    0x2703a6f: je     2703c71
    0x2703a75: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2703a7a: mov    rdx,QWORD PTR [rip+0x1418bc7]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x2703a81: lea    rdi,[rsp+0x140]
    0x2703a89: xor    ecx,ecx
    0x2703a8b: mov    rsi,rax
    0x2703a8e: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x2703a93: lea    rdi,[rsp+0xc8]
    0x2703a9b: call   1f32f50 <GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedVector()@plt>
    0x2703aa0: mov    rdi,rbx
    0x2703aa3: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2703aa8: mov    rcx,QWORD PTR [rax]
    0x2703aab: mov    rdi,rax
    0x2703aae: call   QWORD PTR [rcx+0x38]
    0x2703ab1: lea    rdi,[rsp+0x58]
    0x2703ab6: mov    rsi,rax
    0x2703ab9: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2703abe: lea    rdi,[rsp+0x58]
    0x2703ac3: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2703ac8: mov    r15,rax
    0x2703acb: test   r15,r15
    0x2703ace: je     2703b55
    0x2703ad4: mov    rdi,r15
    0x2703ad7: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2703adc: mov    r12,rax
    0x2703adf: mov    rdi,r12
    0x2703ae2: call   1eb71e0 <GameCore::City::Districts::begin() const@plt>
    0x2703ae7: mov    rbp,rax
    0x2703aea: mov    rdi,r12
    0x2703aed: call   1e63320 <GameCore::City::Districts::end() const@plt>
    0x2703af2: mov    r12,rax
    0x2703af5: cmp    rbp,r12
    0x2703af8: je     2703b55
    0x2703afa: mov    rdi,r15
    0x2703afd: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2703b02: mov    esi,DWORD PTR [rbp+0x0]
    0x2703b05: mov    rdi,rax
    0x2703b08: call   1f03be0 <GameCore::City::Districts::GetDistrictByID(unsigned int) const@plt>
    0x2703b0d: mov    r13,rax
    0x2703b10: test   r13,r13
    0x2703b13: je     2703b4c
    0x2703b15: mov    rdi,r13
    0x2703b18: call   1f017b0 <GameCore::District::Instance::GetDefinition() const@plt>
    0x2703b1d: mov    rdi,rax
    0x2703b20: call   1f00aa0 <GameCore::Definition::District::GetTravelTime() const@plt>
    0x2703b25: test   eax,eax
    0x2703b27: jle    2703b4c
    0x2703b29: mov    rdi,r13
    0x2703b2c: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2703b31: mov    DWORD PTR [rsp+0x58],eax
    0x2703b35: mov    edx,0x1
    0x2703b3a: lea    rdi,[rsp+0xc8]
    0x2703b42: lea    rsi,[rsp+0x58]
    0x2703b47: call   1efe310 <GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::push_back(GameCore::DistrictTypes const&, int)@plt>
    0x2703b4c: add    rbp,0x4
    0x2703b50: cmp    r12,rbp
    0x2703b53: jne    2703afa
    0x2703b55: lea    rdi,[rsp+0xc8]
    0x2703b5d: call   1e8abc0 <GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::size() const@plt>
    0x2703b62: test   eax,eax
    0x2703b64: jle    2703c5f
    0x2703b6a: lea    rdx,[rip+0x803a16]        # 2f07587 <typeinfo name for GameCore::AI::BehaviorTree::NavalEscortEvaluator+0xe7>
    0x2703b71: lea    rdi,[rsp+0xc8]
    0x2703b79: lea    rsi,[rsp+0x140]
    0x2703b81: call   1fb3370 <GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x2703b86: mov    ebp,eax
    0x2703b88: lea    rdi,[rsp+0x158]
    0x2703b90: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x2703b95: lea    rdi,[rsp+0xf8]
    0x2703b9d: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x2703ba2: lea    rdi,[rsp+0xf8]
    0x2703baa: mov    esi,0x5fae19ef
    0x2703baf: mov    edx,ebp
    0x2703bb1: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x2703bb6: mov    rdi,rbx
    0x2703bb9: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2703bbe: lea    rdi,[rsp+0xf8]
    0x2703bc6: mov    esi,0xc26f6f5b
    0x2703bcb: mov    edx,eax
    0x2703bcd: call   1e01df0 <Data::TypedVariantVectorMap::SetVariant(unsigned int, unsigned int)@plt>
    0x2703bd2: mov    rdi,r14
    0x2703bd5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2703bda: lea    rdx,[rsp+0xf8]
    0x2703be2: lea    rcx,[rsp+0x158]
    0x2703bea: mov    esi,0x63737dc4
    0x2703bef: mov    edi,eax
    0x2703bf1: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x2703bf6: mov    rdi,r14
    0x2703bf9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2703bfe: lea    rsi,[rsp+0x158]
    0x2703c06: xor    edx,edx
    0x2703c08: xor    ecx,ecx
    0x2703c0a: mov    edi,eax
    0x2703c0c: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x2703c11: test   al,al
    0x2703c13: je     2703c45
    0x2703c15: mov    rdi,r14
    0x2703c18: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2703c1d: lea    rdi,[rsp+0x58]
    0x2703c22: lea    rdx,[rsp+0x158]
    0x2703c2a: mov    esi,eax
    0x2703c2c: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x2703c31: lea    rdi,[rsp+0x58]
    0x2703c36: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x2703c3b: lea    rdi,[rsp+0x58]
    0x2703c40: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x2703c45: lea    rdi,[rsp+0xf8]
    0x2703c4d: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2703c52: lea    rdi,[rsp+0x158]
    0x2703c5a: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x2703c5f: lea    rdi,[rsp+0xc8]
    0x2703c67: call   1fa25c0 <GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::~WeightedVector()@plt>
    0x2703c6c: jmp    2703a41
    0x2703c71: mov    rdi,r14
    0x2703c74: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x2703c79: mov    r13,rax
    0x2703c7c: mov    rdi,r13
    0x2703c7f: call   1e92210 <GameCore::Player::Espionage::GetNumSpiesOffMap() const@plt>
    0x2703c84: mov    DWORD PTR [rsp+0x24],eax
    0x2703c88: lea    rdi,[rsp+0x58]
    0x2703c8d: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x2703c92: lea    rdi,[rsp+0x8]
    0x2703c97: lea    rsi,[rsp+0x58]
    0x2703c9c: call   1ebcf30 <GameCore::Unit::Operations::SpyTravelNewCity::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x2703ca1: cmp    QWORD PTR [rsp+0x10],0x0
    0x2703ca7: je     2703d3c
    0x2703cad: mov    rax,QWORD PTR [rsp+0x10]
    0x2703cb2: mov    rax,QWORD PTR [rax]
    0x2703cb5: mov    rax,QWORD PTR [rax+0x10]
    0x2703cb9: mov    QWORD PTR [rsp+0x30],rax
    0x2703cbe: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2703cc3: mov    rdi,rax
    0x2703cc6: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2703ccb: mov    DWORD PTR [rsp+0x20],eax
    0x2703ccf: mov    rdi,r14
    0x2703cd2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2703cd7: mov    DWORD PTR [rsp+0x1c],eax
    0x2703cdb: mov    rdi,rbx
    0x2703cde: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2703ce3: mov    r12d,eax
    0x2703ce6: mov    r15d,DWORD PTR [rsp+0x8]
    0x2703ceb: mov    eax,DWORD PTR [rsp+0xc]
    0x2703cef: mov    QWORD PTR [rsp+0x28],rax
    0x2703cf4: mov    rdi,rbx
    0x2703cf7: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2703cfc: mov    r14d,DWORD PTR [rax]
    0x2703cff: mov    rdi,rbx
    0x2703d02: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2703d07: mov    ebp,DWORD PTR [rax+0x4]
    0x2703d0a: sub    rsp,0x8
    0x2703d0e: lea    rsi,[rip+0x803844]        # 2f07559 <typeinfo name for GameCore::AI::BehaviorTree::NavalEscortEvaluator+0xb9>
    0x2703d15: mov    eax,0x0
    0x2703d1a: mov    rdi,QWORD PTR [rsp+0x18]
    0x2703d1f: mov    edx,DWORD PTR [rsp+0x28]
    0x2703d23: mov    ecx,DWORD PTR [rsp+0x24]
    0x2703d27: mov    r8d,r12d
    0x2703d2a: mov    r9d,r15d
    0x2703d2d: push   rbp
    0x2703d2e: push   r14
    0x2703d30: push   QWORD PTR [rsp+0x40]
    0x2703d34: call   QWORD PTR [rsp+0x50]
    0x2703d38: add    rsp,0x20
    0x2703d3c: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2703d41: mov    rbp,QWORD PTR [rax]
    0x2703d44: lea    rdx,[rsp+0x58]
    0x2703d49: xor    ecx,ecx
    0x2703d4b: mov    rdi,rax
    0x2703d4e: mov    rsi,rbx
    0x2703d51: call   QWORD PTR [rbp+0x68]
    0x2703d54: mov    esi,0x1
    0x2703d59: mov    rdi,rbx
    0x2703d5c: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x2703d61: mov    rdi,r13
    0x2703d64: call   1e92210 <GameCore::Player::Espionage::GetNumSpiesOffMap() const@plt>
    0x2703d69: cmp    eax,DWORD PTR [rsp+0x24]
    0x2703d6d: jle    2703d87
    0x2703d6f: add    eax,0xffffffff
    0x2703d72: mov    rdi,r13
    0x2703d75: mov    esi,eax
    0x2703d77: call   1e1ad40 <GameCore::Player::Espionage::GetNthOffMapSpy(int) const@plt>
    0x2703d7c: mov    eax,DWORD PTR [rax+0x10]
    0x2703d7f: mov    rcx,QWORD PTR [rsp+0x38]
    0x2703d84: mov    DWORD PTR [rcx+0x20],eax
    0x2703d87: lea    rdi,[rsp+0x58]
    0x2703d8c: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2703d91: jmp    2703a41
    0x2703d96: mov    rbx,rax
    0x2703d99: lea    rdi,[rsp+0x58]
    0x2703d9e: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x2703da3: jmp    2703dc7
    0x2703da5: jmp    2703dc4
    0x2703da7: mov    rbx,rax
    0x2703daa: jmp    2703dd4
    0x2703dac: jmp    2703dfc
    0x2703dae: jmp    2703dfc
    0x2703db0: jmp    2703dfc
    0x2703db2: jmp    2703dfc
    0x2703db4: jmp    2703dfc
    0x2703db6: jmp    2703dfc
    0x2703db8: jmp    2703e10
    0x2703dba: jmp    2703e10
    0x2703dbc: jmp    2703e10
    0x2703dbe: jmp    2703e10
    0x2703dc0: jmp    2703de5
    0x2703dc2: jmp    2703e10
    0x2703dc4: mov    rbx,rax
    0x2703dc7: lea    rdi,[rsp+0xf8]
    0x2703dcf: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2703dd4: lea    rdi,[rsp+0x158]
    0x2703ddc: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x2703de1: jmp    2703dff
    0x2703de3: jmp    2703dfc
    0x2703de5: mov    rbx,rax
    0x2703de8: lea    rdi,[rsp+0x58]
    0x2703ded: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2703df2: jmp    2703e13
    0x2703df4: jmp    2703e10
    0x2703df6: jmp    2703e10
    0x2703df8: jmp    2703dfc
    0x2703dfa: jmp    2703dfc
    0x2703dfc: mov    rbx,rax
    0x2703dff: lea    rdi,[rsp+0xc8]
    0x2703e07: call   1fa25c0 <GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::~WeightedVector()@plt>
    0x2703e0c: jmp    2703e13
    0x2703e0e: jmp    2703e10
    0x2703e10: mov    rbx,rax
    0x2703e13: lea    rdi,[rsp+0x40]
    0x2703e18: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2703e1d: mov    rdi,rbx
    0x2703e20: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27038d0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
