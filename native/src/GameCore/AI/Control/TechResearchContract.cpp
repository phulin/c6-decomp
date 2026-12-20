#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/Player/Techs.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200c310
TechResearchContract::TechResearchContract()
    : m_goalTech("m_goalTech", m_syncArchive, TechTypes{-1}),
      m_nextTech("m_nextTech", m_syncArchive, TechTypes{-1}),
      m_bestController("m_bestController", m_syncArchive, UINT32_MAX) {}

// Linux XP2 RVA 0x200c460
GameCore::AI::Control::Handle TechResearchContract::Initialize(GameCore::TechTypes goalTech, int priority, int presentValue, GameCore::PlayerTypes owner) {
    m_goalTech.edit() = goalTech;
    SetPresentValue(FixedPoint{presentValue});
    return InitializeBase(owner, UINT32_MAX, priority);
}

} // namespace GameCore::AI::Control

// Linux XP2 RVA 0x26d1680
GameCore::TechTypes GameCore::AI::Control::TechResearchContract::GetTech() const { return m_goalTech.get(); }
