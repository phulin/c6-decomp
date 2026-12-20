#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/Player/Culture.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200c9d0
CivicResearchContract::CivicResearchContract()
    : m_goalCivic("m_goalCivic", m_syncArchive, CivicTypes{-1}),
      m_nextCivic("m_nextCivic", m_syncArchive, CivicTypes{-1}) {}

} // namespace GameCore::AI::Control

// Linux XP2 RVA 0x26d16a0
GameCore::CivicTypes GameCore::AI::Control::CivicResearchContract::GetCivic() const { return m_goalCivic.get(); }
