#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantPlayerSpecificTechBoostGreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236bf90
const char * GrantPlayerSpecificTechBoostGreatPerson::GetTypeName() { return "EFFECT_GRANT_PLAYER_SPECIFIC_TECH_BOOST_GREAT_PERSON"; }

// Linux XP2 RVA 0x236bfa0
void GrantPlayerSpecificTechBoostGreatPerson::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236bfb0
bool GrantPlayerSpecificTechBoostGreatPerson::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_TechType = GameCore::TechTypes(
        args.GetDefinitionIndex("TechType", GameCore::Definitions::GetTechnologyDefinitions(), -1));
    m_bGrantTechIfBoosted = args.GetBooleanValue("GrantTechIfBoosted", false);
    m_Owner = parameters.Owner;
    return true;
}

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x236c0a0
void GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x236c0b0
void GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x236c0c0
void GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x236c0d0
void GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x236c0e0
bool GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson::Apply(
    const GameEffects::ModifierObjectReference & object, int) {
    auto * playerInterface = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    if (!playerInterface) return false;

    auto * player = playerInterface->EditPlayer();
    if (m_bGrantTechIfBoosted && player->EditTechs().HasBoostBeenTriggered(m_TechType)) {
        if (!player->EditTechs().HasTech(m_TechType)) {
            player->EditTechs().SetResearchProgress(
                m_TechType, GameCore::FixedPoint(player->EditTechs().GetResearchCost(m_TechType)));
        }
    } else {
        player->EditTechs().TriggerBoost(m_TechType, GameCore::BOOST_SOURCE_GREAT_PERSON);
    }
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236c1a0
bool GrantPlayerSpecificTechBoostGreatPerson::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x236c1b0
bool GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236c1c0
void GrantPlayerSpecificTechBoostGreatPerson::PushTextArguments(LocalizedString&, int, ModifierObjectReference) const {}

// Linux XP2 RVA 0x236c1d0
bool GrantPlayerSpecificTechBoostGreatPerson::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const { return false; }

// Linux XP2 RVA 0x236c1e0
bool GrantPlayerSpecificTechBoostGreatPerson::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>> autoregGrantPlayerSpecificTechBoostGreatPerson;

} // namespace
