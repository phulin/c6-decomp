#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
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

#include "Reconstruction/inc/AutoVariableBodies.hpp"
