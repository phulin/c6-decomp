#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Alliance.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8dd0
void Alliance::SetAllianceType(const char * allianceType) {
    if (allianceType) {
        m_AllianceType = allianceType;
        m_AllianceTypeHash = GameCore::Utilities::MakeHash(allianceType);
    } else {
        m_AllianceType.Clear();
        m_AllianceTypeHash = 0;
    }
}

} // namespace GameCore::Definition
