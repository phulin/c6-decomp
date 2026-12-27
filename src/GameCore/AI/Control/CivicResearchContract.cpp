#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "FixedPointT.inl"
#include "Serialization/FieldStreams.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/Player/Culture.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "au/GameCore/AI/Control/CivicResearchContract.cpp.h"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200c9d0
CivicResearchContract::CivicResearchContract()
    : m_goalCivic("m_goalCivic", m_syncArchive, static_cast<CivicTypes>(-1), false),
      m_nextCivic("m_nextCivic", m_syncArchive, static_cast<CivicTypes>(-1), false) {}

} // namespace GameCore::AI::Control



namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200cac0
Handle CivicResearchContract::Initialize(CivicTypes goalCivic, int priority, int presentValue, PlayerTypes owner) {
    if (goalCivic == static_cast<CivicTypes>(-1)) SetStatus(decltype(GetProgress())::CP_INVALID);
    m_goalCivic = goalCivic;
    SetPresentValue(FixedPoint{presentValue});
    return InitializeBase(owner, UINT32_MAX, priority);
}

// Linux XP2 RVA 0x200cb50
bool CivicResearchContract::Execute(CultureAi& controller) {
    controller.IncreasePriority(m_goalCivic.get(), GetPresentValue());
    return true;
}

// Linux XP2 RVA 0x200cb90
bool CivicResearchContract::Update(const CultureAi& controller) {
    const auto& culture = controller.GetCulture();
    if (m_goalCivic == static_cast<CivicTypes>(-1)) return false;
    if (culture.HasCivic(m_goalCivic.get())) {
        SetStatus(decltype(GetProgress())::CP_COMPLETED);
    } else if (culture.IsProgressingCivic(m_goalCivic.get())) {
        m_nextCivic = m_goalCivic.get();
        SetStatus(decltype(GetProgress())::CP_IN_PROGRESS);
    }
    return true;
}

// Linux XP2 RVA 0x200cc30
bool CivicResearchContract::Validate(const CultureAi& controller) const {
    return m_goalCivic != static_cast<CivicTypes>(-1) && !controller.GetCulture().HasCivic(m_goalCivic.get()) &&
           GetProgress() != decltype(GetProgress())::CP_COMPLETED;
}

// Linux XP2 RVA 0x200cc90
void CivicResearchContract::Read(Serialization::IStream& stream) {
    Contract::Read(stream);
    unsigned version;
    stream >> version;
    m_goalCivic = CivicTypes(Serialization::ReadHashToIndex(stream, Definitions::GetCivicDefinitions()));
    m_nextCivic = CivicTypes(Serialization::ReadHashToIndex(stream, Definitions::GetCivicDefinitions()));
}

// Linux XP2 RVA 0x200cd10
void CivicResearchContract::Write(Serialization::OStream& stream) const {
    Contract::Write(stream);
    stream << 1u;
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_goalCivic.get()), Definitions::GetCivicDefinitions());
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_nextCivic.get()), Definitions::GetCivicDefinitions());
}

} // namespace GameCore::AI::Control

#include "AutoVariableBodies.hpp"
