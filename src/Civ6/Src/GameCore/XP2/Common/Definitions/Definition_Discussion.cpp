#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Discussion.cpp.h"

// Linux XP2 RVA 0x27ba890
uint32 GameCore::Definition::Discussion::GetProposalTypeHash() const {
    return m_ProposalTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f4610
void Discussion::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Clear();
        m_EmergencyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x27ba8d0
const char * Discussion::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition
