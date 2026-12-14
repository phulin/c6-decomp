#include "GameCore/Exports/PlayerVisibility.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c914c0
void PlayerVisibility::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c914d0
void* PlayerVisibility::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c914e0
PlayerVisibility::PlayerVisibility(GameCore::Map::Player::Visibility::Instance * pkPlayerVisibility)
    : m_pkPlayerVisibility(pkPlayerVisibility), m_pkCachePlayerVisibility(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91520
PlayerVisibility::PlayerVisibility(const GameCore::Cache::Map::Player::Visibility::Instance * pkPlayerVisibility)
    : m_pkPlayerVisibility(nullptr), m_pkCachePlayerVisibility(pkPlayerVisibility), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91560
PlayerVisibility::~PlayerVisibility() = default;

// Linux XP2 RVA 0x2c91570
void * PlayerVisibility::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerVisibility1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerVisibility1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c915d0
void PlayerVisibility::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c915e0
bool PlayerVisibility::IsValid(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2c915e0: push   r14
    0x2c915e2: push   rbx
    0x2c915e3: push   rax
    0x2c915e4: mov    rax,QWORD PTR [rdi+0x8]
    0x2c915e8: test   rax,rax
    0x2c915eb: je     2c915fc
    0x2c915ed: mov    rdi,rax
    0x2c915f0: add    rsp,0x8
    0x2c915f4: pop    rbx
    0x2c915f5: pop    r14
    0x2c915f7: jmp    1e75250 <GameCore::Map::Player::Visibility::Instance::IsValid(GameCore::PlotCoord const&) const@plt>
    0x2c915fc: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c91600: mov    r14,rsp
    0x2c91603: mov    rdi,r14
    0x2c91606: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c9160b: mov    rdi,rbx
    0x2c9160e: mov    rsi,r14
    0x2c91611: call   1e1ed10 <GameCore::Cache::Map::Player::Visibility::Instance::IsValid(GameCore::PlotCoord) const@plt>
    0x2c91616: add    rsp,0x8
    0x2c9161a: pop    rbx
    0x2c9161b: pop    r14
    0x2c9161d: ret
    */
    xp2::unimplemented(0x2c915e0);
}

// XP2 pending 0x2c91620
bool PlayerVisibility::IsValid(int iX, int iY) const {
    /* XP2 assembly
    0x2c91620: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91624: test   rax,rax
    0x2c91627: je     2c91631
    0x2c91629: mov    rdi,rax
    0x2c9162c: jmp    1ed51d0 <GameCore::Map::Player::Visibility::Instance::IsValid(int, int) const@plt>
    0x2c91631: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91635: jmp    1e5e310 <GameCore::Cache::Map::Player::Visibility::Instance::IsValid(int, int) const@plt>
    */
    xp2::unimplemented(0x2c91620);
}

// XP2 pending 0x2c91640
bool PlayerVisibility::IsValid(unsigned int uiPlotIndex) const {
    /* XP2 assembly
    0x2c91640: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91644: test   rax,rax
    0x2c91647: je     2c91651
    0x2c91649: mov    rdi,rax
    0x2c9164c: jmp    1e70770 <GameCore::Map::Player::Visibility::Instance::IsValid(unsigned int) const@plt>
    0x2c91651: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91655: jmp    1ef48d0 <GameCore::Cache::Map::Player::Visibility::Instance::IsValid(unsigned int) const@plt>
    */
    xp2::unimplemented(0x2c91640);
}

// XP2 pending 0x2c91660
bool PlayerVisibility::IsRevealed(int iX, int iY) const {
    /* XP2 assembly
    0x2c91660: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91664: test   rax,rax
    0x2c91667: je     2c91671
    0x2c91669: mov    rdi,rax
    0x2c9166c: jmp    1f18480 <GameCore::Map::Player::Visibility::Instance::IsRevealed(int, int) const@plt>
    0x2c91671: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91675: jmp    1e9a710 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(int, int) const@plt>
    */
    xp2::unimplemented(0x2c91660);
}

// XP2 pending 0x2c91680
bool PlayerVisibility::IsRevealed(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2c91680: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91684: test   rax,rax
    0x2c91687: je     2c91691
    0x2c91689: mov    rdi,rax
    0x2c9168c: jmp    1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2c91691: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91695: jmp    1eee1a0 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    */
    xp2::unimplemented(0x2c91680);
}

// XP2 pending 0x2c916a0
bool PlayerVisibility::IsRevealed(unsigned int uiPlotIndex) const {
    /* XP2 assembly
    0x2c916a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c916a4: test   rax,rax
    0x2c916a7: je     2c916b1
    0x2c916a9: mov    rdi,rax
    0x2c916ac: jmp    1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2c916b1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c916b5: jmp    1f2bdf0 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    */
    xp2::unimplemented(0x2c916a0);
}

// XP2 pending 0x2c916c0
bool PlayerVisibility::IsVisible(int iX, int iY) const {
    /* XP2 assembly
    0x2c916c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c916c4: test   rax,rax
    0x2c916c7: je     2c916d1
    0x2c916c9: mov    rdi,rax
    0x2c916cc: jmp    1f60d20 <GameCore::Map::Player::Visibility::Instance::IsVisible(int, int) const@plt>
    0x2c916d1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c916d5: jmp    1f4a8d0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(int, int) const@plt>
    */
    xp2::unimplemented(0x2c916c0);
}

// XP2 pending 0x2c916e0
bool PlayerVisibility::IsVisible(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2c916e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c916e4: test   rax,rax
    0x2c916e7: je     2c916f1
    0x2c916e9: mov    rdi,rax
    0x2c916ec: jmp    1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2c916f1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c916f5: jmp    1e5e0a0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    */
    xp2::unimplemented(0x2c916e0);
}

// XP2 pending 0x2c91700
bool PlayerVisibility::IsVisible(unsigned int uiPlotIndex) const {
    /* XP2 assembly
    0x2c91700: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91704: test   rax,rax
    0x2c91707: je     2c91711
    0x2c91709: mov    rdi,rax
    0x2c9170c: jmp    1e6db60 <GameCore::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    0x2c91711: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91715: jmp    1e7c3d0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    */
    xp2::unimplemented(0x2c91700);
}

// XP2 pending 0x2c91720
bool PlayerVisibility::IsLayerVisible(int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const {
    /* XP2 assembly
    0x2c91720: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91724: test   rax,rax
    0x2c91727: je     2c91731
    0x2c91729: mov    rdi,rax
    0x2c9172c: jmp    1f2b9a0 <GameCore::Map::Player::Visibility::Instance::IsLayerVisible(int, int, unsigned int) const@plt>
    0x2c91731: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91735: jmp    1f6d890 <GameCore::Cache::Map::Player::Visibility::Instance::IsLayerVisible(int, int, unsigned int) const@plt>
    */
    xp2::unimplemented(0x2c91720);
}

// XP2 pending 0x2c91740
bool PlayerVisibility::IsLayerVisible(unsigned int uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const {
    /* XP2 assembly
    0x2c91740: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91744: test   rax,rax
    0x2c91747: je     2c91751
    0x2c91749: mov    rdi,rax
    0x2c9174c: jmp    1f836f0 <GameCore::Map::Player::Visibility::Instance::IsLayerVisible(unsigned int, unsigned int) const@plt>
    0x2c91751: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91755: jmp    1e53780 <GameCore::Cache::Map::Player::Visibility::Instance::IsLayerVisible(unsigned int, unsigned int) const@plt>
    */
    xp2::unimplemented(0x2c91740);
}

// XP2 pending 0x2c91760
void PlayerVisibility::FillRevealedCache(bool * pkBuffer, unsigned int uiBufferElementSize) const {
    /* XP2 assembly
    0x2c91760: mov    eax,edx
    0x2c91762: mov    rcx,rsi
    0x2c91765: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c91769: mov    esi,0x1
    0x2c9176e: mov    rdx,rcx
    0x2c91771: mov    ecx,eax
    0x2c91773: jmp    1e93f50 <GameCore::Cache::Map::Player::Visibility::Instance::FillRevealedCache(GameCore::Map::Player::Visibility::Instance const*, GameCore::Map::Player::Visibility::VisibilityGroup, bool*, unsigned int)@plt>
    */
    xp2::unimplemented(0x2c91760);
}

// XP2 pending 0x2c91780
void PlayerVisibility::FillLayerCache(unsigned int uiLayerIndex, xp2::Type<"GameCore::Interfaces::IPlayerVisibility1::LayerEntryType"> * pkBuffer, unsigned int uiBufferElementSize) const {
    /* XP2 assembly
    0x2c91780: push   rbp
    0x2c91781: push   r15
    0x2c91783: push   r14
    0x2c91785: push   rbx
    0x2c91786: push   rax
    0x2c91787: mov    r14d,ecx
    0x2c9178a: mov    r15,rdx
    0x2c9178d: mov    ebp,esi
    0x2c9178f: mov    rbx,rdi
    0x2c91792: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c91796: mov    esi,0x1
    0x2c9179b: call   1eb2fc0 <GameCore::Map::Player::Visibility::Instance::GetGroupLayerArray(GameCore::Map::Player::Visibility::VisibilityGroup) const@plt>
    0x2c917a0: mov    rdi,rax
    0x2c917a3: call   1ecd9f0 <Types::Vector<GameCore::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::size() const@plt>
    0x2c917a8: cmp    eax,ebp
    0x2c917aa: jbe    2c917cc
    0x2c917ac: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c917b0: mov    esi,0x1
    0x2c917b5: mov    edx,ebp
    0x2c917b7: mov    rcx,r15
    0x2c917ba: mov    r8d,r14d
    0x2c917bd: add    rsp,0x8
    0x2c917c1: pop    rbx
    0x2c917c2: pop    r14
    0x2c917c4: pop    r15
    0x2c917c6: pop    rbp
    0x2c917c7: jmp    1e04fe0 <GameCore::Cache::Map::Player::Visibility::Instance::FillLayerCache(GameCore::Map::Player::Visibility::Instance const*, GameCore::Map::Player::Visibility::VisibilityGroup, unsigned int, short*, unsigned int)@plt>
    0x2c917cc: add    rsp,0x8
    0x2c917d0: pop    rbx
    0x2c917d1: pop    r14
    0x2c917d3: pop    r15
    0x2c917d5: pop    rbp
    0x2c917d6: ret
    */
    xp2::unimplemented(0x2c91780);
}

// XP2 pending 0x2c917e0
int PlayerVisibility::GetLayerValue(unsigned int uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const {
    /* XP2 assembly
    0x2c917e0: push   rax
    0x2c917e1: mov    rax,rdi
    0x2c917e4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c917e8: test   rdi,rdi
    0x2c917eb: je     2c917f4
    0x2c917ed: call   1f511e0 <GameCore::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int, unsigned int) const@plt>
    0x2c917f2: jmp    2c917fd
    0x2c917f4: mov    rdi,QWORD PTR [rax+0x10]
    0x2c917f8: call   1e54a30 <GameCore::Cache::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int, unsigned int) const@plt>
    0x2c917fd: cwde
    0x2c917fe: pop    rcx
    0x2c917ff: ret
    */
    xp2::unimplemented(0x2c917e0);
}

// Linux XP2 RVA 0x2c91840
unsigned int PlayerVisibility::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c91850
unsigned int PlayerVisibility::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
