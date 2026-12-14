#include "xp2/GameCore/Game/RandomEvents.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2a0f280
// XP2 pending 0x2a0f2e0
RandomEvents::~RandomEvents() {
    /* XP2 assembly
    0x2a0f280: push   rbx
    0x2a0f281: mov    rbx,rdi
    0x2a0f284: mov    rax,QWORD PTR [rip+0x110498d]        # 3b13c18 <vtable for GameCore::Game::RandomEvents+0x40718>
    0x2a0f28b: add    rax,0x10
    0x2a0f28f: mov    QWORD PTR [rbx],rax
    0x2a0f292: lea    rdi,[rbx+0x148]
    0x2a0f299: call   1f27690 <GameCore::Utilities::WeightedVector<int, 1>::~WeightedVector()@plt>
    0x2a0f29e: lea    rdi,[rbx+0x128]
    0x2a0f2a5: call   1f970f0 <eastl::vector<GameCore::Game::PossibleEvent, eastl::allocator>::~vector()@plt>
    0x2a0f2aa: lea    rdi,[rbx+0x108]
    0x2a0f2b1: call   1f970f0 <eastl::vector<GameCore::Game::PossibleEvent, eastl::allocator>::~vector()@plt>
    0x2a0f2b6: lea    rdi,[rbx+0xe8]
    0x2a0f2bd: call   1e21c90 <eastl::vector<GameCore::Game::HistoricalEvent, eastl::allocator>::~vector()@plt>
    0x2a0f2c2: lea    rdi,[rbx+0x18]
    0x2a0f2c6: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a0f2cb: mov    rdi,rbx
    0x2a0f2ce: pop    rbx
    0x2a0f2cf: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2a0f2e0: push   rbx
    0x2a0f2e1: mov    rbx,rdi
    0x2a0f2e4: call   1fb0660 <GameCore::Game::RandomEvents::~RandomEvents()@plt>
    0x2a0f2e9: mov    rdi,rbx
    0x2a0f2ec: pop    rbx
    0x2a0f2ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2a0f280);
}

// XP2 pending 0x2a0f720
void RandomEvents::LogPossibleEvents(GameCore::RealismSettingTypes eRealism) {
    /* XP2 assembly
    0x2a0f720: push   rbp
    0x2a0f721: push   r15
    0x2a0f723: push   r14
    0x2a0f725: push   r13
    0x2a0f727: push   r12
    0x2a0f729: push   rbx
    0x2a0f72a: sub    rsp,0x58
    0x2a0f72e: mov    r14d,esi
    0x2a0f731: call   1e983b0 <GameCore::Map::Feature::Manager::Edit()@plt>
    0x2a0f736: mov    rbp,rax
    0x2a0f739: call   1faa300 <GameCore::Map::River::Manager::Edit()@plt>
    0x2a0f73e: mov    r15,rax
    0x2a0f741: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2a0f746: mov    rcx,QWORD PTR [rax]
    0x2a0f749: mov    esi,0x139cb572
    0x2a0f74e: mov    rdi,rax
    0x2a0f751: call   QWORD PTR [rcx+0x48]
    0x2a0f754: mov    QWORD PTR [rsp+0x10],rax
    0x2a0f759: test   rax,rax
    0x2a0f75c: je     2a0f947
    0x2a0f762: mov    rdi,rsp
    0x2a0f765: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2a0f76a: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2a0f76f: mov    rdi,rax
    0x2a0f772: call   1f8c270 <GameCore::Game::Climate::Manager::GetTotalCO2Footprint() const@plt>
    0x2a0f777: mov    r12d,eax
    0x2a0f77a: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2a0f77f: mov    rdi,rax
    0x2a0f782: call   1e8aba0 <GameCore::Game::Climate::Manager::GetResourceModel() const@plt>
    0x2a0f787: mov    rdi,rax
    0x2a0f78a: call   1f2f280 <GameCore::Game::Climate::ResourceModel::GetCO2ByUsageTypeList() const@plt>
    0x2a0f78f: xor    esi,esi
    0x2a0f791: mov    rdi,rax
    0x2a0f794: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2a0f799: mov    r13d,DWORD PTR [rax]
    0x2a0f79c: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2a0f7a1: mov    rdi,rax
    0x2a0f7a4: call   1e8aba0 <GameCore::Game::Climate::Manager::GetResourceModel() const@plt>
    0x2a0f7a9: mov    rdi,rax
    0x2a0f7ac: call   1f2f280 <GameCore::Game::Climate::ResourceModel::GetCO2ByUsageTypeList() const@plt>
    0x2a0f7b1: mov    esi,0x1
    0x2a0f7b6: mov    rdi,rax
    0x2a0f7b9: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2a0f7be: mov    ebx,DWORD PTR [rax]
    0x2a0f7c0: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2a0f7c5: mov    rdi,rax
    0x2a0f7c8: call   1e8aba0 <GameCore::Game::Climate::Manager::GetResourceModel() const@plt>
    0x2a0f7cd: mov    rdi,rax
    0x2a0f7d0: call   1f2f280 <GameCore::Game::Climate::ResourceModel::GetCO2ByUsageTypeList() const@plt>
    0x2a0f7d5: mov    esi,0x2
    0x2a0f7da: mov    rdi,rax
    0x2a0f7dd: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2a0f7e2: mov    eax,DWORD PTR [rax]
    0x2a0f7e4: mov    QWORD PTR [rsp+0x50],rax
    0x2a0f7e9: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2a0f7ee: mov    rdi,rax
    0x2a0f7f1: call   1e8aba0 <GameCore::Game::Climate::Manager::GetResourceModel() const@plt>
    0x2a0f7f6: mov    rdi,rax
    0x2a0f7f9: call   1f2f280 <GameCore::Game::Climate::ResourceModel::GetCO2ByUsageTypeList() const@plt>
    0x2a0f7fe: mov    esi,0x3
    0x2a0f803: mov    rdi,rax
    0x2a0f806: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2a0f80b: mov    eax,DWORD PTR [rax]
    0x2a0f80d: mov    QWORD PTR [rsp+0x48],rax
    0x2a0f812: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2a0f817: mov    rdi,rax
    0x2a0f81a: call   1e9f400 <GameCore::Game::Climate::Manager::GetCO2FootprintModifier() const@plt>
    0x2a0f81f: mov    QWORD PTR [rsp+0x40],rax
    0x2a0f824: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2a0f829: mov    rdi,rax
    0x2a0f82c: call   1e2b860 <GameCore::Game::Climate::Manager::GetClimateChangeLevel() const@plt>
    0x2a0f831: mov    QWORD PTR [rsp+0x38],rax
    0x2a0f836: mov    rax,QWORD PTR [rbp+0x0]
    0x2a0f83a: xor    esi,esi
    0x2a0f83c: mov    rdi,rbp
    0x2a0f83f: call   QWORD PTR [rax+0xb8]
    0x2a0f845: mov    QWORD PTR [rsp+0x30],rax
    0x2a0f84a: mov    rax,QWORD PTR [rbp+0x0]
    0x2a0f84e: mov    rdi,rbp
    0x2a0f851: call   QWORD PTR [rax+0xf0]
    0x2a0f857: mov    QWORD PTR [rsp+0x28],rax
    0x2a0f85c: mov    DWORD PTR [rsp+0xc],r13d
    0x2a0f861: mov    QWORD PTR [rsp+0x20],rbx
    0x2a0f866: mov    rax,QWORD PTR [rbp+0x0]
    0x2a0f86a: mov    rdi,rbp
    0x2a0f86d: call   QWORD PTR [rax+0xa8]
    0x2a0f873: mov    ebx,eax
    0x2a0f875: mov    r13d,r12d
    0x2a0f878: mov    rax,QWORD PTR [rbp+0x0]
    0x2a0f87c: mov    rdi,rbp
    0x2a0f87f: call   QWORD PTR [rax+0xc0]
    0x2a0f885: mov    QWORD PTR [rsp+0x18],rax
    0x2a0f88a: mov    r12,rbx
    0x2a0f88d: mov    rdi,r15
    0x2a0f890: call   1fad700 <GameCore::Map::River::Manager::GetNumFloodableRivers() const@plt>
    0x2a0f895: mov    rdi,r15
    0x2a0f898: mov    r15d,eax
    0x2a0f89b: call   1eecf20 <GameCore::Map::River::Manager::GetNumFloods() const@plt>
    0x2a0f8a0: mov    ebx,eax
    0x2a0f8a2: mov    rdi,rbp
    0x2a0f8a5: call   1ecaf10 <GameCore::Map::Feature::Manager::GetNumNaturalWondersEruptions() const@plt>
    0x2a0f8aa: mov    ebp,eax
    0x2a0f8ac: mov    rdi,rsp
    0x2a0f8af: mov    esi,0x80
    0x2a0f8b4: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x2a0f8b9: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2a0f8be: mov    rdi,rax
    0x2a0f8c1: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a0f8c6: mov    ecx,eax
    0x2a0f8c8: lea    rsi,[rip+0x55867c]        # 2f67f4b <Serialization::CurrentVersion+0x67f>
    0x2a0f8cf: mov    rdi,rsp
    0x2a0f8d2: mov    eax,0x0
    0x2a0f8d7: mov    edx,ecx
    0x2a0f8d9: mov    ecx,r14d
    0x2a0f8dc: mov    r8d,r13d
    0x2a0f8df: mov    r9d,DWORD PTR [rsp+0xc]
    0x2a0f8e4: push   rbp
    0x2a0f8e5: push   rbx
    0x2a0f8e6: push   r15
    0x2a0f8e8: push   QWORD PTR [rsp+0x30]
    0x2a0f8ec: push   r12
    0x2a0f8ee: push   QWORD PTR [rsp+0x50]
    0x2a0f8f2: push   QWORD PTR [rsp+0x60]
    0x2a0f8f6: push   QWORD PTR [rsp+0x70]
    0x2a0f8fa: push   QWORD PTR [rsp+0x80]
    0x2a0f901: push   QWORD PTR [rsp+0x90]
    0x2a0f908: push   QWORD PTR [rsp+0xa0]
    0x2a0f90f: push   QWORD PTR [rsp+0x78]
    0x2a0f913: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2a0f918: add    rsp,0x60
    0x2a0f91c: mov    rax,QWORD PTR [rsp+0x10]
    0x2a0f921: mov    rax,QWORD PTR [rax]
    0x2a0f924: mov    rbx,QWORD PTR [rax+0x10]
    0x2a0f928: mov    rdi,rsp
    0x2a0f92b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a0f930: mov    rcx,rax
    0x2a0f933: xor    eax,eax
    0x2a0f935: mov    rdi,QWORD PTR [rsp+0x10]
    0x2a0f93a: mov    rsi,rcx
    0x2a0f93d: call   rbx
    0x2a0f93f: mov    rdi,rsp
    0x2a0f942: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a0f947: add    rsp,0x58
    0x2a0f94b: pop    rbx
    0x2a0f94c: pop    r12
    0x2a0f94e: pop    r13
    0x2a0f950: pop    r14
    0x2a0f952: pop    r15
    0x2a0f954: pop    rbp
    0x2a0f955: ret
    0x2a0f956: jmp    2a0f970
    0x2a0f958: jmp    2a0f970
    0x2a0f95a: jmp    2a0f970
    0x2a0f95c: jmp    2a0f970
    0x2a0f95e: jmp    2a0f970
    0x2a0f960: jmp    2a0f970
    0x2a0f962: jmp    2a0f970
    0x2a0f964: jmp    2a0f970
    0x2a0f966: jmp    2a0f970
    0x2a0f968: jmp    2a0f970
    0x2a0f96a: jmp    2a0f970
    0x2a0f96c: jmp    2a0f970
    0x2a0f96e: jmp    2a0f970
    0x2a0f970: mov    rbx,rax
    0x2a0f973: mov    rdi,rsp
    0x2a0f976: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a0f97b: mov    rdi,rbx
    0x2a0f97e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a0f720);
}

// XP2 pending 0x2cb7340
GameCore::FixedPoint RandomEvents::GetStormPercentChance() const {
    /* XP2 assembly
    0x2cb7340: push   rbx
    0x2cb7341: mov    rbx,rdi
    0x2cb7344: add    rsi,0xb0
    0x2cb734b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb7350: mov    rax,rbx
    0x2cb7353: pop    rbx
    0x2cb7354: ret
    */
    xp2::unimplemented(0x2cb7340);
}

// XP2 pending 0x2cb7360
GameCore::FixedPoint RandomEvents::GetDroughtPercentChance() const {
    /* XP2 assembly
    0x2cb7360: push   rbx
    0x2cb7361: mov    rbx,rdi
    0x2cb7364: add    rsi,0xb4
    0x2cb736b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb7370: mov    rax,rbx
    0x2cb7373: pop    rbx
    0x2cb7374: ret
    */
    xp2::unimplemented(0x2cb7360);
}

// XP2 pending 0x2cb7380
GameCore::FixedPoint RandomEvents::GetFloodPercentChance() const {
    /* XP2 assembly
    0x2cb7380: push   rbx
    0x2cb7381: mov    rbx,rdi
    0x2cb7384: add    rsi,0xbc
    0x2cb738b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb7390: mov    rax,rbx
    0x2cb7393: pop    rbx
    0x2cb7394: ret
    */
    xp2::unimplemented(0x2cb7380);
}

// XP2 pending 0x2cb73a0
GameCore::FixedPoint RandomEvents::GetEruptionPercentChance() const {
    /* XP2 assembly
    0x2cb73a0: push   rbx
    0x2cb73a1: mov    rbx,rdi
    0x2cb73a4: add    rsi,0xc4
    0x2cb73ab: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb73b0: mov    rax,rbx
    0x2cb73b3: pop    rbx
    0x2cb73b4: ret
    */
    xp2::unimplemented(0x2cb73a0);
}

// XP2 pending 0x2cb73c0
GameCore::FixedPoint RandomEvents::GetFirePercentChance() const {
    /* XP2 assembly
    0x2cb73c0: push   rbx
    0x2cb73c1: mov    rbx,rdi
    0x2cb73c4: add    rsi,0xb8
    0x2cb73cb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb73d0: mov    rax,rbx
    0x2cb73d3: pop    rbx
    0x2cb73d4: ret
    */
    xp2::unimplemented(0x2cb73c0);
}

// XP2 pending 0x2cb73e0
GameCore::FixedPoint RandomEvents::GetStormClimateIncreasedChance() const {
    /* XP2 assembly
    0x2cb73e0: push   rbx
    0x2cb73e1: mov    rbx,rdi
    0x2cb73e4: add    rsi,0xc8
    0x2cb73eb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb73f0: mov    rax,rbx
    0x2cb73f3: pop    rbx
    0x2cb73f4: ret
    */
    xp2::unimplemented(0x2cb73e0);
}

// XP2 pending 0x2cb7400
GameCore::FixedPoint RandomEvents::GetDroughtClimateIncreasedChance() const {
    /* XP2 assembly
    0x2cb7400: push   rbx
    0x2cb7401: mov    rbx,rdi
    0x2cb7404: add    rsi,0xcc
    0x2cb740b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb7410: mov    rax,rbx
    0x2cb7413: pop    rbx
    0x2cb7414: ret
    */
    xp2::unimplemented(0x2cb7400);
}

// XP2 pending 0x2cb7420
GameCore::FixedPoint RandomEvents::GetFloodClimateIncreasedChance() const {
    /* XP2 assembly
    0x2cb7420: push   rbx
    0x2cb7421: mov    rbx,rdi
    0x2cb7424: add    rsi,0xd4
    0x2cb742b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb7430: mov    rax,rbx
    0x2cb7433: pop    rbx
    0x2cb7434: ret
    */
    xp2::unimplemented(0x2cb7420);
}

// XP2 pending 0x2cb7440
GameCore::FixedPoint RandomEvents::GetEruptionClimateIncreasedChance() const {
    /* XP2 assembly
    0x2cb7440: push   rbx
    0x2cb7441: mov    rbx,rdi
    0x2cb7444: add    rsi,0xdc
    0x2cb744b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb7450: mov    rax,rbx
    0x2cb7453: pop    rbx
    0x2cb7454: ret
    */
    xp2::unimplemented(0x2cb7440);
}

// XP2 pending 0x2cb7460
GameCore::FixedPoint RandomEvents::GetFireClimateIncreasedChance() const {
    /* XP2 assembly
    0x2cb7460: push   rbx
    0x2cb7461: mov    rbx,rdi
    0x2cb7464: add    rsi,0xd0
    0x2cb746b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb7470: mov    rax,rbx
    0x2cb7473: pop    rbx
    0x2cb7474: ret
    */
    xp2::unimplemented(0x2cb7460);
}

} // namespace xp2::GameCore::Game
