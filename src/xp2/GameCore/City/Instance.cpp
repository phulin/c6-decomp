#include "xp2/GameCore/City/Instance.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x1fcd170
const GameCore::AI::CityBuild & Instance::GetCityBuildAI() const {
    /* XP2 assembly
    0x1fcd170: mov    rax,QWORD PTR [rdi+0x1958]
    0x1fcd177: ret
    */
    xp2::unimplemented(0x1fcd170);
}

// XP2 pending 0x1fe4b70
void Instance::SetCityBuildAI(GameCore::AI::CityBuild * ai) {
    /* XP2 assembly
    0x1fe4b70: mov    QWORD PTR [rdi+0x1958],rsi
    0x1fe4b77: ret
    */
    xp2::unimplemented(0x1fe4b70);
}

// XP2 pending 0x20214b0
GameCore::IDType Instance::GetAiController() const {
    /* XP2 assembly
    0x20214b0: mov    eax,DWORD PTR [rdi+0x14c0]
    0x20214b6: ret
    */
    xp2::unimplemented(0x20214b0);
}

// XP2 pending 0x21274c0
GameCore::AI::CityBuild & Instance::EditCityBuildAI() {
    /* XP2 assembly
    0x21274c0: mov    rax,QWORD PTR [rdi+0x1958]
    0x21274c7: ret
    */
    xp2::unimplemented(0x21274c0);
}

// XP2 pending 0x21d5240
int Instance::GetYieldModifier(GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x21d5240: push   rax
    0x21d5241: add    rdi,0x4b8
    0x21d5248: call   1f28f30 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int) const@plt>
    0x21d524d: mov    eax,DWORD PTR [rax]
    0x21d524f: pop    rcx
    0x21d5250: ret
    */
    xp2::unimplemented(0x21d5240);
}

// XP2 pending 0x2422c30
void Instance::ChangeMaxUnitLevel(int iDelta) {
    /* XP2 assembly
    0x2422c30: push   rax
    0x2422c31: add    esi,DWORD PTR [rdi+0x878]
    0x2422c37: add    rdi,0x868
    0x2422c3e: mov    DWORD PTR [rsp+0x4],esi
    0x2422c42: lea    rsi,[rsp+0x4]
    0x2422c47: call   1f40a30 <FAutoVariable<int, GameCore::City::Instance>::operator=(int&&)@plt>
    0x2422c4c: pop    rax
    0x2422c4d: ret
    */
    xp2::unimplemented(0x2422c30);
}

// XP2 pending 0x2717930
bool Instance::HasCityBuildAI() const {
    /* XP2 assembly
    0x2717930: cmp    QWORD PTR [rdi+0x1958],0x0
    0x2717938: setne  al
    0x271793b: ret
    */
    xp2::unimplemented(0x2717930);
}

// XP2 pending 0x2894350
Instance::~Instance() {
    /* XP2 assembly
    0x2894350: push   rbx
    0x2894351: mov    rbx,rdi
    0x2894354: call   1f394f0 <GameCore::City::Instance::~Instance()@plt>
    0x2894359: mov    rdi,rbx
    0x289435c: pop    rbx
    0x289435d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2894350);
}

// XP2 pending 0x2894370
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2894370: test   esi,esi
    0x2894372: sete   al
    0x2894375: ret
    */
    xp2::unimplemented(0x2894370);
}

// XP2 pending 0x2894380
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2894380: test   esi,esi
    0x2894382: sete   al
    0x2894385: ret
    */
    xp2::unimplemented(0x2894380);
}

// XP2 pending 0x2894b30
const char * Instance::GetName() const {
    /* XP2 assembly
    0x2894b30: add    rdi,0x8a8
    0x2894b37: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x2894b30);
}

// XP2 pending 0x2894b40
const GameCore::LocalizationString & Instance::GetLocalizedName() const {
    /* XP2 assembly
    0x2894b40: lea    rax,[rdi+0x8a8]
    0x2894b47: ret
    */
    xp2::unimplemented(0x2894b40);
}

// XP2 pending 0x2894c30
void Instance::SetLocalizedName(const GameCore::LocalizationString & szName) {
    /* XP2 assembly
    0x2894c30: push   r15
    0x2894c32: push   r14
    0x2894c34: push   r12
    0x2894c36: push   rbx
    0x2894c37: sub    rsp,0x18
    0x2894c3b: mov    r12,rsi
    0x2894c3e: mov    r14,rdi
    0x2894c41: lea    r15,[r14+0x898]
    0x2894c48: lea    rbx,[r14+0x8a8]
    0x2894c4f: mov    rdi,rbx
    0x2894c52: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2894c57: test   rax,rax
    0x2894c5a: je     2894c96
    0x2894c5c: mov    rdi,rbx
    0x2894c5f: mov    rsi,r12
    0x2894c62: call   1e30400 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&) const@plt>
    0x2894c67: mov    ebx,eax
    0x2894c69: mov    rdi,r15
    0x2894c6c: mov    rsi,r12
    0x2894c6f: call   1e59e00 <void CopyAssignment<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::City::Instance> >(FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::City::Instance>&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2894c74: test   bl,bl
    0x2894c76: je     2894ca1
    0x2894c78: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2894c7d: mov    rdi,rax
    0x2894c80: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2894c85: lea    rdi,[rax+0x1908]
    0x2894c8c: mov    rsi,r14
    0x2894c8f: call   1eb9540 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::City::Instance const&)@plt>
    0x2894c94: jmp    2894ca1
    0x2894c96: mov    rdi,r15
    0x2894c99: mov    rsi,r12
    0x2894c9c: call   1e59e00 <void CopyAssignment<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::City::Instance> >(FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::City::Instance>&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2894ca1: mov    rdi,r14
    0x2894ca4: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2894ca9: mov    rdi,rax
    0x2894cac: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2894cb1: test   al,al
    0x2894cb3: je     2894ce1
    0x2894cb5: lea    rdi,[rsp+0x8]
    0x2894cba: mov    esi,0xd4820ab3
    0x2894cbf: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2894cc4: lea    rbx,[rsp+0x10]
    0x2894cc9: mov    rdi,rbx
    0x2894ccc: mov    rsi,r14
    0x2894ccf: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2894cd4: mov    rdi,QWORD PTR [rsp+0x8]
    0x2894cd9: mov    rsi,rbx
    0x2894cdc: call   1eaf290 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&)@plt>
    0x2894ce1: add    rsp,0x18
    0x2894ce5: pop    rbx
    0x2894ce6: pop    r12
    0x2894ce8: pop    r14
    0x2894cea: pop    r15
    0x2894cec: ret
    */
    xp2::unimplemented(0x2894c30);
}

// XP2 pending 0x2897460
void Instance::SetYieldModifier(GameCore::YieldTypes eYield, int iValue) {
    /* XP2 assembly
    0x2897460: push   rbp
    0x2897461: push   r14
    0x2897463: push   rbx
    0x2897464: sub    rsp,0x10
    0x2897468: mov    r14d,edx
    0x289746b: mov    ebp,esi
    0x289746d: mov    rbx,rdi
    0x2897470: lea    rdi,[rbx+0x4a8]
    0x2897477: call   1ef4b90 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>::edit()@plt>
    0x289747c: mov    rdi,rax
    0x289747f: mov    esi,ebp
    0x2897481: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x2897486: mov    DWORD PTR [rax],r14d
    0x2897489: mov    rdi,rsp
    0x289748c: mov    esi,0xef1e2348
    0x2897491: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2897496: lea    r14,[rsp+0x8]
    0x289749b: mov    rdi,r14
    0x289749e: mov    rsi,rbx
    0x28974a1: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x28974a6: mov    rdi,QWORD PTR [rsp]
    0x28974aa: mov    rsi,r14
    0x28974ad: mov    edx,ebp
    0x28974af: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x28974b4: add    rsp,0x10
    0x28974b8: pop    rbx
    0x28974b9: pop    r14
    0x28974bb: pop    rbp
    0x28974bc: ret
    */
    xp2::unimplemented(0x2897460);
}

// XP2 pending 0x2897520
void Instance::SetFollowerYieldModifier(GameCore::YieldTypes eYield, int iValue) {
    /* XP2 assembly
    0x2897520: push   rbp
    0x2897521: push   r14
    0x2897523: push   rbx
    0x2897524: sub    rsp,0x10
    0x2897528: mov    r14d,edx
    0x289752b: mov    ebp,esi
    0x289752d: mov    rbx,rdi
    0x2897530: lea    rdi,[rbx+0x4d8]
    0x2897537: call   1ef4b90 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>::edit()@plt>
    0x289753c: mov    rdi,rax
    0x289753f: mov    esi,ebp
    0x2897541: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x2897546: mov    DWORD PTR [rax],r14d
    0x2897549: mov    rdi,rsp
    0x289754c: mov    esi,0xef1e2348
    0x2897551: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2897556: lea    r14,[rsp+0x8]
    0x289755b: mov    rdi,r14
    0x289755e: mov    rsi,rbx
    0x2897561: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2897566: mov    rdi,QWORD PTR [rsp]
    0x289756a: mov    rsi,r14
    0x289756d: mov    edx,ebp
    0x289756f: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2897574: add    rsp,0x10
    0x2897578: pop    rbx
    0x2897579: pop    r14
    0x289757b: pop    rbp
    0x289757c: ret
    */
    xp2::unimplemented(0x2897520);
}

// XP2 pending 0x28975e0
void Instance::SetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    /* XP2 assembly
    0x28975e0: push   rbp
    0x28975e1: push   r14
    0x28975e3: push   rbx
    0x28975e4: sub    rsp,0x10
    0x28975e8: mov    r14,rdx
    0x28975eb: mov    ebp,esi
    0x28975ed: mov    rbx,rdi
    0x28975f0: lea    rdi,[rbx+0x508]
    0x28975f7: call   1f555a0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>::edit()@plt>
    0x28975fc: mov    rdi,rax
    0x28975ff: mov    esi,ebp
    0x2897601: call   1f4aae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x2897606: mov    rdi,rax
    0x2897609: mov    rsi,r14
    0x289760c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2897611: mov    rdi,rsp
    0x2897614: mov    esi,0xef1e2348
    0x2897619: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x289761e: lea    r14,[rsp+0x8]
    0x2897623: mov    rdi,r14
    0x2897626: mov    rsi,rbx
    0x2897629: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x289762e: mov    rdi,QWORD PTR [rsp]
    0x2897632: mov    rsi,r14
    0x2897635: mov    edx,ebp
    0x2897637: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x289763c: add    rsp,0x10
    0x2897640: pop    rbx
    0x2897641: pop    r14
    0x2897643: pop    rbp
    0x2897644: ret
    */
    xp2::unimplemented(0x28975e0);
}

// XP2 pending 0x28976c0
void Instance::SetYieldChange(GameCore::YieldTypes eYield, int iValue) {
    /* XP2 assembly
    0x28976c0: push   rbp
    0x28976c1: push   r14
    0x28976c3: push   rbx
    0x28976c4: sub    rsp,0x10
    0x28976c8: mov    r14d,edx
    0x28976cb: mov    ebp,esi
    0x28976cd: mov    rbx,rdi
    0x28976d0: lea    rdi,[rbx+0x538]
    0x28976d7: call   1ef4b90 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>::edit()@plt>
    0x28976dc: mov    rdi,rax
    0x28976df: mov    esi,ebp
    0x28976e1: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x28976e6: mov    DWORD PTR [rax],r14d
    0x28976e9: mov    rdi,rsp
    0x28976ec: mov    esi,0xef1e2348
    0x28976f1: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x28976f6: lea    r14,[rsp+0x8]
    0x28976fb: mov    rdi,r14
    0x28976fe: mov    rsi,rbx
    0x2897701: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2897706: mov    rdi,QWORD PTR [rsp]
    0x289770a: mov    rsi,r14
    0x289770d: mov    edx,ebp
    0x289770f: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2897714: add    rsp,0x10
    0x2897718: pop    rbx
    0x2897719: pop    r14
    0x289771b: pop    rbp
    0x289771c: ret
    */
    xp2::unimplemented(0x28976c0);
}

// XP2 pending 0x2898500
bool Instance::RestoreVisualState() {
    /* XP2 assembly
    0x2898500: push   rbp
    0x2898501: push   r15
    0x2898503: push   r14
    0x2898505: push   rbx
    0x2898506: sub    rsp,0x18
    0x289850a: mov    r14,rdi
    0x289850d: lea    rdi,[rsp+0x10]
    0x2898512: mov    esi,0xfa5b1159
    0x2898517: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x289851c: lea    rbx,[rsp+0x8]
    0x2898521: mov    rdi,rbx
    0x2898524: mov    rsi,r14
    0x2898527: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x289852c: mov    rdi,r14
    0x289852f: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2898534: mov    rdi,QWORD PTR [rsp+0x10]
    0x2898539: mov    rsi,rbx
    0x289853c: mov    rdx,rax
    0x289853f: call   1f302f0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&)@plt>
    0x2898544: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2898549: mov    rbx,rax
    0x289854c: mov    rdi,r14
    0x289854f: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2898554: mov    rdi,rbx
    0x2898557: mov    rsi,rax
    0x289855a: call   1e1bc70 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(GameCore::PlotCoord const&) const@plt>
    0x289855f: mov    ebx,eax
    0x2898561: test   ebx,ebx
    0x2898563: je     2898590
    0x2898565: mov    rdi,rsp
    0x2898568: mov    esi,0x1d355e83
    0x289856d: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2898572: lea    rbp,[rsp+0x8]
    0x2898577: mov    rdi,rbp
    0x289857a: mov    rsi,r14
    0x289857d: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2898582: mov    rdi,QWORD PTR [rsp]
    0x2898586: mov    rsi,rbp
    0x2898589: mov    edx,ebx
    0x289858b: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2898590: mov    rdi,r14
    0x2898593: call   1faab00 <GameCore::City::Instance::EditGrowth()@plt>
    0x2898598: mov    rdi,rax
    0x289859b: call   1ed1350 <GameCore::City::Growth::RestoreVisualState()@plt>
    0x28985a0: mov    rdi,r14
    0x28985a3: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x28985a8: mov    rbx,rax
    0x28985ab: mov    rdi,rbx
    0x28985ae: call   1e04420 <GameCore::City::Districts::Begin() const@plt>
    0x28985b3: mov    rbp,rax
    0x28985b6: mov    rdi,rbx
    0x28985b9: call   1efbd10 <GameCore::City::Districts::End() const@plt>
    0x28985be: mov    r15b,0x1
    0x28985c1: cmp    rbp,rax
    0x28985c4: jne    28985e1
    0x28985c6: jmp    28985fe
    0x28985c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x28985d0: add    rbp,0x4
    0x28985d4: mov    rdi,rbx
    0x28985d7: call   1efbd10 <GameCore::City::Districts::End() const@plt>
    0x28985dc: cmp    rbp,rax
    0x28985df: je     28985fe
    0x28985e1: mov    esi,DWORD PTR [rbp+0x0]
    0x28985e4: mov    rdi,rbx
    0x28985e7: call   1eeb780 <GameCore::City::Districts::EditDistrictByID(unsigned int)@plt>
    0x28985ec: test   rax,rax
    0x28985ef: je     28985d0
    0x28985f1: mov    rdi,rax
    0x28985f4: call   1efea00 <GameCore::District::Instance::RestoreVisualState()@plt>
    0x28985f9: and    r15b,al
    0x28985fc: jmp    28985d0
    0x28985fe: mov    rdi,r14
    0x2898601: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2898606: mov    rdi,rax
    0x2898609: call   1f7a680 <GameCore::City::BuildQueue::RestoreVisualState()@plt>
    0x289860e: mov    rdi,r14
    0x2898611: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x2898616: mov    rdi,rax
    0x2898619: call   1f643a0 <GameCore::City::Buildings::RestoreVisualState()@plt>
    0x289861e: and    r15b,0x1
    0x2898622: mov    eax,r15d
    0x2898625: add    rsp,0x18
    0x2898629: pop    rbx
    0x289862a: pop    r14
    0x289862c: pop    r15
    0x289862e: pop    rbp
    0x289862f: ret
    */
    xp2::unimplemented(0x2898500);
}

// XP2 pending 0x2898630
bool Instance::RestoreVisibility() {
    /* XP2 assembly
    0x2898630: push   rbp
    0x2898631: push   r15
    0x2898633: push   r14
    0x2898635: push   rbx
    0x2898636: sub    rsp,0x18
    0x289863a: mov    r14,rdi
    0x289863d: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2898642: mov    rbx,rax
    0x2898645: mov    rdi,r14
    0x2898648: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x289864d: mov    rdi,rbx
    0x2898650: mov    rsi,rax
    0x2898653: call   1e1bc70 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(GameCore::PlotCoord const&) const@plt>
    0x2898658: mov    ebx,eax
    0x289865a: lea    rdi,[rsp+0x8]
    0x289865f: mov    esi,0x1d355e83
    0x2898664: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2898669: lea    rbp,[rsp+0x10]
    0x289866e: mov    rdi,rbp
    0x2898671: mov    rsi,r14
    0x2898674: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2898679: mov    rdi,QWORD PTR [rsp+0x8]
    0x289867e: mov    rsi,rbp
    0x2898681: mov    edx,ebx
    0x2898683: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2898688: mov    rdi,r14
    0x289868b: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x2898690: mov    rbx,rax
    0x2898693: mov    rdi,rbx
    0x2898696: call   1e04420 <GameCore::City::Districts::Begin() const@plt>
    0x289869b: mov    rbp,rax
    0x289869e: mov    rdi,rbx
    0x28986a1: call   1efbd10 <GameCore::City::Districts::End() const@plt>
    0x28986a6: mov    r15b,0x1
    0x28986a9: cmp    rbp,rax
    0x28986ac: jne    28986c1
    0x28986ae: jmp    28986de
    0x28986b0: add    rbp,0x4
    0x28986b4: mov    rdi,rbx
    0x28986b7: call   1efbd10 <GameCore::City::Districts::End() const@plt>
    0x28986bc: cmp    rbp,rax
    0x28986bf: je     28986de
    0x28986c1: mov    esi,DWORD PTR [rbp+0x0]
    0x28986c4: mov    rdi,rbx
    0x28986c7: call   1eeb780 <GameCore::City::Districts::EditDistrictByID(unsigned int)@plt>
    0x28986cc: test   rax,rax
    0x28986cf: je     28986b0
    0x28986d1: mov    rdi,rax
    0x28986d4: call   1f69450 <GameCore::District::Instance::RestoreVisibility()@plt>
    0x28986d9: and    r15b,al
    0x28986dc: jmp    28986b0
    0x28986de: mov    rdi,r14
    0x28986e1: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x28986e6: mov    rdi,rax
    0x28986e9: call   1ea6a50 <GameCore::City::BuildQueue::RestoreVisibility()@plt>
    0x28986ee: mov    rdi,r14
    0x28986f1: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x28986f6: mov    rdi,rax
    0x28986f9: call   1e5f380 <GameCore::City::Buildings::RestoreVisibility()@plt>
    0x28986fe: and    r15b,0x1
    0x2898702: mov    eax,r15d
    0x2898705: add    rsp,0x18
    0x2898709: pop    rbx
    0x289870a: pop    r14
    0x289870c: pop    r15
    0x289870e: pop    rbp
    0x289870f: ret
    */
    xp2::unimplemented(0x2898630);
}

// XP2 pending 0x2898780
void Instance::PostAutoArchiveCreate() {
    /* XP2 assembly
    0x2898780: push   r15
    0x2898782: push   r14
    0x2898784: push   rbx
    0x2898785: sub    rsp,0x10
    0x2898789: mov    rbx,rdi
    0x289878c: lea    r14,[rbx+0x8]
    0x2898790: lea    r15,[rsp+0x8]
    0x2898795: mov    rdi,r15
    0x2898798: mov    rsi,rbx
    0x289879b: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x28987a0: mov    rdi,r15
    0x28987a3: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x28987a8: mov    rdi,r14
    0x28987ab: mov    rsi,rax
    0x28987ae: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x28987b3: mov    edi,DWORD PTR [rbx+0xe0]
    0x28987b9: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28987be: mov    rdi,rax
    0x28987c1: call   1ed8c40 <GameCore::Player::Instance::GetCityManager()@plt>
    0x28987c6: mov    esi,DWORD PTR [rbx+0x258]
    0x28987cc: mov    rdi,rax
    0x28987cf: call   1e4b630 <GameCore::AI::CityManager::Find(unsigned int)@plt>
    0x28987d4: mov    QWORD PTR [rbx+0x1958],rax
    0x28987db: test   rax,rax
    0x28987de: je     28987e7
    0x28987e0: mov    QWORD PTR [rax+0x98],rbx
    0x28987e7: add    rsp,0x10
    0x28987eb: pop    rbx
    0x28987ec: pop    r14
    0x28987ee: pop    r15
    0x28987f0: ret
    */
    xp2::unimplemented(0x2898780);
}

// XP2 pending 0x28bcfb0
xp2::Type<"FAutoArchive"> & Instance::GetAutoArchive() {
    /* XP2 assembly
    0x28bcfb0: lea    rax,[rdi+0x8]
    0x28bcfb4: ret
    */
    xp2::unimplemented(0x28bcfb0);
}

// XP2 pending 0x2718770
Instance::BuildingYields::~BuildingYields() {
    /* XP2 assembly
    0x2718770: add    rdi,0x8
    0x2718774: jmp    1fa1050 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    */
    xp2::unimplemented(0x2718770);
}

// XP2 pending 0x271bc90
Instance::BuildingYields & Instance::BuildingYields::operator=(const Instance::BuildingYields &) {
    /* XP2 assembly
    0x271bc90: push   rbx
    0x271bc91: mov    rbx,rdi
    0x271bc94: mov    eax,DWORD PTR [rsi]
    0x271bc96: mov    DWORD PTR [rbx],eax
    0x271bc98: lea    rdi,[rbx+0x8]
    0x271bc9c: add    rsi,0x8
    0x271bca0: call   1ec6b90 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x271bca5: mov    rax,rbx
    0x271bca8: pop    rbx
    0x271bca9: ret
    */
    xp2::unimplemented(0x271bc90);
}

// XP2 pending 0x271bcb0
Instance::BuildingYields::BuildingYields(const Instance::BuildingYields &) {
    /* XP2 assembly
    0x271bcb0: mov    eax,DWORD PTR [rsi]
    0x271bcb2: mov    DWORD PTR [rdi],eax
    0x271bcb4: add    rdi,0x8
    0x271bcb8: add    rsi,0x8
    0x271bcbc: jmp    1e1b8a0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList(GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    */
    xp2::unimplemented(0x271bcb0);
}

// XP2 pending 0x28b8980
Instance::BuildingYields::BuildingYields() {
    /* XP2 assembly
    0x28b8980: add    rdi,0x8
    0x28b8984: jmp    1f4cf00 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList()@plt>
    */
    xp2::unimplemented(0x28b8980);
}

} // namespace xp2::GameCore::City
