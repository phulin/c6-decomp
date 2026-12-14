#include "GameCore/AI/TacticalUnit.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21a3520
TacticalUnit::TacticalUnit()
    : m_iID(0), m_iAuxData(0), m_iMovesToTarget(-1), m_intermediateLocation(PlotCoord::Default()),
      m_pTarget(nullptr), m_unitType{-1}, m_expectedTargetDamage(0), m_expectedSelfDamage(0) {}

// Linux XP2 RVA 0x21a3560
void TacticalUnit::SetID(int iID) { this->m_iID = iID; }

// Linux XP2 RVA 0x21a3570
void TacticalUnit::SetUnitType(GameCore::UnitTypes type) { this->m_unitType = type; }

// Linux XP2 RVA 0x21a3580
void TacticalUnit::SetAuxIntData(int iAuxData) { this->m_iAuxData = iAuxData; }

// Linux XP2 RVA 0x21a3600
void TacticalUnit::SetTarget(const GameCore::Map::Plot::Instance * pPlot) { this->m_pTarget = pPlot; }

// Linux XP2 RVA 0x21a3690
GameCore::UnitTypes TacticalUnit::GetUnitType() const { return m_unitType; }

// Linux XP2 RVA 0x21a36a0
int TacticalUnit::GetID() const { return m_iID; }

// XP2 pending 0x21a36d0
void TacticalUnit::SetIntermediateLocation(const GameCore::PlotCoord & loc) {
    /* XP2 assembly
    0x21a36d0: mov    rax,QWORD PTR [rsi]
    0x21a36d3: mov    QWORD PTR [rdi+0xc],rax
    0x21a36d7: ret
    */
    xp2::unimplemented(0x21a36d0);
}

// Linux XP2 RVA 0x21a3930
int TacticalUnit::GetExpectedSelfDamage() const { return m_expectedSelfDamage; }

// Linux XP2 RVA 0x21a3940
int TacticalUnit::GetExpectedTargetDamage() const { return m_expectedTargetDamage; }

// Linux XP2 RVA 0x21a3990
TacticalUnit::TacticalUnit(const TacticalUnit&) = default;

// XP2 pending 0x21a3a10
const GameCore::PlotCoord & TacticalUnit::GetIntermediateLocation() const {
    /* XP2 assembly
    0x21a3a10: lea    rax,[rdi+0xc]
    0x21a3a14: ret
    */
    xp2::unimplemented(0x21a3a10);
}

// Linux XP2 RVA 0x21a3a20
const GameCore::Map::Plot::Instance * TacticalUnit::GetTarget() const { return m_pTarget; }

// Linux XP2 RVA 0x21a3a60
int TacticalUnit::GetAuxIntData() const { return m_iAuxData; }

// Linux XP2 RVA 0x21a3bb0
void TacticalUnit::SetMovesToTarget(int iMoves) { this->m_iMovesToTarget = iMoves; }

// XP2 pending 0x21a3c10
void TacticalUnit::SetExpectedTargetDamage(int damage) {
    /* XP2 assembly
    0x21a3c10: mov    DWORD PTR [rdi+0x24],esi
    0x21a3c13: ret
    */
    xp2::unimplemented(0x21a3c10);
}

// XP2 pending 0x21a3c20
void TacticalUnit::SetExpectedSelfDamage(int damage) {
    /* XP2 assembly
    0x21a3c20: mov    DWORD PTR [rdi+0x28],esi
    0x21a3c23: ret
    */
    xp2::unimplemented(0x21a3c20);
}

// Linux XP2 RVA 0x21a68d0
TacticalUnit::TacticalUnit(TacticalUnit&&) = default;

// Linux XP2 RVA 0x21a6d10
bool TacticalUnit::operator<(const TacticalUnit& unit) const {
    return GetMovesToTarget() < unit.GetMovesToTarget();
}

// Linux XP2 RVA 0x21a6d40
int TacticalUnit::GetMovesToTarget() const { return m_iMovesToTarget; }

} // namespace GameCore::AI
