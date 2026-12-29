#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AddPlayerProjectAvailability.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AddPlayerProjectAvailability.cpp.h"

// Linux XP2 RVA 0x2344150
bool GameEffects::Effects::AddPlayerProjectAvailability::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344080
const char * AddPlayerProjectAvailability::GetTypeName() { return "EFFECT_ADD_PLAYER_PROJECT_AVAILABILITY"; }

// Linux XP2 RVA 0x2344090
void AddPlayerProjectAvailability::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23440a0
bool AddPlayerProjectAvailability::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_ProjectType = GameCore::ProjectTypes(
        args.GetDefinitionIndex("ProjectType", GameCore::Definitions::GetProjectDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2344110
bool AddPlayerProjectAvailability::Apply(GameEffects::PlayerReference object) {
    object->AddSpecialAllowedProject(m_ProjectType);
    return true;
}

// Linux XP2 RVA 0x2344130
bool AddPlayerProjectAvailability::Remove(GameEffects::PlayerReference object) {
    object->RemoveSpecialAllowedProject(m_ProjectType);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability>> autoregAddPlayerProjectAvailability;
}
