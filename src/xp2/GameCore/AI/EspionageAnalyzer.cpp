#include "xp2/GameCore/AI/EspionageAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20b0140
EspionageAnalyzer::EspionageAnalyzer() {
    /* XP2 assembly
    0x20b0140: push   rbx
    0x20b0141: mov    rbx,rdi
    0x20b0144: call   1f4b010 <Platform::Job::Job()@plt>
    0x20b0149: mov    rax,QWORD PTR [rip+0x1a604e8]        # 3b10638 <vtable for GameCore::AI::EspionageAnalyzer+0x104998>
    0x20b0150: add    rax,0x10
    0x20b0154: mov    QWORD PTR [rbx],rax
    0x20b0157: mov    QWORD PTR [rbx+0x28],0x0
    0x20b015f: mov    DWORD PTR [rbx+0x30],0xffffffff
    0x20b0166: mov    BYTE PTR [rbx+0x34],0x0
    0x20b016a: pop    rbx
    0x20b016b: ret
    */
    xp2::unimplemented(0x20b0140);
}

// XP2 pending 0x20b0170
void EspionageAnalyzer::Initialize(xp2::Type<"Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1, 0> >"> & analyzers, GameCore::PlayerTypes playerId) {
    /* XP2 assembly
    0x20b0170: mov    QWORD PTR [rdi+0x28],rsi
    0x20b0174: mov    DWORD PTR [rdi+0x30],edx
    0x20b0177: mov    BYTE PTR [rdi+0x34],0x0
    0x20b017b: ret
    */
    xp2::unimplemented(0x20b0170);
}

// XP2 pending 0x20b0180
void EspionageAnalyzer::Execute(const uint32_t nThreadID) {
    /* XP2 assembly
    0x20b0180: push   rbp
    0x20b0181: push   r15
    0x20b0183: push   r14
    0x20b0185: push   r13
    0x20b0187: push   r12
    0x20b0189: push   rbx
    0x20b018a: sub    rsp,0x128
    0x20b0191: mov    QWORD PTR [rsp+0x8],rdi
    0x20b0196: cmp    QWORD PTR [rdi+0x28],0x0
    0x20b019b: je     20b136d
    0x20b01a1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b01a6: mov    rbx,QWORD PTR [rsp+0x8]
    0x20b01ab: mov    esi,DWORD PTR [rbx+0x30]
    0x20b01ae: mov    rdi,rax
    0x20b01b1: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20b01b6: mov    QWORD PTR [rsp],rax
    0x20b01ba: mov    rbx,QWORD PTR [rbx+0x28]
    0x20b01be: mov    rdi,rbx
    0x20b01c1: call   1f26eb0 <Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20b01c6: mov    r12,rax
    0x20b01c9: mov    rdi,rbx
    0x20b01cc: call   1fb5670 <Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20b01d1: mov    r15,rax
    0x20b01d4: cmp    r12,r15
    0x20b01d7: je     20b136d
    0x20b01dd: mov    r13,QWORD PTR [rip+0x1a5c1a4]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20b01e4: lea    r14,[rsp+0x80]
    0x20b01ec: mov    QWORD PTR [rsp+0x30],r15
    0x20b01f1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b0200: lea    rbx,[r12+0x8]
    0x20b0205: mov    ebp,0xc
    0x20b020a: mov    QWORD PTR [rsp+0x48],rbx
    0x20b020f: nop
    0x20b0210: mov    rdi,rbx
    0x20b0213: mov    rsi,r13
    0x20b0216: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b021b: add    rbx,0x4
    0x20b021f: add    rbp,0xffffffffffffffff
    0x20b0223: cmp    rbp,0x1
    0x20b0227: ja     20b0210
    0x20b0229: mov    rdi,r12
    0x20b022c: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20b0231: mov    QWORD PTR [rsp+0x28],rax
    0x20b0236: test   rax,rax
    0x20b0239: je     20b1360
    0x20b023f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b0244: mov    rbx,rax
    0x20b0247: mov    rdi,r12
    0x20b024a: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x20b024f: mov    rdi,rbx
    0x20b0252: mov    esi,eax
    0x20b0254: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20b0259: mov    rbp,rax
    0x20b025c: mov    rdi,rbp
    0x20b025f: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x20b0264: test   al,al
    0x20b0266: je     20b05e0
    0x20b026c: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b0271: mov    rbx,rax
    0x20b0274: call   1e4bfb0 <GameCore::Unit::Operations::XP1::SpyFabricateScandal::GetOperationHash()@plt>
    0x20b0279: mov    rdi,rbx
    0x20b027c: mov    esi,eax
    0x20b027e: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b0283: test   rax,rax
    0x20b0286: je     20b05e0
    0x20b028c: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b0291: mov    r15,rax
    0x20b0294: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0299: mov    QWORD PTR [rsp+0x18],rbp
    0x20b029e: mov    ebp,DWORD PTR [rax+0x30]
    0x20b02a1: mov    edi,0x8
    0x20b02a6: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b02ab: mov    ebx,eax
    0x20b02ad: mov    rdi,QWORD PTR [rsp+0x28]
    0x20b02b2: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20b02b7: lea    r14,[rsp+0x120]
    0x20b02bf: mov    rdi,r14
    0x20b02c2: mov    rsi,rax
    0x20b02c5: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b02ca: mov    rdi,r15
    0x20b02cd: mov    r15,QWORD PTR [rsp+0x30]
    0x20b02d2: mov    esi,ebp
    0x20b02d4: mov    rbp,QWORD PTR [rsp+0x18]
    0x20b02d9: mov    r13,QWORD PTR [rip+0x1a5c0a8]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20b02e0: mov    edx,ebx
    0x20b02e2: mov    rcx,r14
    0x20b02e5: lea    r14,[rsp+0x80]
    0x20b02ed: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b02f2: test   al,al
    0x20b02f4: jne    20b05e0
    0x20b02fa: mov    rdi,QWORD PTR [rsp]
    0x20b02fe: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20b0303: mov    rdi,rax
    0x20b0306: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20b030b: mov    rbx,rax
    0x20b030e: mov    rdi,r12
    0x20b0311: call   1e80960 <GameCore::AI::EspionageCityAnalysis::GetCity() const@plt>
    0x20b0316: lea    rbp,[rsp+0x118]
    0x20b031e: mov    rdi,rbp
    0x20b0321: mov    rsi,rax
    0x20b0324: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x20b0329: mov    rdi,rbx
    0x20b032c: mov    rsi,rbp
    0x20b032f: mov    rbp,QWORD PTR [rsp+0x18]
    0x20b0334: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20b0339: test   rax,rax
    0x20b033c: je     20b05e0
    0x20b0342: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20b0347: mov    rdi,rax
    0x20b034a: call   1f72800 <GameCore::Game::GlobalParameters::ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED() const@plt>
    0x20b034f: mov    r15d,eax
    0x20b0352: mov    rbp,QWORD PTR [rsp]
    0x20b0356: mov    rdi,rbp
    0x20b0359: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x20b035e: lea    r14,[rsp+0xa0]
    0x20b0366: mov    rdi,r14
    0x20b0369: mov    rsi,rax
    0x20b036c: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x20b0371: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20b0376: mov    rdi,rax
    0x20b0379: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20b037e: mov    esi,0x1
    0x20b0383: mov    rdi,rax
    0x20b0386: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x20b038b: mov    ebx,eax
    0x20b038d: mov    rdi,QWORD PTR [rsp+0x18]
    0x20b0392: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20b0397: mov    rdi,rax
    0x20b039a: call   1e949b0 <GameCore::AI::Diplomatic::GetInfluenceModifiers() const@plt>
    0x20b039f: mov    ecx,0x0
    0x20b03a4: lea    rdi,[rsp+0x80]
    0x20b03ac: mov    esi,r15d
    0x20b03af: mov    rdx,r14
    0x20b03b2: lea    r14,[rsp+0x80]
    0x20b03ba: mov    r8d,ebx
    0x20b03bd: mov    r9,rbp
    0x20b03c0: mov    rbp,QWORD PTR [rsp+0x18]
    0x20b03c5: push   rax
    0x20b03c6: push   rbp
    0x20b03c7: call   1e1eb80 <GameCore::AI::ValueManager::InfluenceValue(int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x20b03cc: add    rsp,0x10
    0x20b03d0: mov    rdi,rbp
    0x20b03d3: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20b03d8: mov    rdi,rax
    0x20b03db: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x20b03e0: cmp    eax,0xffffffff
    0x20b03e3: lea    r13,[rsp+0x10]
    0x20b03e8: je     20b04d5
    0x20b03ee: mov    rdi,rbp
    0x20b03f1: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20b03f6: mov    rdi,rax
    0x20b03f9: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x20b03fe: mov    ebx,eax
    0x20b0400: mov    rdi,QWORD PTR [rsp]
    0x20b0404: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0409: cmp    ebx,eax
    0x20b040b: je     20b04d5
    0x20b0411: mov    rdi,rbp
    0x20b0414: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20b0419: mov    rdi,rax
    0x20b041c: call   1fb95b0 <GameCore::Player::Influence::GetMostTokensReceived() const@plt>
    0x20b0421: mov    ebx,eax
    0x20b0423: mov    rdi,rbp
    0x20b0426: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20b042b: mov    rbp,rax
    0x20b042e: mov    rdi,QWORD PTR [rsp]
    0x20b0432: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0437: mov    rdi,rbp
    0x20b043a: mov    rbp,QWORD PTR [rsp+0x18]
    0x20b043f: mov    esi,eax
    0x20b0441: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x20b0446: sub    ebx,eax
    0x20b0448: cmp    ebx,r15d
    0x20b044b: jg     20b04d5
    0x20b0451: mov    esi,0x4b
    0x20b0456: mov    rdi,r13
    0x20b0459: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b045e: mov    rdi,r14
    0x20b0461: mov    rsi,r13
    0x20b0464: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20b0469: mov    rdi,QWORD PTR [rsp]
    0x20b046d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b0472: mov    rbx,rax
    0x20b0475: mov    rdi,rbp
    0x20b0478: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20b047d: mov    rdi,rax
    0x20b0480: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x20b0485: mov    rdi,rbx
    0x20b0488: mov    esi,eax
    0x20b048a: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x20b048f: test   al,al
    0x20b0491: jne    20b04bd
    0x20b0493: mov    rdi,QWORD PTR [rsp]
    0x20b0497: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b049c: mov    rbx,rax
    0x20b049f: mov    rdi,rbp
    0x20b04a2: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20b04a7: mov    rdi,rax
    0x20b04aa: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x20b04af: mov    rdi,rbx
    0x20b04b2: mov    esi,eax
    0x20b04b4: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20b04b9: test   al,al
    0x20b04bb: je     20b04d5
    0x20b04bd: mov    esi,0x4b
    0x20b04c2: mov    rdi,r13
    0x20b04c5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b04ca: mov    rdi,r14
    0x20b04cd: mov    rsi,r13
    0x20b04d0: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20b04d5: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b04da: mov    rdi,rax
    0x20b04dd: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20b04e2: mov    rbx,rax
    0x20b04e5: mov    rdi,rbx
    0x20b04e8: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20b04ed: mov    rbp,rax
    0x20b04f0: mov    rdi,rbx
    0x20b04f3: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20b04f8: mov    r15,rax
    0x20b04fb: cmp    rbp,r15
    0x20b04fe: je     20b05b8
    0x20b0504: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b0510: mov    rdi,QWORD PTR [rbp+0x0]
    0x20b0514: cmp    rdi,QWORD PTR [rsp]
    0x20b0518: je     20b05ab
    0x20b051e: call   1e0edc0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const*)@plt>
    0x20b0523: mov    rdi,rax
    0x20b0526: mov    rsi,QWORD PTR [rsp+0x28]
    0x20b052b: call   1f9e3c0 <GameCore::Player::Governors::GetAssignedGovernor(GameCore::City::Instance const*) const@plt>
    0x20b0530: test   rax,rax
    0x20b0533: je     20b05ab
    0x20b0535: mov    esi,0x19
    0x20b053a: mov    rdi,r13
    0x20b053d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b0542: mov    rdi,r14
    0x20b0545: mov    rsi,r13
    0x20b0548: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20b054d: mov    rdi,QWORD PTR [rsp]
    0x20b0551: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b0556: mov    rbx,rax
    0x20b0559: mov    rdi,QWORD PTR [rbp+0x0]
    0x20b055d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0562: mov    rdi,rbx
    0x20b0565: mov    esi,eax
    0x20b0567: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x20b056c: test   al,al
    0x20b056e: jne    20b0593
    0x20b0570: mov    rdi,QWORD PTR [rsp]
    0x20b0574: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b0579: mov    rbx,rax
    0x20b057c: mov    rdi,QWORD PTR [rbp+0x0]
    0x20b0580: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0585: mov    rdi,rbx
    0x20b0588: mov    esi,eax
    0x20b058a: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20b058f: test   al,al
    0x20b0591: je     20b05ab
    0x20b0593: mov    esi,0x19
    0x20b0598: mov    rdi,r13
    0x20b059b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b05a0: mov    rdi,r14
    0x20b05a3: mov    rsi,r13
    0x20b05a6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20b05ab: add    rbp,0x8
    0x20b05af: cmp    r15,rbp
    0x20b05b2: jne    20b0510
    0x20b05b8: lea    rdi,[r12+0x28]
    0x20b05bd: xor    esi,esi
    0x20b05bf: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20b05c4: mov    r15,QWORD PTR [rsp+0x30]
    0x20b05c9: mov    r13,QWORD PTR [rip+0x1a5bdb8]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20b05d0: mov    rbp,QWORD PTR [rsp+0x18]
    0x20b05d5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b05e0: mov    rdi,rbp
    0x20b05e3: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x20b05e8: test   al,al
    0x20b05ea: je     20b1360
    0x20b05f0: mov    rdi,rbp
    0x20b05f3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b05f8: mov    rcx,QWORD PTR [rsp+0x8]
    0x20b05fd: cmp    eax,DWORD PTR [rcx+0x30]
    0x20b0600: je     20b1360
    0x20b0606: mov    rdi,QWORD PTR [rsp]
    0x20b060a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b060f: mov    rbx,rax
    0x20b0612: mov    rdi,rbp
    0x20b0615: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b061a: mov    edx,0xc298a89c
    0x20b061f: xor    ecx,ecx
    0x20b0621: xor    r8d,r8d
    0x20b0624: xor    r9d,r9d
    0x20b0627: mov    rdi,rbx
    0x20b062a: mov    esi,eax
    0x20b062c: call   1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    0x20b0631: test   al,al
    0x20b0633: jne    20b1360
    0x20b0639: mov    rdi,rbp
    0x20b063c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0641: mov    rcx,QWORD PTR [rsp+0x8]
    0x20b0646: cmp    eax,DWORD PTR [rcx+0x30]
    0x20b0649: mov    QWORD PTR [rsp+0x18],rbp
    0x20b064e: je     20b073e
    0x20b0654: mov    rdi,QWORD PTR [rsp]
    0x20b0658: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b065d: mov    rbx,rax
    0x20b0660: mov    rdi,rbp
    0x20b0663: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0668: mov    rdi,rbx
    0x20b066b: mov    esi,eax
    0x20b066d: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x20b0672: cmp    eax,0x3
    0x20b0675: jg     20b073e
    0x20b067b: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b0680: mov    r15,rax
    0x20b0683: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0688: mov    ebp,DWORD PTR [rax+0x30]
    0x20b068b: xor    edi,edi
    0x20b068d: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b0692: mov    ebx,eax
    0x20b0694: mov    rdi,QWORD PTR [rsp+0x28]
    0x20b0699: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20b069e: lea    r13,[rsp+0x110]
    0x20b06a6: mov    rdi,r13
    0x20b06a9: mov    rsi,rax
    0x20b06ac: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b06b1: mov    rdi,r15
    0x20b06b4: mov    esi,ebp
    0x20b06b6: mov    rbp,QWORD PTR [rsp+0x18]
    0x20b06bb: mov    edx,ebx
    0x20b06bd: mov    rcx,r13
    0x20b06c0: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b06c5: test   al,al
    0x20b06c7: jne    20b073e
    0x20b06c9: mov    rbp,QWORD PTR [rsp]
    0x20b06cd: mov    rdi,rbp
    0x20b06d0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b06d5: mov    rbx,rax
    0x20b06d8: mov    rdi,QWORD PTR [rsp+0x18]
    0x20b06dd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b06e2: mov    rdi,rbx
    0x20b06e5: mov    esi,eax
    0x20b06e7: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x20b06ec: mov    rdi,r14
    0x20b06ef: mov    esi,eax
    0x20b06f1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b06f6: mov    rdi,QWORD PTR [rsp+0x18]
    0x20b06fb: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x20b0700: mov    ebx,eax
    0x20b0702: mov    rdi,rbp
    0x20b0705: mov    rbp,QWORD PTR [rsp+0x18]
    0x20b070a: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x20b070f: xor    esi,esi
    0x20b0711: cmp    ebx,eax
    0x20b0713: setg   sil
    0x20b0717: add    esi,esi
    0x20b0719: lea    rbx,[rsp+0x10]
    0x20b071e: mov    rdi,rbx
    0x20b0721: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b0726: mov    rdi,r14
    0x20b0729: mov    rsi,rbx
    0x20b072c: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20b0731: mov    rdi,QWORD PTR [rsp+0x48]
    0x20b0736: mov    rsi,r14
    0x20b0739: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b073e: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0743: mov    ebx,DWORD PTR [rax+0x30]
    0x20b0746: mov    rdi,rbp
    0x20b0749: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b074e: mov    edi,ebx
    0x20b0750: mov    esi,eax
    0x20b0752: call   1e139d0 <GameCore::Unit::Operations::SpyStealTechBoost::FindBestBoostToSteal(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x20b0757: mov    ebp,eax
    0x20b0759: cmp    ebp,0xffffffff
    0x20b075c: mov    r13,QWORD PTR [rsp+0x28]
    0x20b0761: je     20b0862
    0x20b0767: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b076c: mov    rbx,rax
    0x20b076f: call   1e57070 <GameCore::Unit::Operations::SpyStealTechBoost::GetOperationHash()@plt>
    0x20b0774: mov    rdi,rbx
    0x20b0777: mov    esi,eax
    0x20b0779: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b077e: mov    rbx,rax
    0x20b0781: test   rbx,rbx
    0x20b0784: je     20b0862
    0x20b078a: mov    rdi,r13
    0x20b078d: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0792: mov    r15,rax
    0x20b0795: mov    rdi,rbx
    0x20b0798: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b079d: mov    rdi,rax
    0x20b07a0: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b07a5: mov    edx,0x1
    0x20b07aa: mov    rdi,r15
    0x20b07ad: mov    esi,eax
    0x20b07af: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b07b4: test   rax,rax
    0x20b07b7: je     20b0862
    0x20b07bd: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b07c2: mov    QWORD PTR [rsp+0x38],rax
    0x20b07c7: mov    rax,QWORD PTR [rsp+0x8]
    0x20b07cc: mov    eax,DWORD PTR [rax+0x30]
    0x20b07cf: mov    DWORD PTR [rsp+0x20],eax
    0x20b07d3: mov    edi,0x2
    0x20b07d8: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b07dd: mov    DWORD PTR [rsp+0x44],eax
    0x20b07e1: mov    rdi,r13
    0x20b07e4: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b07e9: mov    r15,rax
    0x20b07ec: mov    rdi,rbx
    0x20b07ef: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b07f4: mov    rdi,rax
    0x20b07f7: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b07fc: mov    edx,0x1
    0x20b0801: mov    rdi,r15
    0x20b0804: mov    esi,eax
    0x20b0806: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b080b: mov    rdi,rax
    0x20b080e: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20b0813: lea    rbx,[rsp+0x108]
    0x20b081b: mov    rdi,rbx
    0x20b081e: mov    rsi,rax
    0x20b0821: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b0826: mov    rdi,QWORD PTR [rsp+0x38]
    0x20b082b: mov    esi,DWORD PTR [rsp+0x20]
    0x20b082f: mov    edx,DWORD PTR [rsp+0x44]
    0x20b0833: mov    rcx,rbx
    0x20b0836: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b083b: test   al,al
    0x20b083d: jne    20b0862
    0x20b083f: mov    rdi,QWORD PTR [rsp]
    0x20b0843: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x20b0848: mov    rdi,r14
    0x20b084b: mov    rsi,rax
    0x20b084e: mov    edx,ebp
    0x20b0850: call   1eb31b0 <GameCore::AI::Research::TechValue(GameCore::TechTypes) const@plt>
    0x20b0855: lea    rdi,[r12+0x10]
    0x20b085a: mov    rsi,r14
    0x20b085d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b0862: mov    QWORD PTR [rsp+0x20],r12
    0x20b0867: mov    rdi,r13
    0x20b086a: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b086f: xor    esi,esi
    0x20b0871: xor    edx,edx
    0x20b0873: xor    ecx,ecx
    0x20b0875: xor    r8d,r8d
    0x20b0878: xor    r9d,r9d
    0x20b087b: mov    rdi,rax
    0x20b087e: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x20b0883: test   eax,eax
    0x20b0885: jle    20b0992
    0x20b088b: mov    rax,QWORD PTR [rsp+0x20]
    0x20b0890: lea    rax,[rax+0x14]
    0x20b0894: mov    QWORD PTR [rsp+0x38],rax
    0x20b0899: xor    r15d,r15d
    0x20b089c: nop    DWORD PTR [rax+0x0]
    0x20b08a0: mov    rdi,r13
    0x20b08a3: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b08a8: mov    rdi,rax
    0x20b08ab: mov    esi,r15d
    0x20b08ae: call   1e74c80 <GameCore::City::Districts::GetDistrictByIndex(unsigned int) const@plt>
    0x20b08b3: mov    rbx,rax
    0x20b08b6: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b08bb: mov    rbp,rax
    0x20b08be: mov    rax,QWORD PTR [rsp+0x8]
    0x20b08c3: mov    r14d,DWORD PTR [rax+0x30]
    0x20b08c7: mov    edi,0x8
    0x20b08cc: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b08d1: mov    r12d,eax
    0x20b08d4: mov    r13,rbx
    0x20b08d7: mov    rdi,rbx
    0x20b08da: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20b08df: lea    rbx,[rsp+0x100]
    0x20b08e7: mov    rdi,rbx
    0x20b08ea: mov    rsi,rax
    0x20b08ed: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b08f2: mov    rdi,rbp
    0x20b08f5: mov    esi,r14d
    0x20b08f8: lea    r14,[rsp+0x80]
    0x20b0900: mov    edx,r12d
    0x20b0903: mov    rcx,rbx
    0x20b0906: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b090b: test   al,al
    0x20b090d: jne    20b0964
    0x20b090f: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0914: mov    edi,DWORD PTR [rax+0x30]
    0x20b0917: mov    rsi,r13
    0x20b091a: call   1f3f350 <GameCore::Unit::Operations::SpyGreatWorkHeist::FindBestGreatWorkToSteal(GameCore::PlayerTypes, GameCore::District::Instance const*)@plt>
    0x20b091f: cmp    eax,0xffffffff
    0x20b0922: je     20b0964
    0x20b0924: mov    esi,0xfa
    0x20b0929: lea    rbp,[rsp+0x98]
    0x20b0931: mov    rdi,rbp
    0x20b0934: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b0939: mov    rax,QWORD PTR [rip+0x1a66f50]        # 3b17890 <GameCore::PSEUDOYIELD_GPP_ARTIST-0xe8e60>
    0x20b0940: mov    edx,DWORD PTR [rax]
    0x20b0942: mov    r8d,0xffffffff
    0x20b0948: mov    rdi,r14
    0x20b094b: mov    rsi,rbp
    0x20b094e: mov    rcx,QWORD PTR [rsp]
    0x20b0952: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20b0957: mov    rdi,QWORD PTR [rsp+0x38]
    0x20b095c: mov    rsi,r14
    0x20b095f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b0964: add    r15d,0x1
    0x20b0968: mov    r13,QWORD PTR [rsp+0x28]
    0x20b096d: mov    rdi,r13
    0x20b0970: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0975: xor    esi,esi
    0x20b0977: xor    edx,edx
    0x20b0979: xor    ecx,ecx
    0x20b097b: xor    r8d,r8d
    0x20b097e: xor    r9d,r9d
    0x20b0981: mov    rdi,rax
    0x20b0984: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x20b0989: cmp    r15d,eax
    0x20b098c: jl     20b08a0
    0x20b0992: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b0997: mov    rbx,rax
    0x20b099a: call   1f13fa0 <GameCore::Unit::Operations::SpySabotageProduction::GetOperationHash()@plt>
    0x20b099f: mov    rdi,rbx
    0x20b09a2: mov    esi,eax
    0x20b09a4: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b09a9: mov    rbx,rax
    0x20b09ac: test   rbx,rbx
    0x20b09af: je     20b0b82
    0x20b09b5: mov    rdi,r13
    0x20b09b8: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b09bd: mov    rbp,rax
    0x20b09c0: mov    rdi,rbx
    0x20b09c3: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b09c8: mov    rdi,rax
    0x20b09cb: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b09d0: mov    edx,0x1
    0x20b09d5: mov    rdi,rbp
    0x20b09d8: mov    esi,eax
    0x20b09da: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b09df: test   rax,rax
    0x20b09e2: je     20b0b82
    0x20b09e8: mov    rdi,r13
    0x20b09eb: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b09f0: mov    rbp,rax
    0x20b09f3: mov    rdi,rbx
    0x20b09f6: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b09fb: mov    rdi,rax
    0x20b09fe: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b0a03: mov    edx,0x1
    0x20b0a08: mov    rdi,rbp
    0x20b0a0b: mov    esi,eax
    0x20b0a0d: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b0a12: mov    rbx,rax
    0x20b0a15: test   rbx,rbx
    0x20b0a18: je     20b0b82
    0x20b0a1e: mov    rdi,rbx
    0x20b0a21: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x20b0a26: test   al,al
    0x20b0a28: je     20b0b82
    0x20b0a2e: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b0a33: mov    r12,rax
    0x20b0a36: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0a3b: mov    r15d,DWORD PTR [rax+0x30]
    0x20b0a3f: mov    edi,0x4
    0x20b0a44: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b0a49: mov    ebp,eax
    0x20b0a4b: mov    rdi,rbx
    0x20b0a4e: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20b0a53: lea    r13,[rsp+0xf8]
    0x20b0a5b: mov    rdi,r13
    0x20b0a5e: mov    rsi,rax
    0x20b0a61: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b0a66: mov    rdi,r12
    0x20b0a69: mov    esi,r15d
    0x20b0a6c: mov    edx,ebp
    0x20b0a6e: mov    rcx,r13
    0x20b0a71: mov    r13,QWORD PTR [rsp+0x28]
    0x20b0a76: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b0a7b: test   al,al
    0x20b0a7d: jne    20b0b82
    0x20b0a83: xor    esi,esi
    0x20b0a85: lea    rdi,[rsp+0x10]
    0x20b0a8a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b0a8f: mov    rdi,r14
    0x20b0a92: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20b0a97: mov    rdi,r13
    0x20b0a9a: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x20b0a9f: mov    rbp,rax
    0x20b0aa2: mov    rdi,rbx
    0x20b0aa5: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x20b0aaa: mov    rdi,rax
    0x20b0aad: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x20b0ab2: mov    rdi,rbp
    0x20b0ab5: mov    esi,eax
    0x20b0ab7: mov    rdx,r14
    0x20b0aba: call   1ec94d0 <GameCore::City::Buildings::GetBuildingsAtLocation(int, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20b0abf: mov    rdi,r14
    0x20b0ac2: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20b0ac7: mov    rbx,rax
    0x20b0aca: mov    rdi,r14
    0x20b0acd: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20b0ad2: mov    rbp,rax
    0x20b0ad5: cmp    rbx,rbp
    0x20b0ad8: mov    r15,QWORD PTR [rsp+0x20]
    0x20b0add: lea    r12,[rsp+0x78]
    0x20b0ae2: je     20b0b34
    0x20b0ae4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b0af0: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20b0af5: mov    esi,DWORD PTR [rbx]
    0x20b0af7: mov    rdi,rax
    0x20b0afa: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x20b0aff: mov    rdi,rax
    0x20b0b02: call   1e94130 <GameCore::Definition::Building::GetCost() const@plt>
    0x20b0b07: xorps  xmm0,xmm0
    0x20b0b0a: cvtsi2ss xmm0,eax
    0x20b0b0e: mulss  xmm0,DWORD PTR [rip+0xd4b83e]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20b0b16: mov    rdi,r12
    0x20b0b19: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20b0b1e: lea    rdi,[rsp+0x10]
    0x20b0b23: mov    rsi,r12
    0x20b0b26: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20b0b2b: add    rbx,0x4
    0x20b0b2f: cmp    rbp,rbx
    0x20b0b32: jne    20b0af0
    0x20b0b34: lea    rbx,[rsp+0x70]
    0x20b0b39: mov    rdi,rbx
    0x20b0b3c: lea    rsi,[rsp+0x10]
    0x20b0b41: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b0b46: mov    rax,QWORD PTR [rip+0x1a5bd0b]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20b0b4d: mov    edx,DWORD PTR [rax]
    0x20b0b4f: mov    rdi,r12
    0x20b0b52: mov    rsi,rbx
    0x20b0b55: mov    rcx,QWORD PTR [rsp]
    0x20b0b59: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20b0b5e: lea    rbx,[rsp+0x10]
    0x20b0b63: mov    rdi,rbx
    0x20b0b66: mov    rsi,r12
    0x20b0b69: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b0b6e: lea    rdi,[r15+0x18]
    0x20b0b72: mov    rsi,rbx
    0x20b0b75: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b0b7a: mov    rdi,r14
    0x20b0b7d: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20b0b82: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b0b87: mov    rbx,rax
    0x20b0b8a: call   1ef6090 <GameCore::Unit::Operations::SpySiphonFunds::GetOperationHash()@plt>
    0x20b0b8f: mov    rdi,rbx
    0x20b0b92: mov    esi,eax
    0x20b0b94: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b0b99: mov    rbp,rax
    0x20b0b9c: test   rbp,rbp
    0x20b0b9f: je     20b0cf5
    0x20b0ba5: mov    rdi,r13
    0x20b0ba8: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0bad: mov    rbx,rax
    0x20b0bb0: mov    rdi,rbp
    0x20b0bb3: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b0bb8: mov    rdi,rax
    0x20b0bbb: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b0bc0: mov    edx,0x1
    0x20b0bc5: mov    rdi,rbx
    0x20b0bc8: mov    esi,eax
    0x20b0bca: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b0bcf: test   rax,rax
    0x20b0bd2: je     20b0cf5
    0x20b0bd8: mov    rdi,r13
    0x20b0bdb: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0be0: mov    rbx,rax
    0x20b0be3: mov    rdi,rbp
    0x20b0be6: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b0beb: mov    rdi,rax
    0x20b0bee: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b0bf3: mov    edx,0x1
    0x20b0bf8: mov    rdi,rbx
    0x20b0bfb: mov    esi,eax
    0x20b0bfd: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b0c02: mov    rbx,rax
    0x20b0c05: test   rbx,rbx
    0x20b0c08: je     20b0cf5
    0x20b0c0e: mov    rdi,rbx
    0x20b0c11: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x20b0c16: test   al,al
    0x20b0c18: je     20b0cf5
    0x20b0c1e: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b0c23: mov    r15,rax
    0x20b0c26: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0c2b: mov    r12d,DWORD PTR [rax+0x30]
    0x20b0c2f: mov    edi,0x5
    0x20b0c34: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b0c39: mov    r13d,eax
    0x20b0c3c: mov    rdi,rbx
    0x20b0c3f: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20b0c44: lea    rbx,[rsp+0xf0]
    0x20b0c4c: mov    rdi,rbx
    0x20b0c4f: mov    rsi,rax
    0x20b0c52: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b0c57: mov    rdi,r15
    0x20b0c5a: mov    esi,r12d
    0x20b0c5d: mov    edx,r13d
    0x20b0c60: mov    r13,QWORD PTR [rsp+0x28]
    0x20b0c65: mov    rcx,rbx
    0x20b0c68: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b0c6d: test   al,al
    0x20b0c6f: jne    20b0cf5
    0x20b0c75: mov    rax,QWORD PTR [rip+0x1a5bd84]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20b0c7c: mov    r15,rax
    0x20b0c7f: mov    edx,DWORD PTR [r15]
    0x20b0c82: lea    rbx,[rsp+0x68]
    0x20b0c87: mov    rdi,rbx
    0x20b0c8a: mov    rsi,r13
    0x20b0c8d: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20b0c92: mov    rdi,rbp
    0x20b0c95: call   1e278c0 <GameCore::Definition::UnitOperation::GetTurns() const@plt>
    0x20b0c9a: lea    rbp,[rsp+0x10]
    0x20b0c9f: mov    rdi,rbp
    0x20b0ca2: mov    esi,eax
    0x20b0ca4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b0ca9: mov    rdi,r14
    0x20b0cac: mov    rsi,rbx
    0x20b0caf: mov    rdx,rbp
    0x20b0cb2: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20b0cb7: lea    rbx,[rsp+0x60]
    0x20b0cbc: mov    rdi,rbx
    0x20b0cbf: mov    rsi,r14
    0x20b0cc2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b0cc7: mov    edx,DWORD PTR [r15]
    0x20b0cca: mov    rdi,rbp
    0x20b0ccd: mov    rsi,rbx
    0x20b0cd0: mov    rcx,QWORD PTR [rsp]
    0x20b0cd4: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20b0cd9: mov    rdi,r14
    0x20b0cdc: mov    rsi,rbp
    0x20b0cdf: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b0ce4: mov    rax,QWORD PTR [rsp+0x20]
    0x20b0ce9: lea    rdi,[rax+0x1c]
    0x20b0ced: mov    rsi,r14
    0x20b0cf0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b0cf5: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b0cfa: mov    rbx,rax
    0x20b0cfd: call   1fb1300 <GameCore::Unit::Operations::SpyRecruitPartisans::GetOperationHash()@plt>
    0x20b0d02: mov    rdi,rbx
    0x20b0d05: mov    esi,eax
    0x20b0d07: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b0d0c: mov    rbx,rax
    0x20b0d0f: mov    rdi,QWORD PTR [rsp]
    0x20b0d13: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b0d18: mov    rbp,rax
    0x20b0d1b: mov    rdi,QWORD PTR [rsp+0x18]
    0x20b0d20: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0d25: mov    rdi,rbp
    0x20b0d28: mov    esi,eax
    0x20b0d2a: call   1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x20b0d2f: test   rbx,rbx
    0x20b0d32: je     20b0e66
    0x20b0d38: test   al,al
    0x20b0d3a: jne    20b0e66
    0x20b0d40: mov    rdi,r13
    0x20b0d43: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0d48: mov    rbp,rax
    0x20b0d4b: mov    rdi,rbx
    0x20b0d4e: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b0d53: mov    rdi,rax
    0x20b0d56: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b0d5b: mov    edx,0x1
    0x20b0d60: mov    rdi,rbp
    0x20b0d63: mov    esi,eax
    0x20b0d65: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b0d6a: test   rax,rax
    0x20b0d6d: je     20b0e66
    0x20b0d73: mov    rdi,r13
    0x20b0d76: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0d7b: mov    rbp,rax
    0x20b0d7e: mov    rdi,rbx
    0x20b0d81: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b0d86: mov    rdi,rax
    0x20b0d89: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b0d8e: mov    edx,0x1
    0x20b0d93: mov    rdi,rbp
    0x20b0d96: mov    esi,eax
    0x20b0d98: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b0d9d: mov    rbx,rax
    0x20b0da0: test   rbx,rbx
    0x20b0da3: je     20b0e66
    0x20b0da9: mov    rdi,rbx
    0x20b0dac: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x20b0db1: test   al,al
    0x20b0db3: je     20b0e66
    0x20b0db9: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b0dbe: mov    r12,rax
    0x20b0dc1: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0dc6: mov    r15d,DWORD PTR [rax+0x30]
    0x20b0dca: mov    edi,0x6
    0x20b0dcf: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b0dd4: mov    ebp,eax
    0x20b0dd6: mov    rdi,rbx
    0x20b0dd9: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20b0dde: lea    rbx,[rsp+0xe8]
    0x20b0de6: mov    rdi,rbx
    0x20b0de9: mov    rsi,rax
    0x20b0dec: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b0df1: mov    rdi,r12
    0x20b0df4: mov    esi,r15d
    0x20b0df7: mov    edx,ebp
    0x20b0df9: mov    rcx,rbx
    0x20b0dfc: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b0e01: test   al,al
    0x20b0e03: jne    20b0e66
    0x20b0e05: mov    rdi,QWORD PTR [rsp]
    0x20b0e09: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20b0e0e: mov    rdi,rax
    0x20b0e11: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20b0e16: mov    rbx,rax
    0x20b0e19: mov    rdi,QWORD PTR [rsp+0x20]
    0x20b0e1e: call   1e80960 <GameCore::AI::EspionageCityAnalysis::GetCity() const@plt>
    0x20b0e23: lea    rbp,[rsp+0xe0]
    0x20b0e2b: mov    rdi,rbp
    0x20b0e2e: mov    rsi,rax
    0x20b0e31: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x20b0e36: mov    rdi,rbx
    0x20b0e39: mov    rsi,rbp
    0x20b0e3c: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20b0e41: test   rax,rax
    0x20b0e44: je     20b0e66
    0x20b0e46: mov    rdi,r14
    0x20b0e49: mov    rsi,rax
    0x20b0e4c: mov    rdx,QWORD PTR [rsp]
    0x20b0e50: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x20b0e55: mov    rax,QWORD PTR [rsp+0x20]
    0x20b0e5a: lea    rdi,[rax+0x20]
    0x20b0e5e: mov    rsi,r14
    0x20b0e61: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b0e66: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b0e6b: mov    rbx,rax
    0x20b0e6e: call   1eb4270 <GameCore::Unit::Operations::SpyDisruptRocketry::GetOperationHash()@plt>
    0x20b0e73: mov    rdi,rbx
    0x20b0e76: mov    esi,eax
    0x20b0e78: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b0e7d: mov    rbx,rax
    0x20b0e80: test   rbx,rbx
    0x20b0e83: je     20b104d
    0x20b0e89: mov    rdi,r13
    0x20b0e8c: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0e91: mov    rbp,rax
    0x20b0e94: mov    rdi,rbx
    0x20b0e97: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b0e9c: mov    rdi,rax
    0x20b0e9f: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b0ea4: mov    edx,0x1
    0x20b0ea9: mov    rdi,rbp
    0x20b0eac: mov    esi,eax
    0x20b0eae: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b0eb3: test   rax,rax
    0x20b0eb6: je     20b104d
    0x20b0ebc: mov    rdi,r13
    0x20b0ebf: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0ec4: mov    rbp,rax
    0x20b0ec7: mov    rdi,rbx
    0x20b0eca: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b0ecf: mov    rdi,rax
    0x20b0ed2: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b0ed7: mov    edx,0x1
    0x20b0edc: mov    rdi,rbp
    0x20b0edf: mov    esi,eax
    0x20b0ee1: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b0ee6: mov    rbx,rax
    0x20b0ee9: test   rbx,rbx
    0x20b0eec: je     20b104d
    0x20b0ef2: mov    rdi,rbx
    0x20b0ef5: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x20b0efa: test   al,al
    0x20b0efc: je     20b104d
    0x20b0f02: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b0f07: mov    r12,rax
    0x20b0f0a: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0f0f: mov    r15d,DWORD PTR [rax+0x30]
    0x20b0f13: mov    edi,0x7
    0x20b0f18: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b0f1d: mov    ebp,eax
    0x20b0f1f: mov    rdi,rbx
    0x20b0f22: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20b0f27: lea    rbx,[rsp+0xd8]
    0x20b0f2f: mov    rdi,rbx
    0x20b0f32: mov    rsi,rax
    0x20b0f35: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b0f3a: mov    rdi,r12
    0x20b0f3d: mov    esi,r15d
    0x20b0f40: mov    edx,ebp
    0x20b0f42: mov    rcx,rbx
    0x20b0f45: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b0f4a: test   al,al
    0x20b0f4c: jne    20b104d
    0x20b0f52: mov    rdi,QWORD PTR [rsp]
    0x20b0f56: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20b0f5b: mov    rdi,rax
    0x20b0f5e: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20b0f63: mov    rbx,rax
    0x20b0f66: mov    rdi,QWORD PTR [rsp+0x20]
    0x20b0f6b: call   1e80960 <GameCore::AI::EspionageCityAnalysis::GetCity() const@plt>
    0x20b0f70: lea    rbp,[rsp+0xd0]
    0x20b0f78: mov    rdi,rbp
    0x20b0f7b: mov    rsi,rax
    0x20b0f7e: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x20b0f83: mov    rdi,rbx
    0x20b0f86: mov    rsi,rbp
    0x20b0f89: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20b0f8e: test   rax,rax
    0x20b0f91: je     20b104d
    0x20b0f97: mov    rbp,QWORD PTR [rsp]
    0x20b0f9b: mov    rdi,rbp
    0x20b0f9e: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20b0fa3: mov    rdi,rax
    0x20b0fa6: call   1f11850 <GameCore::AI::Diplomatic::GetNumMajorsMet() const@plt>
    0x20b0fab: mov    ebx,eax
    0x20b0fad: mov    rdi,rbp
    0x20b0fb0: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20b0fb5: mov    rbp,rax
    0x20b0fb8: mov    rdi,QWORD PTR [rsp+0x18]
    0x20b0fbd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0fc2: mov    rdi,rbp
    0x20b0fc5: mov    esi,eax
    0x20b0fc7: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x20b0fcc: sub    ebx,eax
    0x20b0fce: imul   esi,ebx,0x96
    0x20b0fd4: mov    rdi,r14
    0x20b0fd7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b0fdc: mov    rdi,r13
    0x20b0fdf: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20b0fe4: mov    rdi,rax
    0x20b0fe7: call   1edc7c0 <GameCore::City::BuildQueue::GetCurrentProductionProject() const@plt>
    0x20b0fec: cmp    eax,0xffffffff
    0x20b0fef: je     20b103c
    0x20b0ff1: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x20b0ff6: mov    rbx,rax
    0x20b0ff9: mov    rdi,r13
    0x20b0ffc: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20b1001: mov    rdi,rax
    0x20b1004: call   1edc7c0 <GameCore::City::BuildQueue::GetCurrentProductionProject() const@plt>
    0x20b1009: mov    rdi,rbx
    0x20b100c: mov    esi,eax
    0x20b100e: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x20b1013: mov    rdi,rax
    0x20b1016: call   1e84ee0 <GameCore::Definition::Project::IsSpaceRace() const@plt>
    0x20b101b: test   al,al
    0x20b101d: je     20b103c
    0x20b101f: mov    esi,0x3
    0x20b1024: lea    rbx,[rsp+0x10]
    0x20b1029: mov    rdi,rbx
    0x20b102c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b1031: mov    rdi,r14
    0x20b1034: mov    rsi,rbx
    0x20b1037: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x20b103c: mov    rax,QWORD PTR [rsp+0x20]
    0x20b1041: lea    rdi,[rax+0x24]
    0x20b1045: mov    rsi,r14
    0x20b1048: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b104d: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b1052: mov    rbx,rax
    0x20b1055: call   1e5b0b0 <GameCore::Unit::Operations::XP1::SpyFomentUnrest::GetOperationHash()@plt>
    0x20b105a: mov    rdi,rbx
    0x20b105d: mov    esi,eax
    0x20b105f: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b1064: test   rax,rax
    0x20b1067: mov    r12,QWORD PTR [rsp+0x20]
    0x20b106c: je     20b11b5
    0x20b1072: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b1077: mov    r15,rax
    0x20b107a: mov    rax,QWORD PTR [rsp+0x8]
    0x20b107f: mov    ebp,DWORD PTR [rax+0x30]
    0x20b1082: mov    edi,0x9
    0x20b1087: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b108c: mov    ebx,eax
    0x20b108e: mov    rdi,r13
    0x20b1091: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20b1096: lea    r13,[rsp+0xc8]
    0x20b109e: mov    rdi,r13
    0x20b10a1: mov    rsi,rax
    0x20b10a4: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b10a9: mov    rdi,r15
    0x20b10ac: mov    esi,ebp
    0x20b10ae: mov    edx,ebx
    0x20b10b0: mov    rcx,r13
    0x20b10b3: mov    r13,QWORD PTR [rsp+0x28]
    0x20b10b8: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b10bd: test   al,al
    0x20b10bf: jne    20b11b5
    0x20b10c5: mov    rdi,QWORD PTR [rsp]
    0x20b10c9: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20b10ce: mov    rdi,rax
    0x20b10d1: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20b10d6: mov    rbx,rax
    0x20b10d9: mov    rdi,r12
    0x20b10dc: call   1e80960 <GameCore::AI::EspionageCityAnalysis::GetCity() const@plt>
    0x20b10e1: lea    rbp,[rsp+0xc0]
    0x20b10e9: mov    rdi,rbp
    0x20b10ec: mov    rsi,rax
    0x20b10ef: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x20b10f4: mov    rdi,rbx
    0x20b10f7: mov    rsi,rbp
    0x20b10fa: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20b10ff: mov    rbx,rax
    0x20b1102: test   rbx,rbx
    0x20b1105: je     20b11b5
    0x20b110b: lea    rbp,[rsp+0x58]
    0x20b1110: mov    rdi,rbp
    0x20b1113: mov    rsi,rbx
    0x20b1116: call   1e4ee00 <GameCore::AI::CityKnowledge::GetLoyaltyChange() const@plt>
    0x20b111b: xor    esi,esi
    0x20b111d: mov    rdi,r14
    0x20b1120: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b1125: mov    rdi,rbp
    0x20b1128: mov    rsi,r14
    0x20b112b: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20b1130: test   al,al
    0x20b1132: je     20b1146
    0x20b1134: mov    rdi,rbx
    0x20b1137: call   1e9dc90 <GameCore::AI::CityKnowledge::GetNextHighestIdentity() const@plt>
    0x20b113c: mov    rcx,QWORD PTR [rsp+0x8]
    0x20b1141: cmp    eax,DWORD PTR [rcx+0x30]
    0x20b1144: je     20b1199
    0x20b1146: mov    rdi,QWORD PTR [rsp]
    0x20b114a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b114f: mov    rbp,rax
    0x20b1152: mov    rdi,rbx
    0x20b1155: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x20b115a: mov    rdi,rbp
    0x20b115d: mov    esi,eax
    0x20b115f: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20b1164: test   al,al
    0x20b1166: je     20b11b5
    0x20b1168: lea    r15,[rsp+0x50]
    0x20b116d: mov    rdi,r15
    0x20b1170: mov    rsi,rbx
    0x20b1173: call   1edd770 <GameCore::AI::CityKnowledge::GetLoyalty() const@plt>
    0x20b1178: mov    esi,0x14
    0x20b117d: lea    rbp,[rsp+0x10]
    0x20b1182: mov    rdi,rbp
    0x20b1185: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b118a: mov    rdi,r15
    0x20b118d: mov    rsi,rbp
    0x20b1190: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20b1195: test   al,al
    0x20b1197: je     20b11b5
    0x20b1199: mov    rdi,r14
    0x20b119c: mov    rsi,rbx
    0x20b119f: mov    rdx,QWORD PTR [rsp]
    0x20b11a3: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x20b11a8: lea    rdi,[r12+0x2c]
    0x20b11ad: mov    rsi,r14
    0x20b11b0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b11b5: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b11ba: mov    rbx,rax
    0x20b11bd: call   1e7b730 <GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor::GetOperationHash()@plt>
    0x20b11c2: mov    rdi,rbx
    0x20b11c5: mov    esi,eax
    0x20b11c7: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b11cc: test   rax,rax
    0x20b11cf: je     20b12f9
    0x20b11d5: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b11da: mov    r15,rax
    0x20b11dd: mov    rax,QWORD PTR [rsp+0x8]
    0x20b11e2: mov    ebp,DWORD PTR [rax+0x30]
    0x20b11e5: mov    edi,0xa
    0x20b11ea: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b11ef: mov    ebx,eax
    0x20b11f1: mov    rdi,r13
    0x20b11f4: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20b11f9: lea    r13,[rsp+0xb8]
    0x20b1201: mov    rdi,r13
    0x20b1204: mov    rsi,rax
    0x20b1207: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b120c: mov    rdi,r15
    0x20b120f: mov    esi,ebp
    0x20b1211: mov    edx,ebx
    0x20b1213: mov    rcx,r13
    0x20b1216: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b121b: test   al,al
    0x20b121d: jne    20b12f9
    0x20b1223: mov    rdi,QWORD PTR [rsp]
    0x20b1227: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20b122c: mov    rdi,rax
    0x20b122f: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20b1234: mov    rbx,rax
    0x20b1237: mov    rdi,r12
    0x20b123a: call   1e80960 <GameCore::AI::EspionageCityAnalysis::GetCity() const@plt>
    0x20b123f: lea    rbp,[rsp+0xb0]
    0x20b1247: mov    rdi,rbp
    0x20b124a: mov    rsi,rax
    0x20b124d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x20b1252: mov    rdi,rbx
    0x20b1255: mov    rsi,rbp
    0x20b1258: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20b125d: mov    rbx,rax
    0x20b1260: test   rbx,rbx
    0x20b1263: je     20b12f9
    0x20b1269: mov    rdi,QWORD PTR [rsp]
    0x20b126d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b1272: mov    rbp,rax
    0x20b1275: mov    rdi,rbx
    0x20b1278: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x20b127d: mov    rdi,rbp
    0x20b1280: mov    esi,eax
    0x20b1282: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x20b1287: test   al,al
    0x20b1289: jne    20b12ad
    0x20b128b: mov    rdi,QWORD PTR [rsp]
    0x20b128f: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b1294: mov    rbp,rax
    0x20b1297: mov    rdi,rbx
    0x20b129a: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x20b129f: mov    rdi,rbp
    0x20b12a2: mov    esi,eax
    0x20b12a4: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20b12a9: test   al,al
    0x20b12ab: je     20b12f9
    0x20b12ad: mov    rdi,QWORD PTR [rsp+0x18]
    0x20b12b2: call   1fa49c0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const&)@plt>
    0x20b12b7: mov    rbp,rax
    0x20b12ba: lea    r15,[rsp+0xa8]
    0x20b12c2: mov    rdi,r15
    0x20b12c5: mov    rsi,rbx
    0x20b12c8: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x20b12cd: mov    rdi,rbp
    0x20b12d0: mov    rsi,r15
    0x20b12d3: call   1e10bd0 <GameCore::Player::Governors::GetAssignedGovernor(GameCore::Player::CityID) const@plt>
    0x20b12d8: test   rax,rax
    0x20b12db: je     20b12f9
    0x20b12dd: mov    rdi,r14
    0x20b12e0: mov    rsi,rbx
    0x20b12e3: mov    rdx,QWORD PTR [rsp]
    0x20b12e7: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x20b12ec: lea    rdi,[r12+0x30]
    0x20b12f1: mov    rsi,r14
    0x20b12f4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b12f9: cmp    DWORD PTR [r12+0x34],0x0
    0x20b12ff: mov    r15,QWORD PTR [rsp+0x30]
    0x20b1304: mov    r13,QWORD PTR [rip+0x1a5b07d]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20b130b: mov    rbp,QWORD PTR [rsp+0x48]
    0x20b1310: jle    20b1360
    0x20b1312: mov    ebx,0x2c
    0x20b1317: nop    WORD PTR [rax+rax*1+0x0]
    0x20b1320: xor    esi,esi
    0x20b1322: mov    rdi,r14
    0x20b1325: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b132a: mov    rdi,rbp
    0x20b132d: mov    rsi,r14
    0x20b1330: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20b1335: test   al,al
    0x20b1337: je     20b1355
    0x20b1339: imul   esi,DWORD PTR [r12+0x34],0x96
    0x20b1342: mov    rdi,r14
    0x20b1345: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b134a: mov    rdi,rbp
    0x20b134d: mov    rsi,r14
    0x20b1350: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20b1355: add    rbp,0x4
    0x20b1359: add    rbx,0xfffffffffffffffc
    0x20b135d: jne    20b1320
    0x20b135f: nop
    0x20b1360: add    r12,0x38
    0x20b1364: cmp    r12,r15
    0x20b1367: jne    20b0200
    0x20b136d: mov    rax,QWORD PTR [rsp+0x8]
    0x20b1372: mov    BYTE PTR [rax+0x34],0x1
    0x20b1376: add    rsp,0x128
    0x20b137d: pop    rbx
    0x20b137e: pop    r12
    0x20b1380: pop    r13
    0x20b1382: pop    r14
    0x20b1384: pop    r15
    0x20b1386: pop    rbp
    0x20b1387: ret
    0x20b1388: jmp    20b138c
    0x20b138a: jmp    20b138c
    0x20b138c: mov    rbx,rax
    0x20b138f: lea    rdi,[rsp+0x80]
    0x20b1397: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20b139c: mov    rdi,rbx
    0x20b139f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20b0180);
}

// XP2 pending 0x20b4700
EspionageAnalyzer::~EspionageAnalyzer() {
    /* XP2 assembly
    0x20b4700: push   rbx
    0x20b4701: mov    rbx,rdi
    0x20b4704: call   1e147b0 <Platform::Job::~Job()@plt>
    0x20b4709: mov    rdi,rbx
    0x20b470c: pop    rbx
    0x20b470d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20b4700);
}

} // namespace xp2::GameCore::AI
