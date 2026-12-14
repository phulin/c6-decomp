#include "GameCore/Cache/Map/Instance.hpp"

#include "GameCore/Cache/District/EventStream/Entry.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "c6/map/instance.hpp"

namespace GameCore::Cache::Map {
namespace {

Plot::Instance* at_location(Plot::Instance* plots, const c6::Map& grid, int x, int y) {
    if (x == -9999 || y == -9999) return nullptr;
    x = c6::Map::CoordRange(x, grid.GetGridWidth(), grid.IsWrapX());
    y = c6::Map::CoordRange(y, grid.GetGridHeight(), grid.IsWrapY());
    return plots && grid.IsPlot(x, y) ? plots + grid.GetPlotIndex(x, y) : nullptr;
}

GameCore::Map::Reflection::Constants1 constants(const c6::Map& grid) {
    return {grid.GetGridWidth(), grid.GetGridHeight(), int(grid.GetPlotCount()),
            grid.GetTopLatitude(), grid.GetBottomLatitude(), GameCore::MapSizeTypes(grid.GetMapSize()),
            grid.IsWrapX(), grid.IsWrapY()};
}

} // namespace

// Linux XP2 RVA 0x271c900
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotByIndex(int iIndex) const {
    if (iIndex < 0 || !m_aPlots || iIndex >= int(GetPlotCount())) return nullptr;
    return m_aPlots.get() + iIndex;
}

// XP2 pending 0x27226f0
const GameCore::Cache::Map::Player::Visibility::Instance & Instance::GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27226f0: add    rdi,0x178
    0x27226f7: jmp    1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x27226f0);
}

// Linux XP2 RVA 0x2722700
const GameCore::Cache::Map::Player::Visibility::Manager & Instance::GetPlayerVisibility() const {
    return m_kPlayerVisibility;
}

// XP2 pending 0x2722760
GameCore::Cache::Map::Player::Visibility::Instance & Instance::EditPlayerVisibility(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2722760: add    rdi,0x178
    0x2722767: jmp    1ef8320 <GameCore::Cache::Map::Player::Visibility::Manager::EditVisibility(GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x2722760);
}

// Linux XP2 RVA 0x2722770
GameCore::Cache::Map::Player::Visibility::Manager & Instance::EditPlayerVisibility() {
    return m_kPlayerVisibility;
}

// Linux XP2 RVA 0x2796030
const GameCore::Cache::Map::Plot::Instance * Instance::GetAdjacentPlot(const c6::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    const auto* plot = c6::Map::GetAdjacentPlot(kLocation, int(eDirection));
    return plot && m_aPlots ? m_aPlots.get() + plot->index : nullptr;
}

// Linux XP2 RVA 0x2799020
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotFromDelta(c6::PlotCoord kLoc, int iDX, int iDY) const {
    const auto* plot = c6::Map::GetPlotFromDelta(kLoc, iDX, iDY);
    return plot && m_aPlots ? m_aPlots.get() + plot->index : nullptr;
}

// Linux XP2 RVA 0x2799080
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotFromDeltaWithRangeCheck(c6::PlotCoord kLoc, int iDX, int iDY, int iRange) const {
    const auto* plot = c6::Map::GetPlotFromDeltaWithRangeCheck(kLoc, iDX, iDY, iRange);
    return plot && m_aPlots ? m_aPlots.get() + plot->index : nullptr;
}

// Linux XP2 RVA 0x27990d0
const GameCore::Cache::Map::Plot::Instance * Instance::GetAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) const {
    const auto* plot = c6::Map::GetAdjacentPlot(iX, iY, int(eDirection));
    return plot && m_aPlots ? m_aPlots.get() + plot->index : nullptr;
}

// Linux XP2 RVA 0x2799360
const GameCore::Cache::Map::CityPlots & Instance::GetCityPlots() const {
    return m_kCityPlots;
}

// Linux XP2 RVA 0x27c2ee0
bool Instance::IsKindOf(unsigned int uiType) const {
    return uiType == 0x49ec56a8;
}

// Linux XP2 RVA 0x27c2ef0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    return uiType == 0x49ec56a8;
}

// Linux XP2 RVA 0x27c2f00
Instance::Instance(GameCore::Cache::Game::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27c3030
// Linux XP2 RVA 0x27c3100
Instance::~Instance() {
    m_aPlots.reset();
}

// Linux XP2 RVA 0x27c3120
void Instance::Initialize(const GameCore::Map::Instance * pkMap, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27c3120: push   rbp
    0x27c3121: mov    rbp,rsp
    0x27c3124: push   r15
    0x27c3126: push   r14
    0x27c3128: push   r13
    0x27c312a: push   r12
    0x27c312c: push   rbx
    0x27c312d: sub    rsp,0x28
    0x27c3131: mov    ebx,edx
    0x27c3133: mov    r15,rsi
    0x27c3136: mov    r13,rdi
    0x27c3139: lea    rsi,[r13+0x28]
    0x27c313d: mov    rdi,r15
    0x27c3140: mov    QWORD PTR [rbp-0x50],rsi
    0x27c3144: call   1f08e60 <GameCore::Cache::Map::Instance::Fill(GameCore::Map::Instance const*, GameCore::Map::Reflection::Constants1*)@plt>
    0x27c3149: lea    rsi,[r13+0x60]
    0x27c314d: xor    edx,edx
    0x27c314f: mov    rdi,r15
    0x27c3152: call   1e39d80 <GameCore::Cache::Map::Instance::Fill(GameCore::Map::Instance const*, GameCore::Map::Reflection::Counts1*, bool)@plt>
    0x27c3157: lea    rsi,[r13+0x70]
    0x27c315b: xor    edx,edx
    0x27c315d: mov    rdi,r15
    0x27c3160: call   1e16470 <GameCore::Cache::Map::Instance::Fill(GameCore::Map::Instance const*, GameCore::Map::Reflection::Resources1*, bool)@plt>
    0x27c3165: mov    eax,DWORD PTR [r13+0x30]
    0x27c3169: cmp    DWORD PTR [r13+0x168],eax
    0x27c3170: mov    QWORD PTR [rbp-0x48],r13
    0x27c3174: mov    DWORD PTR [rbp-0x2c],ebx
    0x27c3177: jne    27c330e
    0x27c317d: cmp    QWORD PTR [r13+0x170],0x0
    0x27c3185: je     27c330e
    0x27c318b: test   bl,bl
    0x27c318d: je     27c3416
    0x27c3193: lea    rdi,[r13+0x1c8]
    0x27c319a: call   1e28fe0 <GameCore::Cache::Map::CityPlots::Initialize()@plt>
    0x27c319f: cmp    DWORD PTR [r13+0x30],0x0
    0x27c31a4: jle    27c31e6
    0x27c31a6: xor    r12d,r12d
    0x27c31a9: xor    ebx,ebx
    0x27c31ab: nop    DWORD PTR [rax+rax*1+0x0]
    0x27c31b0: mov    r14,QWORD PTR [r13+0x170]
    0x27c31b7: add    r14,r12
    0x27c31ba: mov    rax,QWORD PTR [r15]
    0x27c31bd: mov    rdi,r15
    0x27c31c0: mov    esi,ebx
    0x27c31c2: call   QWORD PTR [rax+0x48]
    0x27c31c5: mov    edx,0x1
    0x27c31ca: mov    rdi,r14
    0x27c31cd: mov    rsi,rax
    0x27c31d0: call   1f5f5d0 <GameCore::Cache::Map::Plot::Instance::Initialize(GameCore::Map::Plot::Instance const*, bool)@plt>
    0x27c31d5: add    rbx,0x1
    0x27c31d9: movsxd rax,DWORD PTR [r13+0x30]
    0x27c31dd: add    r12,0x60
    0x27c31e1: cmp    rbx,rax
    0x27c31e4: jl     27c31b0
    0x27c31e6: lea    r12,[r13+0xb0]
    0x27c31ed: mov    esi,DWORD PTR [r13+0x28]
    0x27c31f1: mov    edx,DWORD PTR [r13+0x2c]
    0x27c31f5: mov    rdi,r12
    0x27c31f8: call   1f43260 <GameCore::Map::UnitContainer::Initialize(unsigned int, unsigned int)@plt>
    0x27c31fd: xor    r14d,r14d
    0x27c3200: xor    esi,esi
    0x27c3202: mov    rdi,r12
    0x27c3205: call   1fb1000 <GameCore::Map::UnitContainer::AddLayer(unsigned int)@plt>
    0x27c320a: mov    rax,QWORD PTR [r15]
    0x27c320d: mov    rdi,r15
    0x27c3210: call   QWORD PTR [rax+0xc0]
    0x27c3216: mov    rbx,rax
    0x27c3219: mov    rdi,rbx
    0x27c321c: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27c3221: test   eax,eax
    0x27c3223: jle    27c32c5
    0x27c3229: nop    DWORD PTR [rax+0x0]
    0x27c3230: mov    rdi,rbx
    0x27c3233: mov    esi,r14d
    0x27c3236: call   1f1f260 <GameCore::Map::UnitContainer::GetLayerIndexID(int) const@plt>
    0x27c323b: mov    rdi,r12
    0x27c323e: mov    esi,eax
    0x27c3240: call   1fb1000 <GameCore::Map::UnitContainer::AddLayer(unsigned int)@plt>
    0x27c3245: cmp    DWORD PTR [r13+0x2c],0x0
    0x27c324a: mov    rax,QWORD PTR [rbp-0x50]
    0x27c324e: jle    27c32b0
    0x27c3250: xor    r15d,r15d
    0x27c3253: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c3260: cmp    DWORD PTR [rax],0x0
    0x27c3263: jle    27c32a2
    0x27c3265: xor    r13d,r13d
    0x27c3268: nop    DWORD PTR [rax+rax*1+0x0]
    0x27c3270: mov    rdi,rbx
    0x27c3273: mov    esi,r13d
    0x27c3276: mov    edx,r15d
    0x27c3279: mov    ecx,r14d
    0x27c327c: call   1f9db70 <GameCore::Map::UnitContainer::GetUnitsByIndex(int, int, int) const@plt>
    0x27c3281: mov    rdi,r12
    0x27c3284: mov    esi,r13d
    0x27c3287: mov    edx,r15d
    0x27c328a: mov    rcx,rax
    0x27c328d: mov    r8d,r14d
    0x27c3290: call   1fb0390 <GameCore::Cache::Map::UnitContainer::Initialize(int, int, GameCore::Map::ComponentIDFixedVector const&, int)@plt>
    0x27c3295: mov    rax,QWORD PTR [rbp-0x50]
    0x27c3299: add    r13d,0x1
    0x27c329d: cmp    r13d,DWORD PTR [rax]
    0x27c32a0: jl     27c3270
    0x27c32a2: add    r15d,0x1
    0x27c32a6: mov    r13,QWORD PTR [rbp-0x48]
    0x27c32aa: cmp    r15d,DWORD PTR [r13+0x2c]
    0x27c32ae: jl     27c3260
    0x27c32b0: add    r14d,0x1
    0x27c32b4: mov    rdi,rbx
    0x27c32b7: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27c32bc: cmp    r14d,eax
    0x27c32bf: jl     27c3230
    0x27c32c5: lea    rbx,[r13+0x178]
    0x27c32cc: mov    edx,DWORD PTR [r13+0x28]
    0x27c32d0: mov    esi,DWORD PTR [r13+0x2c]
    0x27c32d4: imul   esi,edx
    0x27c32d7: mov    rdi,rbx
    0x27c32da: call   1f98ae0 <GameCore::Cache::Map::Player::Visibility::Manager::Initialize(unsigned int, unsigned int)@plt>
    0x27c32df: call   1fa47e0 <GameCore::Context::Globals::GetPlayerVisibility()@plt>
    0x27c32e4: movzx  edx,BYTE PTR [rbp-0x2c]
    0x27c32e8: mov    rdi,rbx
    0x27c32eb: mov    rsi,rax
    0x27c32ee: call   1ef4750 <GameCore::Cache::Map::Player::Visibility::Manager::Initialize(GameCore::Map::Player::Visibility::Manager const&, bool)@plt>
    0x27c32f3: mov    rax,QWORD PTR [r13+0x0]
    0x27c32f7: mov    rdi,r13
    0x27c32fa: add    rsp,0x28
    0x27c32fe: pop    rbx
    0x27c32ff: pop    r12
    0x27c3301: pop    r13
    0x27c3303: pop    r14
    0x27c3305: pop    r15
    0x27c3307: pop    rbp
    0x27c3308: jmp    QWORD PTR [rax+0x150]
    0x27c330e: mov    DWORD PTR [r13+0x168],eax
    0x27c3315: mov    rax,QWORD PTR [r13+0x170]
    0x27c331c: test   rax,rax
    0x27c331f: je     27c336a
    0x27c3321: lea    r14,[rax-0x8]
    0x27c3325: mov    rcx,QWORD PTR [rax-0x8]
    0x27c3329: test   rcx,rcx
    0x27c332c: je     27c3362
    0x27c332e: imul   r12,rcx,0xffffffffffffffa0
    0x27c3332: lea    rcx,[rcx+rcx*2]
    0x27c3336: shl    rcx,0x5
    0x27c333a: lea    rbx,[rax+rcx*1]
    0x27c333e: add    rbx,0xffffffffffffffa0
    0x27c3342: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c3350: mov    rdi,rbx
    0x27c3353: call   1e90dc0 <GameCore::Cache::Map::Plot::Instance::~Instance()@plt>
    0x27c3358: add    rbx,0xffffffffffffffa0
    0x27c335c: add    r12,0x60
    0x27c3360: jne    27c3350
    0x27c3362: mov    rdi,r14
    0x27c3365: call   1ed8620 <operator delete[](void*)@plt>
    0x27c336a: movsxd r13,DWORD PTR [r13+0x30]
    0x27c336e: mov    ecx,0x60
    0x27c3373: mov    rax,r13
    0x27c3376: mul    rcx
    0x27c3379: pushf
    0x27c337a: pop    rcx
    0x27c337b: add    rax,0x8
    0x27c337f: mov    rbx,0xffffffffffffffff
    0x27c3386: cmovb  rax,rbx
    0x27c338a: push   rcx
    0x27c338b: popf
    0x27c338c: cmovno rbx,rax
    0x27c3390: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27c3395: lea    rdx,[rip+0x75183f]        # 2f14bdb <typeinfo name for GameCore::Cache::Map::EventStream::Manager+0x2b>
    0x27c339c: mov    ecx,0x47
    0x27c33a1: mov    r8d,0x13
    0x27c33a7: xor    r9d,r9d
    0x27c33aa: mov    rdi,rbx
    0x27c33ad: mov    DWORD PTR [rbp-0x3c],eax
    0x27c33b0: mov    esi,eax
    0x27c33b2: call   1e80930 <operator new[](unsigned long, int, char const*, int, int, int)@plt>
    0x27c33b7: mov    QWORD PTR [rbp-0x38],rax
    0x27c33bb: mov    QWORD PTR [rax],r13
    0x27c33be: test   r13,r13
    0x27c33c1: je     27c33f8
    0x27c33c3: mov    rax,QWORD PTR [rbp-0x38]
    0x27c33c7: lea    r14,[rax-0x58]
    0x27c33cb: imul   r12,r13,0xffffffffffffffa0
    0x27c33cf: xor    ebx,ebx
    0x27c33d1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c33e0: lea    r13,[r14+0x60]
    0x27c33e4: mov    rdi,r13
    0x27c33e7: call   1f20ac0 <GameCore::Cache::Map::Plot::Instance::Instance()@plt>
    0x27c33ec: add    rbx,0xffffffffffffffa0
    0x27c33f0: mov    r14,r13
    0x27c33f3: cmp    r12,rbx
    0x27c33f6: jne    27c33e0
    0x27c33f8: mov    rax,QWORD PTR [rbp-0x38]
    0x27c33fc: add    rax,0x8
    0x27c3400: mov    r13,QWORD PTR [rbp-0x48]
    0x27c3404: mov    QWORD PTR [r13+0x170],rax
    0x27c340b: mov    ebx,DWORD PTR [rbp-0x2c]
    0x27c340e: test   bl,bl
    0x27c3410: jne    27c3193
    0x27c3416: add    rsp,0x28
    0x27c341a: pop    rbx
    0x27c341b: pop    r12
    0x27c341d: pop    r13
    0x27c341f: pop    r14
    0x27c3421: pop    r15
    0x27c3423: pop    rbp
    0x27c3424: ret
    0x27c3425: mov    r15,rax
    0x27c3428: test   rbx,rbx
    0x27c342b: je     27c3442
    0x27c342d: nop    DWORD PTR [rax]
    0x27c3430: mov    rdi,r14
    0x27c3433: call   1e90dc0 <GameCore::Cache::Map::Plot::Instance::~Instance()@plt>
    0x27c3438: add    r14,0xffffffffffffffa0
    0x27c343c: add    rbx,0x60
    0x27c3440: jne    27c3430
    0x27c3442: lea    rdx,[rip+0x751792]        # 2f14bdb <typeinfo name for GameCore::Cache::Map::EventStream::Manager+0x2b>
    0x27c3449: mov    ecx,0x47
    0x27c344e: mov    r8d,0x13
    0x27c3454: xor    r9d,r9d
    0x27c3457: mov    rdi,QWORD PTR [rbp-0x38]
    0x27c345b: mov    esi,DWORD PTR [rbp-0x3c]
    0x27c345e: call   1fa3930 <operator delete[](void*, int, char const*, int, int, int)@plt>
    0x27c3463: mov    rdi,r15
    0x27c3466: call   1f76d40 <_Unwind_Resume@plt>
    */
    game_ = &pkMap->game;
    GameCore::Map::Reflection::Constants1 data;
    Fill(pkMap, &data);
    // The host geometry also owns the dense identities used by delta and adjacency lookups.
    static_cast<c6::Map&>(*this) = pkMap->grid;
    Fill(pkMap, &m_kCounts, false);
    Fill(pkMap, &m_kResources, false);
    if (m_uiAllocatedGidSize != unsigned(data.m_iGridSize) || !m_aPlots) {
        m_uiAllocatedGidSize = data.m_iGridSize;
        m_aPlots.reset();
        m_aPlots = std::make_unique_for_overwrite<GameCore::Cache::Map::Plot::Instance[]>(m_uiAllocatedGidSize);
    }
    if (bInitailizeChildObjects) {
        m_kCityPlots.Initialize();
        for (int i = 0; i < data.m_iGridSize; ++i) {
            const auto plot = pkMap->View(i);
            m_aPlots[i].Initialize(&plot, true);
        }
        // Unit layers and player visibility follow the plot loop.
        xp2::unimplemented(0x27c31e6);
    }
}

// Linux XP2 RVA 0x27c3470
void Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Constants1 * pkData) {
    *pkData = constants(pkMap->grid);
}

// Linux XP2 RVA 0x27c3480
void Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) {
    *pkData = {pkMap->GetLandPlotCount(), pkMap->GetOwnedPlotCount(), pkMap->GetNaturalWonderCount()};
}

// Linux XP2 RVA 0x27c34a0
void Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) {
    const auto& resources = pkMap->resources;
    pkData->m_aiResourceCount.assign(resources.resource_count.data(), resources.resource_count.data() + resources.resource_count.size());
    pkData->m_aiLandResourceCount.assign(resources.land_resource_count.data(), resources.land_resource_count.data() + resources.land_resource_count.size());
}

// Linux XP2 RVA 0x27c34d0
void Instance::Uninitialize() {
    m_kUnits.Uninitialize();
    m_kCities.Uninitialize();
    m_kCityPlots.Uninitialize();
    m_kPlayerVisibility.Uninitialize();
    m_aPlots.reset();
    m_uiAllocatedGidSize = 0;
}

// Linux XP2 RVA 0x27c3580
void Instance::Update(const GameCore::Map::Instance * pkMap, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27c3580: push   rbp
    0x27c3581: push   r15
    0x27c3583: push   r14
    0x27c3585: push   r13
    0x27c3587: push   r12
    0x27c3589: push   rbx
    0x27c358a: sub    rsp,0x18
    0x27c358e: mov    r14d,ecx
    0x27c3591: mov    ebp,edx
    0x27c3593: mov    r15,rsi
    0x27c3596: mov    rbx,rdi
    0x27c3599: lea    rsi,[rbx+0x60]
    0x27c359d: xor    edx,edx
    0x27c359f: mov    rdi,r15
    0x27c35a2: call   1e39d80 <GameCore::Cache::Map::Instance::Fill(GameCore::Map::Instance const*, GameCore::Map::Reflection::Counts1*, bool)@plt>
    0x27c35a7: lea    rsi,[rbx+0x70]
    0x27c35ab: xor    edx,edx
    0x27c35ad: mov    rdi,r15
    0x27c35b0: call   1e16470 <GameCore::Cache::Map::Instance::Fill(GameCore::Map::Instance const*, GameCore::Map::Reflection::Resources1*, bool)@plt>
    0x27c35b5: test   ebp,ebp
    0x27c35b7: je     27c3749
    0x27c35bd: mov    DWORD PTR [rsp+0x14],ebp
    0x27c35c1: cmp    DWORD PTR [rbx+0x30],0x0
    0x27c35c5: mov    rcx,rbx
    0x27c35c8: mov    QWORD PTR [rsp+0x8],rcx
    0x27c35cd: jle    27c361b
    0x27c35cf: xor    ebp,ebp
    0x27c35d1: xor    ebx,ebx
    0x27c35d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c35e0: mov    r12,QWORD PTR [rcx+0x170]
    0x27c35e7: add    r12,rbp
    0x27c35ea: mov    rax,QWORD PTR [r15]
    0x27c35ed: mov    rdi,r15
    0x27c35f0: mov    esi,ebx
    0x27c35f2: call   QWORD PTR [rax+0x48]
    0x27c35f5: mov    edx,0x1
    0x27c35fa: mov    rdi,r12
    0x27c35fd: mov    rsi,rax
    0x27c3600: call   1f2b270 <GameCore::Cache::Map::Plot::Instance::Update(GameCore::Map::Plot::Instance const*, bool)@plt>
    0x27c3605: mov    rcx,QWORD PTR [rsp+0x8]
    0x27c360a: add    rbx,0x1
    0x27c360e: movsxd rax,DWORD PTR [rcx+0x30]
    0x27c3612: add    rbp,0x60
    0x27c3616: cmp    rbx,rax
    0x27c3619: jl     27c35e0
    0x27c361b: mov    rax,QWORD PTR [r15]
    0x27c361e: mov    rdi,r15
    0x27c3621: call   QWORD PTR [rax+0xc0]
    0x27c3627: mov    r13,rax
    0x27c362a: mov    rdi,r13
    0x27c362d: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27c3632: test   eax,eax
    0x27c3634: jle    27c36e3
    0x27c363a: mov    rax,QWORD PTR [rsp+0x8]
    0x27c363f: lea    r15,[rax+0xb0]
    0x27c3646: xor    ebp,ebp
    0x27c3648: movzx  ebx,r14b
    0x27c364c: nop    DWORD PTR [rax+0x0]
    0x27c3650: mov    rdi,r13
    0x27c3653: mov    esi,ebp
    0x27c3655: call   1f1f260 <GameCore::Map::UnitContainer::GetLayerIndexID(int) const@plt>
    0x27c365a: mov    rdi,r15
    0x27c365d: mov    esi,eax
    0x27c365f: call   1fb1000 <GameCore::Map::UnitContainer::AddLayer(unsigned int)@plt>
    0x27c3664: mov    rax,QWORD PTR [rsp+0x8]
    0x27c3669: cmp    DWORD PTR [rax+0x2c],0x0
    0x27c366d: jle    27c36d0
    0x27c366f: xor    r14d,r14d
    0x27c3672: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c3680: cmp    DWORD PTR [rax+0x28],0x0
    0x27c3684: jle    27c36c6
    0x27c3686: xor    r12d,r12d
    0x27c3689: nop    DWORD PTR [rax+0x0]
    0x27c3690: mov    rdi,r13
    0x27c3693: mov    esi,r12d
    0x27c3696: mov    edx,r14d
    0x27c3699: mov    ecx,ebp
    0x27c369b: call   1f9db70 <GameCore::Map::UnitContainer::GetUnitsByIndex(int, int, int) const@plt>
    0x27c36a0: mov    rdi,r15
    0x27c36a3: mov    esi,r12d
    0x27c36a6: mov    edx,r14d
    0x27c36a9: mov    rcx,rax
    0x27c36ac: mov    r8d,ebp
    0x27c36af: mov    r9d,ebx
    0x27c36b2: call   1fb31e0 <GameCore::Cache::Map::UnitContainer::Update(int, int, GameCore::Map::ComponentIDFixedVector const&, int, bool)@plt>
    0x27c36b7: mov    rax,QWORD PTR [rsp+0x8]
    0x27c36bc: add    r12d,0x1
    0x27c36c0: cmp    r12d,DWORD PTR [rax+0x28]
    0x27c36c4: jl     27c3690
    0x27c36c6: add    r14d,0x1
    0x27c36ca: cmp    r14d,DWORD PTR [rax+0x2c]
    0x27c36ce: jl     27c3680
    0x27c36d0: add    ebp,0x1
    0x27c36d3: mov    rdi,r13
    0x27c36d6: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27c36db: cmp    ebp,eax
    0x27c36dd: jl     27c3650
    0x27c36e3: mov    rbp,QWORD PTR [rsp+0x8]
    0x27c36e8: lea    rbx,[rbp+0x178]
    0x27c36ef: call   1fa47e0 <GameCore::Context::Globals::GetPlayerVisibility()@plt>
    0x27c36f4: movzx  edx,BYTE PTR [rsp+0x14]
    0x27c36f9: mov    rdi,rbx
    0x27c36fc: mov    rsi,rax
    0x27c36ff: call   1efc690 <GameCore::Cache::Map::Player::Visibility::Manager::Update(GameCore::Map::Player::Visibility::Manager const&, bool)@plt>
    0x27c3704: add    rbp,0x8
    0x27c3708: mov    rdi,rbp
    0x27c370b: call   1e9d7c0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentCount() const@plt>
    0x27c3710: test   eax,eax
    0x27c3712: je     27c3749
    0x27c3714: xor    ebx,ebx
    0x27c3716: cs nop WORD PTR [rax+rax*1+0x0]
    0x27c3720: mov    rdi,rbp
    0x27c3723: mov    esi,ebx
    0x27c3725: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x27c372a: mov    rcx,QWORD PTR [rax]
    0x27c372d: mov    esi,0x1
    0x27c3732: xor    edx,edx
    0x27c3734: mov    rdi,rax
    0x27c3737: call   QWORD PTR [rcx+0x60]
    0x27c373a: add    ebx,0x1
    0x27c373d: mov    rdi,rbp
    0x27c3740: call   1e9d7c0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentCount() const@plt>
    0x27c3745: cmp    ebx,eax
    0x27c3747: jb     27c3720
    0x27c3749: add    rsp,0x18
    0x27c374d: pop    rbx
    0x27c374e: pop    r12
    0x27c3750: pop    r13
    0x27c3752: pop    r14
    0x27c3754: pop    r15
    0x27c3756: pop    rbp
    0x27c3757: ret
    */
    Fill(pkMap, &m_kCounts, false);
    Fill(pkMap, &m_kResources, false);
    if (bUpdateChildObjects) {
        for (unsigned i = 0; i < GetPlotCount(); ++i) {
            const auto plot = pkMap->View(i);
            m_aPlots[i].Update(&plot, true);
        }
        // Unit layers, visibility and component dispatch remain pending.
        xp2::unimplemented(0x27c361b);
    }
}

// XP2 pending 0x27c3760
void Instance::Update(const GameCore::Cache::Map::EventStream::PlotEntry & kEventData, const GameCore::Cache::Map::Plot::Instance & kPlot) {
    /* XP2 assembly
    0x27c3760: push   rbp
    0x27c3761: push   r15
    0x27c3763: push   r14
    0x27c3765: push   r13
    0x27c3767: push   r12
    0x27c3769: push   rbx
    0x27c376a: push   rax
    0x27c376b: mov    rbx,rdx
    0x27c376e: mov    r12,rsi
    0x27c3771: mov    r14,rdi
    0x27c3774: mov    rdi,rbx
    0x27c3777: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x27c377c: mov    ebp,eax
    0x27c377e: movsx  r15d,WORD PTR [r12+0x1c]
    0x27c3784: cmp    ebp,r15d
    0x27c3787: jne    27c37e1
    0x27c3789: cmp    ebp,0xffffffff
    0x27c378c: je     27c386c
    0x27c3792: movzx  r12d,WORD PTR [r12+0x1e]
    0x27c3798: mov    rdi,rbx
    0x27c379b: call   1fb90e0 <GameCore::Map::Plot::Instance::GetResourceCount() const@plt>
    0x27c37a0: sub    r12d,eax
    0x27c37a3: je     27c386c
    0x27c37a9: lea    rdi,[r14+0x70]
    0x27c37ad: mov    esi,ebp
    0x27c37af: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x27c37b4: add    DWORD PTR [rax],r12d
    0x27c37b7: mov    rdi,rbx
    0x27c37ba: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x27c37bf: test   al,al
    0x27c37c1: jne    27c386c
    0x27c37c7: add    r14,0x90
    0x27c37ce: mov    rdi,r14
    0x27c37d1: mov    esi,r15d
    0x27c37d4: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x27c37d9: add    DWORD PTR [rax],r12d
    0x27c37dc: jmp    27c386c
    0x27c37e1: cmp    ebp,0xffffffff
    0x27c37e4: je     27c3827
    0x27c37e6: mov    rdi,rbx
    0x27c37e9: call   1fb90e0 <GameCore::Map::Plot::Instance::GetResourceCount() const@plt>
    0x27c37ee: mov    r13d,eax
    0x27c37f1: lea    rdi,[r14+0x70]
    0x27c37f5: mov    esi,ebp
    0x27c37f7: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x27c37fc: sub    DWORD PTR [rax],r13d
    0x27c37ff: mov    rdi,rbx
    0x27c3802: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x27c3807: test   al,al
    0x27c3809: jne    27c3827
    0x27c380b: mov    rdi,rbx
    0x27c380e: call   1fb90e0 <GameCore::Map::Plot::Instance::GetResourceCount() const@plt>
    0x27c3813: mov    r13d,eax
    0x27c3816: lea    rdi,[r14+0x90]
    0x27c381d: mov    esi,ebp
    0x27c381f: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x27c3824: sub    DWORD PTR [rax],r13d
    0x27c3827: movzx  eax,r15w
    0x27c382b: cmp    eax,0xffff
    0x27c3830: je     27c386c
    0x27c3832: movzx  ebp,WORD PTR [r12+0x1e]
    0x27c3838: lea    rdi,[r14+0x70]
    0x27c383c: mov    esi,r15d
    0x27c383f: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x27c3844: add    DWORD PTR [rax],ebp
    0x27c3846: mov    rdi,rbx
    0x27c3849: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x27c384e: test   al,al
    0x27c3850: jne    27c386c
    0x27c3852: movzx  ebx,WORD PTR [r12+0x1e]
    0x27c3858: add    r14,0x90
    0x27c385f: mov    rdi,r14
    0x27c3862: mov    esi,r15d
    0x27c3865: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x27c386a: add    DWORD PTR [rax],ebx
    0x27c386c: add    rsp,0x8
    0x27c3870: pop    rbx
    0x27c3871: pop    r12
    0x27c3873: pop    r13
    0x27c3875: pop    r14
    0x27c3877: pop    r15
    0x27c3879: pop    rbp
    0x27c387a: ret
    */
    xp2::unimplemented(0x27c3760);
}

// Linux XP2 RVA 0x27c3880
void Instance::Update(const GameCore::Cache::City::EventStream::Entry & kEventEntry) {
    const auto& common = kEventEntry.m_kCommon;
    if (common.m_eCommand != GameCore::Cache::City::EventStream::Command::CREATE) return;
    if (auto* plot = EditPlot(common.m_kValues.m_kConstants.m_kLocation)) {
        auto& attributes = plot->EditCityAttributes();
        attributes.SetPlayer(int(common.m_kValues.m_kVariants.m_eOwner));
        attributes.SetOwningCity(common.m_kValues.m_kConstants.m_id);
    }
}

// Linux XP2 RVA 0x27c38d0
void Instance::Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry) {
    using Command = GameCore::Cache::District::EventStream::Command;
    if (kEventEntry.m_eCommand != Command::CREATE && kEventEntry.m_eCommand != Command::UPDATE) return;
    if (auto* plot = EditPlot(kEventEntry.m_kConstants.m_kLocation)) {
        auto& attributes = plot->EditCityAttributes();
        attributes.SetPlayer(int(kEventEntry.m_kVariants.m_eOwner));
        attributes.SetDistrict(kEventEntry.m_kConstants.m_id);
    }
}

// Linux XP2 RVA 0x27c3930
void Instance::Get(GameCore::Map::Reflection::Constants1 * pkData) const {
    *pkData = constants(*this);
}

// Linux XP2 RVA 0x27c3940
void Instance::Get(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const {
    *pkData = m_kCounts;
}

// Linux XP2 RVA 0x27c3950
void Instance::Get(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const {
    pkData->m_aiLandResourceCount = m_kResources.m_aiLandResourceCount;
    pkData->m_aiResourceCount = m_kResources.m_aiResourceCount;
}

// Linux XP2 RVA 0x27c3980
void Instance::InitPlots() {
    if (!m_aPlots && GetPlotCount())
        m_aPlots = std::make_unique_for_overwrite<GameCore::Cache::Map::Plot::Instance[]>(GetPlotCount());
}

// Linux XP2 RVA 0x27c3ab0
int Instance::GetResourceCount(GameCore::ResourceTypes eIndex) const {
    return m_kResources.m_aiResourceCount[unsigned(eIndex)];
}

// Linux XP2 RVA 0x27c3ac0
int Instance::GetLandResourceCount(GameCore::ResourceTypes eIndex) const {
    return m_kResources.m_aiLandResourceCount[unsigned(eIndex)];
}

// Linux XP2 RVA 0x27c3ae0
int Instance::GetFeatureCount(GameCore::FeatureTypes eFeature) const {
    return c6::map::Get(*game_).GetFeatureCount(unsigned(eFeature));
}

// Linux XP2 RVA 0x27c3b20
const GameCore::Map::Area::Container & Instance::GetAreas() const {
    return c6::map::Get(*game_).GetAreas();
}

// Linux XP2 RVA 0x27c3b40
GameCore::Map::Area::Container & Instance::EditAreas() {
    return c6::map::EditInstance(*game_).EditAreas();
}

// Linux XP2 RVA 0x27c3b60
const GameCore::Map::Continent::ContVector & Instance::GetContinents() const {
    return c6::map::Get(*game_).GetContinents();
}

// Linux XP2 RVA 0x27c3b80
GameCore::Map::Continent::ContVector & Instance::EditContinents() {
    return c6::map::EditInstance(*game_).EditContinents();
}

// Linux XP2 RVA 0x27c3ba0
const GameCore::Map::Landmass::Container & Instance::GetLandmasses() const {
    return c6::map::Get(*game_).GetLandmasses();
}

// Linux XP2 RVA 0x27c3bc0
GameCore::Map::Landmass::Container & Instance::EditLandmasses() {
    return c6::map::EditInstance(*game_).EditLandmasses();
}

// Linux XP2 RVA 0x27c3be0
const GameCore::Map::Region::Container & Instance::GetRegions() const {
    return c6::map::Get(*game_).GetRegions();
}

// Linux XP2 RVA 0x27c3c00
GameCore::Map::Region::Container & Instance::EditRegions() {
    return c6::map::EditInstance(*game_).EditRegions();
}

// Linux XP2 RVA 0x27c3c20
const GameCore::Cache::Game::Instance & Instance::GetParent() const {
    return *m_pkParent;
}

// Linux XP2 RVA 0x27c3c30
GameCore::Cache::Game::Instance & Instance::EditParent() {
    return *m_pkParent;
}

// XP2 pending 0x27c3c40
void Instance::RegisterComponents() {
    /* XP2 assembly
    0x27c3c40: push   rax
    0x27c3c41: call   1e579a0 <GameCore::Cache::Map::Instance::EditParent()@plt>
    0x27c3c46: mov    rdi,rax
    0x27c3c49: call   1e2e470 <GameCore::Cache::Game::Instance::EditParent()@plt>
    0x27c3c4e: mov    rcx,QWORD PTR [rax]
    0x27c3c51: mov    rcx,QWORD PTR [rcx+0xb8]
    0x27c3c58: mov    esi,0x9946ba81
    0x27c3c5d: mov    rdi,rax
    0x27c3c60: pop    rax
    0x27c3c61: jmp    rcx
    */
    xp2::unimplemented(0x27c3c40);
}

// Linux XP2 RVA 0x27c3c70
GameCore::Cache::Map::Plot::Instance * Instance::EditPlot(int iX, int iY) {
    return at_location(m_aPlots.get(), *this, iX, iY);
}

// Linux XP2 RVA 0x27c3d20
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlot(int iX, int iY) const {
    return at_location(m_aPlots.get(), *this, iX, iY);
}

// Linux XP2 RVA 0x27c3dd0
GameCore::Cache::Map::Plot::Instance * Instance::EditPlot(const c6::PlotCoord & kLocation) {
    return at_location(m_aPlots.get(), *this, kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c3e80
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlot(const c6::PlotCoord & kLocation) const {
    return at_location(m_aPlots.get(), *this, kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c3f30
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotCheckInvalid(int iX, int iY) {
    if (iX == -9999 || iY == -9999) return nullptr;
    return m_aPlots.get() + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c3f60
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotCheckInvalid(int iX, int iY) const {
    if (iX == -9999 || iY == -9999) return nullptr;
    return m_aPlots.get() + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c3f90
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotCheckInvalid(const c6::PlotCoord & kLocation) {
    if (kLocation.x == -9999 || kLocation.y == -9999) return nullptr;
    return m_aPlots.get() + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c3fd0
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotCheckInvalid(const c6::PlotCoord & kLocation) const {
    if (kLocation.x == -9999 || kLocation.y == -9999) return nullptr;
    return m_aPlots.get() + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c4010
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotUnchecked(int iX, int iY) {
    return m_aPlots.get() + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c4030
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotUnchecked(int iX, int iY) const {
    return m_aPlots.get() + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c4050
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotUnchecked(const c6::PlotCoord & kLocation) {
    return m_aPlots.get() + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c4080
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotUnchecked(const c6::PlotCoord & kLocation) const {
    return m_aPlots.get() + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c41f0
GameCore::Cache::Map::Plot::Instance * Instance::EditPlot(int iIndex) {
    if (iIndex < 0 || !m_aPlots || iIndex >= int(GetPlotCount())) return nullptr;
    return m_aPlots.get() + iIndex;
}

// Linux XP2 RVA 0x27c4240
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlot(int iIndex) const {
    if (iIndex < 0 || !m_aPlots || iIndex >= int(GetPlotCount())) return nullptr;
    return m_aPlots.get() + iIndex;
}

// Linux XP2 RVA 0x27c4290
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotUnchecked(int iIndex) {
    return m_aPlots ? m_aPlots.get() + iIndex : nullptr;
}

// Linux XP2 RVA 0x27c42b0
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotUnchecked(int iIndex) const {
    return m_aPlots ? m_aPlots.get() + iIndex : nullptr;
}

// Linux XP2 RVA 0x27c42d0
const GameCore::Cache::Map::UnitContainer & Instance::GetUnits() const {
    return m_kUnits;
}

// Linux XP2 RVA 0x27c42e0
GameCore::Cache::Map::UnitContainer & Instance::EditUnits() {
    return m_kUnits;
}

// Linux XP2 RVA 0x27c42f0
const GameCore::Cache::Map::CityContainer & Instance::GetCities() const {
    return m_kCities;
}

// Linux XP2 RVA 0x27c4300
GameCore::Cache::Map::CityContainer & Instance::EditCities() {
    return m_kCities;
}

// Linux XP2 RVA 0x27c4310
int Instance::GetLandPlotCount() const {
    return m_kCounts.m_iLandPlots;
}

// Linux XP2 RVA 0x27c4320
int Instance::GetOwnedPlotCount() const {
    return m_kCounts.m_iOwnedPlots;
}

// Linux XP2 RVA 0x27c4330
int Instance::GetNaturalWonderCount() const {
    return m_kCounts.m_iNaturalWonderCount;
}

} // namespace GameCore::Cache::Map
