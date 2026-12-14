#include "GameCore/Cache/Unit/Archaeology.hpp"
#include "GameCore/Cache/UnitArchaeology/EventStream/Entry.hpp"
#include "c6/player_operations/player_operations.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27b03a0
int Archaeology::GetArtifactIndex() const {
    return m_Variants.m_iArtifactIndex;
}

// Linux XP2 RVA 0x27b0400
GameCore::GreatWorkListIndex Archaeology::GetGreatWorkIndex() const {
    return m_Variants.m_iGreatWorkIndex;
}

// Linux XP2 RVA 0x27b0460
unsigned int Archaeology::GetHomeCityID() const {
    return m_Variants.m_kHomeCityID;
}

// Linux XP2 RVA 0x27b04c0
GameCore::BuildingTypes Archaeology::GetHomeBuilding() const {
    return m_Variants.m_eHomeBuilding;
}

// Linux XP2 RVA 0x27fcc60
Archaeology::Archaeology(GameCore::Cache::Unit::Instance* pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27fcc70
void Archaeology::Initialize(const GameCore::Unit::Archaeology* pkUnitArchaeology, bool) {
    Update(pkUnitArchaeology, false, false);
}

// Linux XP2 RVA 0x27fcc80
void Archaeology::Update(const GameCore::Unit::Archaeology* pkUnitArchaeology, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        decltype(m_Variants) check;
        Fill(pkUnitArchaeology, &check);
    }
    Fill(pkUnitArchaeology, &m_Variants);
}

// Linux XP2 RVA 0x27fccc0
void Archaeology::Fill(const GameCore::Unit::Archaeology* pkUnitArchaeology, Archaeology::Variants* pkBuffer) {
    if (!pkBuffer) return;
    *pkBuffer = {pkUnitArchaeology->home_city, static_cast<GameCore::BuildingTypes>(pkUnitArchaeology->home_building),
                 pkUnitArchaeology->artifact, static_cast<GameCore::GreatWorkListIndex>(pkUnitArchaeology->work),
                 pkUnitArchaeology->can_extract_sea, pkUnitArchaeology->choosing};
}

// Linux XP2 RVA 0x27fcce0
void Archaeology::Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry& kEntry, bool) {
    m_Variants = kEntry.m_kVariants;
}

// XP2 pending 0x27fccf0
void Archaeology::GetActivationPlots(GameCore::Cache::Unit::PlotList & kPlots, int range) const {
    /* XP2 assembly
    0x27fccf0: push   rbp
    0x27fccf1: push   r14
    0x27fccf3: push   rbx
    0x27fccf4: sub    rsp,0x10
    0x27fccf8: mov    r14d,edx
    0x27fccfb: mov    rbx,rsi
    0x27fccfe: call   1fa3f80 <GameCore::Cache::Unit::Archaeology::GetUnit() const@plt>
    0x27fcd03: lea    rbp,[rsp+0x8]
    0x27fcd08: mov    rdi,rbp
    0x27fcd0b: mov    rsi,rax
    0x27fcd0e: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27fcd13: mov    rdi,rbp
    0x27fcd16: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x27fcd1b: test   rax,rax
    0x27fcd1e: je     27fcd36
    0x27fcd20: mov    rdi,rax
    0x27fcd23: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x27fcd28: mov    rdi,rax
    0x27fcd2b: mov    rsi,rbx
    0x27fcd2e: mov    edx,r14d
    0x27fcd31: call   1f2d9f0 <GameCore::Unit::Archaeology::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const@plt>
    0x27fcd36: add    rsp,0x10
    0x27fcd3a: pop    rbx
    0x27fcd3b: pop    r14
    0x27fcd3d: pop    rbp
    0x27fcd3e: ret
    */
    xp2::unimplemented(0x27fccf0);
}

// Linux XP2 RVA 0x27fcd40
GameCore::Cache::Unit::Instance * Archaeology::GetUnit() const {
    return m_pkParent;
}

// XP2 pending 0x27fcd50
void Archaeology::GetAreaHighlightPlots(GameCore::Cache::Unit::PlotList & kPlots) const {
    /* XP2 assembly
    0x27fcd50: push   rbp
    0x27fcd51: push   r15
    0x27fcd53: push   r14
    0x27fcd55: push   r13
    0x27fcd57: push   r12
    0x27fcd59: push   rbx
    0x27fcd5a: sub    rsp,0x28
    0x27fcd5e: mov    QWORD PTR [rsp+0x8],rsi
    0x27fcd63: mov    QWORD PTR [rsp+0x10],rdi
    0x27fcd68: call   1fa3f80 <GameCore::Cache::Unit::Archaeology::GetUnit() const@plt>
    0x27fcd6d: test   rax,rax
    0x27fcd70: je     27fce37
    0x27fcd76: mov    rdi,QWORD PTR [rsp+0x8]
    0x27fcd7b: call   1e27bb0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::clear()@plt>
    0x27fcd80: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27fcd85: mov    r12,rax
    0x27fcd88: mov    rdi,QWORD PTR [rsp+0x10]
    0x27fcd8d: call   1fa3f80 <GameCore::Cache::Unit::Archaeology::GetUnit() const@plt>
    0x27fcd92: mov    rdi,rax
    0x27fcd95: call   1fb8948 <GameCore::Cache::Unit::Instance::GetMaxMoves() const@plt>
    0x27fcd9a: mov    ebp,eax
    0x27fcd9c: neg    eax
    0x27fcd9e: mov    DWORD PTR [rsp],eax
    0x27fcda1: cmp    ebp,eax
    0x27fcda3: jl     27fce37
    0x27fcda9: mov    eax,ebp
    0x27fcdab: not    eax
    0x27fcdad: mov    DWORD PTR [rsp+0x4],eax
    0x27fcdb1: lea    rbx,[rsp+0x20]
    0x27fcdb6: mov    eax,DWORD PTR [rsp]
    0x27fcdb9: mov    r14d,eax
    0x27fcdbc: nop    DWORD PTR [rax+0x0]
    0x27fcdc0: mov    r13d,DWORD PTR [rsp+0x4]
    0x27fcdc5: cmp    ebp,DWORD PTR [rsp]
    0x27fcdc8: jl     27fce2b
    0x27fcdca: nop    WORD PTR [rax+rax*1+0x0]
    0x27fcdd0: add    r13d,0x1
    0x27fcdd4: mov    rdi,QWORD PTR [rsp+0x10]
    0x27fcdd9: call   1fa3f80 <GameCore::Cache::Unit::Archaeology::GetUnit() const@plt>
    0x27fcdde: mov    rdi,rbx
    0x27fcde1: mov    rsi,rax
    0x27fcde4: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27fcde9: mov    rdi,r12
    0x27fcdec: mov    rsi,rbx
    0x27fcdef: mov    edx,r14d
    0x27fcdf2: mov    ecx,r13d
    0x27fcdf5: mov    r8d,ebp
    0x27fcdf8: call   1eec2c0 <GameCore::Cache::Map::Instance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int) const@plt>
    0x27fcdfd: test   rax,rax
    0x27fce00: je     27fce26
    0x27fce02: mov    rdi,rax
    0x27fce05: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x27fce0a: lea    r15,[rsp+0x18]
    0x27fce0f: mov    rdi,r15
    0x27fce12: mov    esi,eax
    0x27fce14: call   1f2f790 <GameCore::Unit::Movement::PlotEntry::PlotEntry(int)@plt>
    0x27fce19: mov    rdi,QWORD PTR [rsp+0x8]
    0x27fce1e: mov    rsi,r15
    0x27fce21: call   1e48a30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::push_back(GameCore::Unit::Movement::PlotEntry&&)@plt>
    0x27fce26: cmp    r13d,ebp
    0x27fce29: jl     27fcdd0
    0x27fce2b: lea    eax,[r14+0x1]
    0x27fce2f: cmp    r14d,ebp
    0x27fce32: mov    r14d,eax
    0x27fce35: jl     27fcdc0
    0x27fce37: add    rsp,0x28
    0x27fce3b: pop    rbx
    0x27fce3c: pop    r12
    0x27fce3e: pop    r13
    0x27fce40: pop    r14
    0x27fce42: pop    r15
    0x27fce44: pop    rbp
    0x27fce45: ret
    */
    xp2::unimplemented(0x27fcd50);
}

} // namespace GameCore::Cache::Unit
