#include "xp2/GameCore/AI/CityManager.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fcf530
void CityManager::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x1fcf530: push   r14
    0x1fcf532: push   rbx
    0x1fcf533: push   rax
    0x1fcf534: mov    rbx,rsi
    0x1fcf537: mov    r14,rdi
    0x1fcf53a: lea    rsi,[rip+0xe2c6df]        # 2dfbc20 <GameCore::AI::CurrentVersion>
    0x1fcf541: mov    rdi,rbx
    0x1fcf544: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x1fcf549: mov    rdi,QWORD PTR [r14]
    0x1fcf54c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x1fcf551: mov    DWORD PTR [rsp+0x4],eax
    0x1fcf555: lea    rsi,[rsp+0x4]
    0x1fcf55a: mov    rdi,rbx
    0x1fcf55d: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x1fcf562: lea    rsi,[r14+0x60]
    0x1fcf566: mov    rdi,rbx
    0x1fcf569: call   1e33b30 <Serialization::OStream& Serialization::operator<< <GameCore::AI::CityBuild, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u> const&)@plt>
    0x1fcf56e: add    rsp,0x8
    0x1fcf572: pop    rbx
    0x1fcf573: pop    r14
    0x1fcf575: ret
    */
    xp2::unimplemented(0x1fcf530);
}

// XP2 pending 0x1fcf5a0
void CityManager::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x1fcf5a0: push   rbp
    0x1fcf5a1: push   r14
    0x1fcf5a3: push   rbx
    0x1fcf5a4: sub    rsp,0x10
    0x1fcf5a8: mov    r14,rsi
    0x1fcf5ab: mov    rbx,rdi
    0x1fcf5ae: lea    rsi,[rsp+0xc]
    0x1fcf5b3: mov    rdi,r14
    0x1fcf5b6: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x1fcf5bb: mov    ebp,DWORD PTR [rsp+0xc]
    0x1fcf5bf: mov    DWORD PTR [rsp+0x8],0x2
    0x1fcf5c7: mov    rdi,QWORD PTR [rbx]
    0x1fcf5ca: test   rdi,rdi
    0x1fcf5cd: je     1fcf5d6
    0x1fcf5cf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x1fcf5d4: jmp    1fcf5db
    0x1fcf5d6: mov    eax,0xffffffff
    0x1fcf5db: mov    DWORD PTR [rsp+0x4],eax
    0x1fcf5df: mov    rsi,rsp
    0x1fcf5e2: lea    rcx,[rsp+0x8]
    0x1fcf5e7: lea    r8,[rsp+0x4]
    0x1fcf5ec: mov    rdi,r14
    0x1fcf5ef: mov    edx,ebp
    0x1fcf5f1: call   1ebf120 <Serialization::IStream& Serialization::ReadVersioned<GameCore::PlayerTypes, GameCore::PlayerTypes>(Serialization::IStream&, GameCore::PlayerTypes&, int, int&&, GameCore::PlayerTypes&&)@plt>
    0x1fcf5f6: cmp    DWORD PTR [rsp],0xffffffff
    0x1fcf5fa: je     1fcf614
    0x1fcf5fc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x1fcf601: mov    esi,DWORD PTR [rsp]
    0x1fcf604: mov    rdi,rax
    0x1fcf607: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fcf60c: mov    rsi,rax
    0x1fcf60f: mov    QWORD PTR [rbx],rsi
    0x1fcf612: jmp    1fcf61c
    0x1fcf614: mov    rsi,QWORD PTR [rbx]
    0x1fcf617: test   rsi,rsi
    0x1fcf61a: je     1fcf624
    0x1fcf61c: mov    rdi,rbx
    0x1fcf61f: call   1f59e30 <GameCore::AI::CityManager::Initialize(GameCore::Player::Instance*)@plt>
    0x1fcf624: add    rbx,0x60
    0x1fcf628: mov    rdi,r14
    0x1fcf62b: mov    rsi,rbx
    0x1fcf62e: call   1e53f80 <Serialization::IStream& Serialization::operator>><GameCore::AI::CityBuild, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>&)@plt>
    0x1fcf633: add    rsp,0x10
    0x1fcf637: pop    rbx
    0x1fcf638: pop    r14
    0x1fcf63a: pop    rbp
    0x1fcf63b: ret
    */
    xp2::unimplemented(0x1fcf5a0);
}

// XP2 pending 0x1fcf640
CityManager::CityManager(GameCore::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x1fcf640: push   rbp
    0x1fcf641: push   r15
    0x1fcf643: push   r14
    0x1fcf645: push   r13
    0x1fcf647: push   r12
    0x1fcf649: push   rbx
    0x1fcf64a: push   rax
    0x1fcf64b: mov    rbx,rdi
    0x1fcf64e: mov    QWORD PTR [rbx],rsi
    0x1fcf651: mov    DWORD PTR [rbx+0x8],0x0
    0x1fcf658: lea    r14,[rbx+0x10]
    0x1fcf65c: mov    rdi,r14
    0x1fcf65f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x1fcf664: lea    r15,[rbx+0x20]
    0x1fcf668: mov    rdi,r15
    0x1fcf66b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x1fcf670: lea    r13,[rbx+0x30]
    0x1fcf674: mov    rdi,r13
    0x1fcf677: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x1fcf67c: lea    rbp,[rbx+0x40]
    0x1fcf680: mov    rdi,rbp
    0x1fcf683: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x1fcf688: lea    r12,[rbx+0x50]
    0x1fcf68c: mov    rdi,r12
    0x1fcf68f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x1fcf694: add    rbx,0x60
    0x1fcf698: mov    rdi,rbx
    0x1fcf69b: call   1f1c3e0 <RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::RecycledIDContainer()@plt>
    0x1fcf6a0: add    rsp,0x8
    0x1fcf6a4: pop    rbx
    0x1fcf6a5: pop    r12
    0x1fcf6a7: pop    r13
    0x1fcf6a9: pop    r14
    0x1fcf6ab: pop    r15
    0x1fcf6ad: pop    rbp
    0x1fcf6ae: ret
    0x1fcf6af: mov    rbx,rax
    0x1fcf6b2: mov    rdi,r12
    0x1fcf6b5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fcf6ba: jmp    1fcf6bf
    0x1fcf6bc: mov    rbx,rax
    0x1fcf6bf: mov    rdi,rbp
    0x1fcf6c2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fcf6c7: jmp    1fcf6cc
    0x1fcf6c9: mov    rbx,rax
    0x1fcf6cc: mov    rdi,r13
    0x1fcf6cf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fcf6d4: jmp    1fcf6d9
    0x1fcf6d6: mov    rbx,rax
    0x1fcf6d9: mov    rdi,r15
    0x1fcf6dc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fcf6e1: jmp    1fcf6e6
    0x1fcf6e3: mov    rbx,rax
    0x1fcf6e6: mov    rdi,r14
    0x1fcf6e9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fcf6ee: mov    rdi,rbx
    0x1fcf6f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fcf640);
}

// XP2 pending 0x1fcf700
CityManager::~CityManager() {
    /* XP2 assembly
    0x1fcf700: push   rbx
    0x1fcf701: mov    rbx,rdi
    0x1fcf704: lea    rdi,[rbx+0x60]
    0x1fcf708: call   1fad4c0 <RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::~RecycledIDContainer()@plt>
    0x1fcf70d: lea    rdi,[rbx+0x50]
    0x1fcf711: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fcf716: lea    rdi,[rbx+0x40]
    0x1fcf71a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fcf71f: lea    rdi,[rbx+0x30]
    0x1fcf723: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fcf728: lea    rdi,[rbx+0x20]
    0x1fcf72c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fcf731: add    rbx,0x10
    0x1fcf735: mov    rdi,rbx
    0x1fcf738: pop    rbx
    0x1fcf739: jmp    1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    */
    xp2::unimplemented(0x1fcf700);
}

// XP2 pending 0x1fcfe00
void CityManager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x1fcfe00: push   rbp
    0x1fcfe01: push   r14
    0x1fcfe03: push   rbx
    0x1fcfe04: sub    rsp,0x10
    0x1fcfe08: mov    ebp,esi
    0x1fcfe0a: mov    rbx,rdi
    0x1fcfe0d: add    rbx,0x60
    0x1fcfe11: mov    rdi,rbx
    0x1fcfe14: call   1eef680 <RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::begin()@plt>
    0x1fcfe19: mov    QWORD PTR [rsp+0x8],rax
    0x1fcfe1e: mov    rdi,rbx
    0x1fcfe21: call   1f22940 <RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::end()@plt>
    0x1fcfe26: mov    QWORD PTR [rsp],rax
    0x1fcfe2a: lea    rdi,[rsp+0x8]
    0x1fcfe2f: mov    rsi,rsp
    0x1fcfe32: call   1f6d4b0 <RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::iterator const&)@plt>
    0x1fcfe37: test   al,al
    0x1fcfe39: je     1fcfe79
    0x1fcfe3b: lea    rbx,[rsp+0x8]
    0x1fcfe40: mov    r14,rsp
    0x1fcfe43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fcfe50: mov    rdi,rbx
    0x1fcfe53: call   1e7a5b0 <RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::iterator::operator*()@plt>
    0x1fcfe58: mov    rdi,rax
    0x1fcfe5b: mov    esi,ebp
    0x1fcfe5d: call   1e47c00 <GameCore::AI::CityBuild::AddPlayerAgenda(GameCore::AgendaTypes)@plt>
    0x1fcfe62: mov    rdi,rbx
    0x1fcfe65: call   1e92ed0 <RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::iterator::operator++()@plt>
    0x1fcfe6a: mov    rdi,rbx
    0x1fcfe6d: mov    rsi,r14
    0x1fcfe70: call   1f6d4b0 <RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::iterator const&)@plt>
    0x1fcfe75: test   al,al
    0x1fcfe77: jne    1fcfe50
    0x1fcfe79: add    rsp,0x10
    0x1fcfe7d: pop    rbx
    0x1fcfe7e: pop    r14
    0x1fcfe80: pop    rbp
    0x1fcfe81: ret
    */
    xp2::unimplemented(0x1fcfe00);
}

// XP2 pending 0x1fcfe90
void CityManager::Uninitialize() {
    /* XP2 assembly
    0x1fcfe90: push   rbx
    0x1fcfe91: mov    rbx,rdi
    0x1fcfe94: mov    DWORD PTR [rbx+0x8],0x3
    0x1fcfe9b: mov    rdi,QWORD PTR [rbx]
    0x1fcfe9e: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x1fcfea3: lea    rdi,[rax+0x210]
    0x1fcfeaa: lea    rsi,[rbx+0x40]
    0x1fcfeae: call   1f26440 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x1fcfeb3: mov    rdi,QWORD PTR [rbx]
    0x1fcfeb6: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x1fcfebb: lea    rdi,[rax+0x1f8]
    0x1fcfec2: lea    rsi,[rbx+0x30]
    0x1fcfec6: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x1fcfecb: mov    rdi,QWORD PTR [rbx]
    0x1fcfece: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x1fcfed3: lea    rdi,[rax+0x228]
    0x1fcfeda: lea    rsi,[rbx+0x50]
    0x1fcfede: call   1f10db0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x1fcfee3: mov    rdi,QWORD PTR [rbx]
    0x1fcfee6: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x1fcfeeb: lea    rdi,[rax+0x1e0]
    0x1fcfef2: lea    rsi,[rbx+0x10]
    0x1fcfef6: call   1e51620 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x1fcfefb: mov    rdi,QWORD PTR [rbx]
    0x1fcfefe: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x1fcff03: lea    rdi,[rax+0x258]
    0x1fcff0a: lea    rsi,[rbx+0x20]
    0x1fcff0e: call   1f5abb0 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x1fcff13: mov    DWORD PTR [rbx+0x8],0x0
    0x1fcff1a: pop    rbx
    0x1fcff1b: ret
    */
    xp2::unimplemented(0x1fcfe90);
}

// XP2 pending 0x1fcff20
GameCore::AI::CityBuild * CityManager::Create() {
    /* XP2 assembly
    0x1fcff20: push   rbx
    0x1fcff21: sub    rsp,0x10
    0x1fcff25: mov    rbx,rdi
    0x1fcff28: mov    QWORD PTR [rsp],0x0
    0x1fcff30: call   1e79720 <GameCore::AI::CityManager::IsInitialized() const@plt>
    0x1fcff35: test   al,al
    0x1fcff37: je     1fcff5f
    0x1fcff39: add    rbx,0x60
    0x1fcff3d: mov    rsi,rsp
    0x1fcff40: mov    rdi,rbx
    0x1fcff43: call   1e54160 <RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::Add(GameCore::AI::CityBuild**)@plt>
    0x1fcff48: mov    DWORD PTR [rsp+0xc],eax
    0x1fcff4c: mov    edi,0x130
    0x1fcff51: add    rdi,QWORD PTR [rsp]
    0x1fcff55: lea    rsi,[rsp+0xc]
    0x1fcff5a: call   1ec76f0 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::CityBuild> >(FAutoVariable<unsigned int, GameCore::AI::CityBuild>&, unsigned int const&)@plt>
    0x1fcff5f: mov    rax,QWORD PTR [rsp]
    0x1fcff63: add    rsp,0x10
    0x1fcff67: pop    rbx
    0x1fcff68: ret
    */
    xp2::unimplemented(0x1fcff20);
}

// XP2 pending 0x1fcff70
GameCore::AI::CityBuild * CityManager::Find(GameCore::IDType id) {
    /* XP2 assembly
    0x1fcff70: add    rdi,0x60
    0x1fcff74: jmp    1e74bc0 <RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::Find(unsigned int) const@plt>
    */
    xp2::unimplemented(0x1fcff70);
}

// XP2 pending 0x1fcff80
void CityManager::Destroy(GameCore::AI::CityBuild * ai) {
    /* XP2 assembly
    0x1fcff80: test   rsi,rsi
    0x1fcff83: je     1fcff94
    0x1fcff85: mov    esi,DWORD PTR [rsi+0x140]
    0x1fcff8b: add    rdi,0x60
    0x1fcff8f: jmp    1ee0e70 <RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::Remove(unsigned int)@plt>
    0x1fcff94: ret
    */
    xp2::unimplemented(0x1fcff80);
}

// XP2 pending 0x1fd0030
xp2::Type<"FAutoArchive"> * CityManager::CreateCityBuildAi(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x1fd0030: push   r15
    0x1fd0032: push   r14
    0x1fd0034: push   rbx
    0x1fd0035: sub    rsp,0x10
    0x1fd0039: mov    r14,rsi
    0x1fd003c: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x1fd0041: lea    r15,[rsp+0x8]
    0x1fd0046: mov    rdi,r15
    0x1fd0049: mov    rsi,rax
    0x1fd004c: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x1fd0051: mov    rdi,r15
    0x1fd0054: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x1fd0059: mov    edi,eax
    0x1fd005b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fd0060: mov    rdi,rax
    0x1fd0063: call   1ed8c40 <GameCore::Player::Instance::GetCityManager()@plt>
    0x1fd0068: lea    rbx,[rax+0x60]
    0x1fd006c: mov    rdi,r15
    0x1fd006f: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x1fd0074: mov    rdi,rbx
    0x1fd0077: mov    esi,eax
    0x1fd0079: call   1f20c00 <RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::AddAt(unsigned int)@plt>
    0x1fd007e: mov    rbx,rax
    0x1fd0081: test   rbx,rbx
    0x1fd0084: je     1fd00ab
    0x1fd0086: mov    rdi,rbx
    0x1fd0089: call   1f1bf50 <GameCore::AI::CityBuild::GetAutoArchive()@plt>
    0x1fd008e: mov    rdi,rax
    0x1fd0091: mov    rsi,r14
    0x1fd0094: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x1fd0099: mov    rdi,rbx
    0x1fd009c: call   1fa36f0 <GameCore::AI::CityBuild::PostAutoArchiveCreate()@plt>
    0x1fd00a1: mov    rdi,rbx
    0x1fd00a4: call   1f1bf50 <GameCore::AI::CityBuild::GetAutoArchive()@plt>
    0x1fd00a9: jmp    1fd00ad
    0x1fd00ab: xor    eax,eax
    0x1fd00ad: add    rsp,0x10
    0x1fd00b1: pop    rbx
    0x1fd00b2: pop    r14
    0x1fd00b4: pop    r15
    0x1fd00b6: ret
    */
    xp2::unimplemented(0x1fd0030);
}

// XP2 pending 0x1fd00c0
bool CityManager::DestroyCityBuildAi(xp2::Type<"FAutoArchiveHeader"> & destroyArchive) {
    /* XP2 assembly
    0x1fd00c0: push   r14
    0x1fd00c2: push   rbx
    0x1fd00c3: push   rax
    0x1fd00c4: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x1fd00c9: mov    r14,rsp
    0x1fd00cc: mov    rdi,r14
    0x1fd00cf: mov    rsi,rax
    0x1fd00d2: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x1fd00d7: mov    rdi,r14
    0x1fd00da: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x1fd00df: mov    edi,eax
    0x1fd00e1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fd00e6: mov    rdi,rax
    0x1fd00e9: call   1ed8c40 <GameCore::Player::Instance::GetCityManager()@plt>
    0x1fd00ee: mov    rbx,rax
    0x1fd00f1: add    rbx,0x60
    0x1fd00f5: mov    rdi,r14
    0x1fd00f8: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x1fd00fd: mov    rdi,rbx
    0x1fd0100: mov    esi,eax
    0x1fd0102: call   1e74bc0 <RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::Find(unsigned int) const@plt>
    0x1fd0107: test   rax,rax
    0x1fd010a: je     1fd0122
    0x1fd010c: mov    rdi,rsp
    0x1fd010f: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x1fd0114: mov    rdi,rbx
    0x1fd0117: mov    esi,eax
    0x1fd0119: call   1ee0e70 <RecycledIDContainer<GameCore::AI::CityBuild, 8u, 16u>::Remove(unsigned int)@plt>
    0x1fd011e: mov    al,0x1
    0x1fd0120: jmp    1fd0124
    0x1fd0122: xor    eax,eax
    0x1fd0124: add    rsp,0x8
    0x1fd0128: pop    rbx
    0x1fd0129: pop    r14
    0x1fd012b: ret
    */
    xp2::unimplemented(0x1fd00c0);
}

// XP2 pending 0x1fd0700
bool CityManager::IsInitialized() const {
    /* XP2 assembly
    0x1fd0700: cmp    DWORD PTR [rdi+0x8],0x2
    0x1fd0704: sete   al
    0x1fd0707: ret
    */
    xp2::unimplemented(0x1fd0700);
}

} // namespace xp2::GameCore::AI
