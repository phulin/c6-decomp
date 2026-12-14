#include "xp2/GameCore/AI/BehaviorTree/SpyChooseMissionNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x2704610
GameCore::AI::BehaviorTree::ACTION_STATE SpyChooseMissionNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x2704610: push   rbp
    0x2704611: push   r15
    0x2704613: push   r14
    0x2704615: push   r13
    0x2704617: push   r12
    0x2704619: push   rbx
    0x270461a: sub    rsp,0x58
    0x270461e: mov    rbx,r8
    0x2704621: mov    r15,rcx
    0x2704624: mov    rbp,rdi
    0x2704627: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x270462c: test   rax,rax
    0x270462f: je     270475e
    0x2704635: mov    QWORD PTR [rsp+0x28],rbp
    0x270463a: lea    rdi,[rsp+0x38]
    0x270463f: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2704644: mov    rdi,r15
    0x2704647: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x270464c: mov    rbp,rax
    0x270464f: mov    rdi,rbx
    0x2704652: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x2704657: lea    rdx,[rsp+0x38]
    0x270465c: mov    rdi,rbp
    0x270465f: mov    esi,eax
    0x2704661: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2704666: lea    rbx,[rsp+0x38]
    0x270466b: mov    rdi,rbx
    0x270466e: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2704673: mov    rbp,rax
    0x2704676: mov    rdi,rbx
    0x2704679: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x270467e: mov    r14,rax
    0x2704681: mov    ebx,0x3
    0x2704686: cmp    rbp,r14
    0x2704689: je     2704752
    0x270468f: lea    r13,[rsp+0x50]
    0x2704694: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27046a0: mov    rdi,r15
    0x27046a3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x27046a8: mov    esi,DWORD PTR [rbp+0x0]
    0x27046ab: mov    rdi,rax
    0x27046ae: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x27046b3: mov    rbx,rax
    0x27046b6: test   rbx,rbx
    0x27046b9: je     2704740
    0x27046bf: mov    rdi,rbx
    0x27046c2: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x27046c7: mov    rdi,rax
    0x27046ca: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x27046cf: test   al,al
    0x27046d1: je     2704740
    0x27046d3: mov    rdi,rbx
    0x27046d6: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x27046db: test   rax,rax
    0x27046de: je     2704740
    0x27046e0: mov    rdi,rbx
    0x27046e3: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x27046e8: mov    rcx,QWORD PTR [rax]
    0x27046eb: mov    rdi,rax
    0x27046ee: call   QWORD PTR [rcx+0x38]
    0x27046f1: mov    rdi,r13
    0x27046f4: mov    rsi,rax
    0x27046f7: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x27046fc: mov    rdi,r13
    0x27046ff: call   1e1d680 <GameCore::Player::ComponentID::IsInvalid() const@plt>
    0x2704704: test   al,al
    0x2704706: jne    2704740
    0x2704708: mov    rdi,r15
    0x270470b: call   1e75fa0 <GameCore::Player::Instance::GetEspionageAI() const@plt>
    0x2704710: mov    r12,rax
    0x2704713: lea    rdi,[rsp+0x30]
    0x2704718: mov    rsi,r13
    0x270471b: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2704720: mov    rdi,r12
    0x2704723: lea    rsi,[rsp+0x30]
    0x2704728: mov    rdx,rbx
    0x270472b: call   1f60ca0 <GameCore::AI::Espionage::GetBestOpFor(GameCore::Player::CityID, GameCore::Unit::Instance const*) const@plt>
    0x2704730: mov    r12d,eax
    0x2704733: cmp    r12d,0xffffffff
    0x2704737: jne    2704774
    0x2704739: nop    DWORD PTR [rax+0x0]
    0x2704740: add    rbp,0x4
    0x2704744: cmp    r14,rbp
    0x2704747: jne    27046a0
    0x270474d: mov    ebx,0x3
    0x2704752: lea    rdi,[rsp+0x38]
    0x2704757: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270475c: jmp    2704763
    0x270475e: mov    ebx,0x4
    0x2704763: mov    eax,ebx
    0x2704765: add    rsp,0x58
    0x2704769: pop    rbx
    0x270476a: pop    r12
    0x270476c: pop    r13
    0x270476e: pop    r14
    0x2704770: pop    r15
    0x2704772: pop    rbp
    0x2704773: ret
    0x2704774: mov    rbp,QWORD PTR [rsp+0x28]
    0x2704779: lea    r15,[rbp+0x10]
    0x270477d: mov    rdi,r15
    0x2704780: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x2704785: test   rax,rax
    0x2704788: je     2704840
    0x270478e: mov    edi,r12d
    0x2704791: call   1f342b0 <GameCore::AI::Espionage::GetUnitOperationType(GameCore::AI::EspionageAct)@plt>
    0x2704796: mov    r14d,eax
    0x2704799: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x270479e: mov    rbp,rax
    0x27047a1: mov    rdi,rbx
    0x27047a4: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x27047a9: mov    QWORD PTR [rsp],rax
    0x27047ad: lea    rdi,[rsp+0x18]
    0x27047b2: mov    edx,0x4
    0x27047b7: xor    r9d,r9d
    0x27047ba: mov    rsi,rbp
    0x27047bd: mov    ecx,r14d
    0x27047c0: mov    r8,rbx
    0x27047c3: call   1f49db0 <GameCore::Rules::Espionage::Instance::GetResultProbability(GameCore::Rules::EspionageResultTypes, GameCore::UnitOperationTypes, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord const&)@plt>
    0x27047c8: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x27047cd: mov    rbp,rax
    0x27047d0: mov    rdi,rbx
    0x27047d3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x27047d8: mov    QWORD PTR [rsp],rax
    0x27047dc: lea    rdi,[rsp+0x10]
    0x27047e1: mov    edx,0x5
    0x27047e6: xor    r9d,r9d
    0x27047e9: mov    rsi,rbp
    0x27047ec: mov    r8,rbx
    0x27047ef: mov    ecx,r14d
    0x27047f2: call   1f49db0 <GameCore::Rules::Espionage::Instance::GetResultProbability(GameCore::Rules::EspionageResultTypes, GameCore::UnitOperationTypes, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord const&)@plt>
    0x27047f7: lea    rdi,[rsp+0x20]
    0x27047fc: lea    rsi,[rsp+0x18]
    0x2704801: lea    rdx,[rsp+0x10]
    0x2704806: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x270480b: mov    rdi,r15
    0x270480e: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x2704813: mov    esi,DWORD PTR [rax]
    0x2704815: lea    rdi,[rsp+0x10]
    0x270481a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x270481f: lea    rdi,[rsp+0x20]
    0x2704824: lea    rsi,[rsp+0x10]
    0x2704829: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x270482e: mov    ebx,0x3
    0x2704833: test   al,al
    0x2704835: mov    rbp,QWORD PTR [rsp+0x28]
    0x270483a: jne    2704752
    0x2704840: mov    rdi,rbp
    0x2704843: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x2704848: mov    DWORD PTR [rax],r12d
    0x270484b: mov    ebx,0x1
    0x2704850: jmp    2704752
    0x2704855: jmp    2704865
    0x2704857: jmp    2704865
    0x2704859: jmp    2704865
    0x270485b: jmp    2704865
    0x270485d: jmp    2704865
    0x270485f: jmp    2704865
    0x2704861: jmp    2704865
    0x2704863: jmp    2704865
    0x2704865: mov    rbx,rax
    0x2704868: lea    rdi,[rsp+0x38]
    0x270486d: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2704872: mov    rdi,rbx
    0x2704875: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2704610);
}

// XP2 pending 0x2704880
const char * SpyChooseMissionNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x2704880: push   r14
    0x2704882: push   rbx
    0x2704883: push   rax
    0x2704884: mov    r14,rcx
    0x2704887: mov    rbx,rdi
    0x270488a: cmp    esi,0x4
    0x270488d: je     27048be
    0x270488f: mov    rdi,rbx
    0x2704892: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x2704897: test   rax,rax
    0x270489a: je     27048a8
    0x270489c: mov    rdi,rbx
    0x270489f: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x27048a4: mov    edx,DWORD PTR [rax]
    0x27048a6: jmp    27048ad
    0x27048a8: mov    edx,0xffffffff
    0x27048ad: lea    rsi,[rip+0x802d6c]        # 2f07620 <typeinfo name for GameCore::AI::BehaviorTree::NavalEscortEvaluator+0x180>
    0x27048b4: xor    eax,eax
    0x27048b6: mov    rdi,r14
    0x27048b9: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x27048be: mov    rdi,r14
    0x27048c1: add    rsp,0x8
    0x27048c5: pop    rbx
    0x27048c6: pop    r14
    0x27048c8: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x2704880);
}

} // namespace xp2::GameCore::AI::BehaviorTree
