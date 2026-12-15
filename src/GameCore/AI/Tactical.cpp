#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/AI/CombatOrders.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "Simulation/UnitAiTurns.hpp"
#include "Simulation/UnitPromotionChoice.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/AI/TacticalAiRecruiter.hpp"
#include "GameCore/Barbarian/Manager.hpp"

namespace GameCore::AI {

void Tactical::bindTurn(Player::Instance& player, const IdList& units) {
    m_pPlayer = &player;
    m_CurrentTurnUnits = units;
    m_usedUnits.clear();
}

// XP2 pending 0x2195480
void Tactical::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x2195480: push   r14
    0x2195482: push   rbx
    0x2195483: push   rax
    0x2195484: mov    rbx,rsi
    0x2195487: mov    r14,rdi
    0x219548a: mov    DWORD PTR [rsp+0x4],0x2
    0x2195492: lea    rsi,[rsp+0x4]
    0x2195497: mov    rdi,rbx
    0x219549a: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x219549f: mov    rdi,QWORD PTR [r14+0xa0]
    0x21954a6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21954ab: mov    DWORD PTR [rsp],eax
    0x21954ae: mov    rsi,rsp
    0x21954b1: mov    rdi,rbx
    0x21954b4: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x21954b9: lea    rsi,[r14+0xe8]
    0x21954c0: mov    rdi,rbx
    0x21954c3: call   1e5e900 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::Tactical>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Tactical> const&)@plt>
    0x21954c8: lea    rsi,[r14+0xa8]
    0x21954cf: mov    rdi,rbx
    0x21954d2: call   1fad7b0 <Serialization::OStream& operator<< <GameCore::AI::MoveList, GameCore::AI::Tactical>(Serialization::OStream&, FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical> const&)@plt>
    0x21954d7: lea    rsi,[r14+0x1b0]
    0x21954de: mov    rdi,rbx
    0x21954e1: call   1f2edd0 <Serialization::operator<<(Serialization::OStream&, GameCore::UnitAITypes const&)@plt>
    0x21954e6: add    rsp,0x8
    0x21954ea: pop    rbx
    0x21954eb: pop    r14
    0x21954ed: ret
    */
    xp2::unimplemented(0x2195480);
}

// XP2 pending 0x2195510
void Tactical::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2195510: push   r15
    0x2195512: push   r14
    0x2195514: push   r12
    0x2195516: push   rbx
    0x2195517: sub    rsp,0xe8
    0x219551e: mov    r14,rsi
    0x2195521: mov    r15,rdi
    0x2195524: lea    rsi,[rsp+0x1c]
    0x2195529: mov    rdi,r14
    0x219552c: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2195531: lea    rsi,[rsp+0x18]
    0x2195536: mov    rdi,r14
    0x2195539: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x219553e: mov    edi,DWORD PTR [rsp+0x18]
    0x2195542: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2195547: mov    QWORD PTR [r15+0xa0],rax
    0x219554e: lea    rbx,[r15+0xe8]
    0x2195555: mov    rdi,r14
    0x2195558: mov    rsi,rbx
    0x219555b: call   1fb0f70 <Serialization::IStream& operator>><unsigned int, GameCore::AI::Tactical>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Tactical>&)@plt>
    0x2195560: lea    rsi,[rip+0xc9a669]        # 2e2fbd0 <GameCore::INVALID_ID>
    0x2195567: mov    rdi,rbx
    0x219556a: call   1eb10a0 <FAutoVariable<unsigned int, GameCore::AI::Tactical>::operator!=(unsigned int const&) const@plt>
    0x219556f: test   al,al
    0x2195571: je     21955a4
    0x2195573: mov    rdi,QWORD PTR [r15+0xa0]
    0x219557a: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x219557f: mov    esi,DWORD PTR [r15+0xf8]
    0x2195586: mov    rdi,rax
    0x2195589: call   1e870d0 <GameCore::AI::Control::Manager::Find(unsigned int)@plt>
    0x219558e: mov    esi,DWORD PTR [r15+0xf8]
    0x2195595: lea    rdx,[r15+0x100]
    0x219559c: mov    rdi,rax
    0x219559f: call   1e8be50 <GameCore::AI::Control::Instance::Initialize(unsigned int, GameCore::AI::Control::Callbacks*)@plt>
    0x21955a4: mov    rdi,QWORD PTR [r15+0xa0]
    0x21955ab: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21955b0: lea    rbx,[rax+0x210]
    0x21955b7: mov    rdx,QWORD PTR [rip+0x198a6ba]        # 3b1fc78 <GameCore::AI::Tactical::DoTurn(GameCore::AI::Control::ControlPriority)+0x1989d18>
    0x21955be: lea    r12,[rsp+0xb0]
    0x21955c6: xor    ecx,ecx
    0x21955c8: mov    rdi,r12
    0x21955cb: mov    rsi,r15
    0x21955ce: call   1eaf400 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, bool (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x21955d3: mov    rdi,rsp
    0x21955d6: mov    rsi,rbx
    0x21955d9: mov    rdx,r12
    0x21955dc: call   1e335a0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x21955e1: lea    rdi,[r15+0x138]
    0x21955e8: mov    rsi,rsp
    0x21955eb: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21955f0: mov    rdi,rsp
    0x21955f3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21955f8: lea    rdi,[rsp+0xb0]
    0x2195600: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2195605: mov    rdi,QWORD PTR [r15+0xa0]
    0x219560c: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2195611: lea    rbx,[rax+0x240]
    0x2195618: mov    rdx,QWORD PTR [rip+0x1982fe9]        # 3b18608 <GameCore::AI::Tactical::DoTurnEnd(GameCore::AI::Control::ControlPriority)+0x1982678>
    0x219561f: lea    r12,[rsp+0x80]
    0x2195627: xor    ecx,ecx
    0x2195629: mov    rdi,r12
    0x219562c: mov    rsi,r15
    0x219562f: call   1e55a40 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x2195634: mov    rdi,rsp
    0x2195637: mov    rsi,rbx
    0x219563a: mov    rdx,r12
    0x219563d: call   1e65d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2195642: lea    rdi,[r15+0x148]
    0x2195649: mov    rsi,rsp
    0x219564c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2195651: mov    rdi,rsp
    0x2195654: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195659: lea    rdi,[rsp+0x80]
    0x2195661: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2195666: mov    rdi,QWORD PTR [r15+0xa0]
    0x219566d: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2195672: lea    rbx,[rax+0x228]
    0x2195679: mov    rdx,QWORD PTR [rip+0x1985ef0]        # 3b1b570 <GameCore::AI::Tactical::OnTurnDeactivate(GameCore::AI::Control::ControlPriority)+0x1985510>
    0x2195680: lea    r12,[rsp+0x50]
    0x2195685: xor    ecx,ecx
    0x2195687: mov    rdi,r12
    0x219568a: mov    rsi,r15
    0x219568d: call   1e55a40 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x2195692: mov    rdi,rsp
    0x2195695: mov    rsi,rbx
    0x2195698: mov    rdx,r12
    0x219569b: call   1e65d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority)>)@plt>
    0x21956a0: lea    rdi,[r15+0x158]
    0x21956a7: mov    rsi,rsp
    0x21956aa: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21956af: mov    rdi,rsp
    0x21956b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21956b7: lea    rdi,[rsp+0x50]
    0x21956bc: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21956c1: mov    rdi,QWORD PTR [r15+0xa0]
    0x21956c8: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21956cd: lea    rbx,[rax+0x1f8]
    0x21956d4: mov    rdx,QWORD PTR [rip+0x198412d]        # 3b19808 <GameCore::AI::Tactical::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19838c8>
    0x21956db: lea    r12,[rsp+0x20]
    0x21956e0: xor    ecx,ecx
    0x21956e2: mov    rdi,r12
    0x21956e5: mov    rsi,r15
    0x21956e8: call   1e08270 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x21956ed: mov    rdi,rsp
    0x21956f0: mov    rsi,rbx
    0x21956f3: mov    rdx,r12
    0x21956f6: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x21956fb: lea    rdi,[r15+0x128]
    0x2195702: mov    rsi,rsp
    0x2195705: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x219570a: mov    rdi,rsp
    0x219570d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195712: lea    rdi,[rsp+0x20]
    0x2195717: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x219571c: lea    rsi,[r15+0xa8]
    0x2195723: mov    rdi,r14
    0x2195726: call   1ed8390 <Serialization::IStream& operator>><GameCore::AI::MoveList, GameCore::AI::Tactical>(Serialization::IStream&, FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical>&)@plt>
    0x219572b: lea    rsi,[r15+0x1b0]
    0x2195732: mov    edx,DWORD PTR [rsp+0x1c]
    0x2195736: mov    DWORD PTR [rsp],0x2
    0x219573d: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x2195745: mov    rcx,rsp
    0x2195748: lea    r8,[rsp+0x14]
    0x219574d: mov    rdi,r14
    0x2195750: call   1f644c0 <Serialization::IStream& Serialization::ReadVersioned<GameCore::UnitAITypes, GameCore::UnitAITypes>(Serialization::IStream&, GameCore::UnitAITypes&, int, int&&, GameCore::UnitAITypes&&)@plt>
    0x2195755: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x219575a: mov    esi,0x1b7a9571
    0x219575f: mov    rdi,rax
    0x2195762: call   1f6fa40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::FindIndex(unsigned int) const@plt>
    0x2195767: mov    DWORD PTR [r15+0x1b0],eax
    0x219576e: mov    rdi,r15
    0x2195771: call   1f63e40 <GameCore::AI::Tactical::InitArchive()@plt>
    0x2195776: add    rsp,0xe8
    0x219577d: pop    rbx
    0x219577e: pop    r12
    0x2195780: pop    r14
    0x2195782: pop    r15
    0x2195784: ret
    0x2195785: mov    rbx,rax
    0x2195788: mov    rdi,rsp
    0x219578b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195790: jmp    2195795
    0x2195792: mov    rbx,rax
    0x2195795: lea    rdi,[rsp+0x20]
    0x219579a: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x219579f: mov    rdi,rbx
    0x21957a2: call   1f76d40 <_Unwind_Resume@plt>
    0x21957a7: mov    rbx,rax
    0x21957aa: mov    rdi,rsp
    0x21957ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21957b2: jmp    21957b7
    0x21957b4: mov    rbx,rax
    0x21957b7: lea    rdi,[rsp+0x50]
    0x21957bc: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21957c1: mov    rdi,rbx
    0x21957c4: call   1f76d40 <_Unwind_Resume@plt>
    0x21957c9: mov    rbx,rax
    0x21957cc: mov    rdi,rsp
    0x21957cf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21957d4: jmp    21957d9
    0x21957d6: mov    rbx,rax
    0x21957d9: lea    rdi,[rsp+0x80]
    0x21957e1: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21957e6: mov    rdi,rbx
    0x21957e9: call   1f76d40 <_Unwind_Resume@plt>
    0x21957ee: mov    rbx,rax
    0x21957f1: mov    rdi,rsp
    0x21957f4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21957f9: jmp    21957fe
    0x21957fb: mov    rbx,rax
    0x21957fe: lea    rdi,[rsp+0xb0]
    0x2195806: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x219580b: mov    rdi,rbx
    0x219580e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2195510);
}

// Linux XP2 RVA 0x2195820
Tactical::Tactical() {
    /* XP2 assembly
    0x2195820: push   rbp
    0x2195821: push   r15
    0x2195823: push   r14
    0x2195825: push   r13
    0x2195827: push   r12
    0x2195829: push   rbx
    0x219582a: sub    rsp,0x58
    0x219582e: mov    rbx,rdi
    0x2195831: lea    rsi,[rip+0xc9a0a0]        # 2e2f8d8 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x28>
    0x2195838: lea    rdi,[rsp+0x10]
    0x219583d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2195842: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2195847: lea    rdx,[rsp+0x10]
    0x219584c: mov    rdi,rbx
    0x219584f: mov    rsi,rbx
    0x2195852: mov    rcx,rax
    0x2195855: call   1f2a850 <FAutoArchiveClassContainer<GameCore::AI::Tactical>::FAutoArchiveClassContainer(GameCore::AI::Tactical&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x219585a: lea    rdi,[rsp+0x10]
    0x219585f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2195864: mov    BYTE PTR [rbx+0x98],0x0
    0x219586b: mov    QWORD PTR [rbx+0xa0],0x0
    0x2195876: lea    rsi,[rip+0xc94a51]        # 2e2a2ce <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0xae>
    0x219587d: lea    rdi,[rsp+0x10]
    0x2195882: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2195887: lea    r14,[rbx+0xa8]
    0x219588e: lea    rsi,[rsp+0x10]
    0x2195893: mov    rdi,r14
    0x2195896: mov    rdx,rbx
    0x2195899: call   1ea01a0 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x219589e: lea    rdi,[rsp+0x10]
    0x21958a3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21958a8: lea    rsi,[rip+0xc949fe]        # 2e2a2ad <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x8d>
    0x21958af: lea    rdi,[rsp+0x10]
    0x21958b4: mov    QWORD PTR [rsp+0x50],r14
    0x21958b9: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21958be: lea    r15,[rbx+0xe8]
    0x21958c5: lea    rcx,[rip+0xc9a304]        # 2e2fbd0 <GameCore::INVALID_ID>
    0x21958cc: lea    rsi,[rsp+0x10]
    0x21958d1: xor    r8d,r8d
    0x21958d4: mov    rdi,r15
    0x21958d7: mov    rdx,rbx
    0x21958da: call   1e0cdb0 <FAutoVariable<unsigned int, GameCore::AI::Tactical>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x21958df: lea    rdi,[rsp+0x10]
    0x21958e4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21958e9: lea    rdi,[rbx+0x100]
    0x21958f0: mov    rsi,rbx
    0x21958f3: call   1fb7050 <GameCore::AI::TacticalAiControlCallbacks::TacticalAiControlCallbacks(GameCore::AI::Tactical*)@plt>
    0x21958f8: lea    rsi,[rip+0xc99fe6]        # 2e2f8e5 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x35>
    0x21958ff: lea    rdi,[rsp+0x10]
    0x2195904: mov    QWORD PTR [rsp+0x48],r15
    0x2195909: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x219590e: lea    r12,[rbx+0x110]
    0x2195915: mov    DWORD PTR [rsp+0x34],0x1
    0x219591d: lea    rsi,[rsp+0x10]
    0x2195922: lea    rcx,[rsp+0x34]
    0x2195927: xor    r8d,r8d
    0x219592a: mov    rdi,r12
    0x219592d: mov    rdx,rbx
    0x2195930: call   1f6fdd0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Tactical>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x2195935: lea    rdi,[rsp+0x10]
    0x219593a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x219593f: lea    rbp,[rbx+0x128]
    0x2195946: mov    rdi,rbp
    0x2195949: mov    QWORD PTR [rsp+0x40],r12
    0x219594e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2195953: lea    r13,[rbx+0x138]
    0x219595a: mov    rdi,r13
    0x219595d: mov    QWORD PTR [rsp+0x38],rbp
    0x2195962: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2195967: lea    r14,[rbx+0x148]
    0x219596e: mov    rdi,r14
    0x2195971: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2195976: lea    r15,[rbx+0x158]
    0x219597d: mov    rdi,r15
    0x2195980: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2195985: lea    r12,[rbx+0x168]
    0x219598c: mov    rdi,r12
    0x219598f: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2195994: lea    rbp,[rbx+0x180]
    0x219599b: mov    rdi,rbp
    0x219599e: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21959a3: lea    rdi,[rbx+0x198]
    0x21959aa: call   1eb2400 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21959af: add    rsp,0x58
    0x21959b3: pop    rbx
    0x21959b4: pop    r12
    0x21959b6: pop    r13
    0x21959b8: pop    r14
    0x21959ba: pop    r15
    0x21959bc: pop    rbp
    0x21959bd: ret
    0x21959be: mov    QWORD PTR [rsp+0x8],rax
    0x21959c3: mov    rdi,rbp
    0x21959c6: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21959cb: jmp    21959d2
    0x21959cd: mov    QWORD PTR [rsp+0x8],rax
    0x21959d2: mov    rdi,r12
    0x21959d5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21959da: jmp    21959e1
    0x21959dc: mov    QWORD PTR [rsp+0x8],rax
    0x21959e1: mov    rdi,r15
    0x21959e4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21959e9: jmp    21959f0
    0x21959eb: mov    QWORD PTR [rsp+0x8],rax
    0x21959f0: mov    rdi,r14
    0x21959f3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21959f8: jmp    21959ff
    0x21959fa: mov    QWORD PTR [rsp+0x8],rax
    0x21959ff: mov    rdi,r13
    0x2195a02: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195a07: mov    rdi,QWORD PTR [rsp+0x38]
    0x2195a0c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195a11: mov    rdi,QWORD PTR [rsp+0x40]
    0x2195a16: call   1ea4900 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Tactical>::~FAutoVariable()@plt>
    0x2195a1b: mov    rdi,QWORD PTR [rsp+0x48]
    0x2195a20: call   1e9f880 <FAutoVariable<unsigned int, GameCore::AI::Tactical>::~FAutoVariable()@plt>
    0x2195a25: mov    rdi,QWORD PTR [rsp+0x50]
    0x2195a2a: call   1e4f1a0 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical>::~FAutoVariable()@plt>
    0x2195a2f: mov    rdi,rbx
    0x2195a32: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2195a37: mov    rdi,QWORD PTR [rsp+0x8]
    0x2195a3c: call   1f76d40 <_Unwind_Resume@plt>
    0x2195a41: mov    QWORD PTR [rsp+0x8],rax
    0x2195a46: jmp    2195a07
    0x2195a48: mov    QWORD PTR [rsp+0x8],rax
    0x2195a4d: jmp    2195a11
    0x2195a4f: mov    QWORD PTR [rsp+0x8],rax
    0x2195a54: lea    rdi,[rsp+0x10]
    0x2195a59: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2195a5e: jmp    2195a1b
    0x2195a60: mov    QWORD PTR [rsp+0x8],rax
    0x2195a65: jmp    2195a1b
    0x2195a67: mov    QWORD PTR [rsp+0x8],rax
    0x2195a6c: lea    rdi,[rsp+0x10]
    0x2195a71: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2195a76: jmp    2195a25
    0x2195a78: mov    QWORD PTR [rsp+0x8],rax
    0x2195a7d: jmp    2195a25
    0x2195a7f: mov    QWORD PTR [rsp+0x8],rax
    0x2195a84: lea    rdi,[rsp+0x10]
    0x2195a89: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2195a8e: jmp    2195a2f
    0x2195a90: mov    QWORD PTR [rsp+0x8],rax
    0x2195a95: jmp    2195a2f
    0x2195a97: mov    QWORD PTR [rsp+0x8],rax
    0x2195a9c: lea    rdi,[rsp+0x10]
    0x2195aa1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2195aa6: mov    rdi,QWORD PTR [rsp+0x8]
    0x2195aab: call   1f76d40 <_Unwind_Resume@plt>
    */
    m_Initialized = false;
    m_pPlayer = nullptr;
    m_controlId.m_value = UINT32_MAX;
    m_controlPriority.m_value = Control::ControlPriority{1};
}

// Linux XP2 RVA 0x2195ab0
Tactical::~Tactical() {
    if (turns_) Uninitialize();
}

// Linux XP2 RVA 0x2195b70
bool Tactical::Initialize(GameCore::Player::Instance * pPlayer) {
    if (m_Initialized) return true;
    using Turns = Simulation::UnitAiTurns<Tactical>;
    if (!Turns::canBind(*pPlayer, this, &Player::Instance::m_pkTacticalAI)) return false;
    m_pPlayer = pPlayer;
    InitArchive();
    m_zombieType = UnitAITypes{Definitions::GetUnitAiTypeDefinitions().FindIndex(0x1b7a9571)};
    if (GlobalAi::HasAiPersonality(pPlayer)) {
        const auto leader = GlobalAi::GetLeaderType(pPlayer);
        if (leader != LeaderTypes{-1}) {
            const auto* row = Definitions::GetLeaderDefinitions().At(static_cast<unsigned>(leader));
            m_prioritizedMoves.m_value.Initialize(row->GetLeaderType(),
                CivilizationTypes{pPlayer->GetCivilizationType(pPlayer->game->config)},
                MoveListType::TACTICAL_MOVE_LIST, HandicapTypes{pPlayer->difficulty});
        }
        m_prioritizedMoves.m_value.Update();
    }
    auto& control = pPlayer->GetAiControlManager();
    turns_ = std::make_unique<Turns>(*pPlayer, *this, &Player::Instance::m_pkTacticalAI);
    if (auto* controller = control.CreateController(&m_callbacks)) {
        controller->SetRunPriority(Control::ControlPriority{1});
        m_controlId.m_value = controller->GetID();
    }
    m_turnActivateSignal = turns_->activate();
    m_turnSignal = turns_->update();
    m_turnEndSignal = turns_->end();
    m_turnDeactivatedSignal = turns_->onDeactivate(&Tactical::OnTurnDeactivate);
    pPlayer->m_pkTacticalAI = this;
    m_Initialized = true;
    return true;
}

// Linux XP2 RVA 0x2195e90
void Tactical::InitArchive() {
    if (m_pPlayer->IsParticipant()) {
        const Player::ComponentID id{GameCore::PlayerTypes(m_pPlayer->GetID()), 0, Player::ComponentID::AI_TACTICAL};
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }
}

// Linux XP2 RVA 0x2195f40
void Tactical::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (priority == m_controlPriority.m_value && firstActivation) EstablishPriorities();
}

namespace {
bool tacticalOwner(const Player::Instance& player) {
    const auto& slot = player.game->config.GetPlayerConfiguration(player.id);
    return !slot.IsHuman() && (slot.IsMinor() || slot.level == Simulation::Initialization::barbarian ||
                              slot.level == Simulation::Initialization::free_cities);
}
} // namespace

// Linux XP2 RVA 0x2195f60
bool Tactical::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    if (priority == m_controlPriority.m_value && tacticalOwner(*m_pPlayer)) {
        RecruitUnits();
        AssignMoves();
    }
    return true;
}

// Linux XP2 RVA 0x2195f90
void Tactical::DoTurnEnd(Control::ControlPriority) {
    auto& control = m_pPlayer->GetAiControlManager();
    IdList ids;
    control.GetMyUnits(m_controlId.m_value, ids);
    for (const auto id : ids) {
        if (auto* unit = m_pPlayer->EditUnits()->FindByID(id)) {
            unit->SetAiController(UINT32_MAX);
            if (auto* view = control.findUnit(id)) view->controller = unit->GetAiController();
        }
    }
}

// Linux XP2 RVA 0x2196060
void Tactical::OnTurnDeactivate(GameCore::AI::Control::ControlPriority) {
    if (!tacticalOwner(*m_pPlayer)) return;
    auto& game = *m_pPlayer->game;
    auto& grants = *game.grants;
    ::Types::Vector<Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>> stranded;
    stranded.reserve(m_pPlayer->GetUnits()->GetCount());
    auto& roster = *m_pPlayer->EditUnits();
    for (auto it = roster.Begin(), end = roster.End(); it != end; ++it) {
        auto& unit = it->second;
        const auto& row = *unit.GetDefinition(grants);
        if (row.spy || row.IsMakeTradeRoute() || unit.operations.IsDelayedDeath() || !unit.GetPlot(*game.map)) continue;
        const auto location = unit.GetLayeredLocation(grants.occupants);
        if (grants.occupants.GetUnits(location).size() < 2) continue;
        auto& orders = game.commands->worlds.formation->operations(unit);
        if (!orders.moves || !orders.moves->placement_rules)
            throw std::logic_error("stacked tactical units need live placement rules");
        const auto& rules = *orders.moves->placement_rules;
        const auto occupants = rules.occupants(location.location, location.layer);
        if (rules.GetFriendlyUnitsOfTypeCount(roster.movement.units.at(unit.GetID()), occupants, false) < 2) continue;
        if (const auto* plot = grants.FindAlternateLocation(unit, unit.GetLocation(), 10, true))
            Simulation::SkipTurn::MoveExecution{orders}.SetFormation(plot->location, 1, 0);
        else
            stranded.push_back(&unit);
    }
    // A failed search leaves the stack intact for later units. Slot 0x60
    // starts Delete directly, including for units that fail CanStart.
    for (auto* unit : stranded) {
        auto& commands = *game.commands;
        Unit::Commands::Request request;
        request.runtime_id = Unit::Commands::Delete::GetCommandType(commands);
        Simulation::UnitCommands::Actor actor{commands.worlds.formation->operations(*unit), *unit};
        commands.Start(actor, request);
    }
}

// XP2 pending 0x2196310
void Tactical::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x2196310: push   rbp
    0x2196311: push   r15
    0x2196313: push   r14
    0x2196315: push   rbx
    0x2196316: push   rax
    0x2196317: mov    r14d,esi
    0x219631a: mov    rbx,rdi
    0x219631d: lea    rbp,[rbx+0xa8]
    0x2196324: mov    rdi,rbp
    0x2196327: call   1ef8860 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical>::edit()@plt>
    0x219632c: mov    r15,rax
    0x219632f: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2196336: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x219633b: xor    edx,edx
    0x219633d: mov    rdi,r15
    0x2196340: mov    esi,r14d
    0x2196343: mov    ecx,eax
    0x2196345: call   1f11800 <GameCore::AI::MoveList::Modify(GameCore::AgendaTypes, GameCore::AI::MoveListType, GameCore::HandicapTypes)@plt>
    0x219634a: mov    rdi,rbp
    0x219634d: call   1ef8860 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical>::edit()@plt>
    0x2196352: mov    rdi,rax
    0x2196355: add    rsp,0x8
    0x2196359: pop    rbx
    0x219635a: pop    r14
    0x219635c: pop    r15
    0x219635e: pop    rbp
    0x219635f: jmp    1f167f0 <GameCore::AI::MoveList::Update()@plt>
    */
    xp2::unimplemented(0x2196310);
}

// Linux XP2 RVA 0x2196370
bool Tactical::IsInitialized() const {
    return m_Initialized;
}

// Linux XP2 RVA 0x2196380
void Tactical::Uninitialize() {
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    if (m_controlId.m_value != UINT32_MAX) {
        if (auto manager = turns_->slot.control.lock()) manager->DestroyController(m_controlId.m_value);
        m_controlId.m_value = UINT32_MAX;
    }
    if (m_pPlayer) {
        m_turnActivateSignal.Unsubscribe();
        m_turnSignal.Unsubscribe();
        m_turnEndSignal.Unsubscribe();
        m_turnDeactivatedSignal.Unsubscribe();
    }
    if (turns_ && turns_->player() && m_pPlayer->m_pkTacticalAI == this) m_pPlayer->m_pkTacticalAI = nullptr;
    turns_.reset();
    m_pPlayer = nullptr;
}

// Linux XP2 RVA 0x2196470
void Tactical::EstablishPriorities() {
    m_prioritizedMoves.m_value.Update();
}

// Linux XP2 RVA 0x2196490
void Tactical::RecruitUnits() {
    m_CurrentTurnUnits.clear();
    TacticalAiRecruiter recruiter;
    auto& grants = *m_pPlayer->game->grants;
    recruiter.grants = &grants;
    m_pPlayer->GetAiControlManager().RecruitUnits(*m_pPlayer, grants, Control::ControlPriority{3},
                                                 m_controlId.m_value, &recruiter, 0, false);
    m_pPlayer->GetAiControlManager().GetMyUnits(m_controlId.m_value, m_CurrentTurnUnits);
}

// Linux XP2 RVA 0x2196510
void Tactical::AssignMoves() {
    /* XP2 assembly
    0x2196510: push   rbp
    0x2196511: push   r15
    0x2196513: push   r14
    0x2196515: push   r13
    0x2196517: push   r12
    0x2196519: push   rbx
    0x219651a: sub    rsp,0x28
    0x219651e: mov    QWORD PTR [rsp+0x8],rdi
    0x2196523: lea    rbp,[rdi+0xb8]
    0x219652a: mov    rdi,rbp
    0x219652d: call   1e47140 <GameCore::AI::MoveList::begin() const@plt>
    0x2196532: mov    rbx,rax
    0x2196535: mov    QWORD PTR [rsp+0x20],rbp
    0x219653a: mov    rdi,rbp
    0x219653d: call   1e17af0 <GameCore::AI::MoveList::end() const@plt>
    0x2196542: cmp    rbx,rax
    0x2196545: je     219690c
    0x219654b: mov    rax,QWORD PTR [rsp+0x8]
    0x2196550: lea    rcx,[rax+0x198]
    0x2196557: mov    QWORD PTR [rsp+0x18],rcx
    0x219655c: lea    r14,[rax+0x180]
    0x2196563: lea    rbp,[rax+0x168]
    0x219656a: mov    QWORD PTR [rsp+0x10],r14
    0x219656f: jmp    21967c0
    0x2196574: mov    rcx,QWORD PTR [rip+0x198226d]        # 3b187e8 <GameCore::AI::MOVE_CHASE_TARGET-0xe8048>
    0x219657b: cmp    eax,DWORD PTR [rcx]
    0x219657d: jne    219658e
    0x219657f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196584: call   1f3a130 <GameCore::AI::Tactical::PlotChaseTargetMoves()@plt>
    0x2196589: jmp    2196873
    0x219658e: mov    rcx,QWORD PTR [rip+0x1972cc3]        # 3b09258 <GameCore::AI::MOVE_COASTAL_RAID-0xf7610>
    0x2196595: cmp    eax,DWORD PTR [rcx]
    0x2196597: jne    21965a8
    0x2196599: mov    rdi,QWORD PTR [rsp+0x8]
    0x219659e: call   1f13870 <GameCore::AI::Tactical::PlotCoastalRaids()@plt>
    0x21965a3: jmp    2196873
    0x21965a8: mov    rcx,QWORD PTR [rip+0x197f659]        # 3b15c08 <GameCore::AI::MOVE_DEFEND_CAMP-0xeac18>
    0x21965af: cmp    eax,DWORD PTR [rcx]
    0x21965b1: jne    21965c2
    0x21965b3: mov    rdi,QWORD PTR [rsp+0x8]
    0x21965b8: call   1ea1720 <GameCore::AI::Tactical::PlotCampDefenseMoves()@plt>
    0x21965bd: jmp    2196873
    0x21965c2: mov    rcx,QWORD PTR [rip+0x198123f]        # 3b17808 <GameCore::AI::MOVE_GATHER_GOODY_HUT-0xe903c>
    0x21965c9: cmp    eax,DWORD PTR [rcx]
    0x21965cb: jne    21965dc
    0x21965cd: mov    rdi,QWORD PTR [rsp+0x8]
    0x21965d2: call   1e13dc0 <GameCore::AI::Tactical::PlotGoodyHutMoves()@plt>
    0x21965d7: jmp    2196873
    0x21965dc: mov    rcx,QWORD PTR [rip+0x197d7e5]        # 3b13dc8 <GameCore::AI::MOVE_HEAL-0xeca60>
    0x21965e3: cmp    eax,DWORD PTR [rcx]
    0x21965e5: jne    21965f6
    0x21965e7: mov    rdi,QWORD PTR [rsp+0x8]
    0x21965ec: call   1f01130 <GameCore::AI::Tactical::PlotHealMoves()@plt>
    0x21965f1: jmp    2196873
    0x21965f6: mov    rcx,QWORD PTR [rip+0x1987c1b]        # 3b1e218 <GameCore::AI::MOVE_MAKE_MILITARY_FORMATION-0xe2614>
    0x21965fd: cmp    eax,DWORD PTR [rcx]
    0x21965ff: jne    2196610
    0x2196601: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196606: call   1eb2ce0 <GameCore::AI::Tactical::PlotMakeFormationMoves()@plt>
    0x219660b: jmp    2196873
    0x2196610: mov    rcx,QWORD PTR [rip+0x1983e19]        # 3b1a430 <GameCore::AI::MOVE_PILLAGE_IMPROVEMENT-0xe6408>
    0x2196617: cmp    eax,DWORD PTR [rcx]
    0x2196619: jne    2196624
    0x219661b: mov    rax,QWORD PTR [rip+0x1970386]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x2196622: jmp    2196636
    0x2196624: mov    rcx,QWORD PTR [rip+0x196f8dd]        # 3b05f08 <GameCore::AI::MOVE_PILLAGE_DISTRICT-0xfa934>
    0x219662b: cmp    eax,DWORD PTR [rcx]
    0x219662d: jne    2196647
    0x219662f: mov    rax,QWORD PTR [rip+0x1974732]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x2196636: mov    esi,DWORD PTR [rax]
    0x2196638: mov    rdi,QWORD PTR [rsp+0x8]
    0x219663d: call   1e8e010 <GameCore::AI::Tactical::PlotPillageMoves(GameCore::AI::AiTargetType)@plt>
    0x2196642: jmp    2196873
    0x2196647: mov    rcx,QWORD PTR [rip+0x1974a7a]        # 3b0b0c8 <GameCore::AI::MOVE_PLUNDER_TRADER-0xf5778>
    0x219664e: cmp    eax,DWORD PTR [rcx]
    0x2196650: jne    2196661
    0x2196652: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196657: call   1e55ac0 <GameCore::AI::Tactical::PlotPlunderTrader()@plt>
    0x219665c: jmp    2196873
    0x2196661: mov    rcx,QWORD PTR [rip+0x197c1a8]        # 3b12810 <GameCore::AI::MOVE_PROMOTE_UNIT-0xee03c>
    0x2196668: cmp    eax,DWORD PTR [rcx]
    0x219666a: jne    219667b
    0x219666c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196671: call   1f71220 <GameCore::AI::Tactical::PlotPromotionMoves()@plt>
    0x2196676: jmp    2196873
    0x219667b: mov    rcx,QWORD PTR [rip+0x198224e]        # 3b188d0 <GameCore::AI::MOVE_TO_SAFETY-0xe7f24>
    0x2196682: cmp    eax,DWORD PTR [rcx]
    0x2196684: jne    2196695
    0x2196686: mov    rdi,QWORD PTR [rsp+0x8]
    0x219668b: call   1e8dbe0 <GameCore::AI::Tactical::PlotMoveToSafety()@plt>
    0x2196690: jmp    2196873
    0x2196695: mov    rcx,QWORD PTR [rip+0x197768c]        # 3b0dd28 <GameCore::AI::MOVE_WANDER-0xf2b0c>
    0x219669c: cmp    eax,DWORD PTR [rcx]
    0x219669e: jne    21966af
    0x21966a0: mov    rdi,QWORD PTR [rsp+0x8]
    0x21966a5: call   1e69720 <GameCore::AI::Tactical::PlotWanderMoves()@plt>
    0x21966aa: jmp    2196873
    0x21966af: mov    rcx,QWORD PTR [rip+0x197eed2]        # 3b15588 <GameCore::AI::MOVE_WANDER_NEAR_CAMP-0xeb2d0>
    0x21966b6: cmp    eax,DWORD PTR [rcx]
    0x21966b8: jne    21966c9
    0x21966ba: mov    rdi,QWORD PTR [rsp+0x8]
    0x21966bf: call   1e968f0 <GameCore::AI::Tactical::PlotWanderNearCampMoves()@plt>
    0x21966c4: jmp    2196873
    0x21966c9: mov    rcx,QWORD PTR [rip+0x197d800]        # 3b13ed0 <GameCore::AI::MOVE_WANDER_NEAR_CITY-0xec994>
    0x21966d0: cmp    eax,DWORD PTR [rcx]
    0x21966d2: jne    21966e3
    0x21966d4: mov    rdi,QWORD PTR [rsp+0x8]
    0x21966d9: call   1e5a6d0 <GameCore::AI::Tactical::PlotWanderNearCityMoves()@plt>
    0x21966de: jmp    2196873
    0x21966e3: mov    rcx,QWORD PTR [rip+0x197eb1e]        # 3b15208 <GameCore::AI::MOVE_ATTACK_ENEMY_DISTRICT-0xeb608>
    0x21966ea: cmp    eax,DWORD PTR [rcx]
    0x21966ec: jne    21966fd
    0x21966ee: mov    rdi,QWORD PTR [rsp+0x8]
    0x21966f3: call   1f3d4d0 <GameCore::AI::Tactical::PlotAttackDistrictMoves()@plt>
    0x21966f8: jmp    2196873
    0x21966fd: mov    rcx,QWORD PTR [rip+0x19753f4]        # 3b0baf8 <GameCore::AI::MOVE_AIR_ASSAULT-0xf4d7c>
    0x2196704: cmp    eax,DWORD PTR [rcx]
    0x2196706: jne    2196717
    0x2196708: mov    rdi,QWORD PTR [rsp+0x8]
    0x219670d: call   1f046f0 <GameCore::AI::Tactical::PlotAirAssaultMoves()@plt>
    0x2196712: jmp    2196873
    0x2196717: mov    rcx,QWORD PTR [rip+0x1983c8a]        # 3b1a3a8 <GameCore::AI::MOVE_AIR_DEPLOY-0xe64c8>
    0x219671e: cmp    eax,DWORD PTR [rcx]
    0x2196720: jne    2196731
    0x2196722: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196727: call   1eb21e0 <GameCore::AI::Tactical::PlotAirDeployMoves()@plt>
    0x219672c: jmp    2196873
    0x2196731: mov    rcx,QWORD PTR [rip+0x197cea0]        # 3b135d8 <GameCore::AI::MOVE_AIR_REBASE-0xed2a0>
    0x2196738: cmp    eax,DWORD PTR [rcx]
    0x219673a: jne    219674b
    0x219673c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196741: call   1e19500 <GameCore::AI::Tactical::PlotAirRebaseMoves()@plt>
    0x2196746: jmp    2196873
    0x219674b: mov    rcx,QWORD PTR [rip+0x19799c6]        # 3b10118 <GameCore::AI::MOVE_ATTACK_LEADER_FORMATION-0xf06fc>
    0x2196752: cmp    eax,DWORD PTR [rcx]
    0x2196754: jne    2196765
    0x2196756: mov    rdi,QWORD PTR [rsp+0x8]
    0x219675b: call   1e60ae0 <GameCore::AI::Tactical::PlotLeaderFormationMoves()@plt>
    0x2196760: jmp    2196873
    0x2196765: mov    rcx,QWORD PTR [rip+0x198a0f4]        # 3b20860 <GameCore::AI::MOVE_ATTACK_SUPPORT_FORMATION-0xdffb8>
    0x219676c: cmp    eax,DWORD PTR [rcx]
    0x219676e: jne    219677f
    0x2196770: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196775: call   1f6bd40 <GameCore::AI::Tactical::PlotSupportFormationMoves()@plt>
    0x219677a: jmp    2196873
    0x219677f: mov    rcx,QWORD PTR [rip+0x19790e2]        # 3b0f868 <GameCore::AI::MOVE_BARBARIAN_RAMPAGE-0xf1014>
    0x2196786: cmp    eax,DWORD PTR [rcx]
    0x2196788: jne    2196799
    0x219678a: mov    rdi,QWORD PTR [rsp+0x8]
    0x219678f: call   1eeeb40 <GameCore::AI::Tactical::PlotBarbarianRampageMoves()@plt>
    0x2196794: jmp    2196873
    0x2196799: mov    rcx,QWORD PTR [rip+0x1982090]        # 3b18830 <GameCore::AI::MOVE_ZOMBIE_HORDE-0xe8050>
    0x21967a0: cmp    eax,DWORD PTR [rcx]
    0x21967a2: jne    2196873
    0x21967a8: mov    rdi,QWORD PTR [rsp+0x8]
    0x21967ad: call   1f28130 <GameCore::AI::Tactical::PlotZombieHordeMoves()@plt>
    0x21967b2: jmp    2196873
    0x21967b7: nop    WORD PTR [rax+rax*1+0x0]
    0x21967c0: mov    rdi,QWORD PTR [rsp+0x18]
    0x21967c5: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21967ca: mov    rdi,r14
    0x21967cd: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21967d2: mov    rdi,rbx
    0x21967d5: call   1f04c30 <GameCore::AI::Move::GetType() const@plt>
    0x21967da: mov    rcx,QWORD PTR [rip+0x197bad7]        # 3b122b8 <GameCore::AI::MOVE_ATTACK_CAMP-0xee56c>
    0x21967e1: cmp    eax,DWORD PTR [rcx]
    0x21967e3: jne    2196800
    0x21967e5: mov    rdi,QWORD PTR [rsp+0x8]
    0x21967ea: call   1ee5050 <GameCore::AI::Tactical::PlotBarbarianCampMoves()@plt>
    0x21967ef: jmp    2196873
    0x21967f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2196800: mov    rcx,QWORD PTR [rip+0x1989799]        # 3b1ffa0 <GameCore::AI::MOVE_ATTACK_CIVILIANS-0xe086c>
    0x2196807: cmp    eax,DWORD PTR [rcx]
    0x2196809: jne    2196820
    0x219680b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196810: call   1fa4ee0 <GameCore::AI::Tactical::PlotCivilianAttackMoves()@plt>
    0x2196815: jmp    2196873
    0x2196817: nop    WORD PTR [rax+rax*1+0x0]
    0x2196820: mov    rcx,QWORD PTR [rip+0x1987311]        # 3b1db38 <GameCore::AI::MOVE_ATTACK_HIGH_PRIORITY-0xe2cc8>
    0x2196827: cmp    eax,DWORD PTR [rcx]
    0x2196829: jne    219683b
    0x219682b: mov    rax,QWORD PTR [rip+0x196fb16]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x2196832: mov    esi,DWORD PTR [rax]
    0x2196834: mov    edx,0x1
    0x2196839: jmp    2196869
    0x219683b: mov    rcx,QWORD PTR [rip+0x197c866]        # 3b130a8 <GameCore::AI::MOVE_ATTACK_MEDIUM_PRIORITY-0xed75c>
    0x2196842: cmp    eax,DWORD PTR [rcx]
    0x2196844: jne    219684f
    0x2196846: mov    rax,QWORD PTR [rip+0x1985ed3]        # 3b1c720 <GameCore::AI::TARGET_MEDIUM_PRIORITY_UNIT-0xe41a0>
    0x219684d: jmp    2196865
    0x219684f: mov    rcx,QWORD PTR [rip+0x197f1ea]        # 3b15a40 <GameCore::AI::MOVE_ATTACK_LOW_PRIORITY-0xeadc8>
    0x2196856: cmp    eax,DWORD PTR [rcx]
    0x2196858: jne    2196574
    0x219685e: mov    rax,QWORD PTR [rip+0x1989813]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x2196865: mov    esi,DWORD PTR [rax]
    0x2196867: xor    edx,edx
    0x2196869: mov    rdi,QWORD PTR [rsp+0x8]
    0x219686e: call   1e84790 <GameCore::AI::Tactical::PlotAttackUnitMoves(GameCore::AI::AiTargetType, bool)@plt>
    0x2196873: mov    rdi,r14
    0x2196876: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219687b: mov    r12,rax
    0x219687e: mov    rdi,r14
    0x2196881: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2196886: mov    r14,rax
    0x2196889: cmp    r12,r14
    0x219688c: jne    2196899
    0x219688e: jmp    21968f0
    0x2196890: add    r12,0x4
    0x2196894: cmp    r12,r14
    0x2196897: je     21968f0
    0x2196899: mov    r13d,DWORD PTR [r12]
    0x219689d: mov    rdi,rbp
    0x21968a0: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21968a5: mov    r15,rax
    0x21968a8: mov    rdi,rbp
    0x21968ab: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21968b0: cmp    r15,rax
    0x21968b3: je     21968ce
    0x21968b5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21968c0: cmp    DWORD PTR [r15],r13d
    0x21968c3: je     21968ce
    0x21968c5: add    r15,0x4
    0x21968c9: cmp    rax,r15
    0x21968cc: jne    21968c0
    0x21968ce: mov    rdi,rbp
    0x21968d1: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21968d6: cmp    r15,rax
    0x21968d9: je     2196890
    0x21968db: mov    rdi,rbp
    0x21968de: mov    rsi,r15
    0x21968e1: call   1ebf5c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*)@plt>
    0x21968e6: jmp    2196890
    0x21968e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21968f0: add    rbx,0x8
    0x21968f4: mov    rdi,QWORD PTR [rsp+0x20]
    0x21968f9: call   1e17af0 <GameCore::AI::MoveList::end() const@plt>
    0x21968fe: cmp    rbx,rax
    0x2196901: mov    r14,QWORD PTR [rsp+0x10]
    0x2196906: jne    21967c0
    0x219690c: add    rsp,0x28
    0x2196910: pop    rbx
    0x2196911: pop    r12
    0x2196913: pop    r13
    0x2196915: pop    r14
    0x2196917: pop    r15
    0x2196919: pop    rbp
    0x219691a: ret
    */
    if (priorities().begin() == priorities().end()) return;
    const auto& indices = GlobalAi::Get().indices;
    for (const auto& move : priorities()) {
        m_UnitsForMove.clear();
        m_usedUnits.clear();
        const auto type = move.GetType();
        if (type == MoveType{-1}) continue;
        if (type == indices.MOVE_BARBARIAN_RAMPAGE) PlotBarbarianRampageMoves();
        else if (type == indices.MOVE_ZOMBIE_HORDE) PlotZombieHordeMoves();
        else if (type == indices.MOVE_ATTACK_HIGH_PRIORITY) PlotAttackUnitMoves(m_pPlayer->GetTargets().resolve("TARGET_HIGH_PRIORITY_UNIT"), true);
        else if (type == indices.MOVE_ATTACK_MEDIUM_PRIORITY) PlotAttackUnitMoves(m_pPlayer->GetTargets().resolve("TARGET_MEDIUM_PRIORITY_UNIT"), false);
        else if (type == indices.MOVE_ATTACK_LOW_PRIORITY) PlotAttackUnitMoves(m_pPlayer->GetTargets().resolve("TARGET_LOW_PRIORITY_UNIT"), false);
        else if (type == indices.MOVE_ATTACK_CIVILIANS) PlotCivilianAttackMoves();
        else if (type == indices.MOVE_COASTAL_RAID) PlotCoastalRaids();
        else if (type == indices.MOVE_CHASE_TARGET) PlotChaseTargetMoves();
        else if (type == indices.MOVE_DEFEND_CAMP) PlotCampDefenseMoves();
        else if (type == indices.MOVE_ATTACK_SUPPORT_FORMATION) PlotSupportFormationMoves();
        else if (type == indices.MOVE_MAKE_MILITARY_FORMATION) PlotMakeFormationMoves();
        else if (type == indices.MOVE_HEAL) PlotHealMoves();
        else if (type == indices.MOVE_PROMOTE_UNIT) PlotPromotionMoves();
        else if (type == indices.MOVE_TO_SAFETY) PlotMoveToSafety();
        else if (type == indices.MOVE_PILLAGE_IMPROVEMENT) PlotPillageMoves(m_pPlayer->GetTargets().resolve("TARGET_ENEMY_IMPROVEMENT"));
        else if (type == indices.MOVE_PILLAGE_DISTRICT) PlotPillageMoves(m_pPlayer->GetTargets().resolve("TARGET_ENEMY_PASSIVE_DISTRICT"));
        else if (type == indices.MOVE_PLUNDER_TRADER) PlotPlunderTrader();
        else if (type == indices.MOVE_WANDER_NEAR_CAMP) PlotWanderNearCampMoves();
        else if (type == indices.MOVE_WANDER_NEAR_CITY) PlotWanderNearCityMoves();
        // Other tactical orders still require their native plotting functions.
        for (const auto id : m_usedUnits) {
            auto found = std::find(m_CurrentTurnUnits.begin(), m_CurrentTurnUnits.end(), id);
            if (found != m_CurrentTurnUnits.end()) m_CurrentTurnUnits.erase(found);
        }
    }
}

// XP2 pending 0x2196920
void Tactical::PlotBarbarianCampMoves() {
    /* XP2 assembly
    0x2196920: push   rbp
    0x2196921: push   r15
    0x2196923: push   r14
    0x2196925: push   r13
    0x2196927: push   r12
    0x2196929: push   rbx
    0x219692a: sub    rsp,0x58
    0x219692e: mov    r15,rdi
    0x2196931: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2196936: mov    rcx,QWORD PTR [rax]
    0x2196939: mov    esi,0xa5819a7c
    0x219693e: mov    rdi,rax
    0x2196941: call   QWORD PTR [rcx+0x48]
    0x2196944: mov    r14,rax
    0x2196947: mov    rdi,QWORD PTR [r15+0xa0]
    0x219694e: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2196953: mov    rdi,rax
    0x2196956: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x219695b: mov    rbx,rax
    0x219695e: mov    rdi,QWORD PTR [r15+0xa0]
    0x2196965: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x219696a: mov    rdi,rax
    0x219696d: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2196972: cmp    rbx,rax
    0x2196975: je     2196b31
    0x219697b: lea    rax,[r15+0x198]
    0x2196982: mov    QWORD PTR [rsp+0x20],rax
    0x2196987: mov    r13,QWORD PTR [rip+0x19736aa]        # 3b0a038 <GameCore::AI::TARGET_BARBARIAN_CAMP-0xf6870>
    0x219698e: mov    QWORD PTR [rsp+0x18],r14
    0x2196993: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21969a0: mov    eax,DWORD PTR [rbx]
    0x21969a2: cmp    eax,DWORD PTR [r13+0x0]
    0x21969a6: jne    2196b10
    0x21969ac: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21969b1: mov    rcx,QWORD PTR [rax]
    0x21969b4: lea    r12,[rbx+0x4]
    0x21969b8: mov    rdi,rax
    0x21969bb: mov    rsi,r12
    0x21969be: call   QWORD PTR [rcx+0x78]
    0x21969c1: mov    rbp,rax
    0x21969c4: test   rbp,rbp
    0x21969c7: je     2196b10
    0x21969cd: mov    edx,0x2
    0x21969d2: mov    ecx,0xffffffff
    0x21969d7: mov    rdi,r15
    0x21969da: mov    rsi,rbp
    0x21969dd: call   1fa5d30 <GameCore::AI::Tactical::FindClosestUnit(GameCore::Map::Plot::Instance const*, int, GameCore::UnitAITypes)@plt>
    0x21969e2: test   al,al
    0x21969e4: je     2196b10
    0x21969ea: test   r14,r14
    0x21969ed: je     2196aef
    0x21969f3: mov    rax,QWORD PTR [r14]
    0x21969f6: mov    rdi,r14
    0x21969f9: call   QWORD PTR [rax+0x38]
    0x21969fc: test   al,al
    0x21969fe: je     2196aef
    0x2196a04: mov    rax,QWORD PTR [r14]
    0x2196a07: mov    rax,QWORD PTR [rax+0x10]
    0x2196a0b: mov    QWORD PTR [rsp+0x38],rax
    0x2196a10: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2196a15: mov    rdi,rax
    0x2196a18: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2196a1d: mov    DWORD PTR [rsp+0x14],eax
    0x2196a21: mov    rdi,QWORD PTR [r15+0xa0]
    0x2196a28: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2196a2d: mov    DWORD PTR [rsp+0x10],eax
    0x2196a31: mov    rdi,r13
    0x2196a34: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x2196a39: mov    QWORD PTR [rsp+0x30],rax
    0x2196a3e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2196a43: mov    QWORD PTR [rsp+0x8],rax
    0x2196a48: xor    esi,esi
    0x2196a4a: mov    r14,QWORD PTR [rsp+0x20]
    0x2196a4f: mov    rdi,r14
    0x2196a52: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2196a57: mov    rdi,rax
    0x2196a5a: call   1e744d0 <GameCore::AI::TacticalUnit::GetUnitType() const@plt>
    0x2196a5f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196a64: mov    esi,eax
    0x2196a66: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2196a6b: mov    rdi,rax
    0x2196a6e: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2196a73: mov    QWORD PTR [rsp+0x8],rax
    0x2196a78: xor    esi,esi
    0x2196a7a: mov    rdi,r14
    0x2196a7d: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2196a82: mov    rdi,rax
    0x2196a85: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x2196a8a: mov    QWORD PTR [rsp+0x28],rax
    0x2196a8f: lea    rdi,[rsp+0x48]
    0x2196a94: mov    rsi,rbp
    0x2196a97: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2196a9c: mov    r14d,DWORD PTR [rsp+0x48]
    0x2196aa1: lea    rdi,[rsp+0x40]
    0x2196aa6: mov    rsi,rbp
    0x2196aa9: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2196aae: mov    ebp,DWORD PTR [rsp+0x44]
    0x2196ab2: mov    eax,0x0
    0x2196ab7: mov    rdi,QWORD PTR [rsp+0x18]
    0x2196abc: lea    rsi,[rip+0xc98e7c]        # 2e2f93f <typeinfo name for GameCore::AI::SiteEvaluationJob+0x8f>
    0x2196ac3: mov    edx,DWORD PTR [rsp+0x14]
    0x2196ac7: mov    ecx,DWORD PTR [rsp+0x10]
    0x2196acb: lea    r8,[rip+0xc98e92]        # 2e2f964 <typeinfo name for GameCore::AI::SiteEvaluationJob+0xb4>
    0x2196ad2: mov    r9,QWORD PTR [rsp+0x30]
    0x2196ad7: push   rbp
    0x2196ad8: push   r14
    0x2196ada: mov    r14,QWORD PTR [rsp+0x28]
    0x2196adf: push   QWORD PTR [rsp+0x38]
    0x2196ae3: push   QWORD PTR [rsp+0x20]
    0x2196ae7: call   QWORD PTR [rsp+0x58]
    0x2196aeb: add    rsp,0x20
    0x2196aef: lea    rbp,[rsp+0x50]
    0x2196af4: mov    rdi,rbp
    0x2196af7: mov    rsi,r12
    0x2196afa: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2196aff: mov    edx,0x1
    0x2196b04: mov    rdi,r15
    0x2196b07: mov    rsi,rbp
    0x2196b0a: call   1ede050 <GameCore::AI::Tactical::ExecuteMoveToPlot(GameCore::PlotCoord, bool)@plt>
    0x2196b0f: nop
    0x2196b10: add    rbx,0x28
    0x2196b14: mov    rdi,QWORD PTR [r15+0xa0]
    0x2196b1b: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2196b20: mov    rdi,rax
    0x2196b23: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2196b28: cmp    rbx,rax
    0x2196b2b: jne    21969a0
    0x2196b31: add    rsp,0x58
    0x2196b35: pop    rbx
    0x2196b36: pop    r12
    0x2196b38: pop    r13
    0x2196b3a: pop    r14
    0x2196b3c: pop    r15
    0x2196b3e: pop    rbp
    0x2196b3f: ret
    */
    xp2::unimplemented(0x2196920);
}

// Linux XP2 RVA 0x2196b40
void Tactical::PlotCivilianAttackMoves() {
    const auto& targets = m_pPlayer->GetTargets();
    if (targets.begin() == targets.end()) return;
    const auto civilian = targets.resolve("TARGET_CIVILIAN_UNIT");
    auto& game = *m_pPlayer->game;
    for (const auto& target : targets) {
        if (target.TargetType != civilian) continue;
        const auto* unit = Planning::targetUnit(*game.grants, target.TargetId);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        // Reachability uses the live plot. The order uses the recorded target location.
        const auto* plot = unit->GetPlot(*game.map);
        if (FindUnitsInStrikingDistance(plot ? game.map_instance->BorrowPlot(plot->index) : nullptr,
                                        2, false, false, UnitAITypes{-1}))
            ExecuteCivilianAttack(target);
    }
}

// Linux XP2 RVA 0x2196d80
void Tactical::PlotAttackUnitMoves(AiTargetType targetType, bool allowPoorOdds) {
    const auto& targets = m_pPlayer->GetTargets();
    if (targets.begin() == targets.end()) return;
    const auto high = targets.resolve("TARGET_HIGH_PRIORITY_UNIT");
    const auto low = targets.resolve("TARGET_LOW_PRIORITY_UNIT");
    const auto religious = targets.resolve("TARGET_RELIGIOUS_CIVILIAN");
    auto& game = *m_pPlayer->game;
    for (auto it = targets.begin(); it != targets.end(); ++it) {
        if (it->TargetType != targetType && !(targetType == low && it->TargetType == religious)) continue;
        if (it->TargetType == religious) {
            if (!targets.relations) throw std::logic_error("religious unit attacks require live war relations");
            if (!targets.relations->IsAtWar(m_pPlayer->id, int(it->TargetId.GetOwner()))) continue;
        }
        const auto* enemy = Planning::targetUnit(*game.grants, it->TargetId);
        if (!enemy || enemy->operations.IsDelayedDeath()) continue;
        const auto* tile = enemy->GetPlot(*game.map);
        if (!tile || !FindUnitsInStrikingDistance(game.map_instance->BorrowPlot(tile->index),
                                                 2, true, targetType != high, UnitAITypes{-1})) continue;

        UnitList units;
        units.reserve(m_UnitsForMove.size());
        for (const auto& candidate : m_UnitsForMove)
            units.push_back(RecycledIDContainer<const Unit::Instance>::Find(m_pPlayer->GetUnits()->units, candidate.GetID()));
        CombatOrderVector orders;
        {
            // Filter (0x219e860) uses the anchor's actual type, including religious units.
            const auto& list = targets.GetTargetList();
            TargetList nearby;
            nearby.reserve(list.size());
            const auto center = enemy->GetLocation();
            const auto type = it->TargetType;
            // 0x21a1290 compares the live center to each recorded location.
            for (auto other : list)
                if (other.TargetType == type && game.map->GetPlotDistance(center, other.Location) < 6)
                    nearby.push_back(other);
            PlanCombatMoves(units, nearby, orders, !allowPoorOdds, !allowPoorOdds);
        }
        ExecuteAttack(orders);
    }
}

// Linux XP2 RVA 0x2197260
void Tactical::PlotChaseTargetMoves() {
    GatherUnitMoveList();
    if (m_UnitsForMove.size()) ExecuteChaseTargetMoves();
}

namespace {
const Unit::Operations::XP2::CoastalRaid* coastalRaidHandler(const Unit::Operations::Manager& orders) {
    const auto* registry = orders.context.registry;
    if (!registry) return nullptr;
    return dynamic_cast<const Unit::Operations::XP2::CoastalRaid*>(
        registry->GetHandlerFromHash(Unit::Operations::CoastalRaid::GetOperationHash()));
}
} // namespace

// Linux XP2 RVA 0x2197290
void Tactical::PlotCoastalRaids() {
    const auto& targets = m_pPlayer->GetTargets();
    const auto improvement = targets.resolve("TARGET_ENEMY_IMPROVEMENT");
    const auto district = targets.resolve("TARGET_ENEMY_PASSIVE_DISTRICT");
    for (const auto& target : targets) {
        if (target.TargetType != improvement && target.TargetType != district) continue;
        const auto& map = *m_pPlayer->game->map_instance;
        const auto* plot = map.BorrowPlot(map.grid.GetPlotIndex(target.Location));
        if (!plot || !map.GetImprovementBuilder().game.IsCoastalLand(plot->plot, -1)) continue;
        auto& roster = *m_pPlayer->EditUnits();
        for (const auto id : m_CurrentTurnUnits) {
            auto* unit = roster.FindByID(id);
            if (!unit || unit->operations.IsDelayedDeath() || roster.movement.units.at(id).GetDomain() != 0)
                continue;
            const auto& orders = m_pPlayer->game->commands->worlds.formation->operations(*unit);
            const auto* raid = coastalRaidHandler(orders);
            if (!raid || !raid->world.capture.Effects(*unit).CanConductRaid()) continue;
            auto approach = PlotCoord::Default();
            const auto* planner = unit->GetAiPlanner();
            if (!planner || !planner->CanReach(plot->plot.GetLocation(), 2, false, 1, &approach)) continue;
            TacticalUnit candidate;
            candidate.SetID(int(unit->GetID()));
            candidate.SetUnitType(UnitTypes(unit->GetType()));
            candidate.SetIntermediateLocation(approach);
            candidate.SetTarget(plot);
            m_UnitsForMove.push_back(candidate);
        }
    }
    ExecuteCoastalRaids();
}

// Linux XP2 RVA 0x21975e0
void Tactical::PlotCampDefenseMoves() {
    const auto& targets = m_pPlayer->GetTargets();
    if (targets.begin() == targets.end()) return;
    const auto camp = targets.resolve("TARGET_BARBARIAN_CAMP");
    for (auto it = targets.begin(); it != targets.end(); ++it) {
        if (it->TargetType != camp) continue;
        const auto& map = *m_pPlayer->game->map_instance;
        const auto* tile = map.grid.GetPlot(it->Location);
        if (!tile) continue;
        const auto* plot = map.BorrowPlot(tile->index);
        if (FindClosestUnit(plot, 3, UnitAITypes{4}))
            ExecuteCampDefense(plot->plot.GetLocation());
    }
}

// XP2 pending 0x21977f0
void Tactical::PlotGoodyHutMoves() {
    /* XP2 assembly
    0x21977f0: push   rbp
    0x21977f1: push   r15
    0x21977f3: push   r14
    0x21977f5: push   r13
    0x21977f7: push   r12
    0x21977f9: push   rbx
    0x21977fa: sub    rsp,0x38
    0x21977fe: mov    r15,rdi
    0x2197801: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2197806: mov    rcx,QWORD PTR [rax]
    0x2197809: mov    esi,0xa5819a7c
    0x219780e: mov    rdi,rax
    0x2197811: call   QWORD PTR [rcx+0x48]
    0x2197814: mov    QWORD PTR [rsp],rax
    0x2197818: mov    rdi,QWORD PTR [r15+0xa0]
    0x219781f: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2197824: mov    rdi,rax
    0x2197827: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x219782c: mov    rbx,rax
    0x219782f: mov    rdi,QWORD PTR [r15+0xa0]
    0x2197836: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x219783b: mov    rdi,rax
    0x219783e: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2197843: cmp    rbx,rax
    0x2197846: je     21979e2
    0x219784c: lea    rax,[r15+0x198]
    0x2197853: mov    QWORD PTR [rsp+0x10],rax
    0x2197858: mov    r14,QWORD PTR [rip+0x1975e79]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x219785f: lea    r13,[rsp+0x30]
    0x2197864: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2197870: mov    eax,DWORD PTR [rbx]
    0x2197872: cmp    eax,DWORD PTR [r14]
    0x2197875: jne    21979c1
    0x219787b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2197880: mov    rcx,QWORD PTR [rax]
    0x2197883: lea    r12,[rbx+0x4]
    0x2197887: mov    rdi,rax
    0x219788a: mov    rsi,r12
    0x219788d: call   QWORD PTR [rcx+0x78]
    0x2197890: mov    edx,0x2
    0x2197895: xor    ecx,ecx
    0x2197897: xor    r8d,r8d
    0x219789a: mov    r9d,0xffffffff
    0x21978a0: mov    rdi,r15
    0x21978a3: mov    rsi,rax
    0x21978a6: call   1e9a350 <GameCore::AI::Tactical::FindUnitsInStrikingDistance(GameCore::Map::Plot::Instance const*, int, bool, bool, GameCore::UnitAITypes)@plt>
    0x21978ab: test   al,al
    0x21978ad: je     21979c1
    0x21978b3: cmp    QWORD PTR [rsp],0x0
    0x21978b8: je     21979a9
    0x21978be: mov    rdi,QWORD PTR [rsp]
    0x21978c2: mov    rax,QWORD PTR [rdi]
    0x21978c5: call   QWORD PTR [rax+0x38]
    0x21978c8: test   al,al
    0x21978ca: je     21979a9
    0x21978d0: mov    rax,QWORD PTR [rsp]
    0x21978d4: mov    rax,QWORD PTR [rax]
    0x21978d7: mov    rax,QWORD PTR [rax+0x10]
    0x21978db: mov    QWORD PTR [rsp+0x28],rax
    0x21978e0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21978e5: mov    rdi,rax
    0x21978e8: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21978ed: mov    DWORD PTR [rsp+0xc],eax
    0x21978f1: mov    rdi,QWORD PTR [r15+0xa0]
    0x21978f8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21978fd: mov    DWORD PTR [rsp+0x8],eax
    0x2197901: mov    rdi,r14
    0x2197904: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x2197909: mov    QWORD PTR [rsp+0x20],rax
    0x219790e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2197913: mov    rbp,rax
    0x2197916: xor    esi,esi
    0x2197918: mov    r13,r14
    0x219791b: mov    r14,QWORD PTR [rsp+0x10]
    0x2197920: mov    rdi,r14
    0x2197923: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2197928: mov    rdi,rax
    0x219792b: call   1e744d0 <GameCore::AI::TacticalUnit::GetUnitType() const@plt>
    0x2197930: mov    rdi,rbp
    0x2197933: mov    esi,eax
    0x2197935: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219793a: mov    rdi,rax
    0x219793d: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2197942: mov    QWORD PTR [rsp+0x18],rax
    0x2197947: xor    esi,esi
    0x2197949: mov    rdi,r14
    0x219794c: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2197951: mov    rdi,rax
    0x2197954: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x2197959: mov    ebp,eax
    0x219795b: mov    rdi,r14
    0x219795e: mov    r14,r13
    0x2197961: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2197966: mov    r10d,eax
    0x2197969: mov    eax,0x0
    0x219796e: mov    rdi,QWORD PTR [rsp]
    0x2197972: lea    rsi,[rip+0xc92b6d]        # 2e2a4e6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2c6>
    0x2197979: mov    edx,DWORD PTR [rsp+0xc]
    0x219797d: mov    ecx,DWORD PTR [rsp+0x8]
    0x2197981: lea    r8,[rip+0xc980b5]        # 2e2fa3d <typeinfo name for GameCore::AI::SiteEvaluationJob+0x18d>
    0x2197988: mov    r9,QWORD PTR [rsp+0x20]
    0x219798d: push   r10
    0x219798f: push   rbp
    0x2197990: lea    r13,[rsp+0x40]
    0x2197995: push   QWORD PTR [rsp+0x28]
    0x2197999: lea    rbp,[rip+0xd6ac0f]        # 2f025af <Serialization::CurrentVersion+0x203>
    0x21979a0: push   rbp
    0x21979a1: call   QWORD PTR [rsp+0x48]
    0x21979a5: add    rsp,0x20
    0x21979a9: mov    rdi,r13
    0x21979ac: mov    rsi,r12
    0x21979af: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21979b4: xor    edx,edx
    0x21979b6: mov    rdi,r15
    0x21979b9: mov    rsi,r13
    0x21979bc: call   1ede050 <GameCore::AI::Tactical::ExecuteMoveToPlot(GameCore::PlotCoord, bool)@plt>
    0x21979c1: add    rbx,0x28
    0x21979c5: mov    rdi,QWORD PTR [r15+0xa0]
    0x21979cc: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21979d1: mov    rdi,rax
    0x21979d4: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21979d9: cmp    rbx,rax
    0x21979dc: jne    2197870
    0x21979e2: add    rsp,0x38
    0x21979e6: pop    rbx
    0x21979e7: pop    r12
    0x21979e9: pop    r13
    0x21979eb: pop    r14
    0x21979ed: pop    r15
    0x21979ef: pop    rbp
    0x21979f0: ret
    */
    xp2::unimplemented(0x21977f0);
}

// Linux XP2 RVA 0x2197a00
void Tactical::PlotHealMoves() {
    m_UnitsForMove.clear();
    const auto& map = *m_pPlayer->game->map;
    for (const auto id : m_CurrentTurnUnits) {
        const auto* unit = m_pPlayer->EditUnits()->FindByID(id);
        if (!unit || unit->operations.IsDelayedDeath() || unit->health.damage <= 0 ||
            m_pPlayer->GetUnits()->movement.units.at(id).IsEmbarked()) continue;
        const auto* plot = unit->GetPlot(map);
        if (!plot || m_pPlayer->GetInfluenceMap().GetInfluence(plot->GetIndex(map)) > 0) continue;
        TacticalUnit candidate;
        candidate.SetID(int(unit->GetID()));
        candidate.SetUnitType(UnitTypes(unit->GetType()));
        candidate.SetAuxIntData(unit->health.GetCombat(false));
        m_UnitsForMove.push_back(candidate);
    }
    if (m_UnitsForMove.size()) ExecuteHealMoves();
}

// Linux XP2 RVA 0x2197c00
void Tactical::PlotMakeFormationMoves() {
    m_UnitsForMove.clear();
    auto& game = *m_pPlayer->game;
    auto& roster = *m_pPlayer->EditUnits();
    for (const auto id : m_CurrentTurnUnits) {
        const auto* unit = roster.FindByID(id);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        const auto* plot = unit->GetPlot(*game.map);
        const auto& moving = roster.movement.units.at(id);
        if (!plot || !Simulation::Fortify::IsCombat(moving) || unit->military_formation == 2) continue;
        const auto rank = unit->military_formation == 0 ? 1 : 2;
        const auto& training = game.commands->worlds.formation->military(m_pPlayer->id).training;
        if (!training.CanFormMilitaryFormation(moving.GetDomain(), rank, nullptr)) continue;

        const auto layer = unit->GetLocationLayer(game.grants->occupants);
        IDType partner = UINT32_MAX;
        // The ring visitor at 0x21a13d0 keeps the first match, even if CanStart later rejects it.
        game.map->IterateRing(plot, 1, [&](const auto* neighbor) {
            for (const auto& key : game.grants->occupants.GetUnits(neighbor->GetLocation(), layer)) {
                const auto* other = Planning::targetUnit(*game.grants, {key.GetOwner(), key.GetID(), GameCore::Player::ComponentID::UNIT});
                if (other && partner == UINT32_MAX && other->GetOwner() == unit->GetOwner() &&
                    other->GetType() == unit->GetType() && other->military_formation == 0)
                    partner = other->GetID();
            }
        });
        if (partner == UINT32_MAX) continue;
        TacticalUnit candidate;
        candidate.SetID(int(id));
        candidate.SetUnitType(UnitTypes(unit->GetType()));
        candidate.SetAuxIntData(int(partner));
        m_UnitsForMove.push_back(candidate);
    }
    if (!m_UnitsForMove.empty()) ExecuteMakeFormationMoves();
}

// Linux XP2 RVA 0x2197f40
void Tactical::PlotPillageMoves(GameCore::AI::AiTargetType targetType) {
    m_UnitsForMove.clear();
    for (const auto& target : m_pPlayer->GetTargets()) {
        if (target.TargetType != targetType) continue;
        const auto* map = m_pPlayer->game->map_instance;
        const auto* plot = map->BorrowPlot(map->grid.GetPlotIndex(target.Location));
        if (FindUnitsInStrikingDistance(plot, 1, false, false, m_zombieType)) ExecutePillage(target);
    }
}

// Linux XP2 RVA 0x2198100
void Tactical::PlotPlunderTrader() {
    m_UnitsForMove.clear();
    const auto& targets = m_pPlayer->GetTargets();
    const auto trader = targets.resolve("TARGET_TRADER");
    for (const auto& target : targets) {
        if (target.TargetType != trader) continue;
        const auto* map = m_pPlayer->game->map_instance;
        const auto* plot = map->BorrowPlot(map->grid.GetPlotIndex(target.Location));
        if (FindUnitsInStrikingDistance(plot, 1, false, false, UnitAITypes{-1})) ExecutePlunder(target);
    }
}

// Linux XP2 RVA 0x21982e0
void Tactical::PlotPromotionMoves() {
    m_UnitsForMove.clear();
    for (const auto id : m_CurrentTurnUnits) {
        auto* unit = m_pPlayer->EditUnits()->FindByID(id);
        if (!unit || unit->operations.IsDelayedDeath() || !m_pPlayer->game->grants->GetExperience(*unit).can_promote)
            continue;
        TacticalUnit candidate;
        candidate.SetID(int(unit->GetID()));
        candidate.SetUnitType(UnitTypes(unit->GetType()));
        candidate.SetAuxIntData(unit->health.GetCombat(false));
        m_UnitsForMove.push_back(candidate);
    }
    if (m_UnitsForMove.size()) ExecutePromotions();
}

// Linux XP2 RVA 0x21984a0
void Tactical::PlotMoveToSafety() {
    m_UnitsForMove.clear();
    auto& game = *m_pPlayer->game;
    for (const auto id : m_CurrentTurnUnits) {
        auto* unit = m_pPlayer->EditUnits()->FindByID(id);
        if (!unit || unit->HasProcessedTurn() || unit->operations.IsDelayedDeath()) continue;
        const auto* plot = unit->GetPlot(*game.map);
        if (!plot) continue;
        const int danger = m_pPlayer->GetInfluenceMap().GetInfluence(plot->GetIndex(*game.map));
        if (danger <= 0) continue;
        const auto& moving = m_pPlayer->GetUnits()->movement.units.at(id);
        if (Simulation::Fortify::IsCombat(moving) && !moving.IsEmbarked()) {
            const bool barbarian = unit->IsBarbarian(game);
            if (unit->health.damage > 0) {
                if (!barbarian || moving.GetDomain() != 0) {
                    if (int(unsigned(unit->health.damage) * 2u) < unit->health.max_damage) continue;
                    if (auto* planner = unit->GetAiPlanner(); planner && planner->HasPotentialKill()) continue;
                }
            } else {
                if (barbarian) continue;
                const int strength = std::max(unit->health.GetCombat(false), moving.ranged_combat);
                if (danger <= int(unsigned(strength) + 20u)) continue;
            }
        }
        TacticalUnit candidate;
        candidate.SetID(int(unit->GetID()));
        candidate.SetUnitType(UnitTypes(unit->GetType()));
        candidate.SetAuxIntData(unit->health.GetCombat(false));
        m_UnitsForMove.push_back(candidate);
    }
    ExecuteMovesToSafety();
}

// XP2 pending 0x21987b0
void Tactical::PlotWanderMoves() {
    /* XP2 assembly
    0x21987b0: push   rbp
    0x21987b1: push   r15
    0x21987b3: push   r14
    0x21987b5: push   r13
    0x21987b7: push   r12
    0x21987b9: push   rbx
    0x21987ba: sub    rsp,0xb8
    0x21987c1: mov    rbp,rdi
    0x21987c4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21987c9: mov    rbx,rax
    0x21987cc: mov    rdi,QWORD PTR [rbp+0xa0]
    0x21987d3: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x21987d8: mov    r12,rax
    0x21987db: mov    rdi,rbx
    0x21987de: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x21987e3: mov    rdi,rax
    0x21987e6: call   1e0c1c0 <GameCore::Map::Improvement::Builder::GetBarbarianCampImprovement() const@plt>
    0x21987eb: mov    rdi,QWORD PTR [rbp+0xa0]
    0x21987f2: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x21987f7: mov    QWORD PTR [rsp+0x40],rax
    0x21987fc: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2198803: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2198808: mov    edi,eax
    0x219880a: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x219880f: mov    QWORD PTR [rsp+0x38],rax
    0x2198814: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2198819: mov    rdx,QWORD PTR [rip+0x1983e28]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x2198820: lea    rdi,[rsp+0x80]
    0x2198828: xor    ecx,ecx
    0x219882a: mov    rsi,rax
    0x219882d: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x2198832: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2198837: mov    rcx,QWORD PTR [rax]
    0x219883a: mov    esi,0xa5819a7c
    0x219883f: mov    rdi,rax
    0x2198842: call   QWORD PTR [rcx+0x48]
    0x2198845: mov    QWORD PTR [rsp+0x10],rax
    0x219884a: mov    QWORD PTR [rsp+0x30],rbp
    0x219884f: lea    rbp,[rbp+0x168]
    0x2198856: mov    rdi,rbp
    0x2198859: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219885e: mov    r15,rax
    0x2198861: mov    rdi,rbp
    0x2198864: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2198869: cmp    r15,rax
    0x219886c: je     2198b85
    0x2198872: lea    r14,[rsp+0x48]
    0x2198877: mov    QWORD PTR [rsp+0x28],r12
    0x219887c: mov    QWORD PTR [rsp+0x20],rbp
    0x2198881: jmp    2198980
    0x2198886: mov    edx,DWORD PTR [rsp+0xc]
    0x219888a: jmp    219894f
    0x219888f: nop
    0x2198890: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2198895: mov    rcx,QWORD PTR [rax]
    0x2198898: mov    rdi,rax
    0x219889b: call   QWORD PTR [rcx+0xc0]
    0x21988a1: mov    rdi,rax
    0x21988a4: mov    rsi,r14
    0x21988a7: mov    edx,ebp
    0x21988a9: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x21988ae: mov    r12,rax
    0x21988b1: mov    rax,QWORD PTR [rsp+0x30]
    0x21988b6: mov    rdi,QWORD PTR [rax+0xa0]
    0x21988bd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21988c2: mov    edi,eax
    0x21988c4: mov    rsi,r12
    0x21988c7: call   1ecf1c0 <GameCore::Unit::Placement::HasVisibleEnemyUnit(GameCore::PlayerTypes, GameCore::Map::ComponentIDFixedVector const&)@plt>
    0x21988cc: test   al,al
    0x21988ce: jne    2198960
    0x21988d4: mov    rdi,r13
    0x21988d7: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x21988dc: xor    edx,edx
    0x21988de: mov    rdi,rax
    0x21988e1: mov    rsi,r12
    0x21988e4: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x21988e9: test   eax,eax
    0x21988eb: jne    2198960
    0x21988ed: cmp    DWORD PTR [r14+0x8],0x1
    0x21988f2: jne    2198960
    0x21988f4: mov    rdi,QWORD PTR [rsp+0x40]
    0x21988f9: mov    rsi,r14
    0x21988fc: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x2198901: test   eax,eax
    0x2198903: je     2198920
    0x2198905: mov    rdi,r12
    0x2198908: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x219890d: xor    ecx,ecx
    0x219890f: test   eax,eax
    0x2198911: setne  cl
    0x2198914: lea    eax,[rcx+rcx*2]
    0x2198917: add    eax,0x1
    0x219891a: mov    DWORD PTR [rsp+0xc],eax
    0x219891e: jmp    2198928
    0x2198920: mov    DWORD PTR [rsp+0xc],0x2
    0x2198928: mov    rdi,QWORD PTR [rsp+0x38]
    0x219892d: mov    rsi,r14
    0x2198930: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2198935: test   al,al
    0x2198937: je     2198949
    0x2198939: mov    rdi,r12
    0x219893c: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x2198941: test   eax,eax
    0x2198943: je     2198886
    0x2198949: mov    edx,DWORD PTR [rsp+0xc]
    0x219894d: add    edx,edx
    0x219894f: lea    rdi,[rsp+0x48]
    0x2198954: mov    rsi,r14
    0x2198957: call   1edb3f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::push_back(GameCore::PlotCoord const&, int)@plt>
    0x219895c: nop    DWORD PTR [rax+0x0]
    0x2198960: add    r14,0x10
    0x2198964: cmp    rbx,r14
    0x2198967: jne    2198890
    0x219896d: jmp    2198a01
    0x2198972: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2198980: mov    esi,DWORD PTR [r15]
    0x2198983: mov    rdi,r12
    0x2198986: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219898b: mov    r13,rax
    0x219898e: test   r13,r13
    0x2198991: je     2198b70
    0x2198997: mov    rdi,r13
    0x219899a: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x219899f: cmp    eax,0x3
    0x21989a2: jl     2198b70
    0x21989a8: mov    rdi,r13
    0x21989ab: call   1e07700 <GameCore::Unit::IInstance::HasProcessedTurn() const@plt>
    0x21989b0: test   al,al
    0x21989b2: jne    2198b70
    0x21989b8: mov    rdi,r14
    0x21989bb: call   1edf780 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedVector()@plt>
    0x21989c0: mov    rdi,r13
    0x21989c3: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x21989c8: mov    rbx,rax
    0x21989cb: test   rbx,rbx
    0x21989ce: je     2198b5b
    0x21989d4: mov    rdi,r13
    0x21989d7: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x21989dc: mov    r12d,eax
    0x21989df: mov    rdi,rbx
    0x21989e2: call   1e47e90 <GameCore::AI::Planning::Instance::begin() const@plt>
    0x21989e7: mov    r14,rax
    0x21989ea: mov    rdi,rbx
    0x21989ed: call   1eb6950 <GameCore::AI::Planning::Instance::end() const@plt>
    0x21989f2: mov    rbx,rax
    0x21989f5: cmp    r14,rbx
    0x21989f8: mov    ebp,r12d
    0x21989fb: jne    2198890
    0x2198a01: lea    r14,[rsp+0x48]
    0x2198a06: mov    rdi,r14
    0x2198a09: call   1fab6c0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::size() const@plt>
    0x2198a0e: mov    r12,QWORD PTR [rsp+0x28]
    0x2198a13: mov    rbp,QWORD PTR [rsp+0x20]
    0x2198a18: test   eax,eax
    0x2198a1a: jle    2198b44
    0x2198a20: lea    rdi,[rsp+0x18]
    0x2198a25: mov    rsi,r14
    0x2198a28: lea    rdx,[rsp+0x80]
    0x2198a30: lea    rcx,[rip+0xc91bdd]        # 2e2a614 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x3f4>
    0x2198a37: call   1ee01b0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x2198a3c: lea    rbp,[rsp+0x98]
    0x2198a44: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2198a49: mov    rbx,rax
    0x2198a4c: mov    rax,QWORD PTR [rbx]
    0x2198a4f: mov    r14,QWORD PTR [rax+0x68]
    0x2198a53: mov    esi,DWORD PTR [rsp+0x18]
    0x2198a57: mov    edx,DWORD PTR [rsp+0x1c]
    0x2198a5b: xor    ecx,ecx
    0x2198a5d: mov    rdi,rbp
    0x2198a60: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x2198a65: xor    ecx,ecx
    0x2198a67: mov    rdi,rbx
    0x2198a6a: mov    rsi,r13
    0x2198a6d: mov    rdx,rbp
    0x2198a70: call   r14
    0x2198a73: mov    rdi,rbp
    0x2198a76: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2198a7b: cmp    QWORD PTR [rsp+0x10],0x0
    0x2198a81: je     2198b35
    0x2198a87: mov    rdi,QWORD PTR [rsp+0x10]
    0x2198a8c: mov    rax,QWORD PTR [rdi]
    0x2198a8f: call   QWORD PTR [rax+0x38]
    0x2198a92: test   al,al
    0x2198a94: je     2198b35
    0x2198a9a: mov    rax,QWORD PTR [rsp+0x10]
    0x2198a9f: mov    rax,QWORD PTR [rax]
    0x2198aa2: mov    rbp,QWORD PTR [rax+0x10]
    0x2198aa6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2198aab: mov    rdi,rax
    0x2198aae: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2198ab3: mov    DWORD PTR [rsp+0xc],eax
    0x2198ab7: mov    rax,QWORD PTR [rsp+0x30]
    0x2198abc: mov    rdi,QWORD PTR [rax+0xa0]
    0x2198ac3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2198ac8: mov    r12d,eax
    0x2198acb: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2198ad0: mov    rbx,rax
    0x2198ad3: mov    rdi,r13
    0x2198ad6: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2198adb: mov    rdi,rbx
    0x2198ade: mov    esi,eax
    0x2198ae0: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2198ae5: mov    rdi,rax
    0x2198ae8: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2198aed: mov    r14,rax
    0x2198af0: mov    rdi,r13
    0x2198af3: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2198af8: mov    ebx,eax
    0x2198afa: mov    r10d,DWORD PTR [rsp+0x18]
    0x2198aff: mov    r11d,DWORD PTR [rsp+0x1c]
    0x2198b04: sub    rsp,0x8
    0x2198b08: mov    eax,0x0
    0x2198b0d: mov    rdi,QWORD PTR [rsp+0x18]
    0x2198b12: lea    rsi,[rip+0xc91813]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x2198b19: mov    edx,DWORD PTR [rsp+0x14]
    0x2198b1d: mov    ecx,r12d
    0x2198b20: lea    r8,[rip+0xc61dd0]        # 2dfa8f7 <_fini+0x923>
    0x2198b27: mov    r9,r14
    0x2198b2a: push   r11
    0x2198b2c: push   r10
    0x2198b2e: push   rbx
    0x2198b2f: call   rbp
    0x2198b31: add    rsp,0x20
    0x2198b35: mov    r12,QWORD PTR [rsp+0x28]
    0x2198b3a: lea    r14,[rsp+0x48]
    0x2198b3f: mov    rbp,QWORD PTR [rsp+0x20]
    0x2198b44: mov    rdi,r13
    0x2198b47: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2198b4c: mov    esi,0x1
    0x2198b51: mov    rdi,r13
    0x2198b54: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x2198b59: jmp    2198b5b
    0x2198b5b: mov    rdi,r14
    0x2198b5e: call   1e8e1f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::~WeightedVector()@plt>
    0x2198b63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2198b70: add    r15,0x4
    0x2198b74: mov    rdi,rbp
    0x2198b77: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2198b7c: cmp    r15,rax
    0x2198b7f: jne    2198980
    0x2198b85: add    rsp,0xb8
    0x2198b8c: pop    rbx
    0x2198b8d: pop    r12
    0x2198b8f: pop    r13
    0x2198b91: pop    r14
    0x2198b93: pop    r15
    0x2198b95: pop    rbp
    0x2198b96: ret
    0x2198b97: mov    rbx,rax
    0x2198b9a: lea    rdi,[rsp+0x98]
    0x2198ba2: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2198ba7: jmp    2198bb8
    0x2198ba9: jmp    2198bb5
    0x2198bab: jmp    2198bb5
    0x2198bad: jmp    2198bb5
    0x2198baf: jmp    2198bb5
    0x2198bb1: jmp    2198bb5
    0x2198bb3: jmp    2198bb5
    0x2198bb5: mov    rbx,rax
    0x2198bb8: lea    rdi,[rsp+0x48]
    0x2198bbd: call   1e8e1f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::~WeightedVector()@plt>
    0x2198bc2: mov    rdi,rbx
    0x2198bc5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21987b0);
}

namespace {
unsigned owningCityId(const Simulation::Initialization::Initializer& game, PlotCoord position) {
    const auto& plots = game.map_instance->GetImprovementYields().plots;
    return Simulation::TeleportOperations::GetOwningCity(plots.at(game.map->GetPlotIndex(position))).GetID();
}

void wander(Player::Instance& player, Unit::Instance& unit, PlotCoord center, bool camp) {
    auto& game = *player.game;
    auto& state = *game.commands->worlds.formation;
    auto& orders = state.operations(unit);
    const auto city = camp ? owningCityId(game, center) : UINT32_MAX;
    Utilities::WeightedVector<PlotCoord, 1> choices;
    const auto* planner = unit.GetAiPlanner();
    if (camp && !planner) throw std::logic_error("camp wander needs the unit's active planner");
    if (planner) {
        if (!orders.moves || !orders.moves->placement_rules)
            throw std::logic_error("wander needs live placement rules");
        const auto layer = unit.GetLocationLayer(game.grants->occupants);
        const auto& rules = *orders.moves->placement_rules;
        for (const auto& move : *planner) {
            const auto position = move.ReachablePosition;
            const auto inRange = [&] {
                return move.NumTurns == 1 && game.map->GetPlotDistance(center, position) <= 5;
            };
            if (!camp && !inRange()) continue;
            const auto occupants = rules.occupants(position, layer);
            if (rules.HasVisibleEnemyUnit(player.GetID(), occupants) ||
                rules.GetFriendlyUnitsOfTypeCount(occupants, false)) continue;
            if (camp && !inRange()) continue;
            if (city != UINT32_MAX && owningCityId(game, position) != city) continue;
            int weight = 1 + (player.GetInfluenceMap().GetInfluence(position) == 0);
            const bool occupied = !camp && !occupants.empty();
            if (occupied) weight += 3;
            if (!game.visibility->GetVisibility(player.GetID()).IsRevealed(position) || occupied) weight *= 2;
            choices.push_back(position, weight);
        }
    }
    if (choices.size()) {
        // 0x213d080 draws uniformly by insertion index, even for a singleton.
        const auto target = choices.ChooseAtRandom(
            [&game](std::uint16_t n, const char*) { return game.GetRandNum(n); }, "Random Direction");
        orders.Add(Unit::Operations::MoveTo::MakeRequest(orders.context, target.x, target.y, 0));
    } else if (camp) {
        orders.Add(Unit::Operations::MoveTo::MakeRequest(orders.context, center.x, center.y, 0x1000));
    } else if (const auto* alternate = game.grants->FindAlternateLocation(unit, center, 3, false)) {
        const auto target = alternate->location;
        orders.Add(Unit::Operations::MoveTo::MakeRequest(orders.context, target.x, target.y, 0x1000));
    } else {
        orders.Add(Unit::Operations::Fortify::MakeRequest(orders.context));
    }
    // Neither order acceptance nor actual displacement affects this handoff.
    state.lifetime.FinishMoves(unit);
    player.roster->manager.SetProcessedTurn(unit.GetID(), true);
}
} // namespace

// Linux XP2 RVA 0x2198bd0
void Tactical::PlotWanderNearCampMoves() {
    auto& roster = *m_pPlayer->EditUnits();
    for (const auto id : m_CurrentTurnUnits) {
        auto* unit = roster.FindByID(id);
        if (!unit || unit->ai_type < 3 || unit->GetBarbarianTribeIndex() < 0 ||
            roster.movement.units.at(id).GetMovesRemaining() <= 0) continue;
        const auto center = m_pPlayer->GetSignals().request_camp_location.Dispatch(
            PlayerTypes(m_pPlayer->GetID()), unit->GetBarbarianTribeIndex());
        if (center.IsValid()) wander(*m_pPlayer, *unit, center, true);
    }
}

// Linux XP2 RVA 0x21991a0
void Tactical::PlotWanderNearCityMoves() {
    // 0x2199393 skips the assigned city and DesiresGarrison for non-majors.
    // Leave major orders external even when called outside DoTurn.
    if (!tacticalOwner(*m_pPlayer)) return;
    const auto* cities = m_pPlayer->GetCities();
    if (!cities || cities->GetList().empty()) return;
    const auto& center = cities->Begin()->second.GetLocation();
    auto& roster = *m_pPlayer->EditUnits();
    for (const auto id : m_CurrentTurnUnits) {
        auto* unit = roster.FindByID(id);
        // Find resolves the low-word slot. Movement belongs to its live generation.
        if (!unit || unit->ai_type < 2 || roster.movement.units.at(unit->GetID()).GetMovesRemaining() <= 0) continue;
        wander(*m_pPlayer, *unit, center, false);
    }
}

// XP2 pending 0x21998f0
void Tactical::PlotAttackDistrictMoves() {
    /* XP2 assembly
    0x21998f0: push   rbp
    0x21998f1: push   r15
    0x21998f3: push   r14
    0x21998f5: push   r13
    0x21998f7: push   r12
    0x21998f9: push   rbx
    0x21998fa: sub    rsp,0xa8
    0x2199901: mov    r15,rdi
    0x2199904: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2199909: mov    rcx,QWORD PTR [rax]
    0x219990c: mov    esi,0xa5819a7c
    0x2199911: mov    rdi,rax
    0x2199914: call   QWORD PTR [rcx+0x48]
    0x2199917: mov    QWORD PTR [rsp+0x8],rax
    0x219991c: mov    rdi,QWORD PTR [r15+0xa0]
    0x2199923: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2199928: mov    rdi,rax
    0x219992b: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x2199930: mov    r13,rax
    0x2199933: mov    rdi,QWORD PTR [r15+0xa0]
    0x219993a: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x219993f: mov    rdi,rax
    0x2199942: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2199947: cmp    r13,rax
    0x219994a: je     2199c91
    0x2199950: lea    rbx,[r15+0x198]
    0x2199957: mov    rbp,QWORD PTR [rip+0x197a7ba]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x219995e: mov    QWORD PTR [rsp+0x40],rbx
    0x2199963: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2199970: mov    eax,DWORD PTR [r13+0x0]
    0x2199974: cmp    eax,DWORD PTR [rbp+0x0]
    0x2199977: jne    2199c70
    0x219997d: lea    rdi,[r13+0x10]
    0x2199981: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x2199986: mov    r14,rax
    0x2199989: test   r14,r14
    0x219998c: je     2199c70
    0x2199992: mov    rdi,r14
    0x2199995: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x219999a: mov    edx,0x2
    0x219999f: mov    ecx,0x1
    0x21999a4: mov    r8d,0x1
    0x21999aa: mov    r9d,0xffffffff
    0x21999b0: mov    rdi,r15
    0x21999b3: mov    rsi,rax
    0x21999b6: call   1e9a350 <GameCore::AI::Tactical::FindUnitsInStrikingDistance(GameCore::Map::Plot::Instance const*, int, bool, bool, GameCore::UnitAITypes)@plt>
    0x21999bb: test   al,al
    0x21999bd: je     2199c70
    0x21999c3: lea    rbp,[rsp+0x60]
    0x21999c8: mov    rdi,rbp
    0x21999cb: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21999d0: mov    rdi,rbx
    0x21999d3: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21999d8: mov    esi,eax
    0x21999da: mov    rdi,rbp
    0x21999dd: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x21999e2: mov    rdi,rbx
    0x21999e5: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21999ea: mov    rbp,rax
    0x21999ed: mov    rdi,rbx
    0x21999f0: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21999f5: mov    r12,rax
    0x21999f8: cmp    rbp,r12
    0x21999fb: je     2199a44
    0x21999fd: nop    DWORD PTR [rax]
    0x2199a00: mov    rdi,QWORD PTR [r15+0xa0]
    0x2199a07: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2199a0c: mov    rbx,rax
    0x2199a0f: mov    rdi,rbp
    0x2199a12: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x2199a17: mov    rdi,rbx
    0x2199a1a: mov    esi,eax
    0x2199a1c: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2199a21: mov    QWORD PTR [rsp+0x88],rax
    0x2199a29: lea    rdi,[rsp+0x60]
    0x2199a2e: lea    rsi,[rsp+0x88]
    0x2199a36: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x2199a3b: add    rbp,0x30
    0x2199a3f: cmp    r12,rbp
    0x2199a42: jne    2199a00
    0x2199a44: lea    rdi,[rsp+0x48]
    0x2199a49: call   1ea6d30 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2199a4e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2199a53: mov    rbx,rax
    0x2199a56: mov    rdi,r14
    0x2199a59: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2199a5e: mov    rbp,rax
    0x2199a61: mov    rdi,QWORD PTR [r15+0xa0]
    0x2199a68: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2199a6d: mov    rdi,rax
    0x2199a70: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x2199a75: mov    r12,rax
    0x2199a78: mov    QWORD PTR [rsp+0x78],rbx
    0x2199a7d: lea    rdi,[rsp+0x80]
    0x2199a85: mov    rsi,rbp
    0x2199a88: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2199a8d: lea    rbx,[rsp+0x88]
    0x2199a95: mov    rdi,rbx
    0x2199a98: mov    rsi,r12
    0x2199a9b: lea    rdx,[rsp+0x78]
    0x2199aa0: call   219f040 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::Tactical::PlotAttackDistrictMoves()::$_2>(GameCore::AI::Tactical::PlotAttackDistrictMoves()::$_2) const>
    0x2199aa5: xor    r8d,r8d
    0x2199aa8: mov    r9d,0x1
    0x2199aae: lea    rsi,[rsp+0x60]
    0x2199ab3: mov    rdx,rbx
    0x2199ab6: lea    rcx,[rsp+0x48]
    0x2199abb: call   1e06a70 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)@plt>
    0x2199ac0: mov    rdi,rbx
    0x2199ac3: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x2199ac8: cmp    QWORD PTR [rsp+0x8],0x0
    0x2199ace: je     2199c34
    0x2199ad4: mov    rdi,QWORD PTR [rsp+0x8]
    0x2199ad9: mov    rax,QWORD PTR [rdi]
    0x2199adc: call   QWORD PTR [rax+0x38]
    0x2199adf: test   al,al
    0x2199ae1: je     2199c34
    0x2199ae7: lea    rbx,[rsp+0x48]
    0x2199aec: mov    rdi,rbx
    0x2199aef: call   1fb3b60 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2199af4: mov    r12,rax
    0x2199af7: mov    rdi,rbx
    0x2199afa: call   1e141a0 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2199aff: mov    QWORD PTR [rsp+0x38],rax
    0x2199b04: cmp    r12,rax
    0x2199b07: je     2199c34
    0x2199b0d: cmp    DWORD PTR [r12+0x2c],0x0
    0x2199b13: js     2199c25
    0x2199b19: mov    rdi,QWORD PTR [r15+0xa0]
    0x2199b20: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2199b25: mov    rbx,rax
    0x2199b28: mov    rdi,r12
    0x2199b2b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2199b30: mov    rdi,rbx
    0x2199b33: mov    esi,eax
    0x2199b35: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2199b3a: mov    rbp,rax
    0x2199b3d: mov    rax,QWORD PTR [rsp+0x8]
    0x2199b42: mov    rax,QWORD PTR [rax]
    0x2199b45: mov    rax,QWORD PTR [rax+0x10]
    0x2199b49: mov    QWORD PTR [rsp+0x30],rax
    0x2199b4e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2199b53: mov    rdi,rax
    0x2199b56: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2199b5b: mov    DWORD PTR [rsp+0x14],eax
    0x2199b5f: mov    rdi,QWORD PTR [r15+0xa0]
    0x2199b66: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2199b6b: mov    DWORD PTR [rsp+0x10],eax
    0x2199b6f: mov    rdi,QWORD PTR [rip+0x197a5a2]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x2199b76: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x2199b7b: mov    QWORD PTR [rsp+0x28],rax
    0x2199b80: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2199b85: mov    rbx,rax
    0x2199b88: mov    rdi,r14
    0x2199b8b: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2199b90: mov    rdi,rbx
    0x2199b93: mov    esi,eax
    0x2199b95: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2199b9a: mov    rdi,rax
    0x2199b9d: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x2199ba2: mov    QWORD PTR [rsp+0x20],rax
    0x2199ba7: mov    rdi,r14
    0x2199baa: call   1fb96d0 <GameCore::District::Instance::GetID() const@plt>
    0x2199baf: mov    QWORD PTR [rsp+0x18],rax
    0x2199bb4: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2199bb9: mov    rbx,rax
    0x2199bbc: mov    rdi,rbp
    0x2199bbf: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2199bc4: mov    rdi,rbx
    0x2199bc7: mov    esi,eax
    0x2199bc9: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2199bce: mov    rdi,rax
    0x2199bd1: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2199bd6: mov    rbx,rax
    0x2199bd9: mov    rdi,rbp
    0x2199bdc: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2199be1: mov    ebp,eax
    0x2199be3: mov    r10d,DWORD PTR [r12+0x20]
    0x2199be8: sub    rsp,0x8
    0x2199bec: mov    eax,0x0
    0x2199bf1: mov    rdi,QWORD PTR [rsp+0x10]
    0x2199bf6: lea    rsi,[rip+0xc95daf]        # 2e2f9ac <typeinfo name for GameCore::AI::SiteEvaluationJob+0xfc>
    0x2199bfd: mov    edx,DWORD PTR [rsp+0x1c]
    0x2199c01: mov    ecx,DWORD PTR [rsp+0x18]
    0x2199c05: lea    r8,[rip+0xc95dd6]        # 2e2f9e2 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x132>
    0x2199c0c: mov    r9,QWORD PTR [rsp+0x30]
    0x2199c11: push   r10
    0x2199c13: push   rbp
    0x2199c14: push   rbx
    0x2199c15: push   QWORD PTR [rsp+0x38]
    0x2199c19: push   QWORD PTR [rsp+0x48]
    0x2199c1d: call   QWORD PTR [rsp+0x60]
    0x2199c21: add    rsp,0x30
    0x2199c25: add    r12,0x38
    0x2199c29: cmp    QWORD PTR [rsp+0x38],r12
    0x2199c2e: jne    2199b0d
    0x2199c34: mov    rdi,r15
    0x2199c37: lea    rsi,[rsp+0x48]
    0x2199c3c: call   1e8d030 <GameCore::AI::Tactical::ExecuteAttack(Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2199c41: lea    rdi,[rsp+0x48]
    0x2199c46: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2199c4b: lea    rdi,[rsp+0x60]
    0x2199c50: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2199c55: mov    rbx,QWORD PTR [rsp+0x40]
    0x2199c5a: mov    rbp,QWORD PTR [rip+0x197a4b7]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x2199c61: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2199c70: add    r13,0x28
    0x2199c74: mov    rdi,QWORD PTR [r15+0xa0]
    0x2199c7b: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2199c80: mov    rdi,rax
    0x2199c83: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2199c88: cmp    r13,rax
    0x2199c8b: jne    2199970
    0x2199c91: add    rsp,0xa8
    0x2199c98: pop    rbx
    0x2199c99: pop    r12
    0x2199c9b: pop    r13
    0x2199c9d: pop    r14
    0x2199c9f: pop    r15
    0x2199ca1: pop    rbp
    0x2199ca2: ret
    0x2199ca3: mov    rbx,rax
    0x2199ca6: lea    rdi,[rsp+0x88]
    0x2199cae: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x2199cb3: jmp    2199cc2
    0x2199cb5: jmp    2199cbf
    0x2199cb7: jmp    2199cbf
    0x2199cb9: jmp    2199cce
    0x2199cbb: jmp    2199cce
    0x2199cbd: jmp    2199cbf
    0x2199cbf: mov    rbx,rax
    0x2199cc2: lea    rdi,[rsp+0x48]
    0x2199cc7: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2199ccc: jmp    2199cd1
    0x2199cce: mov    rbx,rax
    0x2199cd1: lea    rdi,[rsp+0x60]
    0x2199cd6: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2199cdb: mov    rdi,rbx
    0x2199cde: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21998f0);
}

// XP2 pending 0x2199cf0
void Tactical::PlotAirAssaultMoves() {
    /* XP2 assembly
    0x2199cf0: push   rbp
    0x2199cf1: push   r15
    0x2199cf3: push   r14
    0x2199cf5: push   r13
    0x2199cf7: push   r12
    0x2199cf9: push   rbx
    0x2199cfa: sub    rsp,0x78
    0x2199cfe: mov    rbx,rdi
    0x2199d01: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2199d08: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2199d0d: mov    r14,rax
    0x2199d10: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2199d17: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2199d1c: mov    QWORD PTR [rsp+0x48],rax
    0x2199d21: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2199d26: mov    QWORD PTR [rsp+0x50],rax
    0x2199d2b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2199d30: mov    rcx,QWORD PTR [rax]
    0x2199d33: mov    esi,0xa5819a7c
    0x2199d38: mov    rdi,rax
    0x2199d3b: call   QWORD PTR [rcx+0x48]
    0x2199d3e: mov    QWORD PTR [rsp+0x28],rax
    0x2199d43: mov    QWORD PTR [rsp+0x40],rbx
    0x2199d48: lea    rbx,[rbx+0x168]
    0x2199d4f: mov    rdi,rbx
    0x2199d52: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2199d57: mov    rbp,rax
    0x2199d5a: mov    rdi,rbx
    0x2199d5d: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2199d62: mov    r13,rax
    0x2199d65: cmp    rbp,r13
    0x2199d68: je     219a1ad
    0x2199d6e: lea    r12,[rsp+0x20]
    0x2199d73: lea    rbx,[rsp+0x58]
    0x2199d78: mov    QWORD PTR [rsp+0x38],r14
    0x2199d7d: mov    QWORD PTR [rsp+0x30],r13
    0x2199d82: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2199d90: mov    esi,DWORD PTR [rbp+0x0]
    0x2199d93: mov    rdi,r14
    0x2199d96: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2199d9b: mov    r15,rax
    0x2199d9e: test   r15,r15
    0x2199da1: je     219a1a0
    0x2199da7: mov    rdi,r15
    0x2199daa: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2199daf: test   al,al
    0x2199db1: jne    219a1a0
    0x2199db7: mov    rdi,r12
    0x2199dba: mov    rsi,r15
    0x2199dbd: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x2199dc2: xor    esi,esi
    0x2199dc4: mov    rdi,rbx
    0x2199dc7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2199dcc: mov    rdi,r12
    0x2199dcf: mov    rsi,rbx
    0x2199dd2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2199dd7: test   al,al
    0x2199dd9: je     219a1a0
    0x2199ddf: mov    rdi,r15
    0x2199de2: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2199de7: cmp    eax,0x1
    0x2199dea: jne    219a1a0
    0x2199df0: lea    rdi,[rsp+0x18]
    0x2199df5: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2199dfa: mov    rbx,QWORD PTR [rsp+0x48]
    0x2199dff: mov    rdi,rbx
    0x2199e02: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x2199e07: mov    r14,rax
    0x2199e0a: mov    rdi,rbx
    0x2199e0d: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2199e12: mov    r12,rax
    0x2199e15: cmp    r14,r12
    0x2199e18: je     219a049
    0x2199e1e: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2199e26: mov    DWORD PTR [rsp+0x10],0x0
    0x2199e2e: jmp    219a010
    0x2199e33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2199e40: mov    eax,DWORD PTR [r14]
    0x2199e43: mov    rcx,QWORD PTR [rip+0x197a2ce]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x2199e4a: cmp    eax,DWORD PTR [rcx]
    0x2199e4c: je     2199eb0
    0x2199e4e: mov    rcx,QWORD PTR [rip+0x1970f13]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x2199e55: cmp    eax,DWORD PTR [rcx]
    0x2199e57: je     2199eb0
    0x2199e59: mov    rcx,QWORD PTR [rip+0x196cb48]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x2199e60: cmp    eax,DWORD PTR [rcx]
    0x2199e62: jne    2199ef2
    0x2199e68: cmp    BYTE PTR [r14+0x22],0x0
    0x2199e6d: je     219a040
    0x2199e73: cmp    DWORD PTR [rsp+0x10],0x3
    0x2199e78: jge    2199fc6
    0x2199e7e: mov    rdi,r15
    0x2199e81: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2199e86: mov    ebx,eax
    0x2199e88: mov    rdi,r15
    0x2199e8b: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2199e90: cmp    ebx,eax
    0x2199e92: jle    219a040
    0x2199e98: mov    rax,QWORD PTR [r14+0x4]
    0x2199e9c: mov    QWORD PTR [rsp+0x18],rax
    0x2199ea1: mov    DWORD PTR [rsp+0x10],0x3
    0x2199ea9: jmp    2199fbc
    0x2199eae: xchg   ax,ax
    0x2199eb0: cmp    BYTE PTR [r14+0x22],0x0
    0x2199eb5: je     219a040
    0x2199ebb: cmp    DWORD PTR [rsp+0x10],0x4
    0x2199ec0: jge    2199f38
    0x2199ec2: mov    rdi,r15
    0x2199ec5: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2199eca: mov    ebx,eax
    0x2199ecc: mov    rdi,r15
    0x2199ecf: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2199ed4: cmp    ebx,eax
    0x2199ed6: jle    219a040
    0x2199edc: mov    rax,QWORD PTR [r14+0x4]
    0x2199ee0: mov    QWORD PTR [rsp+0x18],rax
    0x2199ee5: mov    DWORD PTR [rsp+0x10],0x4
    0x2199eed: jmp    2199fbc
    0x2199ef2: mov    rcx,QWORD PTR [rip+0x197a6d7]        # 3b145d0 <GameCore::AI::TARGET_AIR_UNIT-0xec308>
    0x2199ef9: cmp    eax,DWORD PTR [rcx]
    0x2199efb: jne    2199f61
    0x2199efd: cmp    DWORD PTR [rsp+0x10],0x2
    0x2199f02: jge    2199fe8
    0x2199f08: mov    rdi,r15
    0x2199f0b: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2199f10: mov    ebx,eax
    0x2199f12: mov    rdi,r15
    0x2199f15: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2199f1a: cmp    ebx,eax
    0x2199f1c: jg     219a040
    0x2199f22: mov    rax,QWORD PTR [r14+0x4]
    0x2199f26: mov    QWORD PTR [rsp+0x18],rax
    0x2199f2b: mov    DWORD PTR [rsp+0x10],0x2
    0x2199f33: jmp    2199fbc
    0x2199f38: jne    219a040
    0x2199f3e: cmp    DWORD PTR [rsp+0xc],0x0
    0x2199f43: js     2199ec2
    0x2199f49: cmp    DWORD PTR [rsp+0xc],r13d
    0x2199f4e: jg     2199ec2
    0x2199f54: mov    DWORD PTR [rsp+0x10],0x4
    0x2199f5c: jmp    219a040
    0x2199f61: mov    rcx,QWORD PTR [rip+0x1986110]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x2199f68: cmp    eax,DWORD PTR [rcx]
    0x2199f6a: jl     219a040
    0x2199f70: mov    rcx,QWORD PTR [rip+0x196c3d1]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x2199f77: cmp    eax,DWORD PTR [rcx]
    0x2199f79: jg     219a040
    0x2199f7f: cmp    DWORD PTR [rsp+0x10],0x0
    0x2199f84: jle    2199fab
    0x2199f86: cmp    DWORD PTR [rsp+0x10],0x1
    0x2199f8b: jne    219a040
    0x2199f91: cmp    DWORD PTR [rsp+0xc],0x0
    0x2199f96: js     2199fab
    0x2199f98: mov    DWORD PTR [rsp+0x10],0x1
    0x2199fa0: cmp    DWORD PTR [rsp+0xc],r13d
    0x2199fa5: jle    219a040
    0x2199fab: mov    rax,QWORD PTR [r14+0x4]
    0x2199faf: mov    QWORD PTR [rsp+0x18],rax
    0x2199fb4: mov    DWORD PTR [rsp+0x10],0x1
    0x2199fbc: mov    DWORD PTR [rsp+0xc],r13d
    0x2199fc1: jmp    219a040
    0x2199fc6: jne    219a040
    0x2199fc8: cmp    DWORD PTR [rsp+0xc],0x0
    0x2199fcd: js     2199e7e
    0x2199fd3: cmp    DWORD PTR [rsp+0xc],r13d
    0x2199fd8: jg     2199e7e
    0x2199fde: mov    DWORD PTR [rsp+0x10],0x3
    0x2199fe6: jmp    219a040
    0x2199fe8: jne    219a040
    0x2199fea: cmp    DWORD PTR [rsp+0xc],0x0
    0x2199fef: js     2199f08
    0x2199ff5: cmp    DWORD PTR [rsp+0xc],r13d
    0x2199ffa: jg     2199f08
    0x219a000: mov    DWORD PTR [rsp+0x10],0x2
    0x219a008: jmp    219a040
    0x219a00a: nop    WORD PTR [rax+rax*1+0x0]
    0x219a010: lea    rbx,[r14+0x4]
    0x219a014: mov    rdi,r15
    0x219a017: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219a01c: mov    rdi,QWORD PTR [rsp+0x50]
    0x219a021: mov    rsi,rbx
    0x219a024: mov    rdx,rax
    0x219a027: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219a02c: mov    r13d,eax
    0x219a02f: mov    rdi,r15
    0x219a032: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x219a037: cmp    r13d,eax
    0x219a03a: jle    2199e40
    0x219a040: add    r14,0x28
    0x219a044: cmp    r12,r14
    0x219a047: jne    219a010
    0x219a049: lea    rdi,[rsp+0x18]
    0x219a04e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219a053: test   al,al
    0x219a055: mov    r14,QWORD PTR [rsp+0x38]
    0x219a05a: mov    r13,QWORD PTR [rsp+0x30]
    0x219a05f: je     219a17b
    0x219a065: mov    r12,QWORD PTR [rsp+0x28]
    0x219a06a: test   r12,r12
    0x219a06d: je     219a12d
    0x219a073: mov    rax,QWORD PTR [r12]
    0x219a077: mov    rdi,r12
    0x219a07a: call   QWORD PTR [rax+0x38]
    0x219a07d: test   al,al
    0x219a07f: je     219a12d
    0x219a085: mov    rax,QWORD PTR [r12]
    0x219a089: mov    rax,QWORD PTR [rax+0x10]
    0x219a08d: mov    QWORD PTR [rsp+0x10],rax
    0x219a092: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219a097: mov    rdi,rax
    0x219a09a: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x219a09f: mov    r14d,eax
    0x219a0a2: mov    rax,QWORD PTR [rsp+0x40]
    0x219a0a7: mov    rdi,QWORD PTR [rax+0xa0]
    0x219a0ae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219a0b3: mov    r13d,eax
    0x219a0b6: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x219a0bb: mov    rbx,rax
    0x219a0be: mov    rdi,r15
    0x219a0c1: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219a0c6: mov    rdi,rbx
    0x219a0c9: mov    esi,eax
    0x219a0cb: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219a0d0: mov    rdi,rax
    0x219a0d3: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x219a0d8: mov    rbx,rax
    0x219a0db: mov    rdi,r15
    0x219a0de: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219a0e3: mov    r10d,eax
    0x219a0e6: mov    r11d,DWORD PTR [rsp+0x18]
    0x219a0eb: mov    r12d,DWORD PTR [rsp+0x1c]
    0x219a0f0: sub    rsp,0x8
    0x219a0f4: mov    eax,0x0
    0x219a0f9: mov    rdi,QWORD PTR [rsp+0x30]
    0x219a0fe: lea    rsi,[rip+0xc959c0]        # 2e2fac5 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x215>
    0x219a105: mov    edx,r14d
    0x219a108: mov    r14,QWORD PTR [rsp+0x40]
    0x219a10d: mov    ecx,r13d
    0x219a110: mov    r13,QWORD PTR [rsp+0x38]
    0x219a115: lea    r8,[rip+0xc959d8]        # 2e2faf4 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x244>
    0x219a11c: mov    r9,rbx
    0x219a11f: push   r12
    0x219a121: push   r11
    0x219a123: push   r10
    0x219a125: call   QWORD PTR [rsp+0x30]
    0x219a129: add    rsp,0x20
    0x219a12d: lea    rbx,[rsp+0x58]
    0x219a132: mov    rdi,rbx
    0x219a135: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219a13a: lea    rdi,[rsp+0x18]
    0x219a13f: mov    rsi,rbx
    0x219a142: call   1e48210 <GameCore::Unit::Operations::AirAttack::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219a147: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219a14c: mov    r8,QWORD PTR [rax]
    0x219a14f: xor    ecx,ecx
    0x219a151: mov    rdi,rax
    0x219a154: mov    rsi,r15
    0x219a157: mov    rdx,rbx
    0x219a15a: call   QWORD PTR [r8+0x68]
    0x219a15e: mov    rdi,r15
    0x219a161: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219a166: mov    esi,0x1
    0x219a16b: mov    rdi,r15
    0x219a16e: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219a173: mov    rdi,rbx
    0x219a176: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219a17b: mov    rdi,r15
    0x219a17e: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219a183: mov    esi,0x1
    0x219a188: mov    rdi,r15
    0x219a18b: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219a190: lea    r12,[rsp+0x20]
    0x219a195: lea    rbx,[rsp+0x58]
    0x219a19a: nop    WORD PTR [rax+rax*1+0x0]
    0x219a1a0: add    rbp,0x4
    0x219a1a4: cmp    rbp,r13
    0x219a1a7: jne    2199d90
    0x219a1ad: add    rsp,0x78
    0x219a1b1: pop    rbx
    0x219a1b2: pop    r12
    0x219a1b4: pop    r13
    0x219a1b6: pop    r14
    0x219a1b8: pop    r15
    0x219a1ba: pop    rbp
    0x219a1bb: ret
    0x219a1bc: mov    rbx,rax
    0x219a1bf: lea    rdi,[rsp+0x58]
    0x219a1c4: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219a1c9: mov    rdi,rbx
    0x219a1cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2199cf0);
}

// XP2 pending 0x219a1e0
void Tactical::PlotAirDeployMoves() {
    /* XP2 assembly
    0x219a1e0: push   rbp
    0x219a1e1: push   r15
    0x219a1e3: push   r14
    0x219a1e5: push   r13
    0x219a1e7: push   r12
    0x219a1e9: push   rbx
    0x219a1ea: sub    rsp,0xa8
    0x219a1f1: mov    rbx,rdi
    0x219a1f4: mov    rdi,QWORD PTR [rbx+0xa0]
    0x219a1fb: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219a200: mov    r13,rax
    0x219a203: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219a208: mov    QWORD PTR [rsp+0x40],rax
    0x219a20d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x219a212: mov    rcx,QWORD PTR [rax]
    0x219a215: mov    esi,0xa5819a7c
    0x219a21a: mov    rdi,rax
    0x219a21d: call   QWORD PTR [rcx+0x48]
    0x219a220: mov    QWORD PTR [rsp+0x20],rax
    0x219a225: mov    QWORD PTR [rsp+0x30],rbx
    0x219a22a: lea    rbp,[rbx+0x168]
    0x219a231: mov    rdi,rbp
    0x219a234: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219a239: mov    rbx,rax
    0x219a23c: mov    rdi,rbp
    0x219a23f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219a244: mov    r12,rax
    0x219a247: cmp    rbx,r12
    0x219a24a: je     219a4fd
    0x219a250: mov    rbp,rsp
    0x219a253: lea    r15,[rsp+0x50]
    0x219a258: nop    DWORD PTR [rax+rax*1+0x0]
    0x219a260: mov    esi,DWORD PTR [rbx]
    0x219a262: mov    rdi,r13
    0x219a265: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219a26a: mov    r14,rax
    0x219a26d: test   r14,r14
    0x219a270: je     219a4f0
    0x219a276: mov    rdi,r14
    0x219a279: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219a27e: test   al,al
    0x219a280: jne    219a4f0
    0x219a286: mov    rdi,rbp
    0x219a289: mov    rsi,r14
    0x219a28c: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x219a291: xor    esi,esi
    0x219a293: mov    rdi,r15
    0x219a296: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x219a29b: mov    rdi,rbp
    0x219a29e: mov    rsi,r15
    0x219a2a1: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x219a2a6: test   al,al
    0x219a2a8: je     219a4f0
    0x219a2ae: mov    rdi,r14
    0x219a2b1: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x219a2b6: test   eax,eax
    0x219a2b8: jne    219a4f0
    0x219a2be: mov    rdi,r14
    0x219a2c1: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219a2c6: cmp    eax,0x1
    0x219a2c9: jne    219a4f0
    0x219a2cf: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x219a2d4: mov    r15,rax
    0x219a2d7: lea    rdi,[rsp+0x50]
    0x219a2dc: mov    rsi,r14
    0x219a2df: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x219a2e4: mov    rdi,r15
    0x219a2e7: lea    r15,[rsp+0x50]
    0x219a2ec: mov    rbp,rsp
    0x219a2ef: mov    rsi,r15
    0x219a2f2: call   1e96e10 <GameCore::ObjectPairing::Manager::GetParent(GameCore::Player::ComponentID const&) const@plt>
    0x219a2f7: mov    rdi,rax
    0x219a2fa: call   1e1d680 <GameCore::Player::ComponentID::IsInvalid() const@plt>
    0x219a2ff: test   al,al
    0x219a301: jne    219a4f0
    0x219a307: mov    rdi,r14
    0x219a30a: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x219a30f: mov    rdi,rax
    0x219a312: call   1f61e90 <GameCore::Definition::Unit::GetPromotionClass() const@plt>
    0x219a317: mov    rdi,rax
    0x219a31a: lea    rsi,[rip+0xc957df]        # 2e2fb00 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x250>
    0x219a321: call   1fb52f0 <strcmp@plt>
    0x219a326: test   eax,eax
    0x219a328: je     219a4f0
    0x219a32e: mov    rax,QWORD PTR [rsp+0x30]
    0x219a333: mov    rdi,QWORD PTR [rax+0xa0]
    0x219a33a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219a33f: mov    DWORD PTR [rsp+0x18],eax
    0x219a343: lea    rbp,[rsp+0x8]
    0x219a348: mov    rdi,rbp
    0x219a34b: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x219a350: mov    rdi,r14
    0x219a353: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219a358: mov    QWORD PTR [rsp+0x10],rax
    0x219a35d: mov    rdi,r14
    0x219a360: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x219a365: mov    r15d,eax
    0x219a368: lea    rbp,[rsp+0x70]
    0x219a36d: mov    rdi,rbp
    0x219a370: mov    esi,DWORD PTR [rsp+0x18]
    0x219a374: lea    rdx,[rsp+0x8]
    0x219a379: call   21a0930 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::Tactical::PlotAirDeployMoves()::$_4, void>(GameCore::AI::Tactical::PlotAirDeployMoves()::$_4)>
    0x219a37e: mov    rdi,QWORD PTR [rsp+0x40]
    0x219a383: mov    rsi,QWORD PTR [rsp+0x10]
    0x219a388: mov    edx,r15d
    0x219a38b: mov    rcx,rbp
    0x219a38e: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x219a393: mov    rdi,rbp
    0x219a396: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x219a39b: lea    rdi,[rsp+0x8]
    0x219a3a0: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219a3a5: test   al,al
    0x219a3a7: mov    rbp,rsp
    0x219a3aa: lea    r15,[rsp+0x50]
    0x219a3af: je     219a4f0
    0x219a3b5: cmp    QWORD PTR [rsp+0x20],0x0
    0x219a3bb: je     219a487
    0x219a3c1: mov    rdi,QWORD PTR [rsp+0x20]
    0x219a3c6: mov    rax,QWORD PTR [rdi]
    0x219a3c9: call   QWORD PTR [rax+0x38]
    0x219a3cc: test   al,al
    0x219a3ce: je     219a487
    0x219a3d4: mov    rbp,QWORD PTR [rsp+0x20]
    0x219a3d9: mov    rax,QWORD PTR [rbp+0x0]
    0x219a3dd: mov    rax,QWORD PTR [rax+0x10]
    0x219a3e1: mov    QWORD PTR [rsp+0x18],rax
    0x219a3e6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219a3eb: mov    rdi,rax
    0x219a3ee: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x219a3f3: mov    DWORD PTR [rsp+0x10],eax
    0x219a3f7: mov    rax,QWORD PTR [rsp+0x30]
    0x219a3fc: mov    rdi,QWORD PTR [rax+0xa0]
    0x219a403: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219a408: mov    DWORD PTR [rsp+0x2c],eax
    0x219a40c: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x219a411: mov    r15,rax
    0x219a414: mov    rdi,r14
    0x219a417: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219a41c: mov    rdi,r15
    0x219a41f: mov    esi,eax
    0x219a421: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219a426: mov    rdi,rax
    0x219a429: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x219a42e: mov    r15,rax
    0x219a431: mov    rdi,r14
    0x219a434: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219a439: mov    QWORD PTR [rsp+0x38],rax
    0x219a43e: mov    r11d,DWORD PTR [rsp+0x8]
    0x219a443: mov    r10d,DWORD PTR [rsp+0xc]
    0x219a448: sub    rsp,0x8
    0x219a44c: mov    eax,0x0
    0x219a451: mov    rdi,rbp
    0x219a454: lea    rsi,[rip+0xc8fed1]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x219a45b: mov    edx,DWORD PTR [rsp+0x18]
    0x219a45f: mov    ecx,DWORD PTR [rsp+0x34]
    0x219a463: lea    r8,[rip+0xc9568a]        # 2e2faf4 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x244>
    0x219a46a: mov    r9,r15
    0x219a46d: lea    r15,[rsp+0x58]
    0x219a472: lea    rbp,[rsp+0x8]
    0x219a477: push   r10
    0x219a479: push   r11
    0x219a47b: push   QWORD PTR [rsp+0x50]
    0x219a47f: call   QWORD PTR [rsp+0x38]
    0x219a483: add    rsp,0x20
    0x219a487: mov    rdi,r15
    0x219a48a: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219a48f: lea    rax,[rsp+0x48]
    0x219a494: mov    rdi,rax
    0x219a497: lea    rsi,[rsp+0x8]
    0x219a49c: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x219a4a1: lea    rdi,[rsp+0x48]
    0x219a4a6: mov    rsi,r15
    0x219a4a9: call   1e34e50 <GameCore::Unit::Operations::Deploy::MakeRequest(GameCore::PlotCoord, GameCore::Unit::Operations::Request*)@plt>
    0x219a4ae: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219a4b3: mov    r8,QWORD PTR [rax]
    0x219a4b6: xor    ecx,ecx
    0x219a4b8: mov    rdi,rax
    0x219a4bb: mov    rsi,r14
    0x219a4be: mov    rdx,r15
    0x219a4c1: call   QWORD PTR [r8+0x68]
    0x219a4c5: mov    rdi,r14
    0x219a4c8: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219a4cd: mov    esi,0x1
    0x219a4d2: mov    rdi,r14
    0x219a4d5: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219a4da: mov    rdi,r15
    0x219a4dd: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219a4e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219a4f0: add    rbx,0x4
    0x219a4f4: cmp    r12,rbx
    0x219a4f7: jne    219a260
    0x219a4fd: add    rsp,0xa8
    0x219a504: pop    rbx
    0x219a505: pop    r12
    0x219a507: pop    r13
    0x219a509: pop    r14
    0x219a50b: pop    r15
    0x219a50d: pop    rbp
    0x219a50e: ret
    0x219a50f: mov    rbx,rax
    0x219a512: lea    rdi,[rsp+0x70]
    0x219a517: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x219a51c: jmp    219a52b
    0x219a51e: mov    rbx,rax
    0x219a521: lea    rdi,[rsp+0x50]
    0x219a526: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219a52b: mov    rdi,rbx
    0x219a52e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x219a1e0);
}

// XP2 pending 0x219a540
void Tactical::PlotAirRebaseMoves() {
    /* XP2 assembly
    0x219a540: push   rbp
    0x219a541: push   r15
    0x219a543: push   r14
    0x219a545: push   r13
    0x219a547: push   r12
    0x219a549: push   rbx
    0x219a54a: sub    rsp,0xc8
    0x219a551: mov    rbx,rdi
    0x219a554: mov    rdi,QWORD PTR [rbx+0xa0]
    0x219a55b: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219a560: mov    r13,rax
    0x219a563: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219a568: mov    QWORD PTR [rsp+0x48],rax
    0x219a56d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x219a572: mov    rcx,QWORD PTR [rax]
    0x219a575: mov    esi,0xa5819a7c
    0x219a57a: mov    rdi,rax
    0x219a57d: call   QWORD PTR [rcx+0x48]
    0x219a580: mov    QWORD PTR [rsp+0x20],rax
    0x219a585: mov    QWORD PTR [rsp+0x40],rbx
    0x219a58a: lea    rbp,[rbx+0x168]
    0x219a591: mov    rdi,rbp
    0x219a594: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219a599: mov    rbx,rax
    0x219a59c: mov    rdi,rbp
    0x219a59f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219a5a4: mov    rbp,rax
    0x219a5a7: cmp    rbx,rbp
    0x219a5aa: jne    219a5cd
    0x219a5ac: jmp    219ab42
    0x219a5b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219a5c0: add    rbx,0x4
    0x219a5c4: cmp    rbx,rbp
    0x219a5c7: je     219ab42
    0x219a5cd: mov    esi,DWORD PTR [rbx]
    0x219a5cf: mov    rdi,r13
    0x219a5d2: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219a5d7: mov    r15,rax
    0x219a5da: test   r15,r15
    0x219a5dd: je     219a5c0
    0x219a5df: mov    rdi,r15
    0x219a5e2: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219a5e7: test   al,al
    0x219a5e9: jne    219a5c0
    0x219a5eb: mov    rdi,r15
    0x219a5ee: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219a5f3: cmp    eax,0x1
    0x219a5f6: jne    219a5c0
    0x219a5f8: lea    r12,[rsp+0xa0]
    0x219a600: mov    rdi,r12
    0x219a603: mov    rsi,r15
    0x219a606: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x219a60b: xor    esi,esi
    0x219a60d: lea    r14,[rsp+0xa8]
    0x219a615: mov    rdi,r14
    0x219a618: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x219a61d: mov    rdi,r12
    0x219a620: lea    r12,[rsp+0x28]
    0x219a625: mov    rsi,r14
    0x219a628: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x219a62d: test   al,al
    0x219a62f: je     219a5c0
    0x219a631: mov    QWORD PTR [rsp+0x70],rbp
    0x219a636: lea    rdi,[rsp+0x10]
    0x219a63b: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x219a640: mov    rdi,r15
    0x219a643: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x219a648: mov    r14d,eax
    0x219a64b: mov    rdi,r15
    0x219a64e: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x219a653: mov    DWORD PTR [rsp+0x54],eax
    0x219a657: lea    rbp,[rsp+0xa8]
    0x219a65f: mov    rdi,rbp
    0x219a662: call   1e1fb00 <eastl::vector<unsigned int, eastl::allocator>::vector()@plt>
    0x219a667: mov    esi,0x40
    0x219a66c: mov    rdi,rbp
    0x219a66f: call   1f03690 <eastl::vector<unsigned int, eastl::allocator>::reserve(unsigned int)@plt>
    0x219a674: call   1ed6780 <GameCore::Rules::Movement::Get()@plt>
    0x219a679: mov    rbp,rax
    0x219a67c: mov    rdi,r15
    0x219a67f: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219a684: mov    rdi,rbp
    0x219a687: mov    rsi,r15
    0x219a68a: mov    rdx,rax
    0x219a68d: lea    rcx,[rsp+0xa8]
    0x219a695: call   1f1fc70 <GameCore::Rules::Movement::Instance::GetReBaseLocations(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, eastl::vector<unsigned int, eastl::allocator>&)@plt>
    0x219a69a: mov    DWORD PTR [rsp+0x50],r14d
    0x219a69f: lea    rbp,[rsp+0xa8]
    0x219a6a7: mov    rdi,rbp
    0x219a6aa: call   1e275e0 <eastl::vector<unsigned int, eastl::allocator>::begin()@plt>
    0x219a6af: mov    r14,rax
    0x219a6b2: mov    rdi,rbp
    0x219a6b5: call   1ef15f0 <eastl::vector<unsigned int, eastl::allocator>::end()@plt>
    0x219a6ba: mov    QWORD PTR [rsp+0x38],rax
    0x219a6bf: cmp    r14,rax
    0x219a6c2: lea    rbp,[rsp+0x78]
    0x219a6c7: je     219a9bf
    0x219a6cd: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x219a6d5: mov    rdi,QWORD PTR [rsp+0x48]
    0x219a6da: mov    rax,QWORD PTR [rdi]
    0x219a6dd: mov    esi,DWORD PTR [r14]
    0x219a6e0: call   QWORD PTR [rax+0x48]
    0x219a6e3: mov    rcx,QWORD PTR [rax]
    0x219a6e6: mov    QWORD PTR [rsp+0x18],rax
    0x219a6eb: mov    rdi,rax
    0x219a6ee: call   QWORD PTR [rcx+0x38]
    0x219a6f1: mov    rdi,rbp
    0x219a6f4: mov    rsi,rax
    0x219a6f7: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x219a6fc: mov    rdi,rbp
    0x219a6ff: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x219a704: test   al,al
    0x219a706: je     219a9b0
    0x219a70c: mov    rdi,rbp
    0x219a70f: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x219a714: test   rax,rax
    0x219a717: je     219a9b0
    0x219a71d: mov    QWORD PTR [rsp+0x58],rax
    0x219a722: mov    rdi,rax
    0x219a725: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x219a72a: mov    rbp,rax
    0x219a72d: mov    QWORD PTR [rsp+0x30],r13
    0x219a732: mov    rdi,rbp
    0x219a735: call   1eb71e0 <GameCore::City::Districts::begin() const@plt>
    0x219a73a: mov    r13,rax
    0x219a73d: mov    rdi,rbp
    0x219a740: call   1e63320 <GameCore::City::Districts::end() const@plt>
    0x219a745: mov    QWORD PTR [rsp+0x68],r14
    0x219a74a: cmp    r13,rax
    0x219a74d: je     219a807
    0x219a753: mov    DWORD PTR [rsp+0x8],0x0
    0x219a75b: mov    r14,rax
    0x219a75e: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x219a763: mov    rbp,rax
    0x219a766: mov    rdi,QWORD PTR [rsp+0x58]
    0x219a76b: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x219a770: mov    edx,DWORD PTR [r13+0x0]
    0x219a774: mov    ecx,0x3
    0x219a779: mov    rdi,r12
    0x219a77c: mov    esi,eax
    0x219a77e: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x219a783: mov    rdi,rbp
    0x219a786: mov    rsi,r12
    0x219a789: call   1ef8d50 <GameCore::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const@plt>
    0x219a78e: mov    rbp,rax
    0x219a791: mov    rdi,rbp
    0x219a794: call   1e28ea0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin() const@plt>
    0x219a799: mov    r12,rax
    0x219a79c: mov    rdi,rbp
    0x219a79f: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x219a7a4: mov    rbp,rax
    0x219a7a7: cmp    r12,rbp
    0x219a7aa: je     219a7f0
    0x219a7ac: nop    DWORD PTR [rax+0x0]
    0x219a7b0: mov    rdi,r12
    0x219a7b3: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x219a7b8: cmp    eax,0x1
    0x219a7bb: jne    219a7d7
    0x219a7bd: mov    rdi,r12
    0x219a7c0: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x219a7c5: test   rax,rax
    0x219a7c8: je     219a7d7
    0x219a7ca: mov    rdi,rax
    0x219a7cd: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219a7d2: cmp    eax,0x1
    0x219a7d5: je     219a7e2
    0x219a7d7: add    r12,0x8
    0x219a7db: cmp    rbp,r12
    0x219a7de: jne    219a7b0
    0x219a7e0: jmp    219a7f0
    0x219a7e2: mov    al,0x1
    0x219a7e4: mov    DWORD PTR [rsp+0x8],eax
    0x219a7e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x219a7f0: add    r13,0x4
    0x219a7f4: mov    rax,r14
    0x219a7f7: cmp    r13,rax
    0x219a7fa: lea    r12,[rsp+0x28]
    0x219a7ff: jne    219a75b
    0x219a805: jmp    219a80f
    0x219a807: mov    DWORD PTR [rsp+0x8],0x0
    0x219a80f: lea    rdi,[rip+0xc95305]        # 2e2fb1b <typeinfo name for GameCore::AI::SiteEvaluationJob+0x26b>
    0x219a816: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x219a81b: mov    edi,eax
    0x219a81d: call   1e04fc0 <GameCore::Types::GetIndex(GameCore::UnitPromotionClassTypes)@plt>
    0x219a822: mov    ebp,eax
    0x219a824: mov    rax,QWORD PTR [rsp+0x40]
    0x219a829: mov    rdi,QWORD PTR [rax+0xa0]
    0x219a830: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x219a835: mov    rdi,rax
    0x219a838: mov    esi,ebp
    0x219a83a: call   1e6a4c0 <GameCore::Player::Stats::GetNumUnitsOfPromotionClass(GameCore::UnitPromotionClassTypes) const@plt>
    0x219a83f: mov    r13d,eax
    0x219a842: mov    r14,QWORD PTR [rsp+0x68]
    0x219a847: mov    rax,QWORD PTR [rsp+0x40]
    0x219a84c: mov    rdi,QWORD PTR [rax+0xa0]
    0x219a853: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x219a858: mov    rbp,rax
    0x219a85b: mov    rdi,rbp
    0x219a85e: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x219a863: mov    QWORD PTR [rsp+0x28],rax
    0x219a868: mov    rdi,rbp
    0x219a86b: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x219a870: mov    QWORD PTR [rsp+0x60],rax
    0x219a875: mov    rdi,r12
    0x219a878: lea    rsi,[rsp+0x60]
    0x219a87d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x219a882: xor    ebp,ebp
    0x219a884: test   al,al
    0x219a886: je     219a8c6
    0x219a888: xor    ebp,ebp
    0x219a88a: nop    WORD PTR [rax+rax*1+0x0]
    0x219a890: mov    rdi,r12
    0x219a893: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x219a898: mov    rdi,rax
    0x219a89b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x219a8a0: mov    rdi,rax
    0x219a8a3: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x219a8a8: movzx  eax,al
    0x219a8ab: add    ebp,eax
    0x219a8ad: mov    rdi,r12
    0x219a8b0: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x219a8b5: mov    rdi,r12
    0x219a8b8: lea    rsi,[rsp+0x60]
    0x219a8bd: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x219a8c2: test   al,al
    0x219a8c4: jne    219a890
    0x219a8c6: mov    rdi,QWORD PTR [rsp+0x58]
    0x219a8cb: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x219a8d0: mov    rdi,rax
    0x219a8d3: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x219a8d8: test   BYTE PTR [rsp+0x8],0x1
    0x219a8dd: sete   cl
    0x219a8e0: cmp    r13d,ebp
    0x219a8e3: jl     219a924
    0x219a8e5: and    cl,al
    0x219a8e7: je     219a924
    0x219a8e9: mov    rdi,r15
    0x219a8ec: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219a8f1: mov    rcx,QWORD PTR [rax]
    0x219a8f4: mov    rdi,rax
    0x219a8f7: call   QWORD PTR [rcx+0x38]
    0x219a8fa: lea    rdi,[rsp+0x98]
    0x219a902: mov    rsi,rax
    0x219a905: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x219a90a: lea    rdi,[rsp+0x98]
    0x219a912: lea    rsi,[rsp+0x78]
    0x219a917: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x219a91c: test   al,al
    0x219a91e: jne    219ab21
    0x219a924: cmp    DWORD PTR [rsp+0xc],0x0
    0x219a929: js     219a95c
    0x219a92b: mov    ebp,DWORD PTR [r14]
    0x219a92e: mov    rdi,r15
    0x219a931: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219a936: mov    rdi,rax
    0x219a939: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x219a93e: mov    rdi,QWORD PTR [rsp+0x48]
    0x219a943: mov    esi,ebp
    0x219a945: mov    edx,eax
    0x219a947: call   1f6d170 <GameCore::Map::IInstance::GetPlotDistance(int, int) const@plt>
    0x219a94c: cmp    eax,DWORD PTR [rsp+0xc]
    0x219a950: mov    r13,QWORD PTR [rsp+0x30]
    0x219a955: lea    rbp,[rsp+0x78]
    0x219a95a: jge    219a9b0
    0x219a95c: mov    rdi,r12
    0x219a95f: mov    rsi,QWORD PTR [rsp+0x18]
    0x219a964: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219a969: mov    rax,QWORD PTR [rsp+0x28]
    0x219a96e: mov    QWORD PTR [rsp+0x10],rax
    0x219a973: mov    ebp,DWORD PTR [r14]
    0x219a976: mov    rdi,r15
    0x219a979: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219a97e: mov    rdi,rax
    0x219a981: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x219a986: mov    rdi,QWORD PTR [rsp+0x48]
    0x219a98b: mov    esi,ebp
    0x219a98d: mov    edx,eax
    0x219a98f: call   1f6d170 <GameCore::Map::IInstance::GetPlotDistance(int, int) const@plt>
    0x219a994: mov    DWORD PTR [rsp+0xc],eax
    0x219a998: mov    r13,QWORD PTR [rsp+0x30]
    0x219a99d: lea    rbp,[rsp+0x78]
    0x219a9a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219a9b0: add    r14,0x4
    0x219a9b4: cmp    r14,QWORD PTR [rsp+0x38]
    0x219a9b9: jne    219a6d5
    0x219a9bf: mov    eax,DWORD PTR [rsp+0x50]
    0x219a9c3: cvtsi2ss xmm0,eax
    0x219a9c7: mov    eax,DWORD PTR [rsp+0x54]
    0x219a9cb: cvtsi2ss xmm1,eax
    0x219a9cf: mulss  xmm1,DWORD PTR [rip+0xc6197d]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x219a9d7: ucomiss xmm0,xmm1
    0x219a9da: jb     219ab0a
    0x219a9e0: lea    rdi,[rsp+0x10]
    0x219a9e5: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219a9ea: test   al,al
    0x219a9ec: je     219ab0a
    0x219a9f2: mov    r14,r13
    0x219a9f5: cmp    QWORD PTR [rsp+0x20],0x0
    0x219a9fb: je     219aab6
    0x219aa01: mov    rdi,QWORD PTR [rsp+0x20]
    0x219aa06: mov    rax,QWORD PTR [rdi]
    0x219aa09: call   QWORD PTR [rax+0x38]
    0x219aa0c: test   al,al
    0x219aa0e: je     219aab6
    0x219aa14: mov    rax,QWORD PTR [rsp+0x20]
    0x219aa19: mov    rax,QWORD PTR [rax]
    0x219aa1c: mov    rax,QWORD PTR [rax+0x10]
    0x219aa20: mov    QWORD PTR [rsp+0x38],rax
    0x219aa25: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219aa2a: mov    rdi,rax
    0x219aa2d: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x219aa32: mov    DWORD PTR [rsp+0x18],eax
    0x219aa36: mov    rax,QWORD PTR [rsp+0x40]
    0x219aa3b: mov    rdi,QWORD PTR [rax+0xa0]
    0x219aa42: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219aa47: mov    r12d,eax
    0x219aa4a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x219aa4f: mov    rbp,rax
    0x219aa52: mov    rdi,r15
    0x219aa55: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219aa5a: mov    rdi,rbp
    0x219aa5d: mov    esi,eax
    0x219aa5f: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219aa64: mov    rdi,rax
    0x219aa67: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x219aa6c: mov    r13,rax
    0x219aa6f: mov    rdi,r15
    0x219aa72: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219aa77: mov    ebp,eax
    0x219aa79: mov    r10d,DWORD PTR [rsp+0x10]
    0x219aa7e: mov    r11d,DWORD PTR [rsp+0x14]
    0x219aa83: sub    rsp,0x8
    0x219aa87: mov    eax,0x0
    0x219aa8c: mov    rdi,QWORD PTR [rsp+0x28]
    0x219aa91: lea    rsi,[rip+0xc8f894]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x219aa98: mov    edx,DWORD PTR [rsp+0x20]
    0x219aa9c: mov    ecx,r12d
    0x219aa9f: lea    r8,[rip+0xc95091]        # 2e2fb37 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x287>
    0x219aaa6: mov    r9,r13
    0x219aaa9: push   r11
    0x219aaab: push   r10
    0x219aaad: push   rbp
    0x219aaae: call   QWORD PTR [rsp+0x58]
    0x219aab2: add    rsp,0x20
    0x219aab6: lea    rbp,[rsp+0x78]
    0x219aabb: mov    rdi,rbp
    0x219aabe: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219aac3: lea    rdi,[rsp+0x10]
    0x219aac8: mov    rsi,rbp
    0x219aacb: call   1ea7970 <GameCore::Unit::Operations::ReBase::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219aad0: mov    r13,r14
    0x219aad3: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219aad8: mov    rbp,QWORD PTR [rax]
    0x219aadb: xor    ecx,ecx
    0x219aadd: mov    rdi,rax
    0x219aae0: mov    rsi,r15
    0x219aae3: lea    rdx,[rsp+0x78]
    0x219aae8: call   QWORD PTR [rbp+0x68]
    0x219aaeb: mov    rdi,r15
    0x219aaee: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219aaf3: mov    esi,0x1
    0x219aaf8: mov    rdi,r15
    0x219aafb: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219ab00: lea    rdi,[rsp+0x78]
    0x219ab05: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219ab0a: lea    rdi,[rsp+0xa8]
    0x219ab12: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x219ab17: mov    rbp,QWORD PTR [rsp+0x70]
    0x219ab1c: jmp    219a5c0
    0x219ab21: mov    rdi,r12
    0x219ab24: mov    rsi,QWORD PTR [rsp+0x18]
    0x219ab29: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219ab2e: mov    rax,QWORD PTR [rsp+0x28]
    0x219ab33: mov    QWORD PTR [rsp+0x10],rax
    0x219ab38: mov    r13,QWORD PTR [rsp+0x30]
    0x219ab3d: jmp    219a9e0
    0x219ab42: add    rsp,0xc8
    0x219ab49: pop    rbx
    0x219ab4a: pop    r12
    0x219ab4c: pop    r13
    0x219ab4e: pop    r14
    0x219ab50: pop    r15
    0x219ab52: pop    rbp
    0x219ab53: ret
    0x219ab54: jmp    219ab87
    0x219ab56: jmp    219ab87
    0x219ab58: jmp    219ab87
    0x219ab5a: jmp    219ab87
    0x219ab5c: jmp    219ab87
    0x219ab5e: jmp    219ab87
    0x219ab60: jmp    219ab87
    0x219ab62: mov    rbx,rax
    0x219ab65: lea    rdi,[rsp+0x78]
    0x219ab6a: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219ab6f: jmp    219ab8a
    0x219ab71: jmp    219ab87
    0x219ab73: jmp    219ab87
    0x219ab75: jmp    219ab87
    0x219ab77: jmp    219ab87
    0x219ab79: jmp    219ab87
    0x219ab7b: jmp    219ab87
    0x219ab7d: jmp    219ab87
    0x219ab7f: jmp    219ab87
    0x219ab81: jmp    219ab87
    0x219ab83: jmp    219ab87
    0x219ab85: jmp    219ab87
    0x219ab87: mov    rbx,rax
    0x219ab8a: lea    rdi,[rsp+0xa8]
    0x219ab92: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x219ab97: mov    rdi,rbx
    0x219ab9a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x219a540);
}

// XP2 pending 0x219aba0
void Tactical::PlotLeaderFormationMoves() {
    /* XP2 assembly
    0x219aba0: push   rbp
    0x219aba1: push   r15
    0x219aba3: push   r14
    0x219aba5: push   r13
    0x219aba7: push   r12
    0x219aba9: push   rbx
    0x219abaa: sub    rsp,0x88
    0x219abb1: mov    r13,rdi
    0x219abb4: lea    rdi,[r13+0x198]
    0x219abbb: mov    QWORD PTR [rsp+0x40],rdi
    0x219abc0: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x219abc5: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x219abca: mov    rcx,QWORD PTR [rax]
    0x219abcd: mov    esi,0xa5819a7c
    0x219abd2: mov    rdi,rax
    0x219abd5: call   QWORD PTR [rcx+0x48]
    0x219abd8: mov    QWORD PTR [rsp+0x30],rax
    0x219abdd: lea    rbp,[r13+0x168]
    0x219abe4: mov    rdi,rbp
    0x219abe7: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219abec: mov    rbx,rax
    0x219abef: mov    QWORD PTR [rsp+0x50],rbp
    0x219abf4: mov    rdi,rbp
    0x219abf7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219abfc: cmp    rbx,rax
    0x219abff: je     219b017
    0x219ac05: lea    r12,[rsp+0x58]
    0x219ac0a: nop    WORD PTR [rax+rax*1+0x0]
    0x219ac10: mov    rdi,QWORD PTR [r13+0xa0]
    0x219ac17: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219ac1c: mov    esi,DWORD PTR [rbx]
    0x219ac1e: mov    rdi,rax
    0x219ac21: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219ac26: mov    r15,rax
    0x219ac29: test   r15,r15
    0x219ac2c: je     219b000
    0x219ac32: mov    rdi,r15
    0x219ac35: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219ac3a: test   al,al
    0x219ac3c: jne    219b000
    0x219ac42: mov    rdi,r15
    0x219ac45: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x219ac4a: mov    rdi,rax
    0x219ac4d: call   1e934a0 <GameCore::Unit::GreatPerson::IsGreatPerson() const@plt>
    0x219ac52: test   al,al
    0x219ac54: je     219b000
    0x219ac5a: mov    rdi,r15
    0x219ac5d: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x219ac62: mov    rdi,rax
    0x219ac65: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x219ac6a: mov    rdi,rax
    0x219ac6d: call   1e5bb90 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::size() const@plt>
    0x219ac72: cmp    eax,0x1
    0x219ac75: jne    219b000
    0x219ac7b: mov    rdi,r15
    0x219ac7e: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219ac83: test   rax,rax
    0x219ac86: je     219b000
    0x219ac8c: mov    QWORD PTR [rsp+0x38],rax
    0x219ac91: mov    rdi,QWORD PTR [r13+0xa0]
    0x219ac98: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219ac9d: mov    rbp,rax
    0x219aca0: mov    rdi,rbp
    0x219aca3: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x219aca8: mov    QWORD PTR [rsp+0x58],rax
    0x219acad: mov    rdi,rbp
    0x219acb0: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x219acb5: mov    QWORD PTR [rsp+0x18],rax
    0x219acba: mov    rdi,r12
    0x219acbd: lea    rbp,[rsp+0x18]
    0x219acc2: mov    rsi,rbp
    0x219acc5: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x219acca: test   al,al
    0x219accc: je     219acf1
    0x219acce: xor    eax,eax
    0x219acd0: mov    QWORD PTR [rsp+0x10],rax
    0x219acd5: mov    DWORD PTR [rsp+0x28],0x0
    0x219acdd: mov    DWORD PTR [rsp+0xc],0x0
    0x219ace5: xor    eax,eax
    0x219ace7: mov    QWORD PTR [rsp+0x20],rax
    0x219acec: jmp    219adf0
    0x219acf1: xor    ebp,ebp
    0x219acf3: xor    eax,eax
    0x219acf5: mov    QWORD PTR [rsp+0x20],rax
    0x219acfa: cmp    QWORD PTR [rsp+0x30],0x0
    0x219ad00: jne    219af2b
    0x219ad06: jmp    219b000
    0x219ad0b: mov    rdi,r14
    0x219ad0e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219ad13: mov    edx,0x2
    0x219ad18: xor    ecx,ecx
    0x219ad1a: xor    r8d,r8d
    0x219ad1d: xor    r9d,r9d
    0x219ad20: mov    rdi,QWORD PTR [rsp+0x38]
    0x219ad25: mov    rsi,rax
    0x219ad28: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x219ad2d: test   al,al
    0x219ad2f: je     219ad77
    0x219ad31: cmp    QWORD PTR [rsp+0x10],0x0
    0x219ad37: lea    rbp,[rsp+0x18]
    0x219ad3c: je     219ad52
    0x219ad3e: xor    esi,esi
    0x219ad40: mov    rdi,r14
    0x219ad43: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219ad48: cmp    eax,DWORD PTR [rsp+0xc]
    0x219ad4c: jle    219ae90
    0x219ad52: xor    esi,esi
    0x219ad54: mov    rdi,r14
    0x219ad57: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219ad5c: mov    DWORD PTR [rsp+0xc],eax
    0x219ad60: mov    rdi,r14
    0x219ad63: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219ad68: mov    QWORD PTR [rsp+0x20],rax
    0x219ad6d: mov    QWORD PTR [rsp+0x10],r14
    0x219ad72: jmp    219ae90
    0x219ad77: cmp    DWORD PTR [rsp+0xc],0x0
    0x219ad7c: mov    rax,QWORD PTR [rsp+0x10]
    0x219ad81: je     219ad8c
    0x219ad83: test   rax,rax
    0x219ad86: jne    219ae86
    0x219ad8c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219ad91: mov    QWORD PTR [rsp+0x48],rax
    0x219ad96: mov    rdi,r14
    0x219ad99: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219ad9e: mov    rbp,rax
    0x219ada1: mov    rdi,r15
    0x219ada4: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219ada9: mov    rdi,QWORD PTR [rsp+0x48]
    0x219adae: mov    rsi,rbp
    0x219adb1: mov    rdx,rax
    0x219adb4: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219adb9: mov    ebp,eax
    0x219adbb: cmp    QWORD PTR [rsp+0x10],0x0
    0x219adc1: je     219adcd
    0x219adc3: cmp    ebp,DWORD PTR [rsp+0x28]
    0x219adc7: jge    219ae86
    0x219adcd: mov    rdi,r14
    0x219add0: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219add5: mov    QWORD PTR [rsp+0x20],rax
    0x219adda: mov    DWORD PTR [rsp+0x28],ebp
    0x219adde: mov    QWORD PTR [rsp+0x10],r14
    0x219ade3: jmp    219ae86
    0x219ade8: nop    DWORD PTR [rax+rax*1+0x0]
    0x219adf0: mov    rdi,r12
    0x219adf3: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x219adf8: mov    r14,rax
    0x219adfb: mov    rdi,r14
    0x219adfe: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219ae03: test   al,al
    0x219ae05: jne    219ae90
    0x219ae0b: mov    rdi,r14
    0x219ae0e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219ae13: mov    rdi,rax
    0x219ae16: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219ae1b: test   al,al
    0x219ae1d: je     219ae90
    0x219ae1f: mov    rdi,r14
    0x219ae22: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x219ae27: cmp    eax,0xffffffff
    0x219ae2a: je     219ae3d
    0x219ae2c: mov    rdi,r14
    0x219ae2f: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x219ae34: cmp    eax,DWORD PTR [r13+0xf8]
    0x219ae3b: jne    219ae90
    0x219ae3d: mov    rdi,r14
    0x219ae40: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219ae45: mov    ebp,eax
    0x219ae47: mov    rdi,r15
    0x219ae4a: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219ae4f: cmp    ebp,eax
    0x219ae51: jne    219ae86
    0x219ae53: xor    esi,esi
    0x219ae55: mov    rdi,r14
    0x219ae58: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219ae5d: test   eax,eax
    0x219ae5f: jle    219ae86
    0x219ae61: mov    rdi,r14
    0x219ae64: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x219ae69: mov    rbp,rax
    0x219ae6c: mov    rdi,r15
    0x219ae6f: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x219ae74: mov    rdi,rbp
    0x219ae77: mov    esi,eax
    0x219ae79: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x219ae7e: test   al,al
    0x219ae80: je     219ad0b
    0x219ae86: lea    rbp,[rsp+0x18]
    0x219ae8b: nop    DWORD PTR [rax+rax*1+0x0]
    0x219ae90: mov    rdi,r12
    0x219ae93: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x219ae98: mov    rdi,r12
    0x219ae9b: mov    rsi,rbp
    0x219ae9e: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x219aea3: test   al,al
    0x219aea5: jne    219adf0
    0x219aeab: mov    rbp,QWORD PTR [rsp+0x10]
    0x219aeb0: test   rbp,rbp
    0x219aeb3: je     219af1d
    0x219aeb5: mov    rdi,r12
    0x219aeb8: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x219aebd: mov    rdi,r15
    0x219aec0: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219aec5: mov    rdi,r12
    0x219aec8: mov    esi,eax
    0x219aeca: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x219aecf: mov    rdi,r15
    0x219aed2: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219aed7: mov    rdi,r12
    0x219aeda: mov    esi,eax
    0x219aedc: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x219aee1: mov    rdi,rbp
    0x219aee4: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219aee9: mov    rdi,r12
    0x219aeec: mov    esi,eax
    0x219aeee: call   1fb2bb0 <GameCore::AI::TacticalUnit::SetAuxIntData(int)@plt>
    0x219aef3: mov    rdi,r12
    0x219aef6: mov    rsi,QWORD PTR [rsp+0x20]
    0x219aefb: call   1e625d0 <GameCore::AI::TacticalUnit::SetTarget(GameCore::Map::Plot::Instance const*)@plt>
    0x219af00: mov    rdi,QWORD PTR [rsp+0x40]
    0x219af05: mov    rsi,r12
    0x219af08: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x219af0d: mov    bpl,0x1
    0x219af10: cmp    QWORD PTR [rsp+0x30],0x0
    0x219af16: jne    219af2b
    0x219af18: jmp    219b000
    0x219af1d: xor    ebp,ebp
    0x219af1f: cmp    QWORD PTR [rsp+0x30],0x0
    0x219af25: je     219b000
    0x219af2b: mov    rdi,QWORD PTR [rsp+0x30]
    0x219af30: mov    rax,QWORD PTR [rdi]
    0x219af33: call   QWORD PTR [rax+0x38]
    0x219af36: and    bpl,al
    0x219af39: cmp    bpl,0x1
    0x219af3d: jne    219b000
    0x219af43: mov    rax,QWORD PTR [rsp+0x30]
    0x219af48: mov    rax,QWORD PTR [rax]
    0x219af4b: mov    rax,QWORD PTR [rax+0x10]
    0x219af4f: mov    QWORD PTR [rsp+0x10],rax
    0x219af54: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219af59: mov    rdi,rax
    0x219af5c: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x219af61: mov    DWORD PTR [rsp+0x38],eax
    0x219af65: mov    rdi,QWORD PTR [r13+0xa0]
    0x219af6c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219af71: mov    DWORD PTR [rsp+0xc],eax
    0x219af75: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x219af7a: mov    rbp,rax
    0x219af7d: mov    rdi,r15
    0x219af80: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219af85: mov    rdi,rbp
    0x219af88: mov    esi,eax
    0x219af8a: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219af8f: mov    rdi,rax
    0x219af92: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x219af97: mov    QWORD PTR [rsp+0x28],rax
    0x219af9c: mov    rdi,r15
    0x219af9f: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219afa4: mov    r15d,eax
    0x219afa7: mov    rbp,QWORD PTR [rsp+0x20]
    0x219afac: mov    rdi,rbp
    0x219afaf: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x219afb4: mov    r14d,eax
    0x219afb7: mov    rdi,rbp
    0x219afba: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x219afbf: mov    ebp,eax
    0x219afc1: sub    rsp,0x8
    0x219afc5: mov    eax,0x0
    0x219afca: mov    rdi,QWORD PTR [rsp+0x38]
    0x219afcf: lea    rsi,[rip+0xc8f5aa]        # 2e2a580 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x360>
    0x219afd6: mov    edx,DWORD PTR [rsp+0x40]
    0x219afda: mov    ecx,DWORD PTR [rsp+0x14]
    0x219afde: lea    r8,[rip+0xc5f89b]        # 2dfa880 <_fini+0x8ac>
    0x219afe5: mov    r9,QWORD PTR [rsp+0x30]
    0x219afea: push   rbp
    0x219afeb: push   r14
    0x219afed: push   r15
    0x219afef: call   QWORD PTR [rsp+0x30]
    0x219aff3: add    rsp,0x20
    0x219aff7: nop    WORD PTR [rax+rax*1+0x0]
    0x219b000: add    rbx,0x4
    0x219b004: mov    rdi,QWORD PTR [rsp+0x50]
    0x219b009: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219b00e: cmp    rbx,rax
    0x219b011: jne    219ac10
    0x219b017: mov    rdi,QWORD PTR [rsp+0x40]
    0x219b01c: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x219b021: test   eax,eax
    0x219b023: je     219b02d
    0x219b025: mov    rdi,r13
    0x219b028: call   1e73f80 <GameCore::AI::Tactical::ExecuteLeaderFormationMoves()@plt>
    0x219b02d: add    rsp,0x88
    0x219b034: pop    rbx
    0x219b035: pop    r12
    0x219b037: pop    r13
    0x219b039: pop    r14
    0x219b03b: pop    r15
    0x219b03d: pop    rbp
    0x219b03e: ret
    */
    xp2::unimplemented(0x219aba0);
}

// Linux XP2 RVA 0x219b040
void Tactical::PlotSupportFormationMoves() {
    m_UnitsForMove.clear();
    auto& game = *m_pPlayer->game;
    auto& grants = *game.grants;
    auto& roster = *m_pPlayer->EditUnits();
    for (const auto id : m_CurrentTurnUnits) {
        const auto* unit = roster.FindByID(id);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        const auto formationClass = Simulation::Harvest::GetFormationClass(grants, *unit);
        const auto* group = roster.movement.GetFormation(id);
        const bool support = formationClass == 1 && group && group->GetUnits().size() == 1;
        const int domain = roster.movement.units.at(id).GetDomain();
        if (!support && domain != 2) continue;
        const auto* planner = unit->GetAiPlanner();
        if (!planner) continue;

        const Unit::Instance* best = nullptr;
        int strength = 0;
        int distance = 0;
        for (const auto& [otherId, other] : roster.units) {
            if (other.operations.IsDelayedDeath() || !other.GetLocation().IsValid()) continue;
            const auto controller = other.GetAiController();
            if (controller != UINT32_MAX && (!support || controller != m_controlId.m_value)) continue;
            const auto* formation = roster.movement.GetFormation(otherId);
            if (!formation) continue;
            if (support) {
                if (roster.movement.units.at(otherId).GetDomain() != domain || other.health.GetCombat(false) <= 0 ||
                    formation->IncludesUnitOfClass(grants, formationClass)) continue;
            } else {
                if (Simulation::FormationCommands::GetUnitCount(*formation) != 1) continue;
                const auto* row = Definitions::GetUnitDefinitions().At(other.GetType());
                const auto* yield = row ? row->GetPseudoYieldReference() : nullptr;
                if (!yield || int(yield->GetCollectionIndex()) !=
                    Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_UNIT_SETTLER")) continue;
            }
            if (planner->CanReach(other.GetLocation(), 2, false, 0, nullptr)) {
                const int combat = other.health.GetCombat(false);
                if (best && combat <= strength) continue;
                strength = combat;
            } else {
                // XP2 uses zero combat as its fallback sentinel, including for civilian settlers.
                if (best && strength != 0) continue;
                const int range = game.map->GetPlotDistance(other.GetLocation(), unit->GetLocation());
                if (best && range >= distance) continue;
                distance = range;
            }
            best = &other;
        }
        if (!best) continue;
        const auto* plot = best->GetPlot(*game.map);
        if (!plot) continue;
        TacticalUnit candidate;
        candidate.SetID(int(id));
        candidate.SetUnitType(UnitTypes(unit->GetType()));
        candidate.SetAuxIntData(int(best->GetID()));
        candidate.SetTarget(game.map_instance->BorrowPlot(plot->index));
        m_UnitsForMove.push_back(candidate);
    }
    if (!m_UnitsForMove.empty()) ExecuteLeaderFormationMoves();
}

// Linux XP2 RVA 0x219b860
void Tactical::PlotBarbarianRampageMoves() {
    auto& game = *m_pPlayer->game;
    const auto* barbarians = game.grants->barbarians;
    if (!barbarians) return;
    auto& roster = *m_pPlayer->EditUnits();
    std::vector<int> rampaging;
    barbarians->GetRampagingTribes(rampaging);
    for (const auto id : m_CurrentTurnUnits) {
        auto* unit = roster.FindByID(id);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        const int tribe = unit->GetBarbarianTribeIndex();
        if (tribe < 0 || std::ranges::find(rampaging, tribe) == rampaging.end()) continue;
        const int owner = barbarians->GetRampageTarget(tribe);
        if (owner == -1) continue;

        const auto& targets = m_pPlayer->GetTargets();
        const AiTarget* best = nullptr;
        bool canAttack = false;
        int distance = 0;
        for (const auto& target : targets) {
            if (int(target.TargetId.GetOwner()) != owner) continue;
            const auto range = [&] { return game.map->GetPlotDistance(target.Location, unit->GetLocation()); };
            if (canAttack && distance <= range()) continue;
            const auto* planner = unit->GetAiPlanner();
            if (!planner) throw std::logic_error("rampaging unit needs a target planner");
            const auto* info = planner->TargetInfo(target.TargetId, target.TargetType);
            if (!info) continue;
            if (info->NumAttackPositions > 0) canAttack = true;
            else if (canAttack || (best && distance <= range())) continue;
            best = &target;
            distance = range();
        }
        if (best) {
            const auto* plot = game.map_instance->BorrowPlot(game.map->GetPlotIndex(best->Location));
            TacticalUnit candidate;
            candidate.SetID(int(unit->GetID()));
            candidate.SetUnitType(UnitTypes(unit->GetType()));
            candidate.SetTarget(plot);
            // Only AssignMoves clears this list. Earlier mobile units can act again.
            m_UnitsForMove.push_back(candidate);
            ExecuteAttack(*best, plot, false, false);
            continue;
        }
        const bool clans = game.capability_manager ? Barbarian::ClansManager::IsActive(*game.capability_manager)
                                                   : game.grants->clans_active;
        if (!clans) continue;
        const auto* source = barbarians->GetTribe(tribe);
        if (!source) continue;
        if (!targets.sites_) throw std::logic_error("clan rampage requires the live city roster");
        if (const auto* city = source->GetNearestPlayerCity(16, PlayerTypes(owner), *targets.sites_))
            MoveToEmptySpaceNearTarget(unit, city->GetLocation(), false);
    }
}

// Linux XP2 RVA 0x219bdc0
void Tactical::PlotZombieHordeMoves() {
    if (m_zombieType == UnitAITypes{-1}) return;
    auto& game = *m_pPlayer->game;
    auto& roster = *m_pPlayer->EditUnits();
    for (const auto id : m_CurrentTurnUnits) {
        auto* unit = roster.FindByID(id);
        if (!unit || !UnitProduction::HasUnitAiType(UnitTypes(unit->GetType()), m_zombieType) ||
            unit->operations.IsDelayedDeath()) continue;

        const auto& targets = m_pPlayer->GetTargets();
        const auto district = targets.resolve("TARGET_ENEMY_COMBAT_DISTRICT");
        const auto first = targets.resolve("TARGET_RELIGIOUS_CIVILIAN");
        const auto last = targets.resolve("TARGET_HIGH_PRIORITY_UNIT");
        const AiTarget* best = nullptr;
        bool planned = false;
        int distance = 0;
        for (const auto& target : targets) {
            if (target.TargetType != district && (target.TargetType < first || target.TargetType > last)) continue;
            const auto range = [&] { return game.map->GetPlotDistance(target.Location, unit->GetLocation()); };
            if (planned && distance <= range()) continue;

            // 0x219bfbc compares the live unit type directly to the AI role index, even for district IDs.
            const auto* victim = Planning::targetUnit(*game.grants, target.TargetId);
            if (victim && victim->GetType() == int(m_zombieType)) continue;
            const auto* planner = unit->GetAiPlanner();
            if (!planner) throw std::logic_error("zombie horde needs a target planner");
            const auto* info = planner->TargetInfo(target.TargetId, target.TargetType);
            if (info) {
                // The first planner hit wins even with zero positions. Later hits need a positive count.
                if (planned && info->NumAttackPositions <= 0) continue;
                planned = true;
            } else if (planned || (best && distance <= range())) continue;
            best = &target;
            distance = range();
        }
        if (best) {
            TacticalUnit candidate;
            candidate.SetID(int(unit->GetID()));
            candidate.SetUnitType(UnitTypes(unit->GetType()));
            const auto* plot = game.map_instance->BorrowPlot(game.map->GetPlotIndex(best->Location));
            candidate.SetTarget(plot);
            m_UnitsForMove.push_back(candidate);
            ExecuteAttack(*best, plot, false, false);
        }
        m_pPlayer->roster->manager.SetProcessedTurn(unit->GetID(), true);
    }
}

// Linux XP2 RVA 0x219c2d0
void Tactical::GatherUnitMoveList() {
    auto& roster = *m_pPlayer->EditUnits();
    m_UnitsForMove.clear();
    for (const auto id : m_CurrentTurnUnits) {
        const auto* unit = roster.FindByID(id);
        if (!unit || unit->HasProcessedTurn()) continue;
        TacticalUnit move;
        move.SetID(static_cast<int>(unit->GetID()));
        move.SetUnitType(UnitTypes(unit->GetType()));
        move.SetAuxIntData(unit->health.GetCombat(false));
        m_UnitsForMove.push_back(move);
    }
}

namespace {
Simulation::Stats::Unit tacticalStats(const Player::Instance& player, const Unit::Instance& unit) {
    const auto& row = player.game->grants->types.at(unit.GetType());
    return {unit.health, unit.GetType(), row.domain, row.ranged, row.bombard, unit.health.ranged_modifier, unit.health.GetBombardStrengthModifier()};
}
} // namespace

// Linux XP2 RVA 0x219c3c0
bool Tactical::FindUnitsInStrikingDistance(const GameCore::Map::Plot::Instance * plot, int numTurns, bool allowRangeFire, bool ignoreMeleeInCombatDistrict, GameCore::UnitAITypes excludedUnits) {
    m_UnitsForMove.clear();
    if (!plot) return false;
    auto& roster = *m_pPlayer->EditUnits();
    const auto append = [&](Unit::Instance& unit) {
        TacticalUnit candidate;
        candidate.SetID(int(unit.GetID()));
        candidate.SetUnitType(UnitTypes(unit.GetType()));
        candidate.SetAuxIntData(tacticalStats(*m_pPlayer, unit).GetRangedCombat());
        candidate.SetTarget(plot);
        m_UnitsForMove.push_back(candidate);
    };
    Unit::Instance* deferred = nullptr;
    for (const auto id : m_CurrentTurnUnits) {
        auto* unit = roster.FindByID(id);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        // The argument enables the test. The role itself comes from this+0x1b0.
        if (excludedUnits != UnitAITypes{-1} &&
            UnitProduction::HasUnitAiType(UnitTypes(unit->GetType()), m_zombieType)) continue;
        if (!Simulation::Fortify::IsCombat(roster.movement.units.at(unit->GetID()))) continue;
        if (ignoreMeleeInCombatDistrict && !unit->range && !tacticalStats(*m_pPlayer, *unit).GetBombardCombat()) {
            const auto* map = m_pPlayer->game->map_instance;
            const int district = map->View(map->grid.GetPlotIndex(unit->GetLocation())).GetDistrictType();
            if (district != -1 && Definitions::GetDistrictDefinitions().At(district)->GetHitPoints().value_or(0) > 0)
                continue;
        }
        const auto* planner = unit->GetAiPlanner();
        if (!planner || !planner->CanReach(plot->plot.GetLocation(), numTurns,
                allowRangeFire && tacticalStats(*m_pPlayer, *unit).GetRangedCombat() > 0,
                allowRangeFire ? unit->range : 0, nullptr))
            continue;
        // Only the last leading defender survives, and only if another role follows.
        if (unit->ai_type == 4 && m_UnitsForMove.empty()) {
            deferred = unit;
            continue;
        }
        if (deferred) append(*deferred);
        append(*unit);
        deferred = nullptr;
    }
    if (m_UnitsForMove.size() > 1) std::stable_sort(m_UnitsForMove.begin(), m_UnitsForMove.end());
    return !m_UnitsForMove.empty();
}

// Linux XP2 RVA 0x219c720
bool Tactical::FindClosestUnit(const GameCore::Map::Plot::Instance * pPlot, int iNumTurnsAway, GameCore::UnitAITypes requiredType) {
    m_UnitsForMove.clear();
    auto& roster = *m_pPlayer->EditUnits();
    for (const auto id : m_CurrentTurnUnits) {
        auto* unit = roster.FindByID(id);
        if (!unit || unit->HasProcessedTurn()) continue;
        if (requiredType != UnitAITypes{-1} && unit->ai_type != int(requiredType) &&
            !UnitProduction::HasUnitAiType(UnitTypes(unit->GetType()), requiredType)) continue;

        const auto* planner = unit->GetAiPlanner();
        int distance = 0;
        if (planner) {
            if (!planner->CanReach(pPlot->plot.GetLocation(), iNumTurnsAway, false, 0, nullptr)) continue;
            // A planner hit replaces all earlier formation candidates and ends the scan.
            m_UnitsForMove.clear();
        } else {
            auto& orders = m_pPlayer->game->commands->worlds.formation->operations(*unit);
            Simulation::SkipTurn::MoveExecution movement(orders);
            const int turns = movement.TestMoveTo(&pPlot->plot, 1);
            if (!turns || turns > iNumTurnsAway) continue;
            if (requiredType != UnitAITypes{-1}) {
                auto* view = m_pPlayer->ai_control ? m_pPlayer->ai_control->findUnit(id) : nullptr;
                if (view && view->record == unit) view->SetAIType(int(requiredType));
                else unit->ai_type = int(requiredType);
            }
            distance = m_pPlayer->game->map->GetPlotDistance(unit->GetLocation(), pPlot->plot.GetLocation());
        }
        TacticalUnit candidate;
        candidate.SetID(int(unit->GetID()));
        candidate.SetUnitType(UnitTypes(unit->GetType()));
        candidate.SetMovesToTarget(distance);
        candidate.SetAuxIntData(unit->health.GetCombat(false));
        m_UnitsForMove.push_back(candidate);
        if (planner) return true;
    }
    if (m_UnitsForMove.size() > 1) std::stable_sort(m_UnitsForMove.begin(), m_UnitsForMove.end());
    return m_UnitsForMove.size() != 0;
}

// XP2 pending 0x219c9d0
void Tactical::ExecuteMoveToPlot(GameCore::PlotCoord kLocation, bool bSaveMoves) {
    /* XP2 assembly
    0x219c9d0: push   rbp
    0x219c9d1: push   r15
    0x219c9d3: push   r14
    0x219c9d5: push   r12
    0x219c9d7: push   rbx
    0x219c9d8: sub    rsp,0x10
    0x219c9dc: mov    r14d,edx
    0x219c9df: mov    r15,rsi
    0x219c9e2: mov    rbp,rdi
    0x219c9e5: lea    rdi,[rbp+0x198]
    0x219c9ec: xor    esi,esi
    0x219c9ee: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x219c9f3: mov    rdi,rax
    0x219c9f6: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219c9fb: mov    ebx,eax
    0x219c9fd: lea    r12,[rsp+0x8]
    0x219ca02: mov    rdi,r12
    0x219ca05: mov    rsi,r15
    0x219ca08: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x219ca0d: mov    rdi,rbp
    0x219ca10: mov    esi,ebx
    0x219ca12: mov    rdx,r12
    0x219ca15: mov    ecx,r14d
    0x219ca18: call   1e9c180 <GameCore::AI::Tactical::ExecuteMoveToPlot(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x219ca1d: add    rsp,0x10
    0x219ca21: pop    rbx
    0x219ca22: pop    r12
    0x219ca24: pop    r14
    0x219ca26: pop    r15
    0x219ca28: pop    rbp
    0x219ca29: ret
    */
    xp2::unimplemented(0x219c9d0);
}

// Linux XP2 RVA 0x219ca30
void Tactical::ExecuteAttack(const AiTarget& target, const Map::Plot::Instance* plot,
                             bool mustBeEqualAttack, bool mustSurvive) {
    auto& game = *m_pPlayer->game;
    auto& roster = *m_pPlayer->EditUnits();
    const auto& types = m_pPlayer->GetTargets();
    const auto location = plot->plot.GetLocation();
    // Resolve the defender once, before any movement or commands change the stack.
    const auto* rules = types.strength_ ? &types.strength_->placement : nullptr;
    if (!rules) {
        for (const auto& candidate : m_UnitsForMove) {
            const auto* unit = roster.FindByID(candidate.GetID());
            if (unit && unit->GetAiPlanner()) {
                rules = unit->GetAiPlanner()->placement_;
                break;
            }
        }
    }
    if (!rules) return;
    const bool defended = rules->GetBestDefender(location, -1, m_pPlayer->GetID(), nullptr, 0) ||
                          target.TargetType == types.resolve("TARGET_ENEMY_COMBAT_DISTRICT");
    const bool trader = target.TargetType == types.resolve("TARGET_TRADER");
    const bool religious = target.TargetType == types.resolve("TARGET_RELIGIOUS_CIVILIAN");
    const bool capture = trader || religious || target.TargetType == types.resolve("TARGET_CIVILIAN_UNIT");
    auto& formations = *game.commands->worlds.formation;
    const auto mobile = [&](const TacticalUnit& candidate) -> Unit::Instance* {
        auto* unit = roster.FindByID(candidate.GetID());
        return unit && roster.movement.units.at(unit->GetID()).CanMove() ? unit : nullptr;
    };
    const auto move = [&](Unit::Instance& unit, PlotCoord destination) {
        auto& orders = formations.operations(unit);
        Simulation::SkipTurn::Request request;
        Unit::Operations::MoveTo::MakeRequest(*orders.context.registry, destination, request);
        orders.Add(request);
    };
    for (const auto& candidate : m_UnitsForMove) {
        auto* unit = mobile(candidate);
        if (!unit) continue;
        if (capture && unit->GetLocation() != target.Location) move(*unit, target.Location);
        if (unit->GetLocation() != target.Location || (!trader && !religious)) continue;
        const auto request = trader ? Unit::Commands::PlunderTradeRoute::MakeRequest(*game.commands)
                                    : Unit::Commands::CondemnHeretic::MakeRequest(*game.commands);
        Simulation::UnitCommands::Actor actor{formations.operations(*unit), *unit, nullptr, &game.processor};
        if (game.commands->CanStart(actor, request, false, nullptr)) game.commands->Start(actor, request);
    }

    const auto eligible = [&](const TacticalUnit& candidate, unsigned multiplier) -> Unit::Instance* {
        auto* unit = mobile(candidate);
        if (!unit) return nullptr;
        if (mustSurvive && int(unsigned(unit->health.damage) + multiplier * unsigned(candidate.GetExpectedSelfDamage()))
                               >= unit->health.max_damage) return nullptr;
        if (mustBeEqualAttack && candidate.GetExpectedSelfDamage() > candidate.GetExpectedTargetDamage()) return nullptr;
        return unit;
    };
    const auto finish = [&](Unit::Instance& unit) {
        formations.lifetime.FinishMoves(unit);
        m_pPlayer->roster->manager.SetProcessedTurn(unit.GetID(), true);
        RemoveUnitFromTurnList(unit.GetID());
    };
    if (defended) {
        for (const auto& candidate : m_UnitsForMove) {
            auto* unit = eligible(candidate, 2);
            if (!unit) continue;
            const auto stats = tacticalStats(*m_pPlayer, *unit);
            if (stats.GetRangedCombat() <= 0 && stats.GetBombardCombat() <= 0) continue;
            const auto* planner = unit->GetAiPlanner();
            if (game.map->GetPlotDistance(unit->GetLocation(), location) > unit->range && planner) {
                PlotCoord position;
                const auto layer = unit->GetLocationLayer(game.grants->occupants);
                const auto& placement = *planner->placement_;
                for (const auto& step : *planner) {
                    const auto p = step.ReachablePosition;
                    if (step.NumTurns != 1 || step.MovesRemaining.raw <= 0 ||
                        game.map->GetPlotDistance(p, location) > unit->range) continue;
                    const auto count = placement.GetFriendlyUnitsOfTypeCount(placement.occupants(p, layer), false);
                    if (count != unsigned(p == unit->GetLocation())) continue;
                    position = p;
                    break;
                }
                if (!position.IsValid()) {
                    const Simulation::SkipTurn::MoveExecution movement{formations.operations(*unit)};
                    // Linux XP2 RVA 0x21a16c0
                    const auto tryPosition = [&](const Map::IInstance::Plot* tile) {
                        if (!position.IsValid() && movement.TestMoveTo(tile->location, 0)) position = tile->location;
                    };
                    game.map->IterateRing(location, std::max(1, unit->range), tryPosition);
                }
                if (position.IsValid()) {
                    move(*unit, position);
                    m_pPlayer->roster->manager.SetProcessedTurn(unit->GetID(), true);
                }
            }
            if (game.map->GetPlotDistance(unit->GetLocation(), location) > unit->range) continue;
            auto& orders = formations.operations(*unit);
            Simulation::SkipTurn::Request request;
            Unit::Operations::RangeAttack::MakeRequest(*orders.context.registry, location, request);
            orders.Add(request);
            finish(*unit);
        }
    }
    for (const auto& candidate : m_UnitsForMove) {
        auto* unit = eligible(candidate, 1);
        if (!unit) continue;
        if (defended) {
            const auto stats = tacticalStats(*m_pPlayer, *unit);
            if (stats.GetRangedCombat() || stats.GetBombardCombat()) continue;
        }
        auto& orders = formations.operations(*unit);
        auto request = Unit::Operations::MoveTo::MakeRequest(orders.context, location.x, location.y, 0);
        if (!request.parameters) throw std::logic_error("rampage requires a registered MoveTo operation");
        request.parameters->modifiers = 0x10;
        orders.Add(request);
        finish(*unit);
    }
}

// Linux XP2 RVA 0x219d260
bool Tactical::MoveToEmptySpaceNearTarget(GameCore::Unit::Instance * pUnit, GameCore::PlotCoord kTarget, bool bLand) {
    auto& game = *m_pPlayer->game;
    const auto* target = game.map->GetPlot(kTarget);
    const auto* planner = pUnit->GetAiPlanner();
    if (!target || !planner) return false;
    const int range = std::max(1, pUnit->range);
    const auto layer = pUnit->GetLocationLayer(game.grants->occupants);
    for (const auto& move : *planner) {
        const auto& location = move.ReachablePosition;
        if (move.NumTurns != 1 || game.map->GetPlotDistance(target->GetLocation(), location) > range) continue;
        auto& orders = game.commands->worlds.formation->operations(*pUnit);
        if (!orders.moves || !orders.moves->placement_rules)
            throw std::logic_error("tactical chase requires formation placement");
        const auto& rules = *orders.moves->placement_rules;
        const auto count = rules.GetFriendlyUnitsOfTypeCount(rules.occupants(location, layer), false);
        if (count != unsigned(location == pUnit->GetLocation())) continue;
        if (!location.IsValid()) return false;
        ExecuteMoveToPlot(pUnit->GetID(), location, false);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x219d470
void Tactical::ExecuteCampDefense(const GameCore::PlotCoord & campLocation) {
    auto& roster = *m_pPlayer->EditUnits();
    auto& game = *m_pPlayer->game;
    const auto& types = m_pPlayer->GetTargets();
    const auto high = types.resolve("TARGET_HIGH_PRIORITY_UNIT");
    const auto trader = types.resolve("TARGET_TRADER");
    const auto religious = types.resolve("TARGET_RELIGIOUS_CIVILIAN");
    for (auto candidate : m_UnitsForMove) {
        auto* unit = roster.FindByID(candidate.GetID());
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        const int range = unit->range;
        const auto* planner = unit->GetAiPlanner();
        if (!planner) throw std::logic_error("camp defense requires the recruited unit's planner");
        const auto& targets = planner->GetPotentialTargets();
        // 0x21a1730 counts each actionable high-priority target once.
        const auto threats = std::count_if(targets.begin(), targets.end(), [high](const auto& target) {
            return target.TargetType == high && target.NumAttackPositions > 0;
        });
        // 0x21a1750 inspects only the first position, regardless of target type.
        bool canLeave = std::any_of(targets.begin(), targets.end(), [](const auto& target) {
            return target.NumAttackPositions > 0 && target.ExpectedTargetReturnDamage[0] == 0;
        });
        const Unit::Instance* victim = nullptr;
        PlotCoord position;
        int bestDamage = 0;
        bool plunder = false, condemn = false;
        for (const auto& target : targets) {
            const auto type = target.TargetType;
            if ((!threats || !victim) && (type == trader || type == religious) &&
                unit->GetLocation() == target.TargetLocation) {
                victim = Planning::targetUnit(*game.grants, target.TargetId);
                position = unit->GetLocation();
                plunder = type == trader;
                condemn = type == religious;
                continue;
            }
            if (type != high) continue;
            for (int i = 0; i < target.NumAttackPositions; ++i) {
                if (target.AttackTurn[i] > 2) continue;
                const int loss = int(unsigned(target.ExpectedSelfDamage[i]) + unsigned(target.ExpectedReturnDamage[i]));
                if (loss >= int(unsigned(unit->health.max_damage) - unsigned(unit->health.damage))) continue;
                const bool atCamp = target.AttackPositions[i] == campLocation;
                if (victim && target.ExpectedDamage[i] <= bestDamage && !(canLeave && atCamp)) continue;
                const bool eliminateThreat = threats == 1 && target.IsKillAttack[i] && target.AttackTurn[i] == 1;
                if (!eliminateThreat) {
                    if (range > 0) {
                        if (!atCamp) continue;
                    } else {
                        if (!canLeave && !atCamp) continue;
                        if (target.ExpectedTargetReturnDamage[i] &&
                            target.ExpectedSelfDamage[i] > target.ExpectedReturnDamage[i]) continue;
                    }
                }
                const auto* enemy = Planning::targetUnit(*game.grants, target.TargetId);
                if (!enemy || enemy->operations.IsDelayedDeath() || !enemy->GetLocation().IsValid()) continue;
                victim = enemy;
                canLeave = !atCamp;
                bestDamage = target.ExpectedDamage[i];
                position = target.AttackPositions[i];
                plunder = condemn = false;
            }
        }
        if (!victim) {
            ExecuteMoveToPlot(candidate.GetID(), campLocation, false);
            continue;
        }
        if (unit->GetLocation() != position) ExecuteMoveToPlot(candidate.GetID(), position, true);
        auto& orders = game.commands->worlds.formation->operations(*unit);
        if (plunder || condemn) {
            const auto request = plunder ? Unit::Commands::PlunderTradeRoute::MakeRequest(*game.commands)
                                         : Unit::Commands::CondemnHeretic::MakeRequest(*game.commands);
            Simulation::UnitCommands::Actor actor{orders, *unit, nullptr, &game.processor};
            if (game.commands->CanStart(actor, request, false, nullptr)) game.commands->Start(actor, request);
        } else {
            Simulation::SkipTurn::Request request;
            if (range > 0) {
                Unit::Operations::RangeAttack::MakeRequest(*orders.context.registry, victim->GetLocation(), request);
            } else {
                Unit::Operations::MoveTo::MakeRequest(*orders.context.registry, victim->GetLocation(), request);
                request.parameters->modifiers = 0x10;
            }
            orders.Add(request);
        }
    }
}

// Linux XP2 RVA 0x219db00
void Tactical::PlanCombatMoves(const GameCore::AI::Tactical::UnitList & units, const GameCore::AI::TargetList & targets, GameCore::AI::CombatOrderVector & orders, bool mustBeEqualAttack, bool maximizeSurvival) {
    using namespace GENERALIZEDASSIGNMENT_ALGORITHM;
    if (!units.size()) return;
    orders.clear();
    orders.resize(units.size());
    struct TargetDamageInfo {
        Player::ComponentID id;
        PlotCoord location = PlotCoord::Default();
        int threshold{}, damage{}, garrisonHeal{};
        bool outerDefense{}, capture{}, religious{}, barbarian{}, plunder{};
        std::vector<int> assigned;
        bool contains(int i) const { return std::find(assigned.begin(), assigned.end(), i) != assigned.end(); }
    };
    struct AttackInfo {
        int unit, target, damage, turn, profit{};
    };
    struct Position {
        PlotCoord location;
        std::vector<AttackInfo> attacks;
        int unit{-1}, target{-1};
    };
    std::vector<TargetDamageInfo> goals;
    goals.reserve(targets.size());
    std::vector<Position> positions;
    auto& grants = *m_pPlayer->game->grants;
    const auto& definitions = m_pPlayer->GetTargets();
    const auto* sites = definitions.sites_;
    const auto& map = *m_pPlayer->game->map;
    const auto scale = FixedPointT<8>(1.1f);
    int targetIndex = -1;
    for (const auto& target : targets) {
        ++targetIndex;
        auto& goal = goals.emplace_back();
        goal.id = target.TargetId;
        const bool priority = target.TargetType == definitions.resolve("TARGET_HIGH_PRIORITY_UNIT");
        if (target.TargetId.GetType() == 1) {
            // A vanished unit leaves the default goal in the planner lookup at 0x219ddd0.
            if (const auto* victim = Planning::targetUnit(grants, target.TargetId)) {
                goal.threshold = FixedPointT<8>::AsInt(int(unsigned(scale.raw) * unsigned(victim->health.max_damage))) -
                                 victim->health.damage;
                goal.location = victim->GetLocation();
                goal.plunder = target.TargetType == definitions.resolve("TARGET_TRADER");
                goal.capture = goal.plunder || target.TargetType == definitions.resolve("TARGET_CIVILIAN_UNIT");
                goal.religious = target.TargetType == definitions.resolve("TARGET_RELIGIOUS_CIVILIAN");
                goal.barbarian = victim->IsBarbarian(*m_pPlayer->game);
            }
        } else {
            if (target.TargetId.GetType() != 3 || !sites) continue;
            auto* district = sites->EditDistrict(target.TargetId);
            if (!district || !district->GetCombat()) continue;
            auto* city = district->GetCity(*sites);
            if (!city) continue;
            const auto defenses = sites->city_defenses ? sites->city_defenses(*city) : Simulation::CityDefenses{};
            auto& combat = *district->GetCombat();
            const int outer = city->turn.combat.GetOuterDefenseHitPoints(defenses, city->buildings);
            if (!combat.CanAttack(outer, defenses.max_ranged_strength_trained, city->turn.combat) &&
                !district->IsCityCenter(*sites)) continue;
            const int maximum = combat.GetMaxDamage(Simulation::Defense::garrison, outer);
            goal.threshold = FixedPointT<8>::AsInt(int(unsigned(scale.raw) * unsigned(maximum))) -
                             combat.GetDamage(Simulation::Defense::garrison);
            goal.location = district->GetLocation(map);
            // 0x219dd8d records both values. The assignment callbacks use only
            // the garrison threshold and committed damage for this target.
            const auto* parameters = definitions.GetKnowledgeBase().parameters;
            if (!parameters) parameters = Context::Globals::GetParameters();
            if (parameters) goal.garrisonHeal = parameters->COMBAT_HEAL_CITY_GARRISON();
            goal.outerDefense = combat.GetMaxDamage(Simulation::Defense::outer, outer) >
                                combat.GetDamage(Simulation::Defense::outer);
        }
        int index = 0;
        for (auto* unit : units) {
            const auto& movers = grants.players.at(unit->GetOwner()).movement.units;
            const auto& moving = movers.at(unit->GetID());
            if (moving.GetMovesRemaining() <= 0) { ++index; continue; }
            const bool moved = moving.HasMoved();
            const auto* planner = unit->GetAiPlanner();
            // The null-planner jump at 0x219de93 skips the index increment.
            if (!planner) continue;
            const int i = index++;
            const auto* info = planner->TargetInfo(goal.id, AiTargetType{-1});
            if (!info) continue;
            const auto layer = unit->GetLocationLayer(grants.occupants);
            for (int k = 0; k < info->NumAttackPositions; ++k) {
                const int cost = info->ExpectedSelfDamage[k] + info->ExpectedReturnDamage[k];
                if (!priority && !unit->health.max_melee_trained &&
                    ((mustBeEqualAttack && cost > info->ExpectedDamage[k] + info->ExpectedTargetReturnDamage[k]) ||
                     (maximizeSurvival && cost > unit->health.max_damage - unit->health.damage))) continue;
                const int turn = info->AttackTurn[k];
                const auto point = info->AttackPositions[k];
                if ((unit->ai_type == 4 || (turn == 1 && moved)) && point != unit->GetLocation()) continue;
                bool blocked = false;
                for (const auto& key : grants.occupants.GetUnits(point, layer)) {
                    const auto* other = Planning::targetUnit(grants, key);
                    if (!other || other->operations.IsDelayedDeath() || key == goal.id) continue;
                    if (int(key.GetOwner()) == unit->GetOwner() && other->GetAiController() == unit->GetAiController() &&
                        movers.at(other->GetID()).GetMovesRemaining() != 0) continue;
                    if (Simulation::Harvest::GetFormationClass(grants, *unit) ==
                        Simulation::Harvest::GetFormationClass(grants, *other)) {
                        blocked = true;
                        break;
                    }
                }
                if (blocked) continue;
                auto pos = std::find_if(positions.begin(), positions.end(),
                                        [&](const auto& p) { return p.location == point; });
                if (pos == positions.end()) {
                    positions.push_back({point, {}});
                    pos = positions.end() - 1;
                }
                pos->attacks.push_back({i, targetIndex, info->ExpectedDamage[k], turn});
            }
        }
    }

    // 0x21a22c0 stores each attack's profit while evaluating its position.
    const auto profit = [&](unsigned i, unsigned p, int) -> unsigned {
        int best = 0;
        for (auto& attack : positions[p].attacks) {
            if (attack.unit != int(i)) continue;
            auto& goal = goals[attack.target];
            const bool enough = goal.damage >= goal.threshold;
            if (goal.contains(i)) return attack.damage / attack.turn + (enough ? 100 : 0);
            attack.profit = enough ? 100 - goal.damage + goal.threshold : attack.damage / attack.turn;
            if (goal.barbarian) attack.profit = int(float(attack.profit) * 0.8f);
            best = std::max(best, attack.profit);
        }
        return best;
    };
    const auto release = [&](int i, const AttackInfo& attack) {
        auto& goal = goals[attack.target];
        std::erase(goal.assigned, i);
        if (attack.turn == 1) goal.damage -= attack.damage;
    };
    // 0x21a26d0 removes both a previous allocation and a displaced occupant.
    const auto assign = [&](unsigned i, int p, int old, int) {
        if (old >= 0) {
            auto& previous = positions[old];
            for (const auto& a : previous.attacks)
                if (a.unit == int(i) && goals[a.target].contains(i)) release(i, a);
            previous.unit = previous.target = -1;
        }
        auto& position = positions[p];
        const int displaced = position.unit;
        if (displaced >= 0) {
            for (const auto& a : position.attacks)
                if (a.unit == displaced && a.target == position.target) { release(displaced, a); break; }
        }
        const AttackInfo* best = nullptr;
        for (const auto& a : position.attacks)
            if (a.unit == int(i) && (!best || best->profit < a.profit)) best = &a;
        if (best) {
            auto& goal = goals[best->target];
            goal.assigned.push_back(i);
            if (best->turn == 1) goal.damage += best->damage;
            position.unit = i;
            position.target = best->target;
        }
        return displaced;
    };
    const auto select = [](IntVector weights, IntVector profits, unsigned capacity) {
        IntVector chosen(weights.size(), 0);
        const auto best = std::max_element(profits.begin(), profits.end());
        if (capacity && best != profits.end() && *best > 0) chosen[best - profits.begin()] = 1;
        return chosen;
    };
    const auto assignment = generalized_assignment(units.size(), positions.size(), [](IntVector&) {}, profit,
        [](unsigned, unsigned) { return 1u; }, [](unsigned) { return 1u; }, assign, select, 1);
    for (unsigned i = 0; i < units.size(); ++i) {
        if (assignment[i] < 0) continue;
        auto& order = orders[i];
        const auto& position = positions[assignment[i]];
        for (const auto& attack : position.attacks) {
            if (attack.unit != int(i) || !goals[attack.target].contains(i)) continue;
            order.SourceUnit.Set(Simulation::UnitLifetime::GetComponentID(*units[i]));
            order.MovePosition = position.location;
            order.CurrentPosition = units[i]->GetLocation();
            order.AttackPosition = attack.turn == 1 ? goals[attack.target].location : PlotCoord::Default();
            order.MoveIndex = 1;
            order.MyDamage = units[i]->health.damage;
            const auto& goal = goals[attack.target];
            order.TargetIsReligious = goal.religious;
            order.TargetMustBeCaptured = goal.capture;
            order.TargetMustBePlundered = goal.plunder;
            break;
        }
    }
    // 0x21a3010 prioritizes a unit vacating another unit's destination.
    const auto before = [&](const CombatOrders& a, const CombatOrders& b) {
        if (a.MovePosition.IsValid() != b.MovePosition.IsValid()) return a.MovePosition.IsValid();
        if (a.CurrentPosition.IsValid() != b.CurrentPosition.IsValid()) return !a.CurrentPosition.IsValid();
        if (a.MovePosition.IsValid() && a.MovePosition == b.CurrentPosition) return false;
        if (a.CurrentPosition.IsValid() && a.CurrentPosition == b.MovePosition) return true;
        const auto da = map.GetPlotDistance(a.CurrentPosition, a.MovePosition);
        const auto db = map.GetPlotDistance(b.CurrentPosition, b.MovePosition);
        if (da != db) return da < db;
        if (a.MyDamage != b.MyDamage) return a.MyDamage < b.MyDamage;
        return a.SourceUnit.GetID() < b.SourceUnit.GetID();
    };
    // XP2 merge_sort_buffer (0x21a2da0) splits at floor(n/2) down to
    // singletons. Vacating dependencies can cycle, so a host stable_sort
    // with a different comparison sequence can produce different orders.
    CombatOrderVector scratch;
    scratch.resize(orders.size());
    const auto sort = [&](auto& self, unsigned first, unsigned last) -> void {
        if (last - first < 2) return;
        const auto mid = first + (last - first) / 2;
        self(self, first, mid);
        self(self, mid, last);
        auto left = first, right = mid;
        for (auto i = first; i < last; ++i) {
            // 0x21a2f90 compares right to left and keeps the left on a tie.
            const bool takeRight = left == mid || (right < last && before(orders[right], orders[left]));
            scratch[i] = orders[takeRight ? right++ : left++];
        }
        for (auto i = first; i < last; ++i) orders[i] = scratch[i];
    };
    sort(sort, 0, orders.size());
}

// Linux XP2 RVA 0x219e910
void Tactical::ExecuteAttack(const GameCore::AI::CombatOrderVector & orders) {
    auto& player = *m_pPlayer;
    auto& roster = *player.EditUnits();
    auto lookup = [&](const CombatOrders& order) -> Unit::Instance* {
        if (order.MoveIndex < 0) return nullptr;
        return roster.FindByID(order.SourceUnit.GetID());
    };
    auto& game = *player.game;
    for (const auto& order : orders) {
        auto* unit = lookup(order);
        const auto p = order.MovePosition;
        if (!unit || unit->operations.IsDelayedDeath() || unit->GetLocation() == p) continue;
        auto& manager = game.commands->worlds.formation->operations(*unit);
        manager.Add(Unit::Operations::SwapUnits::MakeRequest(*manager.context.registry, p.x, p.y, 0));
        if (unit->GetLocation() == p) continue;
        const auto& rules = *manager.moves->placement_rules;
        // Read the live layer after the swap attempt, including any partial
        // movement of a formation. A planner's occupancy snapshot can be stale.
        const auto& container = game.grants->occupants;
        std::vector<const Simulation::Movement::Unit*> occupants;
        for (const auto& key : container.GetUnits(p, unit->GetLocationLayer(container))) {
            if (const auto* member = Planning::targetUnit(*game.grants, key))
                occupants.push_back(&game.grants->players.at(int(key.GetOwner())).movement.units.at(member->GetID()));
        }
        if (rules.HasVisibleEnemyUnit(player.id, occupants) ||
            rules.GetFriendlyUnitsOfTypeCount(occupants, false)) continue;
        manager.Add(Unit::Operations::MoveTo::MakeRequest(manager.context, p.x, p.y, 0));
    }
    const auto finish = [&](Unit::Instance& unit, const CombatOrders& order) {
        const auto command = [&](const Unit::Commands::Request& request) {
            Simulation::UnitCommands::Actor actor{game.commands->worlds.formation->operations(unit),
                                                   unit, nullptr, &game.processor};
            if (game.commands->CanStart(actor, request, false, nullptr)) game.commands->Start(actor, request);
        };
        if (order.TargetMustBePlundered) command(Unit::Commands::PlunderTradeRoute::MakeRequest(*game.commands));
        if (order.TargetIsReligious) command(Unit::Commands::CondemnHeretic::MakeRequest(*game.commands));
        game.commands->worlds.formation->lifetime.FinishMoves(unit);
        player.roster->manager.SetProcessedTurn(unit.GetID(), true);
        RemoveUnitFromTurnList(unit.GetID());
    };
    // Each pass re-reads the roster. The last pass has no CanMove gate.
    for (bool bombard : {true, false}) {
        for (const auto& order : orders) {
            if (order.TargetMustBeCaptured) continue;
            auto* unit = lookup(order);
            if (!unit) continue;
            const auto& moving = roster.movement.units.at(unit->GetID());
            bool preferMelee = false;
            if (!bombard && unit->health.GetCombat(false) > moving.ranged_combat) {
                const auto* planner = unit->GetAiPlanner();
                preferMelee = planner && planner->CanReach(order.AttackPosition, 1, false, 0, nullptr);
            }
            if (unit->operations.IsDelayedDeath() || !moving.CanMove() ||
                (bombard ? moving.bombard_combat : moving.ranged_combat) <= 0 || preferMelee) continue;
            if (order.AttackPosition.IsValid()) {
                auto& manager = game.commands->worlds.formation->operations(*unit);
                Simulation::SkipTurn::Request request;
                // Both ranged passes call Add even if the request is empty.
                (void)Unit::Operations::RangeAttack::MakeRequest(*manager.context.registry, order.AttackPosition, request);
                manager.Add(request);
            }
            finish(*unit, order);
        }
    }
    for (const auto& order : orders) {
        auto* unit = lookup(order);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        if (order.AttackPosition.IsValid()) {
            auto& manager = game.commands->worlds.formation->operations(*unit);
            Simulation::SkipTurn::Request request;
            if (Unit::Operations::MoveTo::MakeRequest(*manager.context.registry, order.AttackPosition, request)) {
                request.parameters->modifiers = 0x10;
                manager.Add(request);
            }
        }
        finish(*unit, order);
    }
}

// Linux XP2 RVA 0x219f0f0
void Tactical::ExecuteChaseTargetMoves() {
    auto& roster = *m_pPlayer->EditUnits();
    const auto low = m_pPlayer->GetTargets().resolve("TARGET_LOW_PRIORITY_UNIT");
    if (low == AiTargetType{-1}) return;
    for (const auto& candidate : m_UnitsForMove) {
        auto* unit = roster.FindByID(candidate.GetID());
        if (!unit || roster.movement.units.at(unit->GetID()).GetDomain() != 2) continue;
        const auto target = FindNearbyTarget(unit, 8, low);
        if (!target.IsValid() || !MoveToEmptySpaceNearTarget(unit, target, false)) continue;
        // ExecuteMoveToPlot already finishes the move. XP2 repeats both writes and the list append.
        m_pPlayer->game->commands->worlds.formation->lifetime.FinishMoves(*unit);
        m_pPlayer->roster->manager.SetProcessedTurn(unit->GetID(), true);
        RemoveUnitFromTurnList(unit->GetID());
    }
}

// Linux XP2 RVA 0x219f320
void Tactical::ExecuteCivilianAttack(const GameCore::AI::AiTarget & target) {
    auto& game = *m_pPlayer->game;
    auto& roster = *m_pPlayer->EditUnits();
    const auto finish = [&](Unit::Instance& unit) {
        game.commands->worlds.formation->lifetime.FinishMoves(unit);
        m_pPlayer->roster->manager.SetProcessedTurn(unit.GetID(), true);
        RemoveUnitFromTurnList(unit.GetID());
    };
    for (const auto& candidate : m_UnitsForMove) {
        auto* unit = roster.FindByID(candidate.GetID());
        if (!unit || !roster.movement.units.at(unit->GetID()).CanMove()) continue;
        auto& orders = game.commands->worlds.formation->operations(*unit);
        Simulation::SkipTurn::Request request;
        if (!orders.context.registry ||
            !Unit::Operations::MoveTo::MakeRequest(*orders.context.registry, target.Location, request))
            throw std::logic_error("civilian attack requires a registered MoveTo operation");
        request.parameters->modifiers = 0x10;
        orders.Add(request);
        const auto stats = tacticalStats(*m_pPlayer, *unit);
        if (!stats.GetRangedCombat() && !stats.GetBombardCombat()) finish(*unit);
        const auto* civilian = Planning::targetUnit(*game.grants, target.TargetId);
        if (!civilian || civilian->operations.IsDelayedDeath()) return;
    }
    for (const auto& candidate : m_UnitsForMove) {
        auto* unit = roster.FindByID(candidate.GetID());
        if (!unit || !roster.movement.units.at(unit->GetID()).CanMove()) continue;
        const auto stats = tacticalStats(*m_pPlayer, *unit);
        if (stats.GetRangedCombat() <= 0 && stats.GetBombardCombat() <= 0) continue;
        if (game.map->GetPlotDistance(unit->GetLocation(), target.Location) > unit->range) continue;
        auto& orders = game.commands->worlds.formation->operations(*unit);
        Simulation::SkipTurn::Request request;
        (void)Unit::Operations::RangeAttack::MakeRequest(*orders.context.registry, target.Location, request);
        orders.Add(request);
        finish(*unit);
    }
}

// Linux XP2 RVA 0x219f5d0
void Tactical::ExecuteCoastalRaids() {
    auto& roster = *m_pPlayer->EditUnits();
    for (const auto& candidate : m_UnitsForMove) {
        auto* unit = roster.FindByID(candidate.GetID());
        if (!unit || !roster.movement.units.at(unit->GetID()).CanMove()) continue;
        auto& orders = m_pPlayer->game->commands->worlds.formation->operations(*unit);
        const auto* raid = coastalRaidHandler(orders);
        if (!raid) continue;
        const auto& registry = *orders.context.registry;
        const auto& approach = candidate.GetIntermediateLocation();
        if (approach.IsValid()) {
            Simulation::SkipTurn::Request move;
            if (!Unit::Operations::MoveTo::MakeRequest(registry, approach, move))
                throw std::logic_error("coastal raid requires a registered MoveTo operation");
            move.parameters->modifiers = 0x10;
            orders.Add(move);
        }
        const auto& target = candidate.GetTarget()->plot;
        if (!raid->CanRaidPlot(orders, &target)) continue;
        Simulation::SkipTurn::Request request;
        Unit::Operations::CoastalRaid::MakeRequest(registry, target.GetLocation(), request);
        orders.Add(request);
    }
}

// Linux XP2 RVA 0x219f750
void Tactical::ExecuteHealMoves() {
    auto& game = *m_pPlayer->game;
    for (const auto& move : m_UnitsForMove) {
        auto* unit = m_pPlayer->EditUnits()->FindByID(move.GetID());
        if (!unit) continue;
        auto& orders = game.commands->worlds.formation->operations(*unit);
        Unit::Operations::Request request;
        if (orders.unit.GetDomain() == 0 &&
            game.map_instance->View(game.map->GetPlotIndex(unit->GetLocation())).tile().GetOwner() != unit->GetOwner()) {
            auto destination = PlotCoord::Default();
            int bestDistance = -1;
            for (const auto& [slot, city] : m_pPlayer->GetCities()->GetList()) {
                const int distance = game.map->GetPlotDistance(unit->GetLocation(), city.GetLocation());
                if (bestDistance >= 0 && distance >= bestDistance) continue;
                destination = city.GetLocation();
                bestDistance = game.map->GetPlotDistance(unit->GetLocation(), city.GetLocation());
            }
            // At 0x219f9de both successful placement results bypass MoveTo.
            if (destination.IsValid() &&
                game.grants->IsValidLocation(*unit, destination, 0x10, &destination, INT32_MAX) == 0)
                request = Unit::Operations::Request{Unit::Operations::MoveTo::MakeRequest(
                    orders.context, destination.x, destination.y, 0)};
        } else {
            request = Unit::Operations::Request{Simulation::Fortify::IsFortifyable(orders.unit)
                ? Unit::Operations::Fortify::MakeRequest(orders.context)
                : Unit::Operations::SkipTurn::MakeRequest(orders.context)};
        }
        orders.Add(request.queueRequest());
        m_pPlayer->roster->manager.SetProcessedTurn(unit->GetID(), true);
        RemoveUnitFromTurnList(unit->GetID());
    }
}

// Linux XP2 RVA 0x219fa50
void Tactical::ExecuteLeaderFormationMoves() {
    auto& game = *m_pPlayer->game;
    auto& commands = *game.commands;
    for (const auto& move : m_UnitsForMove) {
        auto* unit = m_pPlayer->EditUnits()->FindByID(move.GetID());
        if (!unit) continue;
        auto& orders = commands.worlds.formation->operations(*unit);
        const auto* target = move.GetTarget();
        const auto location = target->plot.GetLocation();
        orders.Add(Unit::Operations::MoveTo::MakeRequest(orders.context, location.x, location.y, 0));
        if (unit->GetPlot(*game.map) == &target->plot) {
            Unit::Commands::Request command;
            const IDType partner = move.GetAuxIntData();
            Unit::Commands::EnterFormation::MakeRequests(commands, {PlayerTypes(m_pPlayer->id), partner, Player::ComponentID::UNIT}, command);
            Simulation::UnitCommands::Actor actor{orders, *unit};
            if (commands.CanStart(actor, command, false, nullptr)) {
                commands.Start(actor, command);
                if (auto* other = m_pPlayer->EditUnits()->FindByID(partner))
                    m_pPlayer->roster->manager.SetProcessedTurn(other->GetID(), true);
            }
        }
        m_pPlayer->roster->manager.SetProcessedTurn(unit->GetID(), true);
        RemoveUnitFromTurnList(unit->GetID());
    }
}

// Linux XP2 RVA 0x219fcb0
void Tactical::ExecuteMakeFormationMoves() {
    auto& roster = *m_pPlayer->EditUnits();
    auto& commands = *m_pPlayer->game->commands;
    for (const auto& move : m_UnitsForMove) {
        auto* unit = roster.FindByID(move.GetID());
        const auto* other = roster.FindByID(move.GetAuxIntData());
        if (!unit || !other || unit->operations.IsDelayedDeath() || other->operations.IsDelayedDeath()) continue;
        Unit::Commands::Request command;
        if (unit->military_formation == 0)
            Unit::Commands::FormCorps::MakeRequests(commands, m_pPlayer->id, move.GetAuxIntData(), command);
        else
            Unit::Commands::FormArmy::MakeRequests(commands, m_pPlayer->id, move.GetAuxIntData(), command);
        Simulation::UnitCommands::Actor actor{commands.worlds.formation->operations(*unit), *unit};
        if (!commands.CanStart(actor, command, false, nullptr)) continue;
        commands.Start(actor, command);
        m_pPlayer->roster->manager.SetProcessedTurn(unit->GetID(), true);
        RemoveUnitFromTurnList(unit->GetID());
    }
}

// Linux XP2 RVA 0x219fe60
void Tactical::ExecuteMovesToSafety() {
    const auto& influence = m_pPlayer->GetInfluenceMap();
    InfluenceMap::LocationVector reserved;
    reserved.reserve(m_UnitsForMove.size());
    for (const auto& move : m_UnitsForMove) {
        auto* unit = m_pPlayer->EditUnits()->FindByID(move.GetID());
        if (!unit) continue;
        const auto* formation = m_pPlayer->GetUnits()->movement.GetFormation(unit->GetID());
        const auto range = FixedPointT<8>::FromRaw(formation->GetMovesRemaining());
        const auto* plot = influence.GetSafestMovePlotFor(unit, range, &reserved, false, PlotCoord::Default(), 0);
        if (!plot) continue;
        reserved.push_back(plot->plot.GetLocation());
        ExecuteMoveToPlot(unit->GetID(), plot->plot.GetLocation(), false);
    }
}

namespace {
bool canMoveForRaid(Unit::Operations::Manager& orders, const PlotCoord& location) {
    if (!orders.unit.CanMove()) return false;
    if (!orders.formation || !orders.moves || !orders.moves->placement_rules)
        throw std::logic_error("tactical raid requires formation placement");
    const auto& rules = *orders.moves->placement_rules;
    return orders.formation->formation.IsValidLocation(rules.units, location, 0, nullptr, INT32_MAX,
                                                       {}, rules.Validator()) != 0;
}
} // namespace

// Linux XP2 RVA 0x219fff0
void Tactical::ExecutePillage(const GameCore::AI::AiTarget & target) {
    auto& game = *m_pPlayer->game;
    const auto& targets = m_pPlayer->GetTargets();
    for (const auto& candidate : m_UnitsForMove) {
        auto* unit = m_pPlayer->EditUnits()->FindByID(candidate.GetID());
        if (!unit || unit->operations.IsDelayedDeath() || unit->health.IsDead() || !unit->GetLocation().IsValid())
            continue;
        if (unit->GetLocation() != target.Location) {
            const auto current = game.map_instance->View(unit->GetPlot(*game.map)->index);
            if (current.tile().GetImprovementType() != -1 && target.TargetType == targets.resolve("TARGET_ENEMY_IMPROVEMENT"))
                continue;
            if (current.GetDistrictType() != -1 && target.TargetType == targets.resolve("TARGET_ENEMY_PASSIVE_DISTRICT"))
                continue;
        }
        auto& orders = game.commands->worlds.formation->operations(*unit);
        if (canMoveForRaid(orders, target.Location)) {
            if (unit->GetLocation() != target.Location) ExecuteMoveToPlot(candidate.GetID(), target.Location, true);
            if (unit->GetLocation().IsValid() && !unit->operations.IsDelayedDeath()) {
                orders.Add(Unit::Operations::Pillage::MakeRequest(orders.context));
                orders.Add(Unit::Operations::SkipTurn::MakeRequest(orders.context));
            }
            RemoveUnitFromTurnList(unit->GetID());
            m_pPlayer->roster->manager.SetProcessedTurn(unit->GetID(), true);
        }
        if (unit->GetLocation() == target.Location) break;
    }
}

// Linux XP2 RVA 0x21a0300
void Tactical::ExecutePlunder(const GameCore::AI::AiTarget & target) {
    auto& game = *m_pPlayer->game;
    for (const auto& candidate : m_UnitsForMove) {
        auto* unit = m_pPlayer->EditUnits()->FindByID(candidate.GetID());
        if (!unit || unit->operations.IsDelayedDeath() || unit->health.IsDead() || !unit->GetLocation().IsValid())
            continue;
        auto& commands = *game.commands;
        auto& orders = commands.worlds.formation->operations(*unit);
        if (canMoveForRaid(orders, target.Location)) {
            if (unit->GetLocation() != target.Location) ExecuteMoveToPlot(candidate.GetID(), target.Location, true);
            if (unit->GetLocation().IsValid() && !unit->operations.IsDelayedDeath()) {
                Simulation::UnitCommands::Actor actor{orders, *unit, nullptr, &game.processor};
                if (commands.CanStart(actor, Unit::Commands::PlunderTradeRoute::MakeRequest(commands), false, nullptr))
                    commands.Start(actor, Unit::Commands::PlunderTradeRoute::MakeRequest(commands));
            }
            RemoveUnitFromTurnList(unit->GetID());
            m_pPlayer->roster->manager.SetProcessedTurn(unit->GetID(), true);
        }
        if (unit->GetLocation() == target.Location) break;
    }
}

// Linux XP2 RVA 0x21a0590
void Tactical::ExecutePromotions() {
    for (const auto& move : m_UnitsForMove) {
        auto* unit = m_pPlayer->EditUnits()->FindByID(move.GetID());
        if (!unit) continue;
        const auto choice = Simulation::ChooseUnitPromotion(*m_pPlayer, *unit);
        if (choice == UnitPromotionTypes{-1}) continue;
        auto& commands = *m_pPlayer->game->commands;
        auto& state = *commands.worlds.formation;
        Simulation::UnitCommands::Actor actor{state.operations(*unit), *unit};
        actor.operations.Clear();
        Unit::Commands::Request command;
        Unit::Commands::Promote::MakeRequests(commands, int(choice), command);
        auto& xp = m_pPlayer->game->grants->GetExperience(*unit);
        Simulation::UnitCommands::Promotions promotions{xp, state.military(m_pPlayer->id).health,
            Context::Globals::GetParameters()->EXPERIENCE_PROMOTE_HEALED()};
        promotions.signals = m_pPlayer->game->signals.get();
        actor.promotions = &promotions;
        if (commands.CanStart(actor, command, false, nullptr)) commands.Start(actor, command);
        m_pPlayer->roster->manager.SetProcessedTurn(unit->GetID(), true);
        RemoveUnitFromTurnList(unit->GetID());
    }
}

// Linux XP2 RVA 0x21a0970
void Tactical::RemoveUnitFromTurnList(GameCore::IDType unit) {
    if (std::find(m_CurrentTurnUnits.begin(), m_CurrentTurnUnits.end(), unit) != m_CurrentTurnUnits.end())
        m_usedUnits.push_back(unit);
}

// Linux XP2 RVA 0x21a09f0
void Tactical::ExecuteMoveToPlot(GameCore::IDType id, GameCore::PlotCoord kLocation, bool bSaveMoves) {
    auto* unit = m_pPlayer->EditUnits()->FindByID(id);
    if (!unit) return;
    auto& state = *m_pPlayer->game->commands->worlds.formation;
    auto& orders = state.operations(*unit);
    if (kLocation == unit->GetLocation()) {
        if (Simulation::Fortify::IsFortifyable(orders.unit))
            orders.Add(Unit::Operations::Fortify::MakeRequest(orders.context));
    } else {
        orders.Add(Unit::Operations::MoveTo::MakeRequest(orders.context, kLocation.x, kLocation.y, 0x10));
    }
    if (!bSaveMoves) state.lifetime.FinishMoves(*unit);
    if (orders.unit.GetMovesRemaining() == 0) RemoveUnitFromTurnList(unit->GetID());
    m_pPlayer->roster->manager.SetProcessedTurn(unit->GetID(), true);
}

// Linux XP2 RVA 0x21a0b40
GameCore::PlotCoord Tactical::FindNearbyTarget(GameCore::Unit::Instance * pUnit, int iRange, GameCore::AI::AiTargetType eType) {
    const auto* planner = pUnit->GetAiPlanner();
    const auto& targets = m_pPlayer->GetTargets();
    auto result = PlotCoord::Default();
    for (const auto& target : targets) {
        if (eType == AiTargetType{-1}) {
            if (target.TargetType != targets.resolve("TARGET_HIGH_PRIORITY_UNIT") &&
                target.TargetType != targets.resolve("TARGET_MEDIUM_PRIORITY_UNIT") &&
                target.TargetType != targets.resolve("TARGET_LOW_PRIORITY_UNIT")) continue;
        } else if (target.TargetType != eType) continue;
        const int distance = m_pPlayer->game->map->GetPlotDistance(pUnit->GetLocation(), target.Location);
        if (!distance) return target.Location;
        // At 0x21a0c6e the best-turn counter stays at two, so each later hit replaces the last.
        if (distance < iRange && planner && planner->CanReach(target.Location, 2, false, 0, nullptr))
            result = target.Location;
    }
    return result;
}

// XP2 pending 0x21a1020
int Tactical::EstimateDamageToTarget(const GameCore::AI::AiTarget & target, const GameCore::Map::Plot::Instance * plot) {
    /* XP2 assembly
    0x21a1020: push   rbp
    0x21a1021: push   r15
    0x21a1023: push   r14
    0x21a1025: push   r13
    0x21a1027: push   r12
    0x21a1029: push   rbx
    0x21a102a: sub    rsp,0xfc8
    0x21a1031: mov    r14,rsi
    0x21a1034: mov    r13,rdi
    0x21a1037: lea    rbx,[rsp+0x20]
    0x21a103c: mov    rdi,rbx
    0x21a103f: mov    rsi,rdx
    0x21a1042: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21a1047: mov    rdi,QWORD PTR [r13+0xa0]
    0x21a104e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21a1053: xor    ecx,ecx
    0x21a1055: mov    QWORD PTR [rsp+0x10],rcx
    0x21a105a: mov    esi,0xffffffff
    0x21a105f: xor    ecx,ecx
    0x21a1061: mov    r8d,0x1
    0x21a1067: mov    rdi,rbx
    0x21a106a: mov    edx,eax
    0x21a106c: call   1ee2ad0 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x21a1071: mov    QWORD PTR [rsp+0x18],rax
    0x21a1076: lea    r12,[r13+0x198]
    0x21a107d: mov    rdi,r12
    0x21a1080: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21a1085: test   eax,eax
    0x21a1087: je     21a125d
    0x21a108d: xor    ebp,ebp
    0x21a108f: xor    eax,eax
    0x21a1091: mov    QWORD PTR [rsp+0x10],rax
    0x21a1096: mov    DWORD PTR [rsp+0xc],0x0
    0x21a109e: mov    DWORD PTR [rsp+0x8],0x0
    0x21a10a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21a10b0: mov    rdi,QWORD PTR [r13+0xa0]
    0x21a10b7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21a10bc: mov    rbx,rax
    0x21a10bf: mov    rdi,r12
    0x21a10c2: mov    rsi,rbp
    0x21a10c5: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21a10ca: mov    rdi,rax
    0x21a10cd: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x21a10d2: mov    rdi,rbx
    0x21a10d5: mov    esi,eax
    0x21a10d7: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21a10dc: mov    r15,rax
    0x21a10df: mov    eax,DWORD PTR [r14]
    0x21a10e2: mov    rcx,QWORD PTR [rip+0x197ef8f]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x21a10e9: cmp    eax,DWORD PTR [rcx]
    0x21a10eb: jl     21a1246
    0x21a10f1: cmp    QWORD PTR [rsp+0x18],0x0
    0x21a10f7: je     21a1246
    0x21a10fd: mov    rcx,QWORD PTR [rip+0x1965244]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x21a1104: cmp    eax,DWORD PTR [rcx]
    0x21a1106: jg     21a1246
    0x21a110c: lea    rdi,[rsp+0x20]
    0x21a1111: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x21a1116: mov    rdi,r15
    0x21a1119: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x21a111e: cmp    eax,0x1
    0x21a1121: jne    21a1170
    0x21a1123: mov    edi,0x46a0d8c5
    0x21a1128: mov    r8d,0x40
    0x21a112e: mov    rsi,r15
    0x21a1131: mov    rdx,QWORD PTR [rsp+0x18]
    0x21a1136: lea    rcx,[rsp+0x20]
    0x21a113b: call   1e9f770 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::CombatTypes, GameCore::Unit::Instance*, GameCore::Unit::Instance*, GameCore::Combat::Results*, unsigned int)@plt>
    0x21a1140: test   al,al
    0x21a1142: je     21a1200
    0x21a1148: mov    esi,0x1
    0x21a114d: lea    rdi,[rsp+0x20]
    0x21a1152: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21a1157: mov    DWORD PTR [rsp+0xc],eax
    0x21a115b: xor    esi,esi
    0x21a115d: lea    rdi,[rsp+0x20]
    0x21a1162: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21a1167: mov    DWORD PTR [rsp+0x8],eax
    0x21a116b: jmp    21a1200
    0x21a1170: mov    rdi,r15
    0x21a1173: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x21a1178: test   eax,eax
    0x21a117a: jle    21a11ba
    0x21a117c: mov    edi,0x2ec4ce4d
    0x21a1181: mov    r8d,0x40
    0x21a1187: mov    rsi,r15
    0x21a118a: mov    rdx,QWORD PTR [rsp+0x18]
    0x21a118f: lea    rcx,[rsp+0x20]
    0x21a1194: call   1e9f770 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::CombatTypes, GameCore::Unit::Instance*, GameCore::Unit::Instance*, GameCore::Combat::Results*, unsigned int)@plt>
    0x21a1199: test   al,al
    0x21a119b: je     21a1200
    0x21a119d: mov    esi,0x1
    0x21a11a2: lea    rdi,[rsp+0x20]
    0x21a11a7: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21a11ac: mov    DWORD PTR [rsp+0xc],eax
    0x21a11b0: mov    DWORD PTR [rsp+0x8],0x0
    0x21a11b8: jmp    21a1200
    0x21a11ba: mov    edi,0x2ca3edd1
    0x21a11bf: mov    r8d,0x40
    0x21a11c5: mov    rsi,r15
    0x21a11c8: mov    rdx,QWORD PTR [rsp+0x18]
    0x21a11cd: lea    rcx,[rsp+0x20]
    0x21a11d2: call   1e9f770 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::CombatTypes, GameCore::Unit::Instance*, GameCore::Unit::Instance*, GameCore::Combat::Results*, unsigned int)@plt>
    0x21a11d7: test   al,al
    0x21a11d9: je     21a1200
    0x21a11db: mov    esi,0x1
    0x21a11e0: lea    rdi,[rsp+0x20]
    0x21a11e5: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21a11ea: mov    DWORD PTR [rsp+0xc],eax
    0x21a11ee: xor    esi,esi
    0x21a11f0: lea    rdi,[rsp+0x20]
    0x21a11f5: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21a11fa: mov    DWORD PTR [rsp+0x8],eax
    0x21a11fe: xchg   ax,ax
    0x21a1200: mov    rdi,r12
    0x21a1203: mov    rsi,rbp
    0x21a1206: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21a120b: mov    rdi,rax
    0x21a120e: mov    ebx,DWORD PTR [rsp+0xc]
    0x21a1212: mov    esi,ebx
    0x21a1214: call   1f42da0 <GameCore::AI::TacticalUnit::SetExpectedTargetDamage(int)@plt>
    0x21a1219: mov    rdi,r12
    0x21a121c: mov    rsi,rbp
    0x21a121f: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21a1224: mov    rdi,rax
    0x21a1227: mov    esi,DWORD PTR [rsp+0x8]
    0x21a122b: call   1e7d890 <GameCore::AI::TacticalUnit::SetExpectedSelfDamage(int)@plt>
    0x21a1230: mov    rax,QWORD PTR [rsp+0x10]
    0x21a1235: add    eax,ebx
    0x21a1237: mov    QWORD PTR [rsp+0x10],rax
    0x21a123c: lea    rdi,[rsp+0x20]
    0x21a1241: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21a1246: add    rbp,0x1
    0x21a124a: mov    rdi,r12
    0x21a124d: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21a1252: mov    eax,eax
    0x21a1254: cmp    rbp,rax
    0x21a1257: jb     21a10b0
    0x21a125d: mov    rax,QWORD PTR [rsp+0x10]
    0x21a1262: add    rsp,0xfc8
    0x21a1269: pop    rbx
    0x21a126a: pop    r12
    0x21a126c: pop    r13
    0x21a126e: pop    r14
    0x21a1270: pop    r15
    0x21a1272: pop    rbp
    0x21a1273: ret
    0x21a1274: mov    rbx,rax
    0x21a1277: lea    rdi,[rsp+0x20]
    0x21a127c: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21a1281: mov    rdi,rbx
    0x21a1284: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21a1020);
}

const MoveList& Tactical::priorities() const { return m_prioritizedMoves.m_value; }

const IdList& Tactical::remainingUnits() const { return m_CurrentTurnUnits; }

const IdList& Tactical::usedUnits() const { return m_usedUnits; }

} // namespace GameCore::AI
