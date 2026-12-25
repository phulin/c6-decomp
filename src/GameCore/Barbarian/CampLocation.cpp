#include "AutoVariableString.hpp"
#include "GameCore/Barbarian/CampLocation.hpp"

// Linux XP2 RVA 0x2831cf0
void GameCore::Barbarian::CampLocation::SetPlotIndex(int value) { this->m_iPlotIndex = value; }

// Linux XP2 RVA 0x2831ce0
int GameCore::Barbarian::CampLocation::GetPlotIndex() const { return m_iPlotIndex; }

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x2832ce0
CampLocation::CampLocation() : m_iPlotIndex(-1) {}

// XP2 expands these copies wherever it uses them.
CampLocation::CampLocation(const CampLocation& rhs) : m_iPlotIndex(rhs.m_iPlotIndex) {}
CampLocation::CampLocation(CampLocation&& rhs) : m_iPlotIndex(rhs.m_iPlotIndex) {}

// Linux XP2 RVA 0x28337f0
CampLocation& CampLocation::operator=(const CampLocation&) = default;

// Linux XP2 RVA 0x2839610
CampLocation& CampLocation::operator=(CampLocation&&) = default;

// Linux XP2 RVA 0x2833270
AutoVariableString CampLocation::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iPlotIndex=%i", m_iPlotIndex);
    return text;
}

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x28316d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Barbarian::CampLocation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
