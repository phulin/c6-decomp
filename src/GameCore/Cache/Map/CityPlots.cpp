#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Cache/Map/CityPlots.hpp"
#include "GameCore/Player/CityID.hpp"

#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"

namespace GameCore::Cache::Map {
namespace {

// XP2 shares a sparse city attribute pool across cached maps. Slot zero is
// the empty value. Released indices are reused before extending the pool.
std::vector<std::optional<Plot::CityAttributes>> attributes;
std::vector<unsigned> free_slots;

bool valid(unsigned index) {
    return index < attributes.size() && attributes[index].has_value();
}

GameCore::Player::CityID city_id(const Plot::CityAttributes& data, bool working) {
    const auto& key = working ? data.working : data.purchased;
    return {GameCore::PlayerTypes(data.GetPlayer()), key ? key->id : UINT32_MAX};
}

} // namespace

// Linux XP2 RVA 0x27bb230
CityPlots::CityPlots(GameCore::Cache::Map::Instance * pkParent)
    : m_Initialized(false), m_pkParent(pkParent) {
    attributes.reserve(256);
}

// Linux XP2 RVA 0x27bb270
CityPlots::~CityPlots() = default;

// Linux XP2 RVA 0x27bb280
bool CityPlots::Initialize() {
    if (!m_Initialized) {
        attributes.clear();
        free_slots.clear();
        AllocateAttributes();
        for (unsigned i = 0; i < m_pkParent->GetPlotCount(); ++i)
            m_pkParent->EditPlotUnchecked(i)->InitializeCityAttributes();
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x27bb300
void CityPlots::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    for (unsigned i = 0; i < m_pkParent->GetPlotCount(); ++i)
        m_pkParent->EditPlotUnchecked(i)->ClearCityAttributes();
    decltype(attributes){}.swap(attributes);
    decltype(free_slots){}.swap(free_slots);
}

// XP2 pending 0x27bb370
const GameCore::Cache::City::Instance * CityPlots::GetWorkingCity(const Simulation::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x27bb370: push   r14
    0x27bb372: push   rbx
    0x27bb373: push   rax
    0x27bb374: mov    rdi,QWORD PTR [rdi+0x10]
    0x27bb378: mov    rcx,QWORD PTR [rdi]
    0x27bb37b: mov    eax,DWORD PTR [rsi]
    0x27bb37d: mov    edx,DWORD PTR [rsi+0x4]
    0x27bb380: mov    esi,eax
    0x27bb382: call   QWORD PTR [rcx+0x68]
    0x27bb385: test   rax,rax
    0x27bb388: je     27bb3de
    0x27bb38a: mov    rcx,QWORD PTR [rax]
    0x27bb38d: mov    rdi,rax
    0x27bb390: call   QWORD PTR [rcx+0x38]
    0x27bb393: mov    rbx,rsp
    0x27bb396: mov    rdi,rbx
    0x27bb399: mov    rsi,rax
    0x27bb39c: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x27bb3a1: mov    rdi,rbx
    0x27bb3a4: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27bb3a9: test   al,al
    0x27bb3ab: je     27bb3de
    0x27bb3ad: mov    r14,rsp
    0x27bb3b0: mov    rdi,r14
    0x27bb3b3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27bb3b8: mov    edi,eax
    0x27bb3ba: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27bb3bf: mov    rdi,rax
    0x27bb3c2: call   1e060e0 <GameCore::Cache::Player::Instance::GetCities() const@plt>
    0x27bb3c7: mov    rbx,rax
    0x27bb3ca: mov    rdi,r14
    0x27bb3cd: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27bb3d2: mov    rdi,rbx
    0x27bb3d5: mov    esi,eax
    0x27bb3d7: call   1e0f920 <GameCore::Cache::Player::Cities::Find(unsigned int) const@plt>
    0x27bb3dc: jmp    27bb3e0
    0x27bb3de: xor    eax,eax
    0x27bb3e0: add    rsp,0x8
    0x27bb3e4: pop    rbx
    0x27bb3e5: pop    r14
    0x27bb3e7: ret
    */
    xp2::unimplemented(0x27bb370);
}

// Linux XP2 RVA 0x27bb3f0
GameCore::Player::CityID CityPlots::GetWorkingCityID(const Simulation::PlotCoord & kLocation) const {
    const auto* plot = m_pkParent->GetPlot(kLocation.x, kLocation.y);
    return plot ? city_id(plot->GetCityAttributes(), true) : m_kEmpty;
}

// XP2 pending 0x27bb440
const GameCore::Cache::City::Instance * CityPlots::GetPurchasedByCity(const Simulation::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x27bb440: push   r14
    0x27bb442: push   rbx
    0x27bb443: push   rax
    0x27bb444: mov    rdi,QWORD PTR [rdi+0x10]
    0x27bb448: mov    rcx,QWORD PTR [rdi]
    0x27bb44b: mov    eax,DWORD PTR [rsi]
    0x27bb44d: mov    edx,DWORD PTR [rsi+0x4]
    0x27bb450: mov    esi,eax
    0x27bb452: call   QWORD PTR [rcx+0x68]
    0x27bb455: test   rax,rax
    0x27bb458: je     27bb4ae
    0x27bb45a: mov    rcx,QWORD PTR [rax]
    0x27bb45d: mov    rdi,rax
    0x27bb460: call   QWORD PTR [rcx+0x38]
    0x27bb463: mov    rbx,rsp
    0x27bb466: mov    rdi,rbx
    0x27bb469: mov    rsi,rax
    0x27bb46c: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x27bb471: mov    rdi,rbx
    0x27bb474: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27bb479: test   al,al
    0x27bb47b: je     27bb4ae
    0x27bb47d: mov    r14,rsp
    0x27bb480: mov    rdi,r14
    0x27bb483: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27bb488: mov    edi,eax
    0x27bb48a: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27bb48f: mov    rdi,rax
    0x27bb492: call   1e060e0 <GameCore::Cache::Player::Instance::GetCities() const@plt>
    0x27bb497: mov    rbx,rax
    0x27bb49a: mov    rdi,r14
    0x27bb49d: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27bb4a2: mov    rdi,rbx
    0x27bb4a5: mov    esi,eax
    0x27bb4a7: call   1e0f920 <GameCore::Cache::Player::Cities::Find(unsigned int) const@plt>
    0x27bb4ac: jmp    27bb4b0
    0x27bb4ae: xor    eax,eax
    0x27bb4b0: add    rsp,0x8
    0x27bb4b4: pop    rbx
    0x27bb4b5: pop    r14
    0x27bb4b7: ret
    */
    xp2::unimplemented(0x27bb440);
}

// Linux XP2 RVA 0x27bb4c0
GameCore::Player::CityID CityPlots::GetPurchasedByCityID(const Simulation::PlotCoord & kLocation) const {
    const auto* plot = m_pkParent->GetPlot(kLocation.x, kLocation.y);
    return plot ? city_id(plot->GetCityAttributes(), false) : m_kEmpty;
}

// Linux XP2 RVA 0x27bb510
unsigned int CityPlots::GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Cache::Map::CityPlotArray & kOutput) const {
    for (int i = int(m_pkParent->GetPlotCount()) - 1; i >= 0; --i) {
        if (city_id(m_pkParent->GetPlotUnchecked(i)->GetCityAttributes(), false) == kID)
            kOutput.push_back(i);
    }
    return kOutput.size();
}

// Linux XP2 RVA 0x27bb5b0
const GameCore::Cache::Map::Plot::CityAttributes & CityPlots::GetAttributes(unsigned int uiIndex) {
    return *attributes[valid(uiIndex) ? uiIndex : 0];
}

// Linux XP2 RVA 0x27bb5f0
GameCore::Cache::Map::Plot::CityAttributes & CityPlots::EditAttributes(unsigned int uiIndex) {
    return *attributes[valid(uiIndex) ? uiIndex : AllocateAttributes()];
}

// Linux XP2 RVA 0x27bb630
unsigned int CityPlots::AllocateAttributes() {
    if (free_slots.empty()) {
        attributes.emplace_back(std::in_place);
        return attributes.size() - 1;
    }
    const auto index = free_slots.back();
    free_slots.pop_back();
    attributes[index].emplace();
    return index;
}

// Linux XP2 RVA 0x27bb640
void CityPlots::DeallocateAttributes(unsigned int uiIndex) {
    if (uiIndex && valid(uiIndex)) {
        attributes[uiIndex].reset();
        free_slots.push_back(uiIndex);
    }
}

} // namespace GameCore::Cache::Map
