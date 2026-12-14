#include "GameCore/Cache/City/BuildQueue.hpp"

#include "GameCore/Cache/CityBuildQueue/EventStream/Entry.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Founding.hpp"

#include <cstring>

namespace GameCore::Cache::City {
namespace {

// The stream overload uses supplied hash spans. Live queries use the loaded definitions.
unsigned current_hash(const GameCore::City::BuildQueue& queue) {
    const auto* front = queue.Front();
    if (!front) return 0;
    switch (front->item.kind) {
    case Simulation::ProductionKind::building:
        if (const auto* row = Definitions::GetBuildingDefinitions().At(front->GetBuildingType()))
            return row->GetTypeHash();
        break;
    case Simulation::ProductionKind::unit:
        if (const auto* row = Definitions::GetUnitDefinitions().At(front->GetUnitType()))
            return row->GetTypeHash();
        break;
    case Simulation::ProductionKind::district:
        if (const auto* row = Definitions::GetDistrictDefinitions().At(front->GetDistrictType()))
            return row->GetTypeHash();
        break;
    case Simulation::ProductionKind::project:
        if (const auto* row = Definitions::GetProjectDefinitions().At(front->GetProjectType()))
            return row->GetTypeHash();
        break;
    }
    return 0;
}

int current_turns(const GameCore::City::BuildQueue& queue, const Simulation::CityYields& yields) {
    const auto* front = queue.Front();
    if (!front) return -1;
    const auto index = front->item.index;
    switch (front->item.kind) {
    case Simulation::ProductionKind::unit:
        // The current-order query passes formation zero even for a corps or army.
        return queue.GetTurnsLeft({.cost = queue.GetUnitProductionCost(index, 0)},
                                  yields.GetProductionYield(0x15d11e18u));
    case Simulation::ProductionKind::building:
        return queue.GetTurnsLeft(queue.effects.buildings->definitions[index].rules,
                                  yields.GetProductionYield(0xd8a30267u));
    case Simulation::ProductionKind::district:
        return queue.GetTurnsLeft({}, yields.GetProductionYield(0x080d3734u));
    case Simulation::ProductionKind::project:
        return queue.GetTurnsLeft({}, yields.GetProductionYield());
    }
    return -1;
}

void copy_list(const BuildQueue::ProductionCostArray& values, int* buffer, unsigned capacity) {
    if (!buffer) return;
    const auto count = std::min(values.size(), capacity);
    if (count) std::memcpy(buffer, values.data(), count * sizeof(int));
}

} // namespace

// Linux XP2 RVA 0x27096e0
BuildQueue::BuildQueue(GameCore::Cache::City::Instance * pkParent) : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27096f0
void BuildQueue::Initialize(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bInitailizeChildObjects) {
    Update(pkCityBuildQueue, false, false);
}

// Linux XP2 RVA 0x2709700
void BuildQueue::Update(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCityBuildQueue, m_kValues);
    Fill(pkCityBuildQueue, m_kValues);
}

// Linux XP2 RVA 0x2709730
void BuildQueue::Check(const GameCore::City::BuildQueue * pkCityBuildQueue, const GameCore::Cache::City::BuildQueue::Values & kValues) {
    // The release sync pass re-queries the lists and discards the results.
    const auto locations = pkCityBuildQueue->GetConstructionLocationListSize();
    ConstructionLocationArray plots;
    plots.resize(locations);
    pkCityBuildQueue->GetConstructionLocationList(plots.data(), locations);

    ProductionProgressArray progress;
    ProductionCostArray cost, corps, army, resource, corpsResource, armyResource;
    const auto units = pkCityBuildQueue->GetUnitListSize();
    progress.resize(units);
    cost.resize(units);
    pkCityBuildQueue->GetUnitsProgress(progress.data(), units);
    pkCityBuildQueue->GetUnitsCost(cost.data(), units);
    // XP2 leaves these two scratch arrays empty, so both calls receive null.
    pkCityBuildQueue->GetUnitsCorpsCost(corps.data(), units);
    pkCityBuildQueue->GetUnitsArmyCost(army.data(), units);
    resource.resize(units);
    corpsResource.resize(units);
    armyResource.resize(units);
    pkCityBuildQueue->GetUnitsResourceCost(resource.data(), units);
    pkCityBuildQueue->GetUnitsCorpsResourceCost(corpsResource.data(), units);
    pkCityBuildQueue->GetUnitsArmyResourceCost(armyResource.data(), units);

    const auto buildings = pkCityBuildQueue->GetBuildingListSize();
    progress.resize(buildings);
    cost.resize(buildings);
    pkCityBuildQueue->GetBuildingsProgress(progress.data(), buildings);
    pkCityBuildQueue->GetBuildingsCost(cost.data(), buildings);

    const auto districts = pkCityBuildQueue->GetDistrictListSize();
    progress.resize(districts);
    cost.resize(districts);
    pkCityBuildQueue->GetDistrictsProgress(progress.data(), districts);
    pkCityBuildQueue->GetDistrictsCost(cost.data(), districts);

    const auto projects = pkCityBuildQueue->GetProjectListSize();
    progress.resize(projects);
    cost.resize(projects);
    pkCityBuildQueue->GetProjectsProgress(progress.data(), projects);
    pkCityBuildQueue->GetProjectsCost(cost.data(), projects);
}

// Linux XP2 RVA 0x2709a90
void BuildQueue::Fill(const GameCore::City::BuildQueue * pkCityBuildQueue, GameCore::Cache::City::BuildQueue::Values & kValues) {
    const auto& yields = pkCityBuildQueue->GetCity().yields.value();
    kValues.m_iProductionYield = FixedPointT<8>::AsInt(yields.GetProductionYield());
    kValues.m_uiCurrentProductionTypeHash = current_hash(*pkCityBuildQueue);
    kValues.m_uiPreviousProductionTypeHash = pkCityBuildQueue->GetPreviousProductionTypeHash();
    kValues.m_uiCurrentProductionTypeModifier = pkCityBuildQueue->GetCurrentProductionTypeModifier();
    kValues.m_eCurrentProductionBuilding = BuildingTypes(pkCityBuildQueue->GetCurrentProductionBuilding());
    kValues.m_eCurrentProductionDistrict = DistrictTypes(pkCityBuildQueue->GetCurrentProduction(Simulation::ProductionKind::district));
    kValues.m_eCurrentProductionUnit = UnitTypes(pkCityBuildQueue->GetCurrentProduction(Simulation::ProductionKind::unit));
    kValues.m_eCurrentProductionProject = ProjectTypes(pkCityBuildQueue->GetCurrentProduction(Simulation::ProductionKind::project));
    kValues.m_iCurrentProductionTurnsLeft = current_turns(*pkCityBuildQueue, yields);
    kValues.m_iCurrentProductionPercentComplete = kValues.m_iCurrentProductionTurnsLeft < 0
        ? 100 : pkCityBuildQueue->GetPercentComplete(HashID(current_hash(*pkCityBuildQueue)));

    const auto locations = pkCityBuildQueue->GetConstructionLocationListSize();
    kValues.m_aiConstructionLoc.resize(locations);
    pkCityBuildQueue->GetConstructionLocationList(kValues.m_aiConstructionLoc.data(), locations);

    const auto units = pkCityBuildQueue->GetUnitListSize();
    kValues.m_aiUnitProgress.resize(units);
    pkCityBuildQueue->GetUnitsProgress(kValues.m_aiUnitProgress.data(), units);
    kValues.m_aiUnitCost.resize(units);
    pkCityBuildQueue->GetUnitsCost(kValues.m_aiUnitCost.data(), units);
    kValues.m_aiUnitCorpsCost.resize(units);
    pkCityBuildQueue->GetUnitsCorpsCost(kValues.m_aiUnitCorpsCost.data(), units);
    kValues.m_aiUnitArmyCost.resize(units);
    pkCityBuildQueue->GetUnitsArmyCost(kValues.m_aiUnitArmyCost.data(), units);
    kValues.m_aiUnitResourceCost.resize(units);
    pkCityBuildQueue->GetUnitsResourceCost(kValues.m_aiUnitResourceCost.data(), units);
    kValues.m_aiUnitCorpsResourceCost.resize(units);
    pkCityBuildQueue->GetUnitsCorpsResourceCost(kValues.m_aiUnitCorpsResourceCost.data(), units);
    kValues.m_aiUnitArmyResourceCost.resize(units);
    pkCityBuildQueue->GetUnitsArmyResourceCost(kValues.m_aiUnitArmyResourceCost.data(), units);

    const auto buildings = pkCityBuildQueue->GetBuildingListSize();
    kValues.m_aiBuildingProgress.resize(buildings);
    pkCityBuildQueue->GetBuildingsProgress(kValues.m_aiBuildingProgress.data(), buildings);
    kValues.m_aiBuildingCost.resize(buildings);
    pkCityBuildQueue->GetBuildingsCost(kValues.m_aiBuildingCost.data(), buildings);

    const auto districts = pkCityBuildQueue->GetDistrictListSize();
    kValues.m_aiDistrictProgress.resize(districts);
    pkCityBuildQueue->GetDistrictsProgress(kValues.m_aiDistrictProgress.data(), districts);
    kValues.m_aiDistrictCost.resize(districts);
    pkCityBuildQueue->GetDistrictsCost(kValues.m_aiDistrictCost.data(), districts);

    const auto projects = pkCityBuildQueue->GetProjectListSize();
    kValues.m_aiProjectProgress.resize(projects);
    pkCityBuildQueue->GetProjectsProgress(kValues.m_aiProjectProgress.data(), projects);
    kValues.m_aiProjectCost.resize(projects);
    pkCityBuildQueue->GetProjectsCost(kValues.m_aiProjectCost.data(), projects);

    kValues.m_kQueue.nodes = pkCityBuildQueue->GetQueue();
}

// Linux XP2 RVA 0x2709de0
void BuildQueue::Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEntry, bool bUpdateChildObjects) {
    m_kValues = kEntry.m_kValues;
}

// Linux XP2 RVA 0x2709df0
const GameCore::Cache::City::BuildQueueNode * BuildQueue::GetAt(unsigned int uiIndex) const {
    return uiIndex < m_kValues.m_kQueue.GetSize() ? m_kValues.m_kQueue.GetAt(uiIndex) : nullptr;
}

// Linux XP2 RVA 0x2709e30
unsigned int BuildQueue::GetSize() const {
    return m_kValues.m_kQueue.GetSize();
}

// Linux XP2 RVA 0x2709e40
GameCore::Cache::City::Instance * BuildQueue::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x2709e50
int BuildQueue::GetProductionYield() const {
    return m_kValues.m_iProductionYield;
}

// XP2 pending 0x2709e60
int BuildQueue::GetProductionProgress(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x2709e60: push   rbp
    0x2709e61: push   rbx
    0x2709e62: sub    rsp,0x18
    0x2709e66: mov    ebp,esi
    0x2709e68: mov    rbx,rdi
    0x2709e6b: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2709e70: mov    rcx,QWORD PTR [rax]
    0x2709e73: mov    rdi,rax
    0x2709e76: call   QWORD PTR [rcx+0x48]
    0x2709e79: test   al,al
    0x2709e7b: je     2709eb0
    0x2709e7d: mov    rsi,QWORD PTR [rbx]
    0x2709e80: lea    rbx,[rsp+0x10]
    0x2709e85: mov    rdi,rbx
    0x2709e88: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x2709e8d: mov    rdi,rbx
    0x2709e90: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2709e95: test   rax,rax
    0x2709e98: je     2709ef4
    0x2709e9a: mov    rdi,rax
    0x2709e9d: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2709ea2: mov    rdi,rax
    0x2709ea5: mov    esi,ebp
    0x2709ea7: call   1e0f980 <GameCore::City::BuildQueue::GetProgress(GameCore::HashID) const@plt>
    0x2709eac: mov    ebx,eax
    0x2709eae: jmp    2709ef9
    0x2709eb0: lea    rsi,[rsp+0x10]
    0x2709eb5: lea    rdx,[rsp+0xc]
    0x2709eba: mov    edi,ebp
    0x2709ebc: call   1e29430 <GameCore::City::BuildQueue::ProductionHashToOrderType(GameCore::HashID, GameCore::OrderTypes*, int*)@plt>
    0x2709ec1: test   al,al
    0x2709ec3: je     2709eed
    0x2709ec5: mov    eax,DWORD PTR [rsp+0x10]
    0x2709ec9: cmp    rax,0x3
    0x2709ecd: ja     2709eed
    0x2709ecf: lea    rcx,[rip+0x7fdc36]        # 2f07b0c <typeinfo name for GameCore::Cache::AiGrandStrategic::EventStream::Manager+0xac>
    0x2709ed6: movsxd rax,DWORD PTR [rcx+rax*4]
    0x2709eda: add    rax,rcx
    0x2709edd: jmp    rax
    0x2709edf: mov    esi,DWORD PTR [rsp+0xc]
    0x2709ee3: mov    rdi,rbx
    0x2709ee6: call   1ec0d00 <GameCore::Cache::City::BuildQueue::GetUnitProgress(GameCore::UnitTypes) const@plt>
    0x2709eeb: jmp    2709f09
    0x2709eed: mov    eax,0xffffffff
    0x2709ef2: jmp    2709f09
    0x2709ef4: mov    ebx,0xffffffff
    0x2709ef9: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2709efe: mov    rcx,QWORD PTR [rax]
    0x2709f01: mov    rdi,rax
    0x2709f04: call   QWORD PTR [rcx+0x38]
    0x2709f07: mov    eax,ebx
    0x2709f09: add    rsp,0x18
    0x2709f0d: pop    rbx
    0x2709f0e: pop    rbp
    0x2709f0f: ret
    0x2709f10: mov    esi,DWORD PTR [rsp+0xc]
    0x2709f14: mov    rdi,rbx
    0x2709f17: call   1ef0560 <GameCore::Cache::City::BuildQueue::GetBuildingProgress(GameCore::BuildingTypes) const@plt>
    0x2709f1c: jmp    2709f09
    0x2709f1e: mov    esi,DWORD PTR [rsp+0xc]
    0x2709f22: mov    rdi,rbx
    0x2709f25: call   1f62100 <GameCore::Cache::City::BuildQueue::GetDistrictProgress(GameCore::DistrictTypes) const@plt>
    0x2709f2a: jmp    2709f09
    0x2709f2c: mov    esi,DWORD PTR [rsp+0xc]
    0x2709f30: mov    rdi,rbx
    0x2709f33: call   1e6c5a0 <GameCore::Cache::City::BuildQueue::GetProjectProgress(GameCore::ProjectTypes) const@plt>
    0x2709f38: jmp    2709f09
    */
    xp2::unimplemented(0x2709e60);
}

// Linux XP2 RVA 0x2709f40
int BuildQueue::GetUnitProgress(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitProgress[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x2709f60
int BuildQueue::GetDistrictProgress(GameCore::DistrictTypes eDistrict) const {
    return m_kValues.m_aiDistrictProgress[static_cast<int>(eDistrict)];
}

// Linux XP2 RVA 0x2709f80
int BuildQueue::GetBuildingProgress(GameCore::BuildingTypes eBuilding) const {
    return m_kValues.m_aiBuildingProgress[static_cast<int>(eBuilding)];
}

// Linux XP2 RVA 0x2709fa0
int BuildQueue::GetProjectProgress(GameCore::ProjectTypes eProject) const {
    return m_kValues.m_aiProjectProgress[static_cast<int>(eProject)];
}

// Linux XP2 RVA 0x2709fc0
int BuildQueue::GetUnitCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x2709fe0
int BuildQueue::GetUnitCorpsCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitCorpsCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x270a000
int BuildQueue::GetUnitArmyCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitArmyCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x270a020
int BuildQueue::GetUnitResourceCost(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    const auto& cost = m_kValues.m_aiUnitResourceCost[static_cast<int>(eUnit)];
    if (eMilitaryFormation == MilitaryFormationTypes(2)) return GetUnitArmyResourceCost(eUnit);
    if (eMilitaryFormation == MilitaryFormationTypes(1)) return GetUnitCorpsResourceCost(eUnit);
    return cost;
}

// Linux XP2 RVA 0x270a070
int BuildQueue::GetUnitCorpsResourceCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitCorpsResourceCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x270a090
int BuildQueue::GetUnitArmyResourceCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitArmyResourceCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x270a0b0
int BuildQueue::GetBuildingCost(GameCore::BuildingTypes eBuilding) const {
    return m_kValues.m_aiBuildingCost[static_cast<int>(eBuilding)];
}

// Linux XP2 RVA 0x270a0d0
int BuildQueue::GetDistrictCost(GameCore::DistrictTypes eDistrict) const {
    return m_kValues.m_aiDistrictCost[static_cast<int>(eDistrict)];
}

// Linux XP2 RVA 0x270a0f0
int BuildQueue::GetProjectCost(GameCore::ProjectTypes eProject) const {
    return m_kValues.m_aiProjectCost[static_cast<int>(eProject)];
}

// Linux XP2 RVA 0x270a110
uint32_t BuildQueue::GetPreviousProductionTypeHash() const {
    return m_kValues.m_uiPreviousProductionTypeHash;
}

// XP2 pending 0x270a120
uint32_t BuildQueue::GetCurrentProductionTypeHash() const {
    /* XP2 assembly
    0x270a120: push   rbx
    0x270a121: sub    rsp,0x10
    0x270a125: mov    rbx,rdi
    0x270a128: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a12d: mov    rcx,QWORD PTR [rax]
    0x270a130: mov    rdi,rax
    0x270a133: call   QWORD PTR [rcx+0x48]
    0x270a136: test   al,al
    0x270a138: je     270a16b
    0x270a13a: mov    rsi,QWORD PTR [rbx]
    0x270a13d: lea    rbx,[rsp+0x8]
    0x270a142: mov    rdi,rbx
    0x270a145: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a14a: mov    rdi,rbx
    0x270a14d: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a152: test   rax,rax
    0x270a155: je     270a170
    0x270a157: mov    rdi,rax
    0x270a15a: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a15f: mov    rdi,rax
    0x270a162: call   1fae700 <GameCore::City::BuildQueue::GetCurrentProductionTypeHash() const@plt>
    0x270a167: mov    ebx,eax
    0x270a169: jmp    270a172
    0x270a16b: mov    ebx,DWORD PTR [rbx+0xc]
    0x270a16e: jmp    270a180
    0x270a170: xor    ebx,ebx
    0x270a172: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a177: mov    rcx,QWORD PTR [rax]
    0x270a17a: mov    rdi,rax
    0x270a17d: call   QWORD PTR [rcx+0x38]
    0x270a180: mov    eax,ebx
    0x270a182: add    rsp,0x10
    0x270a186: pop    rbx
    0x270a187: ret
    */
    xp2::unimplemented(0x270a120);
}

// XP2 pending 0x270a190
GameCore::BuildingTypes BuildQueue::GetCurrentProductionBuilding() const {
    /* XP2 assembly
    0x270a190: push   rbx
    0x270a191: sub    rsp,0x10
    0x270a195: mov    rbx,rdi
    0x270a198: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a19d: mov    rcx,QWORD PTR [rax]
    0x270a1a0: mov    rdi,rax
    0x270a1a3: call   QWORD PTR [rcx+0x48]
    0x270a1a6: test   al,al
    0x270a1a8: je     270a1db
    0x270a1aa: mov    rsi,QWORD PTR [rbx]
    0x270a1ad: lea    rbx,[rsp+0x8]
    0x270a1b2: mov    rdi,rbx
    0x270a1b5: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a1ba: mov    rdi,rbx
    0x270a1bd: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a1c2: test   rax,rax
    0x270a1c5: je     270a1e0
    0x270a1c7: mov    rdi,rax
    0x270a1ca: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a1cf: mov    rdi,rax
    0x270a1d2: call   1ee1de0 <GameCore::City::BuildQueue::GetCurrentProductionBuilding() const@plt>
    0x270a1d7: mov    ebx,eax
    0x270a1d9: jmp    270a1e5
    0x270a1db: mov    ebx,DWORD PTR [rbx+0x18]
    0x270a1de: jmp    270a1f3
    0x270a1e0: mov    ebx,0xffffffff
    0x270a1e5: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a1ea: mov    rcx,QWORD PTR [rax]
    0x270a1ed: mov    rdi,rax
    0x270a1f0: call   QWORD PTR [rcx+0x38]
    0x270a1f3: mov    eax,ebx
    0x270a1f5: add    rsp,0x10
    0x270a1f9: pop    rbx
    0x270a1fa: ret
    */
    xp2::unimplemented(0x270a190);
}

// XP2 pending 0x270a200
GameCore::DistrictTypes BuildQueue::GetCurrentProductionDistrict() const {
    /* XP2 assembly
    0x270a200: push   rbx
    0x270a201: sub    rsp,0x10
    0x270a205: mov    rbx,rdi
    0x270a208: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a20d: mov    rcx,QWORD PTR [rax]
    0x270a210: mov    rdi,rax
    0x270a213: call   QWORD PTR [rcx+0x48]
    0x270a216: test   al,al
    0x270a218: je     270a24b
    0x270a21a: mov    rsi,QWORD PTR [rbx]
    0x270a21d: lea    rbx,[rsp+0x8]
    0x270a222: mov    rdi,rbx
    0x270a225: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a22a: mov    rdi,rbx
    0x270a22d: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a232: test   rax,rax
    0x270a235: je     270a250
    0x270a237: mov    rdi,rax
    0x270a23a: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a23f: mov    rdi,rax
    0x270a242: call   1f9f840 <GameCore::City::BuildQueue::GetCurrentProductionDistrict() const@plt>
    0x270a247: mov    ebx,eax
    0x270a249: jmp    270a255
    0x270a24b: mov    ebx,DWORD PTR [rbx+0x1c]
    0x270a24e: jmp    270a263
    0x270a250: mov    ebx,0xffffffff
    0x270a255: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a25a: mov    rcx,QWORD PTR [rax]
    0x270a25d: mov    rdi,rax
    0x270a260: call   QWORD PTR [rcx+0x38]
    0x270a263: mov    eax,ebx
    0x270a265: add    rsp,0x10
    0x270a269: pop    rbx
    0x270a26a: ret
    */
    xp2::unimplemented(0x270a200);
}

// XP2 pending 0x270a270
GameCore::UnitTypes BuildQueue::GetCurrentProductionUnit() const {
    /* XP2 assembly
    0x270a270: push   rbx
    0x270a271: sub    rsp,0x10
    0x270a275: mov    rbx,rdi
    0x270a278: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a27d: mov    rcx,QWORD PTR [rax]
    0x270a280: mov    rdi,rax
    0x270a283: call   QWORD PTR [rcx+0x48]
    0x270a286: test   al,al
    0x270a288: je     270a2bb
    0x270a28a: mov    rsi,QWORD PTR [rbx]
    0x270a28d: lea    rbx,[rsp+0x8]
    0x270a292: mov    rdi,rbx
    0x270a295: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a29a: mov    rdi,rbx
    0x270a29d: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a2a2: test   rax,rax
    0x270a2a5: je     270a2c0
    0x270a2a7: mov    rdi,rax
    0x270a2aa: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a2af: mov    rdi,rax
    0x270a2b2: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x270a2b7: mov    ebx,eax
    0x270a2b9: jmp    270a2c5
    0x270a2bb: mov    ebx,DWORD PTR [rbx+0x20]
    0x270a2be: jmp    270a2d3
    0x270a2c0: mov    ebx,0xffffffff
    0x270a2c5: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a2ca: mov    rcx,QWORD PTR [rax]
    0x270a2cd: mov    rdi,rax
    0x270a2d0: call   QWORD PTR [rcx+0x38]
    0x270a2d3: mov    eax,ebx
    0x270a2d5: add    rsp,0x10
    0x270a2d9: pop    rbx
    0x270a2da: ret
    */
    xp2::unimplemented(0x270a270);
}

// XP2 pending 0x270a2e0
GameCore::ProjectTypes BuildQueue::GetCurrentProductionProject() const {
    /* XP2 assembly
    0x270a2e0: push   rbx
    0x270a2e1: sub    rsp,0x10
    0x270a2e5: mov    rbx,rdi
    0x270a2e8: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a2ed: mov    rcx,QWORD PTR [rax]
    0x270a2f0: mov    rdi,rax
    0x270a2f3: call   QWORD PTR [rcx+0x48]
    0x270a2f6: test   al,al
    0x270a2f8: je     270a32b
    0x270a2fa: mov    rsi,QWORD PTR [rbx]
    0x270a2fd: lea    rbx,[rsp+0x8]
    0x270a302: mov    rdi,rbx
    0x270a305: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a30a: mov    rdi,rbx
    0x270a30d: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a312: test   rax,rax
    0x270a315: je     270a330
    0x270a317: mov    rdi,rax
    0x270a31a: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a31f: mov    rdi,rax
    0x270a322: call   1edc7c0 <GameCore::City::BuildQueue::GetCurrentProductionProject() const@plt>
    0x270a327: mov    ebx,eax
    0x270a329: jmp    270a335
    0x270a32b: mov    ebx,DWORD PTR [rbx+0x24]
    0x270a32e: jmp    270a343
    0x270a330: mov    ebx,0xffffffff
    0x270a335: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a33a: mov    rcx,QWORD PTR [rax]
    0x270a33d: mov    rdi,rax
    0x270a340: call   QWORD PTR [rcx+0x38]
    0x270a343: mov    eax,ebx
    0x270a345: add    rsp,0x10
    0x270a349: pop    rbx
    0x270a34a: ret
    */
    xp2::unimplemented(0x270a2e0);
}

// Linux XP2 RVA 0x270a350
uint32_t BuildQueue::GetCurrentProductionTypeModifier() const {
    return m_kValues.m_uiCurrentProductionTypeModifier;
}

// XP2 pending 0x270a360
bool BuildQueue::CanProduce(unsigned int eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, ::Data::TypedVariantMap * pkResults) const {
    /* XP2 assembly
    0x270a360: push   rbp
    0x270a361: push   r15
    0x270a363: push   r14
    0x270a365: push   r12
    0x270a367: push   rbx
    0x270a368: sub    rsp,0x10
    0x270a36c: mov    r14,r8
    0x270a36f: mov    r15,rcx
    0x270a372: mov    r12d,edx
    0x270a375: mov    ebx,esi
    0x270a377: mov    rbp,rdi
    0x270a37a: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a37f: mov    rcx,QWORD PTR [rax]
    0x270a382: mov    rdi,rax
    0x270a385: call   QWORD PTR [rcx+0x40]
    0x270a388: mov    rsi,QWORD PTR [rbp+0x0]
    0x270a38c: lea    rbp,[rsp+0x8]
    0x270a391: mov    rdi,rbp
    0x270a394: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a399: mov    rdi,rbp
    0x270a39c: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a3a1: test   rax,rax
    0x270a3a4: je     270a3d4
    0x270a3a6: mov    rdi,rax
    0x270a3a9: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a3ae: mov    rbp,rax
    0x270a3b1: mov    rdi,rsp
    0x270a3b4: mov    esi,ebx
    0x270a3b6: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x270a3bb: mov    esi,DWORD PTR [rsp]
    0x270a3be: movzx  edx,r12b
    0x270a3c2: mov    rdi,rbp
    0x270a3c5: mov    rcx,r15
    0x270a3c8: mov    r8,r14
    0x270a3cb: call   1ecc9a0 <GameCore::City::BuildQueue::CanProduce(GameCore::HashID, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*) const@plt>
    0x270a3d0: mov    ebx,eax
    0x270a3d2: jmp    270a3d6
    0x270a3d4: xor    ebx,ebx
    0x270a3d6: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a3db: mov    rcx,QWORD PTR [rax]
    0x270a3de: mov    rdi,rax
    0x270a3e1: call   QWORD PTR [rcx+0x38]
    0x270a3e4: mov    eax,ebx
    0x270a3e6: add    rsp,0x10
    0x270a3ea: pop    rbx
    0x270a3eb: pop    r12
    0x270a3ed: pop    r14
    0x270a3ef: pop    r15
    0x270a3f1: pop    rbp
    0x270a3f2: ret
    */
    xp2::unimplemented(0x270a360);
}

// XP2 pending 0x270a400
bool BuildQueue::CanProduce(const GameCore::City::Operations::Request & kRequest, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x270a400: push   rbp
    0x270a401: push   r15
    0x270a403: push   r14
    0x270a405: push   rbx
    0x270a406: push   rax
    0x270a407: mov    r14,rcx
    0x270a40a: mov    ebp,edx
    0x270a40c: mov    r15,rsi
    0x270a40f: mov    rbx,rdi
    0x270a412: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a417: mov    rcx,QWORD PTR [rax]
    0x270a41a: mov    rdi,rax
    0x270a41d: call   QWORD PTR [rcx+0x40]
    0x270a420: mov    rsi,QWORD PTR [rbx]
    0x270a423: mov    rbx,rsp
    0x270a426: mov    rdi,rbx
    0x270a429: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a42e: mov    rdi,rbx
    0x270a431: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a436: test   rax,rax
    0x270a439: je     270a459
    0x270a43b: mov    rdi,rax
    0x270a43e: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a443: movzx  edx,bpl
    0x270a447: mov    rdi,rax
    0x270a44a: mov    rsi,r15
    0x270a44d: mov    rcx,r14
    0x270a450: call   1f49de0 <GameCore::City::BuildQueue::CanProduce(GameCore::City::Operations::Request const&, bool, Data::TypedVariantMap*) const@plt>
    0x270a455: mov    ebx,eax
    0x270a457: jmp    270a45b
    0x270a459: xor    ebx,ebx
    0x270a45b: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a460: mov    rcx,QWORD PTR [rax]
    0x270a463: mov    rdi,rax
    0x270a466: call   QWORD PTR [rcx+0x38]
    0x270a469: mov    eax,ebx
    0x270a46b: add    rsp,0x8
    0x270a46f: pop    rbx
    0x270a470: pop    r14
    0x270a472: pop    r15
    0x270a474: pop    rbp
    0x270a475: ret
    */
    xp2::unimplemented(0x270a400);
}

// XP2 pending 0x270a480
bool BuildQueue::CanProduce(unsigned int eProductionHash, const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x270a480: push   rbp
    0x270a481: push   r15
    0x270a483: push   r14
    0x270a485: push   r13
    0x270a487: push   r12
    0x270a489: push   rbx
    0x270a48a: sub    rsp,0x68
    0x270a48e: mov    r14,r8
    0x270a491: mov    r15d,ecx
    0x270a494: mov    rbx,rdx
    0x270a497: mov    r13d,esi
    0x270a49a: mov    r12,rdi
    0x270a49d: lea    rbp,[rsp+0x10]
    0x270a4a2: mov    rdi,rbp
    0x270a4a5: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x270a4aa: mov    rdi,rbp
    0x270a4ad: mov    rsi,rbx
    0x270a4b0: call   1e494c0 <Data::TypedVariantMap::operator=(Data::TypedVariantMap const&)@plt>
    0x270a4b5: lea    rdi,[rsp+0x10]
    0x270a4ba: mov    esi,0x53af4ae
    0x270a4bf: mov    edx,r13d
    0x270a4c2: call   1f86e50 <Data::TypedVariantMap::SetVariant(unsigned int, unsigned int)@plt>
    0x270a4c7: mov    rdi,r12
    0x270a4ca: call   1e1a7d0 <GameCore::Cache::City::BuildQueue::GetCity() const@plt>
    0x270a4cf: lea    rdi,[rsp+0x8]
    0x270a4d4: mov    rsi,rax
    0x270a4d7: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a4dc: movzx  ecx,r15b
    0x270a4e0: lea    rdi,[rsp+0x8]
    0x270a4e5: lea    rdx,[rsp+0x10]
    0x270a4ea: mov    esi,0x2c0f4a46
    0x270a4ef: mov    r8,r14
    0x270a4f2: call   1f93dd0 <GameCore::Cache::City::Manager::CanStartOperation(GameCore::Player::ComponentID const&, GameCore::City::Operations::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x270a4f7: mov    ebx,eax
    0x270a4f9: lea    rdi,[rsp+0x10]
    0x270a4fe: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x270a503: mov    eax,ebx
    0x270a505: add    rsp,0x68
    0x270a509: pop    rbx
    0x270a50a: pop    r12
    0x270a50c: pop    r13
    0x270a50e: pop    r14
    0x270a510: pop    r15
    0x270a512: pop    rbp
    0x270a513: ret
    0x270a514: jmp    270a516
    0x270a516: mov    rbx,rax
    0x270a519: lea    rdi,[rsp+0x10]
    0x270a51e: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x270a523: mov    rdi,rbx
    0x270a526: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x270a480);
}

// XP2 pending 0x270a530
bool BuildQueue::CanProduce(unsigned int eProductionHash, const ::Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x270a530: push   rbp
    0x270a531: push   r15
    0x270a533: push   r14
    0x270a535: push   r13
    0x270a537: push   r12
    0x270a539: push   rbx
    0x270a53a: sub    rsp,0x68
    0x270a53e: mov    r14,rcx
    0x270a541: mov    rbp,rdx
    0x270a544: mov    r13d,esi
    0x270a547: mov    r15,rdi
    0x270a54a: mov    esi,0x9d2d8804
    0x270a54f: mov    rdi,rbp
    0x270a552: call   1fa9ed0 <GameCore::Utilities::FindVariant(Data::TypedVariantKeyedContainer const&, unsigned int)@plt>
    0x270a557: test   rax,rax
    0x270a55a: je     270a569
    0x270a55c: mov    rdi,rax
    0x270a55f: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x270a564: mov    r12d,eax
    0x270a567: jmp    270a56c
    0x270a569: xor    r12d,r12d
    0x270a56c: lea    rbx,[rsp+0x10]
    0x270a571: mov    rdi,rbx
    0x270a574: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x270a579: mov    rdi,rbx
    0x270a57c: mov    rsi,rbp
    0x270a57f: call   1e494c0 <Data::TypedVariantMap::operator=(Data::TypedVariantMap const&)@plt>
    0x270a584: lea    rdi,[rsp+0x10]
    0x270a589: mov    esi,0x53af4ae
    0x270a58e: mov    edx,r13d
    0x270a591: call   1f86e50 <Data::TypedVariantMap::SetVariant(unsigned int, unsigned int)@plt>
    0x270a596: mov    rdi,r15
    0x270a599: call   1e1a7d0 <GameCore::Cache::City::BuildQueue::GetCity() const@plt>
    0x270a59e: lea    rdi,[rsp+0x8]
    0x270a5a3: mov    rsi,rax
    0x270a5a6: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a5ab: movzx  ecx,r12b
    0x270a5af: lea    rdi,[rsp+0x8]
    0x270a5b4: lea    rdx,[rsp+0x10]
    0x270a5b9: mov    esi,0x2c0f4a46
    0x270a5be: mov    r8,r14
    0x270a5c1: call   1f93dd0 <GameCore::Cache::City::Manager::CanStartOperation(GameCore::Player::ComponentID const&, GameCore::City::Operations::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x270a5c6: mov    ebx,eax
    0x270a5c8: lea    rdi,[rsp+0x10]
    0x270a5cd: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x270a5d2: mov    eax,ebx
    0x270a5d4: add    rsp,0x68
    0x270a5d8: pop    rbx
    0x270a5d9: pop    r12
    0x270a5db: pop    r13
    0x270a5dd: pop    r14
    0x270a5df: pop    r15
    0x270a5e1: pop    rbp
    0x270a5e2: ret
    0x270a5e3: jmp    270a5e5
    0x270a5e5: mov    rbx,rax
    0x270a5e8: lea    rdi,[rsp+0x10]
    0x270a5ed: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x270a5f2: mov    rdi,rbx
    0x270a5f5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x270a530);
}

// XP2 pending 0x270a600
bool BuildQueue::CanProduce(const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x270a600: push   rbp
    0x270a601: push   r15
    0x270a603: push   r14
    0x270a605: push   rbx
    0x270a606: push   rax
    0x270a607: mov    r14,rcx
    0x270a60a: mov    ebp,edx
    0x270a60c: mov    rbx,rsi
    0x270a60f: call   1e1a7d0 <GameCore::Cache::City::BuildQueue::GetCity() const@plt>
    0x270a614: mov    r15,rsp
    0x270a617: mov    rdi,r15
    0x270a61a: mov    rsi,rax
    0x270a61d: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a622: mov    esi,0x2c0f4a46
    0x270a627: mov    rdi,r15
    0x270a62a: mov    rdx,rbx
    0x270a62d: mov    ecx,ebp
    0x270a62f: mov    r8,r14
    0x270a632: call   1f93dd0 <GameCore::Cache::City::Manager::CanStartOperation(GameCore::Player::ComponentID const&, GameCore::City::Operations::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x270a637: add    rsp,0x8
    0x270a63b: pop    rbx
    0x270a63c: pop    r14
    0x270a63e: pop    r15
    0x270a640: pop    rbp
    0x270a641: ret
    */
    xp2::unimplemented(0x270a600);
}

// XP2 pending 0x270a650
bool BuildQueue::CanProduce(const ::Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x270a650: push   rbp
    0x270a651: push   r15
    0x270a653: push   r14
    0x270a655: push   rbx
    0x270a656: push   rax
    0x270a657: mov    r14,rdx
    0x270a65a: mov    rbx,rsi
    0x270a65d: mov    r15,rdi
    0x270a660: mov    esi,0x9d2d8804
    0x270a665: mov    rdi,rbx
    0x270a668: call   1fa9ed0 <GameCore::Utilities::FindVariant(Data::TypedVariantKeyedContainer const&, unsigned int)@plt>
    0x270a66d: test   rax,rax
    0x270a670: je     270a67e
    0x270a672: mov    rdi,rax
    0x270a675: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x270a67a: mov    ebp,eax
    0x270a67c: jmp    270a680
    0x270a67e: xor    ebp,ebp
    0x270a680: mov    rdi,r15
    0x270a683: call   1e1a7d0 <GameCore::Cache::City::BuildQueue::GetCity() const@plt>
    0x270a688: mov    r15,rsp
    0x270a68b: mov    rdi,r15
    0x270a68e: mov    rsi,rax
    0x270a691: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a696: movzx  ecx,bpl
    0x270a69a: mov    esi,0x2c0f4a46
    0x270a69f: mov    rdi,r15
    0x270a6a2: mov    rdx,rbx
    0x270a6a5: mov    r8,r14
    0x270a6a8: call   1f93dd0 <GameCore::Cache::City::Manager::CanStartOperation(GameCore::Player::ComponentID const&, GameCore::City::Operations::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x270a6ad: add    rsp,0x8
    0x270a6b1: pop    rbx
    0x270a6b2: pop    r14
    0x270a6b4: pop    r15
    0x270a6b6: pop    rbp
    0x270a6b7: ret
    */
    xp2::unimplemented(0x270a650);
}

// XP2 pending 0x270a6c0
int BuildQueue::GetTurnsLeft() const {
    /* XP2 assembly
    0x270a6c0: push   rbx
    0x270a6c1: sub    rsp,0x10
    0x270a6c5: mov    rbx,rdi
    0x270a6c8: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a6cd: mov    rcx,QWORD PTR [rax]
    0x270a6d0: mov    rdi,rax
    0x270a6d3: call   QWORD PTR [rcx+0x48]
    0x270a6d6: test   al,al
    0x270a6d8: je     270a70b
    0x270a6da: mov    rsi,QWORD PTR [rbx]
    0x270a6dd: lea    rbx,[rsp+0x8]
    0x270a6e2: mov    rdi,rbx
    0x270a6e5: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a6ea: mov    rdi,rbx
    0x270a6ed: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a6f2: test   rax,rax
    0x270a6f5: je     270a710
    0x270a6f7: mov    rdi,rax
    0x270a6fa: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a6ff: mov    rdi,rax
    0x270a702: call   1e726c0 <GameCore::City::BuildQueue::GetTurnsLeft() const@plt>
    0x270a707: mov    ebx,eax
    0x270a709: jmp    270a712
    0x270a70b: mov    ebx,DWORD PTR [rbx+0x28]
    0x270a70e: jmp    270a720
    0x270a710: xor    ebx,ebx
    0x270a712: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a717: mov    rcx,QWORD PTR [rax]
    0x270a71a: mov    rdi,rax
    0x270a71d: call   QWORD PTR [rcx+0x38]
    0x270a720: mov    eax,ebx
    0x270a722: add    rsp,0x10
    0x270a726: pop    rbx
    0x270a727: ret
    */
    xp2::unimplemented(0x270a6c0);
}

// XP2 pending 0x270a730
int BuildQueue::GetTurnsLeft(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x270a730: push   r14
    0x270a732: push   rbx
    0x270a733: sub    rsp,0x18
    0x270a737: mov    ebx,esi
    0x270a739: mov    r14,rdi
    0x270a73c: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a741: mov    rcx,QWORD PTR [rax]
    0x270a744: mov    rdi,rax
    0x270a747: call   QWORD PTR [rcx+0x48]
    0x270a74a: test   al,al
    0x270a74c: je     270a783
    0x270a74e: mov    rsi,QWORD PTR [r14]
    0x270a751: lea    r14,[rsp+0x10]
    0x270a756: mov    rdi,r14
    0x270a759: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a75e: mov    rdi,r14
    0x270a761: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a766: test   rax,rax
    0x270a769: je     270a7c0
    0x270a76b: mov    rdi,rax
    0x270a76e: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a773: xor    edx,edx
    0x270a775: mov    rdi,rax
    0x270a778: mov    esi,ebx
    0x270a77a: call   1f6aa40 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::HashID, unsigned int) const@plt>
    0x270a77f: mov    ebx,eax
    0x270a781: jmp    270a7c2
    0x270a783: lea    rsi,[rsp+0x10]
    0x270a788: lea    rdx,[rsp+0xc]
    0x270a78d: mov    edi,ebx
    0x270a78f: call   1e29430 <GameCore::City::BuildQueue::ProductionHashToOrderType(GameCore::HashID, GameCore::OrderTypes*, int*)@plt>
    0x270a794: xor    ebx,ebx
    0x270a796: test   al,al
    0x270a798: je     270a7d0
    0x270a79a: mov    eax,DWORD PTR [rsp+0x10]
    0x270a79e: cmp    rax,0x3
    0x270a7a2: ja     270a7d0
    0x270a7a4: lea    rcx,[rip+0x7fd371]        # 2f07b1c <typeinfo name for GameCore::Cache::AiGrandStrategic::EventStream::Manager+0xbc>
    0x270a7ab: movsxd rax,DWORD PTR [rcx+rax*4]
    0x270a7af: add    rax,rcx
    0x270a7b2: jmp    rax
    0x270a7b4: mov    eax,DWORD PTR [rsp+0xc]
    0x270a7b8: cmp    eax,DWORD PTR [r14+0x20]
    0x270a7bc: jne    270a7d0
    0x270a7be: jmp    270a7fc
    0x270a7c0: xor    ebx,ebx
    0x270a7c2: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a7c7: mov    rcx,QWORD PTR [rax]
    0x270a7ca: mov    rdi,rax
    0x270a7cd: call   QWORD PTR [rcx+0x38]
    0x270a7d0: mov    eax,ebx
    0x270a7d2: add    rsp,0x18
    0x270a7d6: pop    rbx
    0x270a7d7: pop    r14
    0x270a7d9: ret
    0x270a7da: mov    eax,DWORD PTR [rsp+0xc]
    0x270a7de: cmp    eax,DWORD PTR [r14+0x18]
    0x270a7e2: jne    270a7d0
    0x270a7e4: jmp    270a7fc
    0x270a7e6: mov    eax,DWORD PTR [rsp+0xc]
    0x270a7ea: cmp    eax,DWORD PTR [r14+0x1c]
    0x270a7ee: jne    270a7d0
    0x270a7f0: jmp    270a7fc
    0x270a7f2: mov    eax,DWORD PTR [rsp+0xc]
    0x270a7f6: cmp    eax,DWORD PTR [r14+0x24]
    0x270a7fa: jne    270a7d0
    0x270a7fc: mov    ebx,DWORD PTR [r14+0x28]
    0x270a800: jmp    270a7d0
    */
    xp2::unimplemented(0x270a730);
}

// XP2 pending 0x270a810
int BuildQueue::GetTurnsLeft(GameCore::HashID eProductionHash, unsigned int eTypeModifier) const {
    /* XP2 assembly
    0x270a810: push   rbp
    0x270a811: push   r15
    0x270a813: push   r14
    0x270a815: push   rbx
    0x270a816: sub    rsp,0x18
    0x270a81a: mov    r15d,edx
    0x270a81d: mov    ebx,esi
    0x270a81f: mov    r14,rdi
    0x270a822: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a827: mov    rcx,QWORD PTR [rax]
    0x270a82a: mov    rdi,rax
    0x270a82d: call   QWORD PTR [rcx+0x48]
    0x270a830: test   al,al
    0x270a832: je     270a86a
    0x270a834: mov    rsi,QWORD PTR [r14]
    0x270a837: lea    rbp,[rsp+0x10]
    0x270a83c: mov    rdi,rbp
    0x270a83f: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a844: mov    rdi,rbp
    0x270a847: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a84c: test   rax,rax
    0x270a84f: je     270a8ad
    0x270a851: mov    rdi,rax
    0x270a854: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a859: mov    rdi,rax
    0x270a85c: mov    esi,ebx
    0x270a85e: mov    edx,r15d
    0x270a861: call   1f6aa40 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::HashID, unsigned int) const@plt>
    0x270a866: mov    ebx,eax
    0x270a868: jmp    270a8af
    0x270a86a: lea    rsi,[rsp+0x10]
    0x270a86f: lea    rdx,[rsp+0xc]
    0x270a874: mov    edi,ebx
    0x270a876: call   1e29430 <GameCore::City::BuildQueue::ProductionHashToOrderType(GameCore::HashID, GameCore::OrderTypes*, int*)@plt>
    0x270a87b: xor    ebx,ebx
    0x270a87d: test   al,al
    0x270a87f: je     270a8bd
    0x270a881: mov    eax,DWORD PTR [rsp+0x10]
    0x270a885: cmp    rax,0x3
    0x270a889: ja     270a8bd
    0x270a88b: lea    rcx,[rip+0x7fd29a]        # 2f07b2c <typeinfo name for GameCore::Cache::AiGrandStrategic::EventStream::Manager+0xcc>
    0x270a892: movsxd rax,DWORD PTR [rcx+rax*4]
    0x270a896: add    rax,rcx
    0x270a899: jmp    rax
    0x270a89b: mov    eax,DWORD PTR [rsp+0xc]
    0x270a89f: cmp    eax,DWORD PTR [r14+0x20]
    0x270a8a3: jne    270a8bd
    0x270a8a5: cmp    DWORD PTR [r14+0x14],r15d
    0x270a8a9: jne    270a8bd
    0x270a8ab: jmp    270a8ec
    0x270a8ad: xor    ebx,ebx
    0x270a8af: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a8b4: mov    rcx,QWORD PTR [rax]
    0x270a8b7: mov    rdi,rax
    0x270a8ba: call   QWORD PTR [rcx+0x38]
    0x270a8bd: mov    eax,ebx
    0x270a8bf: add    rsp,0x18
    0x270a8c3: pop    rbx
    0x270a8c4: pop    r14
    0x270a8c6: pop    r15
    0x270a8c8: pop    rbp
    0x270a8c9: ret
    0x270a8ca: mov    eax,DWORD PTR [rsp+0xc]
    0x270a8ce: cmp    eax,DWORD PTR [r14+0x18]
    0x270a8d2: jne    270a8bd
    0x270a8d4: jmp    270a8ec
    0x270a8d6: mov    eax,DWORD PTR [rsp+0xc]
    0x270a8da: cmp    eax,DWORD PTR [r14+0x1c]
    0x270a8de: jne    270a8bd
    0x270a8e0: jmp    270a8ec
    0x270a8e2: mov    eax,DWORD PTR [rsp+0xc]
    0x270a8e6: cmp    eax,DWORD PTR [r14+0x24]
    0x270a8ea: jne    270a8bd
    0x270a8ec: mov    ebx,DWORD PTR [r14+0x28]
    0x270a8f0: jmp    270a8bd
    */
    xp2::unimplemented(0x270a810);
}

// XP2 pending 0x270a900
bool BuildQueue::HasProductionProgress(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x270a900: push   rbp
    0x270a901: push   rbx
    0x270a902: sub    rsp,0x18
    0x270a906: mov    ebp,esi
    0x270a908: mov    rbx,rdi
    0x270a90b: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a910: mov    rcx,QWORD PTR [rax]
    0x270a913: mov    rdi,rax
    0x270a916: call   QWORD PTR [rcx+0x48]
    0x270a919: test   al,al
    0x270a91b: je     270a950
    0x270a91d: mov    rsi,QWORD PTR [rbx]
    0x270a920: lea    rbx,[rsp+0x10]
    0x270a925: mov    rdi,rbx
    0x270a928: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a92d: mov    rdi,rbx
    0x270a930: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a935: test   rax,rax
    0x270a938: je     270a991
    0x270a93a: mov    rdi,rax
    0x270a93d: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a942: mov    rdi,rax
    0x270a945: mov    esi,ebp
    0x270a947: call   1e2d0e0 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::HashID) const@plt>
    0x270a94c: mov    ebx,eax
    0x270a94e: jmp    270a993
    0x270a950: lea    rsi,[rsp+0x10]
    0x270a955: lea    rdx,[rsp+0xc]
    0x270a95a: mov    edi,ebp
    0x270a95c: call   1e29430 <GameCore::City::BuildQueue::ProductionHashToOrderType(GameCore::HashID, GameCore::OrderTypes*, int*)@plt>
    0x270a961: test   al,al
    0x270a963: je     270a98d
    0x270a965: mov    eax,DWORD PTR [rsp+0x10]
    0x270a969: cmp    rax,0x3
    0x270a96d: ja     270a98d
    0x270a96f: lea    rcx,[rip+0x7fd1c6]        # 2f07b3c <typeinfo name for GameCore::Cache::AiGrandStrategic::EventStream::Manager+0xdc>
    0x270a976: movsxd rax,DWORD PTR [rcx+rax*4]
    0x270a97a: add    rax,rcx
    0x270a97d: jmp    rax
    0x270a97f: mov    esi,DWORD PTR [rsp+0xc]
    0x270a983: mov    rdi,rbx
    0x270a986: call   1eba1a0 <GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes) const@plt>
    0x270a98b: jmp    270a98f
    0x270a98d: xor    eax,eax
    0x270a98f: jmp    270a9a3
    0x270a991: xor    ebx,ebx
    0x270a993: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a998: mov    rcx,QWORD PTR [rax]
    0x270a99b: mov    rdi,rax
    0x270a99e: call   QWORD PTR [rcx+0x38]
    0x270a9a1: mov    eax,ebx
    0x270a9a3: add    rsp,0x18
    0x270a9a7: pop    rbx
    0x270a9a8: pop    rbp
    0x270a9a9: ret
    0x270a9aa: mov    esi,DWORD PTR [rsp+0xc]
    0x270a9ae: mov    rdi,rbx
    0x270a9b1: call   1e31800 <GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::BuildingTypes) const@plt>
    0x270a9b6: jmp    270a98f
    0x270a9b8: mov    esi,DWORD PTR [rsp+0xc]
    0x270a9bc: mov    rdi,rbx
    0x270a9bf: call   1ea0590 <GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::DistrictTypes) const@plt>
    0x270a9c4: jmp    270a98f
    0x270a9c6: mov    esi,DWORD PTR [rsp+0xc]
    0x270a9ca: mov    rdi,rbx
    0x270a9cd: call   1e3c6d0 <GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::ProjectTypes) const@plt>
    0x270a9d2: jmp    270a98f
    */
    xp2::unimplemented(0x270a900);
}

// Linux XP2 RVA 0x270a9e0
bool BuildQueue::HasProductionProgress(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitProgress[static_cast<int>(eUnit)] > 0;
}

// Linux XP2 RVA 0x270aa00
bool BuildQueue::HasProductionProgress(GameCore::DistrictTypes eDistrict) const {
    return m_kValues.m_aiDistrictProgress[static_cast<int>(eDistrict)] > 0;
}

// Linux XP2 RVA 0x270aa20
bool BuildQueue::HasProductionProgress(GameCore::BuildingTypes eBuilding) const {
    return m_kValues.m_aiBuildingProgress[static_cast<int>(eBuilding)] > 0;
}

// Linux XP2 RVA 0x270aa40
bool BuildQueue::HasProductionProgress(GameCore::ProjectTypes eProject) const {
    return m_kValues.m_aiProjectProgress[static_cast<int>(eProject)] > 0;
}

// Linux XP2 RVA 0x270aa60
bool BuildQueue::HasBeenPlaced(GameCore::BuildingTypes eBuilding) const {
    const auto index = static_cast<unsigned>(GameCore::Types::GetIndex(eBuilding));
    const auto& plots = m_kValues.m_aiConstructionLoc;
    return index < plots.size() && plots[index] >= 0;
}

// XP2 pending 0x270aaa0
bool BuildQueue::HasBeenPlaced(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x270aaa0: push   rbx
    0x270aaa1: sub    rsp,0x10
    0x270aaa5: mov    rbx,rdi
    0x270aaa8: mov    edi,esi
    0x270aaaa: call   1ed7660 <GameCore::Types::GetHash(GameCore::DistrictTypes)@plt>
    0x270aaaf: lea    rdi,[rsp+0x8]
    0x270aab4: mov    esi,eax
    0x270aab6: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x270aabb: mov    esi,DWORD PTR [rsp+0x8]
    0x270aabf: mov    rdi,rbx
    0x270aac2: call   1ef29f0 <GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::HashID) const@plt>
    0x270aac7: test   eax,eax
    0x270aac9: setns  al
    0x270aacc: add    rsp,0x10
    0x270aad0: pop    rbx
    0x270aad1: ret
    */
    xp2::unimplemented(0x270aaa0);
}

// XP2 pending 0x270aae0
int BuildQueue::GetConstructionPlot(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x270aae0: push   rbx
    0x270aae1: sub    rsp,0x10
    0x270aae5: mov    rbx,rdi
    0x270aae8: mov    DWORD PTR [rsp],esi
    0x270aaeb: mov    rdi,rsp
    0x270aaee: call   1e0e2a0 <GameCore::HashID::IsIndex() const@plt>
    0x270aaf3: mov    ecx,DWORD PTR [rsp]
    0x270aaf6: test   al,al
    0x270aaf8: je     270ab01
    0x270aafa: mov    rdi,rbx
    0x270aafd: mov    esi,ecx
    0x270aaff: jmp    270ab12
    0x270ab01: mov    edi,ecx
    0x270ab03: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270ab08: cmp    eax,0xffffffff
    0x270ab0b: je     270ab21
    0x270ab0d: mov    rdi,rbx
    0x270ab10: mov    esi,eax
    0x270ab12: call   1e26d50 <GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::BuildingTypes) const@plt>
    0x270ab17: mov    ebx,eax
    0x270ab19: mov    eax,ebx
    0x270ab1b: add    rsp,0x10
    0x270ab1f: pop    rbx
    0x270ab20: ret
    0x270ab21: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270ab26: mov    rcx,QWORD PTR [rax]
    0x270ab29: mov    rdi,rax
    0x270ab2c: call   QWORD PTR [rcx+0x40]
    0x270ab2f: mov    rsi,QWORD PTR [rbx]
    0x270ab32: lea    rbx,[rsp+0x8]
    0x270ab37: mov    rdi,rbx
    0x270ab3a: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270ab3f: mov    rdi,rbx
    0x270ab42: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270ab47: test   rax,rax
    0x270ab4a: je     270ab63
    0x270ab4c: mov    rdi,rax
    0x270ab4f: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270ab54: mov    esi,DWORD PTR [rsp]
    0x270ab57: mov    rdi,rax
    0x270ab5a: call   1e2faa0 <GameCore::City::BuildQueue::GetConstructionPlot(GameCore::HashID) const@plt>
    0x270ab5f: mov    ebx,eax
    0x270ab61: jmp    270ab68
    0x270ab63: mov    ebx,0xffffffff
    0x270ab68: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270ab6d: mov    rcx,QWORD PTR [rax]
    0x270ab70: mov    rdi,rax
    0x270ab73: call   QWORD PTR [rcx+0x38]
    0x270ab76: jmp    270ab19
    */
    xp2::unimplemented(0x270aae0);
}

// XP2 pending 0x270ab80
bool BuildQueue::HasBeenPlaced(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x270ab80: push   rax
    0x270ab81: call   1ef29f0 <GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::HashID) const@plt>
    0x270ab86: test   eax,eax
    0x270ab88: setns  al
    0x270ab8b: pop    rcx
    0x270ab8c: ret
    */
    xp2::unimplemented(0x270ab80);
}

// Linux XP2 RVA 0x270ab90
int BuildQueue::NumEntries(GameCore::UnitTypes eUnit) const {
    const auto index = static_cast<int>(GameCore::Types::GetIndex(eUnit));
    int count = 0;
    for (unsigned i = 0; i < GetSize(); ++i) {
        const auto* node = GetAt(i);
        if (node->item.kind == Simulation::ProductionKind::unit && node->GetUnitType() == index) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x270ac10
int BuildQueue::NumEntries(GameCore::BuildingTypes eBuilding) const {
    const auto index = static_cast<int>(GameCore::Types::GetIndex(eBuilding));
    int count = 0;
    for (unsigned i = 0; i < GetSize(); ++i) {
        const auto* node = GetAt(i);
        if (node->item.kind == Simulation::ProductionKind::building && node->GetBuildingType() == index) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x270ac90
int BuildQueue::NumEntries(GameCore::DistrictTypes eDistrict) const {
    const auto index = static_cast<int>(GameCore::Types::GetIndex(eDistrict));
    int count = 0;
    for (unsigned i = 0; i < GetSize(); ++i) {
        const auto* node = GetAt(i);
        if (node->item.kind == Simulation::ProductionKind::district && node->GetDistrictType() == index) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x270ad10
int BuildQueue::NumEntries(GameCore::ProjectTypes eProject) const {
    const auto index = static_cast<int>(GameCore::Types::GetIndex(eProject));
    int count = 0;
    for (unsigned i = 0; i < GetSize(); ++i) {
        const auto* node = GetAt(i);
        if (node->item.kind == Simulation::ProductionKind::project && node->GetProjectType() == index) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x270ad90
int BuildQueue::NumEntries(GameCore::HashID eProductionHash) const {
    if (!Simulation::IsHash(eProductionHash)) return 0;
    if (const auto* row = Definitions::GetBuildingDefinitions().Find(eProductionHash))
        return NumEntries(BuildingTypes(row->GetCollectionIndex()));
    if (const auto* row = Definitions::GetUnitDefinitions().Find(eProductionHash))
        return NumEntries(UnitTypes(row->GetCollectionIndex()));
    if (const auto* row = Definitions::GetDistrictDefinitions().Find(eProductionHash))
        return NumEntries(DistrictTypes(row->GetCollectionIndex()));
    if (const auto* row = Definitions::GetProjectDefinitions().Find(eProductionHash))
        return NumEntries(ProjectTypes(row->GetCollectionIndex()));
    return 0;
}

// Linux XP2 RVA 0x270aea0
int BuildQueue::GetNumConstructionsAtLocation(int iPlotIndex) const {
    int count = 0;
    for (unsigned i = 0; i < m_kValues.m_aiConstructionLoc.size(); ++i)
        if (m_kValues.m_aiConstructionLoc[i] == iPlotIndex) ++count;
    return count;
}

// Linux XP2 RVA 0x270aef0
void BuildQueue::GetConstructionsAtLocation(int iPlotIndex, BuildQueue::BuildingTypeArray & kBuildings) const {
    for (unsigned i = 0; i < m_kValues.m_aiConstructionLoc.size(); ++i) {
        if (m_kValues.m_aiConstructionLoc[i] == iPlotIndex) {
            const auto type = BuildingTypes(i);
            kBuildings.push_back(&type, 1);
        }
    }
}

// XP2 pending 0x270af70
int BuildQueue::GetPercentComplete(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x270af70: push   rbp
    0x270af71: push   rbx
    0x270af72: push   rax
    0x270af73: mov    ebp,esi
    0x270af75: mov    rbx,rdi
    0x270af78: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270af7d: mov    rcx,QWORD PTR [rax]
    0x270af80: mov    rdi,rax
    0x270af83: call   QWORD PTR [rcx+0x40]
    0x270af86: mov    rsi,QWORD PTR [rbx]
    0x270af89: mov    rbx,rsp
    0x270af8c: mov    rdi,rbx
    0x270af8f: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270af94: mov    rdi,rbx
    0x270af97: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270af9c: test   rax,rax
    0x270af9f: je     270afb7
    0x270afa1: mov    rdi,rax
    0x270afa4: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270afa9: mov    rdi,rax
    0x270afac: mov    esi,ebp
    0x270afae: call   1edfb30 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::HashID) const@plt>
    0x270afb3: mov    ebx,eax
    0x270afb5: jmp    270afbc
    0x270afb7: mov    ebx,0xffffffff
    0x270afbc: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270afc1: mov    rcx,QWORD PTR [rax]
    0x270afc4: mov    rdi,rax
    0x270afc7: call   QWORD PTR [rcx+0x38]
    0x270afca: mov    eax,ebx
    0x270afcc: add    rsp,0x8
    0x270afd0: pop    rbx
    0x270afd1: pop    rbp
    0x270afd2: ret
    */
    xp2::unimplemented(0x270af70);
}

// XP2 pending 0x270afe0
int BuildQueue::GetPercentComplete(GameCore::UnitTypes eUnit) const {
    /* XP2 assembly
    0x270afe0: push   rbp
    0x270afe1: push   rbx
    0x270afe2: push   rax
    0x270afe3: mov    ebp,esi
    0x270afe5: mov    rbx,rdi
    0x270afe8: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270afed: mov    rcx,QWORD PTR [rax]
    0x270aff0: mov    rdi,rax
    0x270aff3: call   QWORD PTR [rcx+0x40]
    0x270aff6: mov    rsi,QWORD PTR [rbx]
    0x270aff9: mov    rbx,rsp
    0x270affc: mov    rdi,rbx
    0x270afff: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270b004: mov    rdi,rbx
    0x270b007: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270b00c: test   rax,rax
    0x270b00f: je     270b027
    0x270b011: mov    rdi,rax
    0x270b014: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270b019: mov    rdi,rax
    0x270b01c: mov    esi,ebp
    0x270b01e: call   1ecc8c0 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::UnitTypes) const@plt>
    0x270b023: mov    ebx,eax
    0x270b025: jmp    270b02c
    0x270b027: mov    ebx,0xffffffff
    0x270b02c: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270b031: mov    rcx,QWORD PTR [rax]
    0x270b034: mov    rdi,rax
    0x270b037: call   QWORD PTR [rcx+0x38]
    0x270b03a: mov    eax,ebx
    0x270b03c: add    rsp,0x8
    0x270b040: pop    rbx
    0x270b041: pop    rbp
    0x270b042: ret
    */
    xp2::unimplemented(0x270afe0);
}

// XP2 pending 0x270b050
int BuildQueue::GetPercentComplete(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270b050: push   rbp
    0x270b051: push   rbx
    0x270b052: push   rax
    0x270b053: mov    ebp,esi
    0x270b055: mov    rbx,rdi
    0x270b058: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270b05d: mov    rcx,QWORD PTR [rax]
    0x270b060: mov    rdi,rax
    0x270b063: call   QWORD PTR [rcx+0x40]
    0x270b066: mov    rsi,QWORD PTR [rbx]
    0x270b069: mov    rbx,rsp
    0x270b06c: mov    rdi,rbx
    0x270b06f: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270b074: mov    rdi,rbx
    0x270b077: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270b07c: test   rax,rax
    0x270b07f: je     270b097
    0x270b081: mov    rdi,rax
    0x270b084: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270b089: mov    rdi,rax
    0x270b08c: mov    esi,ebp
    0x270b08e: call   1f05a70 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::BuildingTypes) const@plt>
    0x270b093: mov    ebx,eax
    0x270b095: jmp    270b09c
    0x270b097: mov    ebx,0xffffffff
    0x270b09c: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270b0a1: mov    rcx,QWORD PTR [rax]
    0x270b0a4: mov    rdi,rax
    0x270b0a7: call   QWORD PTR [rcx+0x38]
    0x270b0aa: mov    eax,ebx
    0x270b0ac: add    rsp,0x8
    0x270b0b0: pop    rbx
    0x270b0b1: pop    rbp
    0x270b0b2: ret
    */
    xp2::unimplemented(0x270b050);
}

// XP2 pending 0x270b0c0
int BuildQueue::GetPercentComplete(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x270b0c0: push   rbp
    0x270b0c1: push   rbx
    0x270b0c2: push   rax
    0x270b0c3: mov    ebp,esi
    0x270b0c5: mov    rbx,rdi
    0x270b0c8: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270b0cd: mov    rcx,QWORD PTR [rax]
    0x270b0d0: mov    rdi,rax
    0x270b0d3: call   QWORD PTR [rcx+0x40]
    0x270b0d6: mov    rsi,QWORD PTR [rbx]
    0x270b0d9: mov    rbx,rsp
    0x270b0dc: mov    rdi,rbx
    0x270b0df: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270b0e4: mov    rdi,rbx
    0x270b0e7: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270b0ec: test   rax,rax
    0x270b0ef: je     270b107
    0x270b0f1: mov    rdi,rax
    0x270b0f4: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270b0f9: mov    rdi,rax
    0x270b0fc: mov    esi,ebp
    0x270b0fe: call   1f8a160 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::DistrictTypes) const@plt>
    0x270b103: mov    ebx,eax
    0x270b105: jmp    270b10c
    0x270b107: mov    ebx,0xffffffff
    0x270b10c: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270b111: mov    rcx,QWORD PTR [rax]
    0x270b114: mov    rdi,rax
    0x270b117: call   QWORD PTR [rcx+0x38]
    0x270b11a: mov    eax,ebx
    0x270b11c: add    rsp,0x8
    0x270b120: pop    rbx
    0x270b121: pop    rbp
    0x270b122: ret
    */
    xp2::unimplemented(0x270b0c0);
}

// XP2 pending 0x270b130
int BuildQueue::GetPercentComplete(GameCore::ProjectTypes eProject) const {
    /* XP2 assembly
    0x270b130: push   rbp
    0x270b131: push   rbx
    0x270b132: push   rax
    0x270b133: mov    ebp,esi
    0x270b135: mov    rbx,rdi
    0x270b138: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270b13d: mov    rcx,QWORD PTR [rax]
    0x270b140: mov    rdi,rax
    0x270b143: call   QWORD PTR [rcx+0x40]
    0x270b146: mov    rsi,QWORD PTR [rbx]
    0x270b149: mov    rbx,rsp
    0x270b14c: mov    rdi,rbx
    0x270b14f: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270b154: mov    rdi,rbx
    0x270b157: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270b15c: test   rax,rax
    0x270b15f: je     270b177
    0x270b161: mov    rdi,rax
    0x270b164: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270b169: mov    rdi,rax
    0x270b16c: mov    esi,ebp
    0x270b16e: call   1e18240 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::ProjectTypes) const@plt>
    0x270b173: mov    ebx,eax
    0x270b175: jmp    270b17c
    0x270b177: mov    ebx,0xffffffff
    0x270b17c: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270b181: mov    rcx,QWORD PTR [rax]
    0x270b184: mov    rdi,rax
    0x270b187: call   QWORD PTR [rcx+0x38]
    0x270b18a: mov    eax,ebx
    0x270b18c: add    rsp,0x8
    0x270b190: pop    rbx
    0x270b191: pop    rbp
    0x270b192: ret
    */
    xp2::unimplemented(0x270b130);
}

// Linux XP2 RVA 0x270b1a0
int BuildQueue::GetConstructionPlot(GameCore::BuildingTypes eBuilding) const {
    const auto index = static_cast<unsigned>(GameCore::Types::GetIndex(eBuilding));
    const auto& plots = m_kValues.m_aiConstructionLoc;
    return index < plots.size() ? plots[index] : -1;
}

// XP2 pending 0x270b1e0
int BuildQueue::GetConstructionPlot(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x270b1e0: push   rbx
    0x270b1e1: sub    rsp,0x10
    0x270b1e5: mov    rbx,rdi
    0x270b1e8: mov    edi,esi
    0x270b1ea: call   1ed7660 <GameCore::Types::GetHash(GameCore::DistrictTypes)@plt>
    0x270b1ef: lea    rdi,[rsp+0x8]
    0x270b1f4: mov    esi,eax
    0x270b1f6: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x270b1fb: mov    esi,DWORD PTR [rsp+0x8]
    0x270b1ff: mov    rdi,rbx
    0x270b202: call   1ef29f0 <GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::HashID) const@plt>
    0x270b207: add    rsp,0x10
    0x270b20b: pop    rbx
    0x270b20c: ret
    */
    xp2::unimplemented(0x270b1e0);
}

// Linux XP2 RVA 0x270b210
unsigned int BuildQueue::GetConstructionLocationListSize() const {
    return m_kValues.m_aiConstructionLoc.size();
}

// Linux XP2 RVA 0x270b220
unsigned int BuildQueue::GetConstructionLocationList(short * pkBuffer, unsigned int uiBufferSize) const {
    const auto& plots = m_kValues.m_aiConstructionLoc;
    if (!pkBuffer) return plots.size();
    const auto count = std::min(plots.size(), uiBufferSize);
    if (count) std::memcpy(pkBuffer, plots.data(), count * sizeof(short));
    return count;
}

// Linux XP2 RVA 0x270b280
unsigned int BuildQueue::GetUnitListSize() const {
    return m_kValues.m_aiUnitProgress.size();
}

// Linux XP2 RVA 0x270b290
void BuildQueue::GetUnitsProgress(int * pkBuffer, unsigned int uiBufferSize) const {
    copy_list(m_kValues.m_aiUnitProgress, pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x270b2f0
void BuildQueue::GetUnitsCost(int * pkBuffer, unsigned int uiBufferSize) const {
    copy_list(m_kValues.m_aiUnitCost, pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x270b350
void BuildQueue::GetUnitsCorpsCost(int * pkBuffer, unsigned int uiBufferSize) const {
    copy_list(m_kValues.m_aiUnitCorpsCost, pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x270b3b0
void BuildQueue::GetUnitsArmyCost(int * pkBuffer, unsigned int uiBufferSize) const {
    copy_list(m_kValues.m_aiUnitArmyCost, pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x270b410
void BuildQueue::GetUnitsResourceCost(int * pkBuffer, unsigned int uiBufferSize) const {
    copy_list(m_kValues.m_aiUnitResourceCost, pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x270b470
void BuildQueue::GetUnitsCorpsResourceCost(int * pkBuffer, unsigned int uiBufferSize) const {
    copy_list(m_kValues.m_aiUnitCorpsResourceCost, pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x270b4d0
void BuildQueue::GetUnitsArmyResourceCost(int * pkBuffer, unsigned int uiBufferSize) const {
    copy_list(m_kValues.m_aiUnitArmyResourceCost, pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x270b530
unsigned int BuildQueue::GetBuildingListSize() const {
    return m_kValues.m_aiBuildingProgress.size();
}

// Linux XP2 RVA 0x270b540
void BuildQueue::GetBuildingsProgress(int * pkBuffer, unsigned int uiBufferSize) const {
    copy_list(m_kValues.m_aiBuildingProgress, pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x270b5a0
void BuildQueue::GetBuildingsCost(int * pkBuffer, unsigned int uiBufferSize) const {
    copy_list(m_kValues.m_aiBuildingCost, pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x270b600
unsigned int BuildQueue::GetDistrictListSize() const {
    return m_kValues.m_aiDistrictProgress.size();
}

// Linux XP2 RVA 0x270b610
void BuildQueue::GetDistrictsProgress(int * pkBuffer, unsigned int uiBufferSize) const {
    copy_list(m_kValues.m_aiDistrictProgress, pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x270b670
void BuildQueue::GetDistrictsCost(int * pkBuffer, unsigned int uiBufferSize) const {
    copy_list(m_kValues.m_aiDistrictCost, pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x270b6d0
unsigned int BuildQueue::GetProjectListSize() const {
    return m_kValues.m_aiProjectProgress.size();
}

// Linux XP2 RVA 0x270b6e0
void BuildQueue::GetProjectsProgress(int * pkBuffer, unsigned int uiBufferSize) const {
    copy_list(m_kValues.m_aiProjectProgress, pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x270b740
void BuildQueue::GetProjectsCost(int * pkBuffer, unsigned int uiBufferSize) const {
    copy_list(m_kValues.m_aiProjectCost, pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x271b280
BuildQueue::~BuildQueue() = default;

// Linux XP2 RVA 0x270b7a0
BuildQueue::Values::Values() = default;

// Linux XP2 RVA 0x270b9a0
BuildQueue::Values & BuildQueue::Values::operator=(const BuildQueue::Values &) = default;

// Linux XP2 RVA 0x270d4e0
BuildQueue::Values::~Values() = default;

} // namespace GameCore::Cache::City
