#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AddExpendedGreatPersonTiles.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AddExpendedGreatPersonTiles.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2343d70
const char * AddExpendedGreatPersonTiles::GetTypeName() { return "EFFECT_ADD_EXPENDED_GREAT_PERSON_TILES"; }

// Linux XP2 RVA 0x2343d80
void AddExpendedGreatPersonTiles::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2343d90
bool AddExpendedGreatPersonTiles::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2343e10
bool AddExpendedGreatPersonTiles::Apply(GameEffects::CityReference object) {
    object->EditCulture().ChangeExpendedGreatPersonTiles(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2343e30
bool AddExpendedGreatPersonTiles::Remove(GameEffects::CityReference object) {
    object->EditCulture().ChangeExpendedGreatPersonTiles(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles>> autoregAddExpendedGreatPersonTiles;
}
