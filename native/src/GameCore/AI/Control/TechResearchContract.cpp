#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "Serialization/FieldStreams.inl"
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

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200c740
bool TechResearchContract::Validate(const Research& controller) const {
    return m_goalTech != TechTypes{-1} && !controller.HasTech(m_goalTech.get()) &&
           GetProgress() != decltype(GetProgress())::CP_COMPLETED;
}

// Linux XP2 RVA 0x200c860
void TechResearchContract::Read(Serialization::IStream& stream) {
    Contract::Read(stream);
    unsigned version;
    stream >> version;
    m_goalTech = TechTypes(Serialization::ReadHashToIndexVersioned(
        stream, Definitions::GetTechnologyDefinitions(), version, 2, -1));
    m_nextTech = TechTypes(Serialization::ReadHashToIndexVersioned(
        stream, Definitions::GetTechnologyDefinitions(), version, 2, -1));
    if (version == 1) stream >> m_goalTech >> m_nextTech;
    stream >> m_bestController;
}

// Linux XP2 RVA 0x200c950
void TechResearchContract::Write(Serialization::OStream& stream) const {
    Contract::Write(stream);
    stream << 2u;
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_goalTech.get()), Definitions::GetTechnologyDefinitions());
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_nextTech.get()), Definitions::GetTechnologyDefinitions());
    stream << m_bestController;
}

} // namespace GameCore::AI::Control
