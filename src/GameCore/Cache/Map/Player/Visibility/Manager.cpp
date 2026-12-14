#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Manager.hpp"

namespace GameCore::Cache::Map::Player::Visibility {
namespace {
Manager* ms_pkInstance;
// The host roster and visibility manager share allocation order. Cache player
// manager construction and its independent player-to-index table remain pending.
using Live = GameCore::Map::Player::Visibility::Manager;
}

// Linux XP2 RVA 0x2722790
bool Manager::IsValid(GameCore::PlayerTypes ePlayer) const {
    return unsigned(ePlayer) < 64 && Live::GetInstance().slot(int(ePlayer)) != UINT32_MAX;
}

// Linux XP2 RVA 0x27227d0
GameCore::Cache::Map::Player::Visibility::Instance & Manager::EditVisibility(GameCore::PlayerTypes ePlayer) {
    if (int(ePlayer) == 1000) return *m_pkAllVisibility;
    if (int(ePlayer) == -1) return *m_pkNoVisibility;
    const auto index = Live::GetInstance().slot(int(ePlayer));
    return index == UINT32_MAX ? *m_pkNoVisibility : *m_aAllocatedPlayerVisibility.at(index);
}

// Linux XP2 RVA 0x2722830
const GameCore::Cache::Map::Player::Visibility::Instance & Manager::GetVisibility(GameCore::PlayerTypes ePlayer) const {
    if (int(ePlayer) == 1000) return *m_pkAllVisibility;
    if (int(ePlayer) == -1) return *m_pkNoVisibility;
    const auto index = Live::GetInstance().slot(int(ePlayer));
    return index == UINT32_MAX ? *m_pkNoVisibility : *m_aAllocatedPlayerVisibility.at(index);
}

// XP2 pending 0x27f5310
unsigned int Manager::GetHiddenVisibilityLayerIndex(GameCore::HiddenVisibilityTypes eType) const {
    /* XP2 assembly
    0x27f5310: movsxd rax,esi
    0x27f5313: mov    eax,DWORD PTR [rdi+rax*4+0x48]
    0x27f5317: ret
    */
    xp2::unimplemented(0x27f5310);
}

// Linux XP2 RVA 0x27f5660
Manager::Manager()
    : m_bIsInitialized(false) {
    ms_pkInstance = this;
}

// Linux XP2 RVA 0x27f5680
void Manager::Initialize(unsigned int uiPlotCount, unsigned int uiGridWidth) {
    m_uiGridWidth = uiGridWidth;
    m_uiGridHeight = uiGridWidth ? uiPlotCount / uiGridWidth : 0;
    m_uiPlotCount = uiPlotCount;
}

// Linux XP2 RVA 0x27f56a0
void Manager::Destroy() {
    while (!m_aAllocatedPlayerVisibility.empty()) m_aAllocatedPlayerVisibility.pop_back();
    m_bIsInitialized = false;
}

// XP2 pending 0x27f5700
const int * Manager::GetPlayerToIndex() const {
    /* XP2 assembly
    0x27f5700: push   rax
    0x27f5701: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27f5706: mov    rdi,rax
    0x27f5709: pop    rax
    0x27f570a: jmp    1f4a4d0 <GameCore::Cache::Player::Manager::GetPlayerToIndex() const@plt>
    */
    xp2::unimplemented(0x27f5700);
}

// Linux XP2 RVA 0x27f5710
void Manager::Initialize(const GameCore::Map::Player::Visibility::Manager & kManager, bool bInitailizeChildObjects) {
    m_bIsInitialized = true;
    m_uiPlayerCount = kManager.GetPlayerCount();
    if (!bInitailizeChildObjects) return;
    const auto layers = kManager.GetLayerCount();
    m_pkNoVisibility = std::make_unique<Instance>();
    m_pkNoVisibility->Initialize(m_uiPlotCount, m_uiGridWidth);
    m_pkAllVisibility = std::make_unique<Instance>();
    auto& all = *m_pkAllVisibility;
    all.Initialize(m_uiPlotCount, m_uiGridWidth);
    for (unsigned i = 0; i < layers; ++i) all.AddLayer(kManager.GetLayerIndexID(i));
    all.Initialize(&kManager.GetAllVisibilityInstance(), true);
    m_iRevealedImprovementTypeLayerIndex = all.GetLayer(0xf7a356cf).GetIndex();
    m_iRevealedResourceTypeLayerIndex = all.GetLayer(0xd180288f).GetIndex();
    m_iRevealedRouteTypeLayerIndex = all.GetLayer(0xa8a6f95c).GetIndex();
    m_aHiddenTypeToLayerIndex[0] = all.GetLayer(m_aHiddenTypeToLayerID[0]).GetIndex();
    for (unsigned i = 0; i < m_uiPlayerCount; ++i)
        InitializePlayer(GameCore::PlayerTypes(kManager.GetVisibilityByIndex(i).GetPlayerID()), true);
}

// Linux XP2 RVA 0x27f5950
void Manager::InitializePlayer(GameCore::PlayerTypes ePlayer, bool bInitailizeChildObjects) {
    if (!m_bIsInitialized) return;
    const auto& live = Live::GetInstance();
    const auto layers = live.GetLayerCount();
    const auto index = live.slot(int(ePlayer));
    if (index == UINT32_MAX) return;
    if (index >= m_aAllocatedPlayerVisibility.size()) m_aAllocatedPlayerVisibility.resize(index + 1);
    auto& player = m_aAllocatedPlayerVisibility[index];
    player = std::make_unique<Instance>();
    player->Initialize(m_uiPlotCount, m_uiGridWidth);
    for (unsigned i = 0; i < layers; ++i) player->AddLayer(live.GetLayerIndexID(i));
    player->Initialize(&live.GetVisibilityByIndex(index), bInitailizeChildObjects);
}

// Linux XP2 RVA 0x27f5ab0
void Manager::UninitializePlayer(GameCore::PlayerTypes ePlayer) {
    if (!m_bIsInitialized) return;
    const auto& live = Live::GetInstance();
    live.GetLayerCount();
    const auto index = live.slot(int(ePlayer));
    if (index != UINT32_MAX && m_aAllocatedPlayerVisibility.at(index))
        m_aAllocatedPlayerVisibility[index]->Destroy();
}

// Linux XP2 RVA 0x27f5b00
void Manager::Uninitialize() {
    Destroy();
}

// Linux XP2 RVA 0x27f5b10
void Manager::Update(const GameCore::Map::Player::Visibility::Manager & kManager, bool bUpdateChildObjects) {
    for (unsigned i = 0; i < m_uiPlayerCount; ++i) {
        if (auto& player = m_aAllocatedPlayerVisibility.at(i))
            player->Update(&kManager.GetVisibilityByIndex(i), bUpdateChildObjects);
    }
    if (m_pkAllVisibility)
        m_pkAllVisibility->Update(&kManager.GetAllVisibilityInstance(), bUpdateChildObjects);
}

// XP2 pending 0x27f5bb0
GameCore::ImprovementTypes Manager::GetRevealedImprovementType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const {
    /* XP2 assembly
    0x27f5bb0: push   rbp
    0x27f5bb1: push   rbx
    0x27f5bb2: push   rax
    0x27f5bb3: mov    ebp,edx
    0x27f5bb5: mov    rbx,rdi
    0x27f5bb8: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x27f5bbd: mov    esi,DWORD PTR [rbx+0x3c]
    0x27f5bc0: mov    rdi,rax
    0x27f5bc3: call   1f20240 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayerIndex(unsigned int) const@plt>
    0x27f5bc8: test   rax,rax
    0x27f5bcb: je     27f5bda
    0x27f5bcd: mov    rdi,rax
    0x27f5bd0: mov    esi,ebp
    0x27f5bd2: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x27f5bd7: cwde
    0x27f5bd8: jmp    27f5bdf
    0x27f5bda: mov    eax,0xffffffff
    0x27f5bdf: add    rsp,0x8
    0x27f5be3: pop    rbx
    0x27f5be4: pop    rbp
    0x27f5be5: ret
    */
    xp2::unimplemented(0x27f5bb0);
}

// XP2 pending 0x27f5bf0
GameCore::ResourceTypes Manager::GetRevealedResourceType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const {
    /* XP2 assembly
    0x27f5bf0: push   rbp
    0x27f5bf1: push   rbx
    0x27f5bf2: push   rax
    0x27f5bf3: mov    ebp,edx
    0x27f5bf5: mov    rbx,rdi
    0x27f5bf8: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x27f5bfd: mov    esi,DWORD PTR [rbx+0x40]
    0x27f5c00: mov    rdi,rax
    0x27f5c03: call   1f20240 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayerIndex(unsigned int) const@plt>
    0x27f5c08: test   rax,rax
    0x27f5c0b: je     27f5c1a
    0x27f5c0d: mov    rdi,rax
    0x27f5c10: mov    esi,ebp
    0x27f5c12: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x27f5c17: cwde
    0x27f5c18: jmp    27f5c1f
    0x27f5c1a: mov    eax,0xffffffff
    0x27f5c1f: add    rsp,0x8
    0x27f5c23: pop    rbx
    0x27f5c24: pop    rbp
    0x27f5c25: ret
    */
    xp2::unimplemented(0x27f5bf0);
}

// XP2 pending 0x27f5c30
GameCore::RouteTypes Manager::GetRevealedRouteType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const {
    /* XP2 assembly
    0x27f5c30: push   rbp
    0x27f5c31: push   rbx
    0x27f5c32: push   rax
    0x27f5c33: mov    ebp,edx
    0x27f5c35: mov    rbx,rdi
    0x27f5c38: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x27f5c3d: mov    esi,DWORD PTR [rbx+0x44]
    0x27f5c40: mov    rdi,rax
    0x27f5c43: call   1f20240 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayerIndex(unsigned int) const@plt>
    0x27f5c48: test   rax,rax
    0x27f5c4b: je     27f5c5a
    0x27f5c4d: mov    rdi,rax
    0x27f5c50: mov    esi,ebp
    0x27f5c52: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x27f5c57: cwde
    0x27f5c58: jmp    27f5c5f
    0x27f5c5a: mov    eax,0xffffffff
    0x27f5c5f: add    rsp,0x8
    0x27f5c63: pop    rbx
    0x27f5c64: pop    rbp
    0x27f5c65: ret
    */
    xp2::unimplemented(0x27f5c30);
}

// XP2 pending 0x27f5c70
bool Manager::IsVisibleToAnyHuman(int iPlotIndex) const {
    /* XP2 assembly
    0x27f5c70: push   rbp
    0x27f5c71: push   r15
    0x27f5c73: push   r14
    0x27f5c75: push   r12
    0x27f5c77: push   rbx
    0x27f5c78: mov    r14d,esi
    0x27f5c7b: mov    r15,rdi
    0x27f5c7e: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27f5c83: mov    rdi,rax
    0x27f5c86: call   1e536e0 <GameCore::Cache::Player::Manager::GetAlive() const@plt>
    0x27f5c8b: mov    rbx,rax
    0x27f5c8e: mov    rdi,rbx
    0x27f5c91: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27f5c96: mov    rbp,rax
    0x27f5c99: mov    rdi,rbx
    0x27f5c9c: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27f5ca1: mov    r12,rax
    0x27f5ca4: cmp    rbp,r12
    0x27f5ca7: je     27f5ceb
    0x27f5ca9: nop    DWORD PTR [rax+0x0]
    0x27f5cb0: mov    rbx,QWORD PTR [rbp+0x0]
    0x27f5cb4: mov    rdi,rbx
    0x27f5cb7: call   1f6d1d0 <GameCore::Cache::Player::Instance::IsHuman() const@plt>
    0x27f5cbc: test   al,al
    0x27f5cbe: je     27f5ce2
    0x27f5cc0: mov    rdi,rbx
    0x27f5cc3: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27f5cc8: mov    rdi,r15
    0x27f5ccb: mov    esi,eax
    0x27f5ccd: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x27f5cd2: mov    rdi,rax
    0x27f5cd5: mov    esi,r14d
    0x27f5cd8: call   1f2db20 <GameCore::Cache::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int) const@plt>
    0x27f5cdd: test   ax,ax
    0x27f5ce0: jg     27f5cef
    0x27f5ce2: add    rbp,0x8
    0x27f5ce6: cmp    r12,rbp
    0x27f5ce9: jne    27f5cb0
    0x27f5ceb: xor    eax,eax
    0x27f5ced: jmp    27f5cf1
    0x27f5cef: mov    al,0x1
    0x27f5cf1: pop    rbx
    0x27f5cf2: pop    r12
    0x27f5cf4: pop    r14
    0x27f5cf6: pop    r15
    0x27f5cf8: pop    rbp
    0x27f5cf9: ret
    */
    xp2::unimplemented(0x27f5c70);
}

// XP2 pending 0x27f5d00
bool Manager::IsVisibleToAnyPlayer(int iPlotIndex) const {
    /* XP2 assembly
    0x27f5d00: push   rbp
    0x27f5d01: push   r15
    0x27f5d03: push   r14
    0x27f5d05: push   rbx
    0x27f5d06: push   rax
    0x27f5d07: mov    r14d,esi
    0x27f5d0a: mov    r15,rdi
    0x27f5d0d: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27f5d12: mov    rdi,rax
    0x27f5d15: call   1e536e0 <GameCore::Cache::Player::Manager::GetAlive() const@plt>
    0x27f5d1a: mov    rbx,rax
    0x27f5d1d: mov    rdi,rbx
    0x27f5d20: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27f5d25: mov    rbp,rax
    0x27f5d28: mov    rdi,rbx
    0x27f5d2b: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27f5d30: mov    rbx,rax
    0x27f5d33: cmp    rbp,rbx
    0x27f5d36: je     27f5d6c
    0x27f5d38: nop    DWORD PTR [rax+rax*1+0x0]
    0x27f5d40: mov    rdi,QWORD PTR [rbp+0x0]
    0x27f5d44: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27f5d49: mov    rdi,r15
    0x27f5d4c: mov    esi,eax
    0x27f5d4e: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x27f5d53: mov    rdi,rax
    0x27f5d56: mov    esi,r14d
    0x27f5d59: call   1f2db20 <GameCore::Cache::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int) const@plt>
    0x27f5d5e: test   ax,ax
    0x27f5d61: jg     27f5d70
    0x27f5d63: add    rbp,0x8
    0x27f5d67: cmp    rbx,rbp
    0x27f5d6a: jne    27f5d40
    0x27f5d6c: xor    eax,eax
    0x27f5d6e: jmp    27f5d72
    0x27f5d70: mov    al,0x1
    0x27f5d72: add    rsp,0x8
    0x27f5d76: pop    rbx
    0x27f5d77: pop    r14
    0x27f5d79: pop    r15
    0x27f5d7b: pop    rbp
    0x27f5d7c: ret
    */
    xp2::unimplemented(0x27f5d00);
}

// XP2 pending 0x27f5d80
bool Manager::IsVisibleToNonOwner(const GameCore::Cache::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x27f5d80: push   rbp
    0x27f5d81: push   r15
    0x27f5d83: push   r14
    0x27f5d85: push   r12
    0x27f5d87: push   rbx
    0x27f5d88: mov    r15,rsi
    0x27f5d8b: mov    r14,rdi
    0x27f5d8e: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27f5d93: mov    rdi,rax
    0x27f5d96: call   1f63650 <GameCore::Cache::Player::Manager::GetAliveIDs() const@plt>
    0x27f5d9b: mov    rbp,rax
    0x27f5d9e: mov    rdi,rbp
    0x27f5da1: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27f5da6: mov    rbx,rax
    0x27f5da9: mov    rdi,rbp
    0x27f5dac: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27f5db1: mov    r12,rax
    0x27f5db4: cmp    rbx,r12
    0x27f5db7: je     27f5df0
    0x27f5db9: nop    DWORD PTR [rax+0x0]
    0x27f5dc0: mov    ebp,DWORD PTR [rbx]
    0x27f5dc2: mov    rdi,r15
    0x27f5dc5: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x27f5dca: cmp    ebp,eax
    0x27f5dcc: je     27f5de7
    0x27f5dce: mov    rdi,r14
    0x27f5dd1: mov    esi,ebp
    0x27f5dd3: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x27f5dd8: mov    rdi,rax
    0x27f5ddb: mov    rsi,r15
    0x27f5dde: call   1e4a520 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(GameCore::Cache::Unit::Instance const*) const@plt>
    0x27f5de3: test   al,al
    0x27f5de5: jne    27f5df4
    0x27f5de7: add    rbx,0x4
    0x27f5deb: cmp    r12,rbx
    0x27f5dee: jne    27f5dc0
    0x27f5df0: xor    eax,eax
    0x27f5df2: jmp    27f5df6
    0x27f5df4: mov    al,0x1
    0x27f5df6: pop    rbx
    0x27f5df7: pop    r12
    0x27f5df9: pop    r14
    0x27f5dfb: pop    r15
    0x27f5dfd: pop    rbp
    0x27f5dfe: ret
    */
    xp2::unimplemented(0x27f5d80);
}

// Linux XP2 RVA 0x27f5e00
unsigned int Manager::GetLayerCount() const {
    return m_aAllocatedPlayerVisibility.empty() ? 0 : m_aAllocatedPlayerVisibility.front()->GetLayerCount();
}

// Linux XP2 RVA 0x27f5e20
unsigned int Manager::GetLayerIndexID(unsigned int uiIndex) const {
    return m_aAllocatedPlayerVisibility.empty() ? 0 : m_aAllocatedPlayerVisibility.front()->GetLayerIndexID(uiIndex);
}

// Linux XP2 RVA 0x27f5e40
GameCore::Cache::Map::Player::Visibility::Manager & Manager::GetInstance() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x2c91eb0
bool Manager::IsValid(int iX, int iY) const {
    return unsigned(iX) < m_uiGridWidth && unsigned(iY) < m_uiGridHeight;
}

// Linux XP2 RVA 0x2c91ee0
bool Manager::IsValid(Simulation::PlotCoord kLocation) const {
    return unsigned(kLocation.x) < m_uiGridWidth && unsigned(kLocation.y) < m_uiGridHeight;
}

// Linux XP2 RVA 0x2c91f10
bool Manager::IsValid(unsigned int uiPlotIndex) const {
    return uiPlotIndex < m_uiGridWidth * m_uiGridHeight;
}

// XP2 pending 0x2c91f30
bool Manager::IsVisibleToAnyHuman(int iX, int iY) const {
    /* XP2 assembly
    0x2c91f30: imul   edx,DWORD PTR [rdi+0x30]
    0x2c91f34: add    esi,edx
    0x2c91f36: jmp    1eeb300 <GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToAnyHuman(int) const@plt>
    */
    xp2::unimplemented(0x2c91f30);
}

// XP2 pending 0x2c91f50
bool Manager::IsVisibleToAnyPlayer(int iX, int iY) const {
    /* XP2 assembly
    0x2c91f50: imul   edx,DWORD PTR [rdi+0x30]
    0x2c91f54: add    esi,edx
    0x2c91f56: jmp    1f03810 <GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToAnyPlayer(int) const@plt>
    */
    xp2::unimplemented(0x2c91f50);
}

} // namespace GameCore::Cache::Map::Player::Visibility
