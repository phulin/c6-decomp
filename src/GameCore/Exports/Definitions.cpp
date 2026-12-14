#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Exports/functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/functions.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/TurnTimer.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/agenda.hpp"
#include "GameCore/Definition/belief.hpp"
#include "GameCore/Definition/building.hpp"
#include "GameCore/Definition/civilization.hpp"
#include "GameCore/Definition/continent.hpp"
#include "GameCore/Definition/deal_item.hpp"
#include "GameCore/Definition/difficulty.hpp"
#include "GameCore/Definition/district.hpp"
#include "GameCore/Definition/era.hpp"
#include "GameCore/Definition/goody_hut.hpp"
#include "GameCore/Definition/great_person_individual.hpp"
#include "GameCore/Definition/improvement.hpp"
#include "GameCore/Definition/leader.hpp"
#include "GameCore/Definition/map.hpp"
#include "GameCore/Definition/moment.hpp"
#include "GameCore/Definition/notification.hpp"
#include "GameCore/Definition/policy.hpp"
#include "GameCore/Definition/random_event.hpp"
#include "GameCore/Definition/religion.hpp"
#include "GameCore/Definition/terrain_class.hpp"
#include "GameCore/Definition/unit.hpp"
#include "GameCore/Definition/unit_ability.hpp"
#include "GameCore/Definition/unit_promotion.hpp"
#include "GameCore/Definition/victory.hpp"
#include "GameCore/Definition/yield.hpp"
#include "c6/builder/builder_operations.hpp"
#include "c6/civics/civics.hpp"
#include "c6/growth.hpp"
#include "c6/influence/influence.hpp"
#include "c6/plot_yield/plot_yield.hpp"
#include "c6/policies/policies.hpp"
#include "c6/research/research.hpp"

namespace GameCore::Exports {

// XP2 pending 0x2c7ea40
void Definitions::operator delete(void * p) {
    /* XP2 assembly
    0x2c7ea40: push   rax
    0x2c7ea41: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7ea46: pop    rax
    0x2c7ea47: ret
    0x2c7ea48: mov    rdi,rax
    0x2c7ea4b: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2c7ea40);
}

// XP2 pending 0x2c7ea50
void* Definitions::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7ea50: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    xp2::unimplemented(0x2c7ea50);
}

// Linux XP2 RVA 0x2c7ea60
Definitions::Definitions() = default;

// Linux XP2 RVA 0x2c7ea90
Definitions::~Definitions() = default;

// XP2 pending 0x2c7eaa0
void * Definitions::QueryInterface(::Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7eaa0: push   r15
    0x2c7eaa2: push   r14
    0x2c7eaa4: push   rbx
    0x2c7eaa5: mov    r15,rdx
    0x2c7eaa8: mov    rbx,rsi
    0x2c7eaab: mov    r14,rdi
    0x2c7eaae: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7eab3: mov    rcx,rdx
    0x2c7eab6: mov    rdi,rbx
    0x2c7eab9: mov    rsi,r15
    0x2c7eabc: mov    rdx,rax
    0x2c7eabf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7eac4: test   al,al
    0x2c7eac6: jne    2c7eb05
    0x2c7eac8: call   1e58070 <GameCore::Interfaces::IDefinitions1::GetInterfaceId()@plt>
    0x2c7eacd: mov    rcx,rdx
    0x2c7ead0: mov    rdi,rbx
    0x2c7ead3: mov    rsi,r15
    0x2c7ead6: mov    rdx,rax
    0x2c7ead9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7eade: test   al,al
    0x2c7eae0: jne    2c7eb05
    0x2c7eae2: call   1e0edb0 <GameCore::Interfaces::IDefinitions2::GetInterfaceId()@plt>
    0x2c7eae7: mov    rcx,rdx
    0x2c7eaea: mov    rdi,rbx
    0x2c7eaed: mov    rsi,r15
    0x2c7eaf0: mov    rdx,rax
    0x2c7eaf3: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7eaf8: test   al,al
    0x2c7eafa: je     2c7eb02
    0x2c7eafc: add    r14,0x8
    0x2c7eb00: jmp    2c7eb05
    0x2c7eb02: xor    r14d,r14d
    0x2c7eb05: mov    rax,r14
    0x2c7eb08: pop    rbx
    0x2c7eb09: pop    r14
    0x2c7eb0b: pop    r15
    0x2c7eb0d: ret
    */
    xp2::unimplemented(0x2c7eaa0);
}

// XP2 pending 0x2c7eb20
void Definitions::Destroy() {
    /* XP2 assembly
    0x2c7eb20: test   rdi,rdi
    0x2c7eb23: je     2c7eb2a
    0x2c7eb25: jmp    1ed28b0 <GameCore::Exports::Definitions::operator delete(void*)@plt>
    0x2c7eb2a: ret
    */
    xp2::unimplemented(0x2c7eb20);
}

// Linux XP2 RVA 0x2c7eb40
unsigned int Definitions::GetTypeHash(GameCore::UnitTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetUnitDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7eb70
unsigned int Definitions::GetTypeIndex(GameCore::UnitTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetUnitDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7eba0
const char* Definitions::GetTypeName(GameCore::UnitTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetUnitDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ebd0
const char* Definitions::GetTypeDisplayName(GameCore::UnitTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetUnitDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ec00
unsigned int Definitions::GetTypeCount_Units() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetUnitDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7ec20
unsigned int Definitions::GetTypeHash(GameCore::BuildingTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetBuildingDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ec50
unsigned int Definitions::GetTypeIndex(GameCore::BuildingTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetBuildingDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ec80
const char* Definitions::GetTypeName(GameCore::BuildingTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetBuildingDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ecb0
const char* Definitions::GetTypeDisplayName(GameCore::BuildingTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetBuildingDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ece0
unsigned int Definitions::GetTypeCount_Buildings() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetBuildingDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7ed00
unsigned int Definitions::GetTypeHash(GameCore::CivilizationTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetCivilizationDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ed30
unsigned int Definitions::GetTypeIndex(GameCore::CivilizationTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetCivilizationDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ed60
const char* Definitions::GetTypeName(GameCore::CivilizationTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetCivilizationDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ed90
const char* Definitions::GetTypeDisplayName(GameCore::CivilizationTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetCivilizationDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7edc0
unsigned int Definitions::GetTypeCount_Civilizations() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetCivilizationDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7ede0
unsigned int Definitions::GetTypeHash(GameCore::LeaderTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetLeaderDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ee10
unsigned int Definitions::GetTypeIndex(GameCore::LeaderTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetLeaderDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ee40
const char* Definitions::GetTypeName(GameCore::LeaderTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetLeaderDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ee70
const char* Definitions::GetTypeDisplayName(GameCore::LeaderTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetLeaderDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7eea0
unsigned int Definitions::GetTypeCount_Leaders() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetLeaderDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7eec0
unsigned int Definitions::GetTypeHash(GameCore::ImprovementTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetImprovementDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7eef0
unsigned int Definitions::GetTypeIndex(GameCore::ImprovementTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetImprovementDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ef20
const char* Definitions::GetTypeName(GameCore::ImprovementTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetImprovementDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ef50
const char* Definitions::GetTypeDisplayName(GameCore::ImprovementTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetImprovementDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ef80
unsigned int Definitions::GetTypeCount_Improvements() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetImprovementDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7efa0
unsigned int Definitions::GetTypeHash(GameCore::FeatureTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetFeatureDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7efd0
unsigned int Definitions::GetTypeIndex(GameCore::FeatureTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetFeatureDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f000
const char* Definitions::GetTypeName(GameCore::FeatureTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetFeatureDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f030
const char* Definitions::GetTypeDisplayName(GameCore::FeatureTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetFeatureDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f060
unsigned int Definitions::GetTypeCount_Features() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetFeatureDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f080
unsigned int Definitions::GetTypeHash(GameCore::ResourceTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetResourceDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f0b0
unsigned int Definitions::GetTypeIndex(GameCore::ResourceTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetResourceDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f0e0
const char* Definitions::GetTypeName(GameCore::ResourceTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetResourceDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f110
const char* Definitions::GetTypeDisplayName(GameCore::ResourceTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetResourceDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f140
unsigned int Definitions::GetTypeCount_Resources() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetResourceDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f160
unsigned int Definitions::GetTypeHash(GameCore::YieldTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetYieldDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f190
unsigned int Definitions::GetTypeIndex(GameCore::YieldTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetYieldDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f1c0
const char* Definitions::GetTypeName(GameCore::YieldTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetYieldDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f1f0
const char* Definitions::GetTypeDisplayName(GameCore::YieldTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetYieldDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f220
unsigned int Definitions::GetTypeCount_Yields() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetYieldDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f240
unsigned int Definitions::GetTypeHash(GameCore::PolicyTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetPolicyDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f270
unsigned int Definitions::GetTypeIndex(GameCore::PolicyTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetPolicyDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f2a0
const char* Definitions::GetTypeName(GameCore::PolicyTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetPolicyDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f2d0
const char* Definitions::GetTypeDisplayName(GameCore::PolicyTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetPolicyDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f300
unsigned int Definitions::GetTypeCount_Policies() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetPolicyDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f320
unsigned int Definitions::GetTypeHash(GameCore::DistrictTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetDistrictDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f350
unsigned int Definitions::GetTypeIndex(GameCore::DistrictTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetDistrictDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f380
const char* Definitions::GetTypeName(GameCore::DistrictTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetDistrictDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f3b0
const char* Definitions::GetTypeDisplayName(GameCore::DistrictTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetDistrictDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f3e0
unsigned int Definitions::GetTypeCount_Districts() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetDistrictDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f400
unsigned int Definitions::GetTypeHash(GameCore::TerrainTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetTerrainDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f430
unsigned int Definitions::GetTypeIndex(GameCore::TerrainTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetTerrainDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f460
const char* Definitions::GetTypeName(GameCore::TerrainTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetTerrainDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f490
const char* Definitions::GetTypeDisplayName(GameCore::TerrainTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetTerrainDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f4c0
unsigned int Definitions::GetTypeCount_Terrain() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetTerrainDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f4e0
unsigned int Definitions::GetTypeHash(GameCore::TerrainClassTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetTerrainClassDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f510
unsigned int Definitions::GetTypeIndex(GameCore::TerrainClassTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetTerrainClassDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f540
const char* Definitions::GetTypeName(GameCore::TerrainClassTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetTerrainClassDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f570
const char* Definitions::GetTypeDisplayName(GameCore::TerrainClassTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetTerrainClassDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f5a0
unsigned int Definitions::GetTypeCount_TerrainClass() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetTerrainClassDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f5c0
unsigned int Definitions::GetTypeHash(GameCore::EraTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetEraDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f5f0
unsigned int Definitions::GetTypeIndex(GameCore::EraTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetEraDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f620
const char* Definitions::GetTypeName(GameCore::EraTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetEraDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f650
const char* Definitions::GetTypeDisplayName(GameCore::EraTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetEraDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f680
unsigned int Definitions::GetTypeCount_Eras() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetEraDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f6a0
unsigned int Definitions::GetTypeHash(GameCore::GoodyHutTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetGoodyHutDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f6d0
unsigned int Definitions::GetTypeIndex(GameCore::GoodyHutTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetGoodyHutDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f700
const char* Definitions::GetTypeName(GameCore::GoodyHutTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetGoodyHutDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f730
const char* Definitions::GetTypeDisplayName(GameCore::GoodyHutTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetGoodyHutDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f760
unsigned int Definitions::GetTypeCount_GoodyHuts() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetGoodyHutDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f780
unsigned int Definitions::GetTypeHash(GameCore::GameSpeedTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetGameSpeedDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f7b0
unsigned int Definitions::GetTypeIndex(GameCore::GameSpeedTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetGameSpeedDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f7e0
const char* Definitions::GetTypeName(GameCore::GameSpeedTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetGameSpeedDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f810
const char* Definitions::GetTypeDisplayName(GameCore::GameSpeedTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetGameSpeedDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f840
unsigned int Definitions::GetTypeCount_GameSpeeds() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetGameSpeedDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f860
unsigned int Definitions::GetTypeHash(GameCore::MapSizeTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetMapDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f890
unsigned int Definitions::GetTypeIndex(GameCore::MapSizeTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetMapDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f8c0
const char* Definitions::GetTypeName(GameCore::MapSizeTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetMapDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f8f0
const char* Definitions::GetTypeDisplayName(GameCore::MapSizeTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetMapDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f920
unsigned int Definitions::GetTypeCount_MapSizes() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetMapDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f940
unsigned int Definitions::GetTypeHash(GameCore::RouteTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetRouteDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f970
unsigned int Definitions::GetTypeIndex(GameCore::RouteTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetRouteDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f9a0
const char* Definitions::GetTypeName(GameCore::RouteTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetRouteDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7f9d0
const char* Definitions::GetTypeDisplayName(GameCore::RouteTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetRouteDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fa00
unsigned int Definitions::GetTypeCount_Routes() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetRouteDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7fa20
unsigned int Definitions::GetTypeHash(GameCore::Notifications::Types eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetNotificationDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fa50
unsigned int Definitions::GetTypeIndex(GameCore::Notifications::Types eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetNotificationDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fa80
const char* Definitions::GetTypeName(GameCore::Notifications::Types eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetNotificationDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fab0
const char* Definitions::GetTypeDisplayName(GameCore::Notifications::Types eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetNotificationDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fae0
unsigned int Definitions::GetTypeCount_Notifications() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetNotificationDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7fb00
unsigned int Definitions::GetTypeHash(GameCore::UnitPromotionTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetUnitPromotionDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fb30
unsigned int Definitions::GetTypeIndex(GameCore::UnitPromotionTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetUnitPromotionDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fb60
const char* Definitions::GetTypeName(GameCore::UnitPromotionTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetUnitPromotionDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fb90
const char* Definitions::GetTypeDisplayName(GameCore::UnitPromotionTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetUnitPromotionDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fbc0
unsigned int Definitions::GetTypeCount_UnitPromotions() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetUnitPromotionDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7fbe0
unsigned int Definitions::GetTypeHash(GameCore::HandicapTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetDifficultyDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fc10
unsigned int Definitions::GetTypeIndex(GameCore::HandicapTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetDifficultyDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fc40
const char* Definitions::GetTypeName(GameCore::HandicapTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetDifficultyDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fc70
const char* Definitions::GetTypeDisplayName(GameCore::HandicapTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetDifficultyDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fca0
unsigned int Definitions::GetTypeCount_Handicaps() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetDifficultyDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7fcc0
unsigned int Definitions::GetTypeHash(GameCore::VictoryTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetVictoryDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fcf0
unsigned int Definitions::GetTypeIndex(GameCore::VictoryTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetVictoryDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fd20
const char* Definitions::GetTypeName(GameCore::VictoryTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetVictoryDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fd50
const char* Definitions::GetTypeDisplayName(GameCore::VictoryTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetVictoryDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fd80
unsigned int Definitions::GetTypeCount_Victories() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetVictoryDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7fda0
unsigned int Definitions::GetTypeHash(GameCore::AgendaTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetAgendaDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fdd0
unsigned int Definitions::GetTypeIndex(GameCore::AgendaTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetAgendaDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fe00
const char* Definitions::GetTypeName(GameCore::AgendaTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetAgendaDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fe30
const char* Definitions::GetTypeDisplayName(GameCore::AgendaTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetAgendaDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fe60
unsigned int Definitions::GetTypeCount_Agendas() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetAgendaDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7fe80
unsigned int Definitions::GetTypeHash(GameCore::Diplomacy::Deal::Item::Types eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetDealItemDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7feb0
unsigned int Definitions::GetTypeIndex(GameCore::Diplomacy::Deal::Item::Types eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetDealItemDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fee0
const char* Definitions::GetTypeName(GameCore::Diplomacy::Deal::Item::Types eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetDealItemDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ff10
const char* Definitions::GetTypeDisplayName(GameCore::Diplomacy::Deal::Item::Types eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetDealItemDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ff40
unsigned int Definitions::GetTypeCount_DealItems() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetDealItemDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7ff60
unsigned int Definitions::GetTypeHash(GameCore::GossipTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetGossipDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ff90
unsigned int Definitions::GetTypeIndex(GameCore::GossipTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetGossipDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7ffc0
const char* Definitions::GetTypeName(GameCore::GossipTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetGossipDefinitions(), eType);
}

// Linux XP2 RVA 0x2c7fff0
const char* Definitions::GetTypeDisplayName(GameCore::GossipTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayDescriptionT(GameCore::Definitions::GetGossipDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80020
unsigned int Definitions::GetTypeCount_Gossips() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetGossipDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80040
unsigned int Definitions::GetTypeHash(GameCore::MomentTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetMomentDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80070
unsigned int Definitions::GetTypeIndex(GameCore::MomentTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetMomentDefinitions(), eType);
}

// Linux XP2 RVA 0x2c800a0
const char* Definitions::GetTypeName(GameCore::MomentTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetMomentDefinitions(), eType);
}

// Linux XP2 RVA 0x2c800d0
const char* Definitions::GetTypeDisplayName(GameCore::MomentTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayDescriptionT(GameCore::Definitions::GetMomentDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80100
unsigned int Definitions::GetTypeCount_Moments() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetMomentDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80120
unsigned int Definitions::GetTypeHash(GameCore::WMDTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetWMDDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80150
unsigned int Definitions::GetTypeIndex(GameCore::WMDTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetWMDDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80180
const char* Definitions::GetTypeName(GameCore::WMDTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetWMDDefinitions(), eType);
}

// Linux XP2 RVA 0x2c801b0
const char* Definitions::GetTypeDisplayName(GameCore::WMDTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetWMDDefinitions(), eType);
}

// Linux XP2 RVA 0x2c801e0
unsigned int Definitions::GetTypeCount_WMDs() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetWMDDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80200
unsigned int Definitions::GetTypeHash(GameCore::ContinentTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetContinentDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80230
unsigned int Definitions::GetTypeIndex(GameCore::ContinentTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetContinentDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80260
const char* Definitions::GetTypeName(GameCore::ContinentTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetContinentDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80290
const char* Definitions::GetTypeDisplayName(GameCore::ContinentTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayDescriptionT(GameCore::Definitions::GetContinentDefinitions(), eType);
}

// Linux XP2 RVA 0x2c802c0
unsigned int Definitions::GetTypeCount_Continents() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetContinentDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c802e0
unsigned int Definitions::GetTypeHash(GameCore::GovernmentTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetGovernmentDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80310
unsigned int Definitions::GetTypeIndex(GameCore::GovernmentTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetGovernmentDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80340
const char* Definitions::GetTypeName(GameCore::GovernmentTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetGovernmentDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80370
const char* Definitions::GetTypeDisplayName(GameCore::GovernmentTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetGovernmentDefinitions(), eType);
}

// Linux XP2 RVA 0x2c803a0
unsigned int Definitions::GetTypeCount_Governments() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetGovernmentDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c803c0
unsigned int Definitions::GetTypeHash(GameCore::CivicTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetCivicDefinitions(), eType);
}

// Linux XP2 RVA 0x2c803f0
unsigned int Definitions::GetTypeIndex(GameCore::CivicTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetCivicDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80420
const char* Definitions::GetTypeName(GameCore::CivicTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetCivicDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80450
const char* Definitions::GetTypeDisplayName(GameCore::CivicTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetCivicDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80480
unsigned int Definitions::GetTypeCount_Civics() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetCivicDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c804a0
unsigned int Definitions::GetTypeHash(GameCore::TechTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetTechnologyDefinitions(), eType);
}

// Linux XP2 RVA 0x2c804d0
unsigned int Definitions::GetTypeIndex(GameCore::TechTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetTechnologyDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80500
const char* Definitions::GetTypeName(GameCore::TechTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetTechnologyDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80530
const char* Definitions::GetTypeDisplayName(GameCore::TechTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetTechnologyDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80560
unsigned int Definitions::GetTypeCount_Techs() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetTechnologyDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80580
unsigned int Definitions::GetTypeHash(GameCore::ReligionTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetReligionDefinitions(), eType);
}

// Linux XP2 RVA 0x2c805b0
unsigned int Definitions::GetTypeIndex(GameCore::ReligionTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetReligionDefinitions(), eType);
}

// Linux XP2 RVA 0x2c805e0
const char* Definitions::GetTypeName(GameCore::ReligionTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetReligionDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80610
const char* Definitions::GetTypeDisplayName(GameCore::ReligionTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetReligionDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80640
unsigned int Definitions::GetTypeCount_Religions() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetReligionDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80660
unsigned int Definitions::GetTypeHash(GameCore::BeliefTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetBeliefDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80690
unsigned int Definitions::GetTypeIndex(GameCore::BeliefTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetBeliefDefinitions(), eType);
}

// Linux XP2 RVA 0x2c806c0
const char* Definitions::GetTypeName(GameCore::BeliefTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetBeliefDefinitions(), eType);
}

// Linux XP2 RVA 0x2c806f0
const char* Definitions::GetTypeDisplayName(GameCore::BeliefTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetBeliefDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80720
unsigned int Definitions::GetTypeCount_Beliefs() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetBeliefDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80740
unsigned int Definitions::GetTypeHash(GameCore::ProjectTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetProjectDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80770
unsigned int Definitions::GetTypeIndex(GameCore::ProjectTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetProjectDefinitions(), eType);
}

// Linux XP2 RVA 0x2c807a0
const char* Definitions::GetTypeName(GameCore::ProjectTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetProjectDefinitions(), eType);
}

// Linux XP2 RVA 0x2c807d0
const char* Definitions::GetTypeDisplayName(GameCore::ProjectTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetProjectDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80800
unsigned int Definitions::GetTypeCount_Projects() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetProjectDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80820
unsigned int Definitions::GetTypeHash(GameCore::GreatPersonIndividualTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetGreatPersonIndividualDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80850
unsigned int Definitions::GetTypeIndex(GameCore::GreatPersonIndividualTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetGreatPersonIndividualDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80880
const char* Definitions::GetTypeName(GameCore::GreatPersonIndividualTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetGreatPersonIndividualDefinitions(), eType);
}

// Linux XP2 RVA 0x2c808b0
const char* Definitions::GetTypeDisplayName(GameCore::GreatPersonIndividualTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetGreatPersonIndividualDefinitions(), eType);
}

// Linux XP2 RVA 0x2c808e0
unsigned int Definitions::GetTypeCount_GreatPersonIndividuals() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetGreatPersonIndividualDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80900
unsigned int Definitions::GetTypeHash(GameCore::TurnTimerTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetTurnTimerDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80930
unsigned int Definitions::GetTypeIndex(GameCore::TurnTimerTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetTurnTimerDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80960
const char* Definitions::GetTypeName(GameCore::TurnTimerTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetTurnTimerDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80990
const char* Definitions::GetTypeDisplayName(GameCore::TurnTimerTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetTurnTimerDefinitions(), eType);
}

// Linux XP2 RVA 0x2c809c0
unsigned int Definitions::GetTypeCount_TurnTimers() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetTurnTimerDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c809e0
unsigned int Definitions::GetTypeHash(GameCore::RandomEventTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetRandomEventDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80a10
unsigned int Definitions::GetTypeIndex(GameCore::RandomEventTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetRandomEventDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80a40
const char* Definitions::GetTypeName(GameCore::RandomEventTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetRandomEventDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80a70
const char* Definitions::GetTypeDisplayName(GameCore::RandomEventTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetRandomEventDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80aa0
unsigned int Definitions::GetTypeCount_RandomEvents() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetRandomEventDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80ac0
unsigned int Definitions::GetTypeHash(GameCore::UnitAbilityTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeHashT(GameCore::Definitions::GetUnitAbilityDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80b00
unsigned int Definitions::GetTypeIndex(GameCore::UnitAbilityTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return UINT32_MAX;
    return GetTypeIndexT(GameCore::Definitions::GetUnitAbilityDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80b40
const char* Definitions::GetTypeName(GameCore::UnitAbilityTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeNameT(GameCore::Definitions::GetUnitAbilityDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80b80
const char* Definitions::GetTypeDisplayName(GameCore::UnitAbilityTypes eType) {
    if (!GameCore::Context::Globals::GetDefinitions()) return nullptr;
    return GetTypeDisplayNameT(GameCore::Definitions::GetUnitAbilityDefinitions(), eType);
}

// Linux XP2 RVA 0x2c80bc0
unsigned int Definitions::GetTypeCount_UnitAbilityTypes() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetUnitAbilityDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80bf0
GameCore::Interfaces::IFeatureDefinition1* Definitions::GetDefinition(GameCore::FeatureTypes) {
    return nullptr;
}

} // namespace GameCore::Exports
