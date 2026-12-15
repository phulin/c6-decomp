#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include <algorithm>

namespace GameCore::Cache::Map::Player::Visibility {

// XP2 pending 0x2799370
bool Instance::IsVisible(int iX, int iY) const {
    /* XP2 assembly
    0x2799370: push   rax
    0x2799371: mov    rax,QWORD PTR [rdi+0x10]
    0x2799375: imul   edx,DWORD PTR [rdi+0x8]
    0x2799379: add    esi,edx
    0x279937b: mov    rdi,rax
    0x279937e: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x2799383: test   ax,ax
    0x2799386: setg   al
    0x2799389: pop    rcx
    0x279938a: ret
    */
    xp2::unimplemented(0x2799370);
}

// XP2 pending 0x2799390
bool Instance::IsRevealed(int iX, int iY) const {
    /* XP2 assembly
    0x2799390: mov    rax,QWORD PTR [rdi+0x18]
    0x2799394: imul   edx,DWORD PTR [rdi+0x8]
    0x2799398: add    edx,esi
    0x279939a: mov    al,BYTE PTR [rax+rdx*1]
    0x279939d: ret
    */
    xp2::unimplemented(0x2799390);
}

// Linux XP2 RVA 0x2799f20
bool Instance::IsVisible(unsigned int uiPlotIndex) const {
    return m_pkPlotVisibilityLayer->GetCount(uiPlotIndex) > 0;
}

// Linux XP2 RVA 0x2799f40
bool Instance::IsRevealed(unsigned int uiPlotIndex) const {
    return m_pbRevealed[uiPlotIndex];
}

// XP2 pending 0x27aa840
bool Instance::IsVisible(const GameCore::PlotCoord & kCoord) const {
    /* XP2 assembly
    0x27aa840: push   rax
    0x27aa841: mov    rax,QWORD PTR [rdi+0x10]
    0x27aa845: mov    ecx,DWORD PTR [rdi+0x8]
    0x27aa848: imul   ecx,DWORD PTR [rsi+0x4]
    0x27aa84c: add    ecx,DWORD PTR [rsi]
    0x27aa84e: mov    rdi,rax
    0x27aa851: mov    esi,ecx
    0x27aa853: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x27aa858: test   ax,ax
    0x27aa85b: setg   al
    0x27aa85e: pop    rcx
    0x27aa85f: ret
    */
    xp2::unimplemented(0x27aa840);
}

// XP2 pending 0x27aa860
bool Instance::IsRevealed(const GameCore::PlotCoord & kCoord) const {
    /* XP2 assembly
    0x27aa860: mov    rax,QWORD PTR [rdi+0x18]
    0x27aa864: mov    ecx,DWORD PTR [rdi+0x8]
    0x27aa867: imul   ecx,DWORD PTR [rsi+0x4]
    0x27aa86b: add    ecx,DWORD PTR [rsi]
    0x27aa86d: mov    al,BYTE PTR [rax+rcx*1]
    0x27aa870: ret
    */
    xp2::unimplemented(0x27aa860);
}

// XP2 pending 0x27aa880
GameCore::RevealedState Instance::GetRevealedState(const GameCore::PlotCoord & kCoord) const {
    /* XP2 assembly
    0x27aa880: mov    eax,DWORD PTR [rdi+0x8]
    0x27aa883: imul   eax,DWORD PTR [rsi+0x4]
    0x27aa887: add    eax,DWORD PTR [rsi]
    0x27aa889: mov    esi,eax
    0x27aa88b: jmp    1f5f190 <GameCore::Cache::Map::Player::Visibility::Instance::GetRevealedState(unsigned int) const@plt>
    */
    xp2::unimplemented(0x27aa880);
}

// Linux XP2 RVA 0x27aa890
const Instance::Layer::EntryType * Instance::GetLayerEntry(unsigned int uiPlotIndex, unsigned int uiLayerID) const {
    const auto* layer = FindLayer(uiLayerID);
    return layer ? layer->GetEntry(uiPlotIndex) : nullptr;
}

// XP2 pending 0x27aa8d0
GameCore::RevealedState Instance::GetRevealedState(unsigned int uiPlotIndex) const {
    /* XP2 assembly
    0x27aa8d0: push   rbp
    0x27aa8d1: push   rbx
    0x27aa8d2: push   rax
    0x27aa8d3: mov    ebp,esi
    0x27aa8d5: mov    rbx,rdi
    0x27aa8d8: call   1e7c3d0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    0x27aa8dd: mov    ecx,eax
    0x27aa8df: mov    eax,0x2
    0x27aa8e4: test   cl,cl
    0x27aa8e6: jne    27aa8f5
    0x27aa8e8: mov    rdi,rbx
    0x27aa8eb: mov    esi,ebp
    0x27aa8ed: call   1f2bdf0 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x27aa8f2: movzx  eax,al
    0x27aa8f5: add    rsp,0x8
    0x27aa8f9: pop    rbx
    0x27aa8fa: pop    rbp
    0x27aa8fb: ret
    */
    xp2::unimplemented(0x27aa8d0);
}

// XP2 pending 0x27bdae0
void Instance::SetRevealed(unsigned int uiPlotIndex, bool bState) {
    /* XP2 assembly
    0x27bdae0: mov    rax,QWORD PTR [rdi+0x18]
    0x27bdae4: mov    ecx,esi
    0x27bdae6: mov    BYTE PTR [rax+rcx*1],dl
    0x27bdae9: ret
    */
    xp2::unimplemented(0x27bdae0);
}

// Linux XP2 RVA 0x27f4a10
void Instance::Initialize(const GameCore::Map::Player::Visibility::Instance * pkVisibility, bool bInitailizeChildObjects) {
    m_eOwner = GameCore::PlayerTypes(pkVisibility->GetPlayerID());
    const auto group = GameCore::Map::Player::Visibility::VisibilityGroup(Simulation::Visibility::combined);
    FillRevealedCache(pkVisibility, group, m_pbRevealed, m_uiPlotCount);
    for (unsigned i = 0; i < m_aLayers.size(); ++i)
        FillLayerCache(pkVisibility, group, i, m_aLayers[i].m_pCount, m_uiPlotCount);
}

// Linux XP2 RVA 0x27f4aa0
void Instance::FillRevealedCache(const GameCore::Map::Player::Visibility::Instance * pkVisibility, GameCore::Map::Player::Visibility::VisibilityGroup eGroup, bool * pkBuffer, unsigned int uiBufferElementSize) {
    const auto& source = pkVisibility->GetGroupRevealedStateArray(Simulation::Visibility::Group(eGroup));
    std::copy_n(source.begin(), std::min<std::size_t>(source.size(), uiBufferElementSize), pkBuffer);
}

// Linux XP2 RVA 0x27f4ae0
void Instance::FillLayerCache(const GameCore::Map::Player::Visibility::Instance * pkVisibility, GameCore::Map::Player::Visibility::VisibilityGroup eGroup, unsigned int uiLayerIndex, Instance::Layer::EntryType * pkBuffer, unsigned int uiBufferSize) {
    if (!pkBuffer) return;
    auto group = Simulation::Visibility::Group(eGroup);
    auto* layer = pkVisibility->GetLayerIndex(group, uiLayerIndex);
    if (group == Simulation::Visibility::combined && (!layer || !layer->IsInitialized()))
        layer = pkVisibility->GetLayerIndex(Simulation::Visibility::own, uiLayerIndex);
    if (layer && layer->IsInitialized())
        std::copy_n(layer->counts.get(), std::min(layer->GetSize(), uiBufferSize), pkBuffer);
}

// Linux XP2 RVA 0x27f4ba0
void Instance::Update(const GameCore::Map::Player::Visibility::Instance * pkVisibility, bool bUpdateChildObjects) {
    const auto group = GameCore::Map::Player::Visibility::VisibilityGroup(Simulation::Visibility::combined);
    FillRevealedCache(pkVisibility, group, m_pbRevealed, m_uiPlotCount);
    for (unsigned i = 0; i < m_aLayers.size(); ++i)
        FillLayerCache(pkVisibility, group, i, m_aLayers[i].m_pCount, m_uiPlotCount);
}

// Linux XP2 RVA 0x27f4cb0
Instance::Instance()
    : m_uiPlotCount(0), m_pbRevealed(nullptr) {}

// Linux XP2 RVA 0x27f4cd0
Instance::~Instance() {
    Destroy();
}

// Linux XP2 RVA 0x27f4cf0
void Instance::Destroy() {
    m_aLayers.clear();
    delete[] m_pbRevealed;
    m_pbRevealed = nullptr;
    m_uiPlotCount = 0;
}

// Linux XP2 RVA 0x27f4d20
void Instance::Initialize(unsigned int uiPlotCount, unsigned int uiGridWidth) {
    if (m_uiPlotCount && m_uiPlotCount != uiPlotCount) Destroy();
    m_uiPlotCount = uiPlotCount;
    m_uiGridWidth = uiGridWidth;
    m_uiGridHeight = uiGridWidth ? uiPlotCount / uiGridWidth : 0;
    m_aLayers.clear();
    m_pkPlotVisibilityLayer = &GetLayer(0x11351026);
    if (!uiPlotCount) return;
    if (!m_pbRevealed) m_pbRevealed = new bool[uiPlotCount];
    std::fill_n(m_pbRevealed, uiPlotCount, false);
}

// Linux XP2 RVA 0x27f4dd0
Instance::Layer & Instance::GetLayer(unsigned int uiLayerID) {
    for (unsigned i = 0; i < m_aLayers.size(); ++i)
        if (m_aLayers[i].m_id == uiLayerID) return m_aLayers.data()[i];
    auto& layer = m_aLayers.emplace_back(uiLayerID);
    m_pkPlotVisibilityLayer = m_aLayers.data();
    layer.m_uiIndex = m_aLayers.size() - 1;
    layer.Initialize(m_uiPlotCount, m_uiGridWidth);
    return layer;
}

// Linux XP2 RVA 0x27f4e90
Instance::Layer & Instance::AddLayer(unsigned int uiLayerID) {
    return GetLayer(uiLayerID);
}

// XP2 pending 0x27f4ea0
bool Instance::IsLayerVisible(unsigned int uiPlotIndex, unsigned int uiLayerID) const {
    /* XP2 assembly
    0x27f4ea0: push   rbx
    0x27f4ea1: mov    ebx,esi
    0x27f4ea3: mov    esi,edx
    0x27f4ea5: call   1f0c140 <GameCore::Cache::Map::Player::Visibility::Instance::FindLayer(unsigned int) const@plt>
    0x27f4eaa: test   rax,rax
    0x27f4ead: je     27f4ec1
    0x27f4eaf: mov    rdi,rax
    0x27f4eb2: mov    esi,ebx
    0x27f4eb4: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x27f4eb9: test   ax,ax
    0x27f4ebc: setg   al
    0x27f4ebf: jmp    27f4ec3
    0x27f4ec1: xor    eax,eax
    0x27f4ec3: pop    rbx
    0x27f4ec4: ret
    */
    xp2::unimplemented(0x27f4ea0);
}

// Linux XP2 RVA 0x27f4ed0
const Instance::Layer * Instance::FindLayer(unsigned int uiLayerID) const {
    for (unsigned i = 0; i < m_aLayers.size(); ++i)
        if (m_aLayers[i].m_id == uiLayerID) return &m_aLayers[i];
    return nullptr;
}

// XP2 pending 0x27f4f20
bool Instance::IsLayerIndexVisible(unsigned int uiPlotIndex, unsigned int uiLayerIndex) const {
    /* XP2 assembly
    0x27f4f20: push   rbp
    0x27f4f21: push   r14
    0x27f4f23: push   rbx
    0x27f4f24: mov    ebp,edx
    0x27f4f26: mov    r14d,esi
    0x27f4f29: mov    rbx,rdi
    0x27f4f2c: add    rbx,0x20
    0x27f4f30: mov    rdi,rbx
    0x27f4f33: call   1f60c00 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::size() const@plt>
    0x27f4f38: cmp    eax,ebp
    0x27f4f3a: jbe    27f4f59
    0x27f4f3c: mov    esi,ebp
    0x27f4f3e: mov    rdi,rbx
    0x27f4f41: call   1e6b200 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::operator[](unsigned long) const@plt>
    0x27f4f46: mov    rdi,rax
    0x27f4f49: mov    esi,r14d
    0x27f4f4c: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x27f4f51: test   ax,ax
    0x27f4f54: setg   al
    0x27f4f57: jmp    27f4f5b
    0x27f4f59: xor    eax,eax
    0x27f4f5b: pop    rbx
    0x27f4f5c: pop    r14
    0x27f4f5e: pop    rbp
    0x27f4f5f: ret
    */
    xp2::unimplemented(0x27f4f20);
}

// XP2 pending 0x27f4f60
bool Instance::IsVisible(const GameCore::Cache::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x27f4f60: push   rbp
    0x27f4f61: push   r15
    0x27f4f63: push   r14
    0x27f4f65: push   rbx
    0x27f4f66: push   rax
    0x27f4f67: mov    rbx,rsi
    0x27f4f6a: mov    r14,rdi
    0x27f4f6d: test   rbx,rbx
    0x27f4f70: je     27f501f
    0x27f4f76: mov    rbp,rsp
    0x27f4f79: mov    rdi,rbp
    0x27f4f7c: mov    rsi,rbx
    0x27f4f7f: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27f4f84: mov    rdi,rbp
    0x27f4f87: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x27f4f8c: test   al,al
    0x27f4f8e: je     27f501f
    0x27f4f94: mov    rbp,rsp
    0x27f4f97: mov    rdi,rbp
    0x27f4f9a: mov    rsi,rbx
    0x27f4f9d: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27f4fa2: mov    rdi,r14
    0x27f4fa5: mov    rsi,rbp
    0x27f4fa8: call   1e5e0a0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x27f4fad: test   al,al
    0x27f4faf: je     27f501f
    0x27f4fb1: call   1eaab40 <GameCore::Cache::Map::Player::Visibility::Manager::GetInstance()@plt>
    0x27f4fb6: mov    rbp,rax
    0x27f4fb9: mov    rdi,rbx
    0x27f4fbc: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x27f4fc1: cmp    eax,DWORD PTR [r14]
    0x27f4fc4: je     27f4ffb
    0x27f4fc6: mov    rdi,rbx
    0x27f4fc9: call   1fb9378 <GameCore::Cache::Unit::Instance::HasHiddenVisibility() const@plt>
    0x27f4fce: test   al,al
    0x27f4fd0: je     27f4ffb
    0x27f4fd2: mov    r15,rsp
    0x27f4fd5: mov    rdi,r15
    0x27f4fd8: mov    rsi,rbx
    0x27f4fdb: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27f4fe0: xor    esi,esi
    0x27f4fe2: mov    rdi,rbp
    0x27f4fe5: call   1fa6d70 <GameCore::Cache::Map::Player::Visibility::Manager::GetHiddenVisibilityLayerIndex(GameCore::HiddenVisibilityTypes) const@plt>
    0x27f4fea: mov    rdi,r14
    0x27f4fed: mov    rsi,r15
    0x27f4ff0: mov    edx,eax
    0x27f4ff2: call   1e1dd30 <GameCore::Cache::Map::Player::Visibility::Instance::IsLayerIndexVisible(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x27f4ff7: test   al,al
    0x27f4ff9: je     27f501f
    0x27f4ffb: mov    rdi,rbx
    0x27f4ffe: call   1ef5e80 <GameCore::Cache::Unit::Instance::GetDefinition() const@plt>
    0x27f5003: mov    rdi,rax
    0x27f5006: call   1ea2960 <GameCore::Definition::Unit::IsTeamVisibility() const@plt>
    0x27f500b: mov    bpl,0x1
    0x27f500e: test   al,al
    0x27f5010: je     27f5021
    0x27f5012: mov    rdi,rbx
    0x27f5015: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x27f501a: cmp    eax,DWORD PTR [r14]
    0x27f501d: je     27f5021
    0x27f501f: xor    ebp,ebp
    0x27f5021: mov    eax,ebp
    0x27f5023: add    rsp,0x8
    0x27f5027: pop    rbx
    0x27f5028: pop    r14
    0x27f502a: pop    r15
    0x27f502c: pop    rbp
    0x27f502d: ret
    */
    xp2::unimplemented(0x27f4f60);
}

// XP2 pending 0x27f5030
Instance::Layer * Instance::FindLayer(unsigned int uiLayerID) {
    /* XP2 assembly
    0x27f5030: push   rbp
    0x27f5031: push   r14
    0x27f5033: push   rbx
    0x27f5034: mov    r14d,esi
    0x27f5037: mov    rbp,rdi
    0x27f503a: add    rbp,0x20
    0x27f503e: mov    rdi,rbp
    0x27f5041: call   1e83cc0 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::begin()@plt>
    0x27f5046: mov    rbx,rax
    0x27f5049: jmp    27f5054
    0x27f504b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27f5050: add    rbx,0x18
    0x27f5054: mov    rdi,rbp
    0x27f5057: call   1ee0e40 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::end()@plt>
    0x27f505c: cmp    rbx,rax
    0x27f505f: je     27f5068
    0x27f5061: cmp    DWORD PTR [rbx],r14d
    0x27f5064: jne    27f5050
    0x27f5066: jmp    27f506a
    0x27f5068: xor    ebx,ebx
    0x27f506a: mov    rax,rbx
    0x27f506d: pop    rbx
    0x27f506e: pop    r14
    0x27f5070: pop    rbp
    0x27f5071: ret
    */
    xp2::unimplemented(0x27f5030);
}

// XP2 pending 0x27f5300
bool Instance::IsLayerIndexVisible(const GameCore::PlotCoord & kCoord, unsigned int uiLayerIndex) const {
    /* XP2 assembly
    0x27f5300: mov    eax,DWORD PTR [rdi+0x8]
    0x27f5303: imul   eax,DWORD PTR [rsi+0x4]
    0x27f5307: add    eax,DWORD PTR [rsi]
    0x27f5309: mov    esi,eax
    0x27f530b: jmp    1fb3020 <GameCore::Cache::Map::Player::Visibility::Instance::IsLayerIndexVisible(unsigned int, unsigned int) const@plt>
    */
    xp2::unimplemented(0x27f5300);
}

// XP2 pending 0x27f5f10
const Instance::Layer * Instance::GetLayerIndex(unsigned int uiLayerIndex) const {
    /* XP2 assembly
    0x27f5f10: push   rbp
    0x27f5f11: push   rbx
    0x27f5f12: push   rax
    0x27f5f13: mov    ebp,esi
    0x27f5f15: mov    rbx,rdi
    0x27f5f18: add    rbx,0x20
    0x27f5f1c: mov    rdi,rbx
    0x27f5f1f: call   1f60c00 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::size() const@plt>
    0x27f5f24: cmp    eax,ebp
    0x27f5f26: jbe    27f5f34
    0x27f5f28: mov    esi,ebp
    0x27f5f2a: mov    rdi,rbx
    0x27f5f2d: call   1e6b200 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::operator[](unsigned long) const@plt>
    0x27f5f32: jmp    27f5f36
    0x27f5f34: xor    eax,eax
    0x27f5f36: add    rsp,0x8
    0x27f5f3a: pop    rbx
    0x27f5f3b: pop    rbp
    0x27f5f3c: ret
    */
    xp2::unimplemented(0x27f5f10);
}

// Linux XP2 RVA 0x27f5f40
Instance::Layer::EntryType Instance::GetVisibilityCount(unsigned int uiPlotIndex) const {
    return m_pkPlotVisibilityLayer->GetCount(uiPlotIndex);
}

// Linux XP2 RVA 0x27f5f50
unsigned int Instance::GetLayerCount() const {
    return m_aLayers.size();
}

// Linux XP2 RVA 0x27f5f60
unsigned int Instance::GetLayerIndexID(unsigned int uiIndex) const {
    return uiIndex < m_aLayers.size() ? m_aLayers[uiIndex].m_id : UINT32_MAX;
}

// XP2 pending 0x2c91890
bool Instance::IsValid(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x2c91890: mov    eax,DWORD PTR [rsi]
    0x2c91892: cmp    eax,DWORD PTR [rdi+0x8]
    0x2c91895: jae    2c918a1
    0x2c91897: mov    eax,DWORD PTR [rsi+0x4]
    0x2c9189a: cmp    eax,DWORD PTR [rdi+0xc]
    0x2c9189d: setb   al
    0x2c918a0: ret
    0x2c918a1: xor    eax,eax
    0x2c918a3: ret
    */
    xp2::unimplemented(0x2c91890);
}

// XP2 pending 0x2c918d0
bool Instance::IsValid(int iX, int iY) const {
    /* XP2 assembly
    0x2c918d0: cmp    DWORD PTR [rdi+0x8],esi
    0x2c918d3: jbe    2c918dc
    0x2c918d5: cmp    DWORD PTR [rdi+0xc],edx
    0x2c918d8: seta   al
    0x2c918db: ret
    0x2c918dc: xor    eax,eax
    0x2c918de: ret
    */
    xp2::unimplemented(0x2c918d0);
}

// XP2 pending 0x2c91900
bool Instance::IsValid(unsigned int uiPlotIndex) const {
    /* XP2 assembly
    0x2c91900: mov    eax,DWORD PTR [rdi+0xc]
    0x2c91903: imul   eax,DWORD PTR [rdi+0x8]
    0x2c91907: cmp    eax,esi
    0x2c91909: seta   al
    0x2c9190c: ret
    */
    xp2::unimplemented(0x2c91900);
}

// XP2 pending 0x2c91920
bool Instance::IsLayerVisible(int iX, int iY, unsigned int uiLayerID) const {
    /* XP2 assembly
    0x2c91920: imul   edx,DWORD PTR [rdi+0x8]
    0x2c91924: add    esi,edx
    0x2c91926: mov    edx,ecx
    0x2c91928: jmp    1e53780 <GameCore::Cache::Map::Player::Visibility::Instance::IsLayerVisible(unsigned int, unsigned int) const@plt>
    */
    xp2::unimplemented(0x2c91920);
}

// Linux XP2 RVA 0x2c91930
Instance::Layer::EntryType Instance::GetVisibilityCount(unsigned int uiPlotIndex, unsigned int uiLayerID) const {
    const auto* layer = FindLayer(uiLayerID);
    return layer ? layer->GetCount(uiPlotIndex) : 0;
}

// Linux XP2 RVA 0x2799700
Instance::Layer::EntryType Instance::Layer::GetCount(unsigned int uiPlotIndex) const {
    return m_pCount[uiPlotIndex];
}

// Linux XP2 RVA 0x27aa900
const Instance::Layer::EntryType * Instance::Layer::GetEntry(unsigned int uiPlotIndex) const {
    return m_pCount + uiPlotIndex;
}

// Linux XP2 RVA 0x27bdad0
void Instance::Layer::SetCount(unsigned int uiPlotIndex, Instance::Layer::EntryType eValue) {
    m_pCount[uiPlotIndex] = eValue;
}

// Linux XP2 RVA 0x27f49d0
Instance::Layer::~Layer() {
    Destroy();
}

// Linux XP2 RVA 0x27f49e0
void Instance::Layer::Destroy() {
    delete[] m_pCount;
    m_pCount = nullptr;
    m_uiCount = 0;
}

// Linux XP2 RVA 0x27f4c30
void Instance::Layer::Initialize(unsigned int uiPlotCount, unsigned int uiGridWidth) {
    if (uiPlotCount != m_uiCount) Destroy();
    m_uiCount = uiPlotCount;
    m_uiGridWidth = uiGridWidth;
    if (!uiPlotCount) return;
    if (!m_pCount) m_pCount = new EntryType[uiPlotCount];
    std::fill_n(m_pCount, uiPlotCount, 0);
}

// Linux XP2 RVA 0x27f5290
Instance::Layer::Layer(unsigned int id)
    : m_id(id), m_uiIndex(UINT32_MAX), m_uiCount(0), m_pCount(nullptr) {}

// Linux XP2 RVA 0x27f5e70
unsigned int Instance::Layer::GetIndex() const {
    return m_uiIndex;
}

Instance::Layer::Layer(Layer&& other) noexcept
    : m_id(other.m_id), m_uiIndex(other.m_uiIndex), m_uiCount(other.m_uiCount),
      m_uiGridWidth(other.m_uiGridWidth), m_pCount(std::exchange(other.m_pCount, nullptr)) {}

} // namespace GameCore::Cache::Map::Player::Visibility
