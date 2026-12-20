#include "GameCore/Cache/Trade/Manager.hpp"

#include "GameCore/ExecuteGameCore.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::Cache::Trade {

namespace {
Simulation::Trade::CityID cityID(PlayerTypes player, int id) {
    const GameCore::Player::CityID key{player, static_cast<unsigned>(id)};
    return {static_cast<int32_t>(key.GetOwner()), key.GetID()};
}
} // namespace

// Linux XP2 RVA 0x27f9320
Manager::Manager() = default;

// Linux XP2 RVA 0x27f9330
Manager::~Manager() = default;

// XP2 pending 0x27f9340
void Manager::Initialize(const GameCore::Trade::Manager * pkTradeManager, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27f9340: ret
    */
    xp2::unimplemented(0x27f9340);
}

// XP2 pending 0x27f9350
void Manager::Fill(const GameCore::Trade::Manager * pkTradeManager, GameCore::TradeManager::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x27f9350: ret
    */
    xp2::unimplemented(0x27f9350);
}

// XP2 pending 0x27f9360
void Manager::Fill(const GameCore::Trade::Manager * pkTradeManager, GameCore::TradeManager::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x27f9360: ret
    */
    xp2::unimplemented(0x27f9360);
}

// XP2 pending 0x27f9370
void Manager::Uninitialize() {
    /* XP2 assembly
    0x27f9370: ret
    */
    xp2::unimplemented(0x27f9370);
}

// XP2 pending 0x27f9380
void Manager::Update(const GameCore::Trade::Manager * pkTradeManager, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27f9380: ret
    */
    xp2::unimplemented(0x27f9380);
}

// Linux XP2 RVA 0x27f9390
bool Manager::CanStartRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, bool ignoreCapacity) const {
    bool result{};
    // Linux XP2 RVA 0x27fa450
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Edit(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->CanStartRoute(
            origin, cityID(destinationCityPlayer, destinationCityID), ignoreCapacity);
    });
    return result;
}

// Linux XP2 RVA 0x27f9410
bool Manager::CanStartRouteWithResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, ResourceTypes resourceType) const {
    bool result{};
    // Linux XP2 RVA 0x27fa4b0
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Edit(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->CanStartRouteWithResource(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(resourceType));
    });
    return result;
}

// Linux XP2 RVA 0x27f9490
bool Manager::IsRouteAllowed(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, bool ignoreCapacity) const {
    bool result{};
    // Linux XP2 RVA 0x27fa510
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Edit(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->IsRouteAllowed(
            origin, cityID(destinationCityPlayer, destinationCityID), ignoreCapacity);
    });
    return result;
}

// Linux XP2 RVA 0x27f9510
int32_t Manager::CalculateOriginYieldFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const {
    int32_t result{};
    // Linux XP2 RVA 0x27fa570
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Get(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->CalculateOriginYieldFromPotentialRoute(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(yieldType));
    });
    return result;
}

// Linux XP2 RVA 0x27f95b0
void Manager::CalculateOriginYieldsFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields) const {
    // Linux XP2 RVA 0x27fa5f0
    ExecuteGameCore([=, this] {
        auto* manager = GameCore::Trade::Manager::Get(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        *paYields = manager->CalculateOriginYieldsFromPotentialRoute(
            origin, cityID(destinationCityPlayer, destinationCityID));
    });
}

// Linux XP2 RVA 0x27f9620
int32_t Manager::CalculateDestinationYieldFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const {
    int32_t result{};
    // Linux XP2 RVA 0x27fa650
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Get(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->CalculateDestinationYieldFromPotentialRoute(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(yieldType));
    });
    return result;
}

// Linux XP2 RVA 0x27f96c0
void Manager::CalculateDestinationYieldsFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields) const {
    // Linux XP2 RVA 0x27fa6d0
    ExecuteGameCore([=, this] {
        auto* manager = GameCore::Trade::Manager::Get(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        *paYields = manager->CalculateDestinationYieldsFromPotentialRoute(
            origin, cityID(destinationCityPlayer, destinationCityID));
    });
}

// Linux XP2 RVA 0x27f9750
int32_t Manager::CalculateOriginYieldFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const {
    int32_t result{};
    // Linux XP2 RVA 0x27fa730
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Get(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->CalculateOriginYieldFromAttachingResource(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(yieldType), static_cast<int>(resourceType));
    });
    return result;
}

// Linux XP2 RVA 0x27f9800
void Manager::CalculateOriginYieldsFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields, ResourceTypes resourceType) const {
    // Linux XP2 RVA 0x27fa7b0
    ExecuteGameCore([=, this] {
        auto* manager = GameCore::Trade::Manager::Get(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        *paYields = manager->CalculateOriginYieldsFromAttachingResource(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(resourceType));
    });
}

// Linux XP2 RVA 0x27f9870
int32_t Manager::CalculateDestinationYieldFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const {
    int32_t result{};
    // Linux XP2 RVA 0x27fa810
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Get(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->CalculateDestinationYieldFromAttachingResource(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(yieldType), static_cast<int>(resourceType));
    });
    return result;
}

// Linux XP2 RVA 0x27f9920
void Manager::CalculateDestinationYieldsFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields, ResourceTypes resourceType) const {
    // Linux XP2 RVA 0x27fa890
    ExecuteGameCore([=, this] {
        auto* manager = GameCore::Trade::Manager::Get(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        *paYields = manager->CalculateDestinationYieldsFromAttachingResource(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(resourceType));
    });
}

// Linux XP2 RVA 0x27f9990
int32_t Manager::CalculateOriginYieldFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const {
    int32_t result{};
    // Linux XP2 RVA 0x27fa8f0
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Get(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->CalculateOriginYieldFromPath(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(yieldType));
    });
    return result;
}

// Linux XP2 RVA 0x27f9a30
void Manager::CalculateOriginYieldsFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields) const {
    // Linux XP2 RVA 0x27fa970
    ExecuteGameCore([=, this] {
        auto* manager = GameCore::Trade::Manager::Get(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        *paYields = manager->CalculateOriginYieldsFromPath(
            origin, cityID(destinationCityPlayer, destinationCityID));
    });
}

// Linux XP2 RVA 0x27f9aa0
int32_t Manager::CalculateDestinationYieldFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const {
    int32_t result{};
    // Linux XP2 RVA 0x27fa9d0
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Get(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->CalculateDestinationYieldFromPath(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(yieldType));
    });
    return result;
}

// Linux XP2 RVA 0x27f9b40
void Manager::CalculateDestinationYieldsFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields) const {
    // Linux XP2 RVA 0x27faa50
    ExecuteGameCore([=, this] {
        auto* manager = GameCore::Trade::Manager::Get(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        *paYields = manager->CalculateDestinationYieldsFromPath(
            origin, cityID(destinationCityPlayer, destinationCityID));
    });
}

// Linux XP2 RVA 0x27f9bb0
int32_t Manager::CalculateOriginYieldFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const {
    int32_t result{};
    // Linux XP2 RVA 0x27faab0
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Edit(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->CalculateOriginYieldFromModifiers(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(yieldType), static_cast<int>(resourceType), true);
    });
    return result;
}

// Linux XP2 RVA 0x27f9c60
void Manager::CalculateOriginYieldsFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields, ResourceTypes resourceType, bool includeTempRoute, YieldTypes onlyYield) {
    // Linux XP2 RVA 0x27fab30
    ExecuteGameCore([=, this] {
        auto* manager = GameCore::Trade::Manager::Edit(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        *paYields = manager->CalculateOriginYieldsFromModifiers(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(resourceType), includeTempRoute, static_cast<int>(onlyYield));
    });
}

// Linux XP2 RVA 0x27f9cf0
int32_t Manager::CalculateDestinationYieldFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const {
    int32_t result{};
    // Linux XP2 RVA 0x27faba0
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Edit(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->CalculateDestinationYieldFromModifiers(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(yieldType), static_cast<int>(resourceType), true);
    });
    return result;
}

// Linux XP2 RVA 0x27f9da0
void Manager::CalculateDestinationYieldsFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields, ResourceTypes resourceType, bool includeTempRoute, YieldTypes onlyYield) {
    // Linux XP2 RVA 0x27fac20
    ExecuteGameCore([=, this] {
        auto* manager = GameCore::Trade::Manager::Edit(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        *paYields = manager->CalculateDestinationYieldsFromModifiers(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(resourceType), includeTempRoute, static_cast<int>(onlyYield));
    });
}

// Linux XP2 RVA 0x27f9e30
int32_t Manager::CalculateOriginReligiousPressureFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, ReligionTypes religion) const {
    int32_t result{};
    // Linux XP2 RVA 0x27fac90
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Get(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->CalculateOriginReligiousPressureFromPotentialRoute(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(religion));
    });
    return result;
}

// Linux XP2 RVA 0x27f9ed0
int32_t Manager::CalculateDestinationReligiousPressureFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, ReligionTypes religion) const {
    int32_t result{};
    // Linux XP2 RVA 0x27fad10
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Get(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->CalculateDestinationReligiousPressureFromPotentialRoute(
            origin, cityID(destinationCityPlayer, destinationCityID), static_cast<int>(religion));
    });
    return result;
}

// Linux XP2 RVA 0x27f9f70
int32_t Manager::CalculateYieldFromOutgoingRoutes(PlayerTypes originCityPlayer, int originCityID, YieldTypes yieldType) const {
    int32_t result{};
    // Linux XP2 RVA 0x27fad90
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Edit(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->CalculateYieldFromOutgoingRoutes(
            origin, static_cast<int>(yieldType));
    });
    return result;
}

// Linux XP2 RVA 0x27fa000
int32_t Manager::CalculateYieldFromIncomingRoutes(PlayerTypes originCityPlayer, int originCityID, YieldTypes yieldType) const {
    int32_t result{};
    // Linux XP2 RVA 0x27fadf0
    ExecuteGameCore([=, this, &result] {
        auto* manager = GameCore::Trade::Manager::Edit(*components);
        const auto origin = cityID(originCityPlayer, originCityID);
        result = manager->CalculateYieldFromIncomingRoutes(
            origin, static_cast<int>(yieldType));
    });
    return result;
}

// XP2 pending 0x27fa090
bool Manager::GetTradeRoutePath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::Cache::Trade::MovementNodeArray & pathPlots) {
    /* XP2 assembly
    0x27fa090: push   rbp
    0x27fa091: push   r15
    0x27fa093: push   r14
    0x27fa095: push   r13
    0x27fa097: push   r12
    0x27fa099: push   rbx
    0x27fa09a: sub    rsp,0xc8
    0x27fa0a1: mov    r12d,r8d
    0x27fa0a4: mov    r13d,ecx
    0x27fa0a7: mov    ebp,edx
    0x27fa0a9: mov    r14d,esi
    0x27fa0ac: mov    QWORD PTR [rsp+0x48],r9
    0x27fa0b1: mov    rdi,r9
    0x27fa0b4: call   1f28860 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27fa0b9: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27fa0be: mov    rcx,QWORD PTR [rax]
    0x27fa0c1: mov    rdi,rax
    0x27fa0c4: call   QWORD PTR [rcx+0x40]
    0x27fa0c7: lea    rbx,[rsp+0xa8]
    0x27fa0cf: mov    rdi,rbx
    0x27fa0d2: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x27fa0d7: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x27fa0dc: mov    r15,rax
    0x27fa0df: lea    rdi,[rsp+0x28]
    0x27fa0e4: mov    esi,r14d
    0x27fa0e7: mov    edx,ebp
    0x27fa0e9: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x27fa0ee: lea    rdi,[rsp+0x20]
    0x27fa0f3: mov    esi,r13d
    0x27fa0f6: mov    edx,r12d
    0x27fa0f9: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x27fa0fe: lea    rdi,[rsp+0xa0]
    0x27fa106: lea    rsi,[rsp+0x28]
    0x27fa10b: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27fa110: lea    rdi,[rsp+0x98]
    0x27fa118: lea    rsi,[rsp+0x20]
    0x27fa11d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27fa122: lea    rsi,[rsp+0xa0]
    0x27fa12a: lea    rdx,[rsp+0x98]
    0x27fa132: mov    rdi,r15
    0x27fa135: call   1f481b0 <GameCore::Trade::Manager::HasExistingPath(GameCore::Player::CityID, GameCore::Player::CityID) const@plt>
    0x27fa13a: test   al,al
    0x27fa13c: je     27fa18b
    0x27fa13e: lea    rdi,[rsp+0x90]
    0x27fa146: lea    rsi,[rsp+0x28]
    0x27fa14b: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27fa150: lea    rdi,[rsp+0x88]
    0x27fa158: lea    rsi,[rsp+0x20]
    0x27fa15d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27fa162: lea    rsi,[rsp+0x90]
    0x27fa16a: lea    rdx,[rsp+0x88]
    0x27fa172: mov    rdi,r15
    0x27fa175: call   1f6af50 <GameCore::Trade::Manager::GetExistingPath(GameCore::Player::CityID, GameCore::Player::CityID) const@plt>
    0x27fa17a: mov    rbx,rax
    0x27fa17d: test   rbx,rbx
    0x27fa180: setne  r12b
    0x27fa184: jne    27fa1c7
    0x27fa186: jmp    27fa3ee
    0x27fa18b: lea    rdi,[rsp+0x80]
    0x27fa193: lea    rsi,[rsp+0x28]
    0x27fa198: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27fa19d: lea    rdi,[rsp+0x78]
    0x27fa1a2: lea    rsi,[rsp+0x20]
    0x27fa1a7: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27fa1ac: lea    rsi,[rsp+0x80]
    0x27fa1b4: lea    rdx,[rsp+0x78]
    0x27fa1b9: mov    rdi,r15
    0x27fa1bc: mov    rcx,rbx
    0x27fa1bf: call   1e39530 <GameCore::Trade::Manager::FindNewPath(GameCore::Player::CityID, GameCore::Player::CityID, eastl::vector<int, eastl::allocator>&) const@plt>
    0x27fa1c4: mov    r12d,eax
    0x27fa1c7: mov    rdi,rbx
    0x27fa1ca: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x27fa1cf: test   eax,eax
    0x27fa1d1: je     27fa3ee
    0x27fa1d7: mov    rdi,rbx
    0x27fa1da: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x27fa1df: mov    r15d,eax
    0x27fa1e2: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27fa1e7: mov    QWORD PTR [rsp+0x18],rax
    0x27fa1ec: call   1f97670 <GameCore::Map::Route::Manager::Get()@plt>
    0x27fa1f1: mov    QWORD PTR [rsp+0x10],rax
    0x27fa1f6: mov    BYTE PTR [rsp+0xf],r12b
    0x27fa1fb: mov    QWORD PTR [rsp+0x50],rbx
    0x27fa200: mov    r12,QWORD PTR [rsp+0x18]
    0x27fa205: mov    rdi,r12
    0x27fa208: mov    esi,r14d
    0x27fa20b: call   1e06700 <GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x27fa210: mov    QWORD PTR [rsp+0x68],rax
    0x27fa215: mov    rdi,r12
    0x27fa218: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x27fa21d: mov    DWORD PTR [rsp+0x3c],eax
    0x27fa221: mov    rdi,r12
    0x27fa224: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x27fa229: mov    DWORD PTR [rsp+0x38],eax
    0x27fa22d: mov    rdi,r12
    0x27fa230: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x27fa235: mov    r13d,eax
    0x27fa238: mov    rdi,r12
    0x27fa23b: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x27fa240: mov    ebx,eax
    0x27fa242: mov    ebp,r15d
    0x27fa245: mov    rdi,QWORD PTR [rsp+0x48]
    0x27fa24a: mov    rsi,rbp
    0x27fa24d: call   1eed5d0 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27fa252: test   r15d,r15d
    0x27fa255: je     27fa3e9
    0x27fa25b: mov    r14d,0xffffffff
    0x27fa261: xor    r15d,r15d
    0x27fa264: movzx  eax,r13b
    0x27fa268: mov    DWORD PTR [rsp+0x34],eax
    0x27fa26c: movzx  eax,bl
    0x27fa26f: mov    DWORD PTR [rsp+0x30],eax
    0x27fa273: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27fa280: mov    rdi,QWORD PTR [rsp+0x50]
    0x27fa285: mov    esi,r15d
    0x27fa288: call   1ee5c40 <eastl::vector<int, eastl::allocator>::at(unsigned int) const@plt>
    0x27fa28d: mov    ebx,DWORD PTR [rax]
    0x27fa28f: lea    rdi,[rsp+0x58]
    0x27fa294: mov    rsi,r12
    0x27fa297: mov    edx,ebx
    0x27fa299: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x27fa29e: mov    rdi,QWORD PTR [rsp+0x48]
    0x27fa2a3: mov    rsi,r15
    0x27fa2a6: call   1eb2370 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27fa2ab: mov    r13,rax
    0x27fa2ae: mov    DWORD PTR [r13+0x0],ebx
    0x27fa2b2: mov    WORD PTR [r13+0x6],r14w
    0x27fa2b7: mov    WORD PTR [r13+0x4],0xffff
    0x27fa2be: mov    rdi,QWORD PTR [rsp+0x68]
    0x27fa2c3: mov    esi,ebx
    0x27fa2c5: call   1f2bdf0 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x27fa2ca: mov    r14d,0xffffffff
    0x27fa2d0: test   al,al
    0x27fa2d2: je     27fa340
    0x27fa2d4: lea    rax,[r15+0x1]
    0x27fa2d8: cmp    rax,rbp
    0x27fa2db: jae    27fa340
    0x27fa2dd: lea    esi,[r15+0x1]
    0x27fa2e1: mov    rdi,QWORD PTR [rsp+0x50]
    0x27fa2e6: call   1ee5c40 <eastl::vector<int, eastl::allocator>::at(unsigned int) const@plt>
    0x27fa2eb: mov    edx,DWORD PTR [rax]
    0x27fa2ed: mov    rsi,r12
    0x27fa2f0: lea    r12,[rsp+0x70]
    0x27fa2f5: mov    rdi,r12
    0x27fa2f8: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x27fa2fd: lea    rbx,[rsp+0x58]
    0x27fa302: mov    rdi,rbx
    0x27fa305: mov    rsi,r12
    0x27fa308: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x27fa30d: mov    r14d,0xffffffff
    0x27fa313: test   al,al
    0x27fa315: je     27fa338
    0x27fa317: mov    rdi,rbx
    0x27fa31a: mov    rsi,r12
    0x27fa31d: mov    edx,DWORD PTR [rsp+0x3c]
    0x27fa321: mov    ecx,DWORD PTR [rsp+0x38]
    0x27fa325: mov    r8d,DWORD PTR [rsp+0x34]
    0x27fa32a: mov    r9d,DWORD PTR [rsp+0x30]
    0x27fa32f: call   1f3e210 <GameCore::Map::IsAdjacentPlotCoord(GameCore::PlotCoord const&, GameCore::PlotCoord const&, int, int, bool, bool)@plt>
    0x27fa334: test   al,al
    0x27fa336: je     27fa352
    0x27fa338: mov    r12,QWORD PTR [rsp+0x18]
    0x27fa33d: nop    DWORD PTR [rax]
    0x27fa340: add    r15,0x1
    0x27fa344: cmp    r15,rbp
    0x27fa347: jb     27fa280
    0x27fa34d: jmp    27fa3e9
    0x27fa352: mov    rsi,rbx
    0x27fa355: mov    rbx,QWORD PTR [rsp+0x10]
    0x27fa35a: mov    rdi,rbx
    0x27fa35d: call   1f7bc40 <GameCore::Map::Route::Manager::GetPortalAtPlot(GameCore::PlotCoord const&) const@plt>
    0x27fa362: mov    QWORD PTR [rsp+0x40],rax
    0x27fa367: mov    r12,QWORD PTR [rsp+0x18]
    0x27fa36c: mov    rdi,rbx
    0x27fa36f: lea    rbx,[rsp+0x70]
    0x27fa374: mov    rsi,rbx
    0x27fa377: call   1f7bc40 <GameCore::Map::Route::Manager::GetPortalAtPlot(GameCore::PlotCoord const&) const@plt>
    0x27fa37c: cmp    QWORD PTR [rsp+0x40],0x0
    0x27fa382: je     27fa340
    0x27fa384: test   rax,rax
    0x27fa387: lea    rsi,[rsp+0x58]
    0x27fa38c: je     27fa340
    0x27fa38e: mov    QWORD PTR [rsp+0x60],rax
    0x27fa393: mov    rdi,QWORD PTR [rsp+0x10]
    0x27fa398: mov    rdx,rbx
    0x27fa39b: call   1f84e80 <GameCore::Map::Route::Manager::GetSharedArea(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x27fa3a0: mov    rbx,rax
    0x27fa3a3: test   rbx,rbx
    0x27fa3a6: je     27fa340
    0x27fa3a8: mov    rdi,QWORD PTR [rsp+0x40]
    0x27fa3ad: call   1fb7480 <GameCore::Map::Route::Portal::Instance::GetSourcePlots() const@plt>
    0x27fa3b2: mov    rdi,QWORD PTR [rsp+0x10]
    0x27fa3b7: mov    rsi,rbx
    0x27fa3ba: mov    rdx,rax
    0x27fa3bd: call   1f007a0 <GameCore::Map::Route::Manager::GetSourcePlotInArea(GameCore::Map::Area::Instance const*, eastl::fixed_vector<int, 6ul, true, eastl::allocator> const&) const@plt>
    0x27fa3c2: mov    WORD PTR [r13+0x4],ax
    0x27fa3c7: mov    rdi,QWORD PTR [rsp+0x60]
    0x27fa3cc: call   1fb7480 <GameCore::Map::Route::Portal::Instance::GetSourcePlots() const@plt>
    0x27fa3d1: mov    rdi,QWORD PTR [rsp+0x10]
    0x27fa3d6: mov    rsi,rbx
    0x27fa3d9: mov    rdx,rax
    0x27fa3dc: call   1f007a0 <GameCore::Map::Route::Manager::GetSourcePlotInArea(GameCore::Map::Area::Instance const*, eastl::fixed_vector<int, 6ul, true, eastl::allocator> const&) const@plt>
    0x27fa3e1: mov    r14d,eax
    0x27fa3e4: jmp    27fa340
    0x27fa3e9: mov    r12b,BYTE PTR [rsp+0xf]
    0x27fa3ee: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27fa3f3: mov    rcx,QWORD PTR [rax]
    0x27fa3f6: mov    rdi,rax
    0x27fa3f9: call   QWORD PTR [rcx+0x38]
    0x27fa3fc: lea    rdi,[rsp+0xa8]
    0x27fa404: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x27fa409: mov    eax,r12d
    0x27fa40c: add    rsp,0xc8
    0x27fa413: pop    rbx
    0x27fa414: pop    r12
    0x27fa416: pop    r13
    0x27fa418: pop    r14
    0x27fa41a: pop    r15
    0x27fa41c: pop    rbp
    0x27fa41d: ret
    0x27fa41e: jmp    27fa436
    0x27fa420: jmp    27fa436
    0x27fa422: jmp    27fa436
    0x27fa424: jmp    27fa436
    0x27fa426: jmp    27fa436
    0x27fa428: jmp    27fa436
    0x27fa42a: jmp    27fa436
    0x27fa42c: jmp    27fa436
    0x27fa42e: jmp    27fa436
    0x27fa430: jmp    27fa436
    0x27fa432: jmp    27fa436
    0x27fa434: jmp    27fa436
    0x27fa436: mov    rbx,rax
    0x27fa439: lea    rdi,[rsp+0xa8]
    0x27fa441: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x27fa446: mov    rdi,rbx
    0x27fa449: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27fa090);
}

void Manager::Bind(Simulation::Components::Game& game) { components = &game; }

} // namespace GameCore::Cache::Trade
