#include "GameEffects/Requirements/CivilizationLevel.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/AllianceSharesSecretSociety.hpp"
#include "GameEffects/Requirements/PlayerEraAtLeast.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CivilizationLevel.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CivilizationLevel>> autoregCivilizationLevel;
}
