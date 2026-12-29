#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CivilizationLevel.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_AllianceSharesSecretSociety.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerEraAtLeast.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Requirements/CivilizationLevel.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377b40
const char * CivilizationLevel::GetTypeName() { return "REQUIREMENT_CIVILIZATION_LEVEL"; }

// Linux XP2 RVA 0x2377b50
void CivilizationLevel::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2377b60
bool CivilizationLevel::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_OwnerCivLevelHash = GameCore::Utilities::MakeHash(
        args.GetStringValue("OwnerCivLevel", "").c_str());
    m_OpponentCivLevelHash = GameCore::Utilities::MakeHash(
        args.GetStringValue("OpponentCivLevel", "").c_str());
    return true;
}

// Linux XP2 RVA 0x2377c60
RequirementState CivilizationLevel::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!context || !subject) return RequirementState::NeverMet;
    const auto* owner = context->GetPlayer();
    const auto* opponent = subject->GetPlayer();
    if (m_OwnerCivLevelHash == -1 ||
        static_cast<int>(owner->GetLevel()) == m_OwnerCivLevelHash) {
        if (m_OpponentCivLevelHash == -1 ||
            static_cast<int>(opponent->GetLevel()) == m_OpponentCivLevelHash)
            return RequirementState::AlwaysMet;
    }
    return RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CivilizationLevel>> autoregCivilizationLevel;
}
