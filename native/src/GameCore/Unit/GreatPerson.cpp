#include "GameCore/ParentPtr.inl"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x2803530
int GameCore::Unit::GreatPerson::GetActionCharges() const {
    return m_iActionCharges;
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x203b890
bool GreatPerson::IsGreatPerson() const {
    return m_eIndividual != GreatPersonIndividualTypes(-1) && m_eClass != GreatPersonClassTypes(-1);
}

// Linux XP2 RVA 0x2429d50
GameCore::GreatPersonClassTypes GreatPerson::GetClass() const { return m_eClass; }

// Linux XP2 RVA 0x242a2f0
GameCore::GreatPersonIndividualTypes GreatPerson::GetIndividual() const { return m_eIndividual; }

// Linux XP2 RVA 0x2c19550
GreatPerson::GreatPerson()
    : m_pUnit(nullptr), m_eIndividual(GreatPersonIndividualTypes(-1)),
      m_eClass(GreatPersonClassTypes(-1)), m_iActionCharges(0) {}

// Linux XP2 RVA 0x2c19570
void GreatPerson::Reset() {
    m_eIndividual = GreatPersonIndividualTypes(-1);
    m_eClass = GreatPersonClassTypes(-1);
    m_iActionCharges = 0;
}

// Linux XP2 RVA 0x2c19580
void GreatPerson::Initialize(GameCore::Unit::Instance * unit) {
    m_pUnit = unit;
    Reset();
}

// Linux XP2 RVA 0x2c195c0
void GreatPerson::ChangeActionCharges(int iChange) {
    if (m_iActionCharges + iChange < 0) return;
    m_iActionCharges += iChange;
    Reporting::Event::Send(Reporting::Event::Type(0x9c3482f5u), m_pUnit->GetComponentID());
}

// Linux XP2 RVA 0x2c19790
void GreatPerson::Set(GreatPersonIndividualTypes eIndividual, GreatPersonClassTypes eClass, int iActionCharges) {
    m_eIndividual = eIndividual;
    m_eClass = eClass;
    m_iActionCharges = iActionCharges;
    Reporting::Event::Send(Reporting::Event::Type(0x9c3482f5u), m_pUnit->GetComponentID());
}

} // namespace GameCore::Unit
