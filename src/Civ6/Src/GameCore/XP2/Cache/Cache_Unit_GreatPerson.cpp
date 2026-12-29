#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2803100
GreatPerson::GreatPerson(GameCore::Cache::Unit::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x28031e0
void GreatPerson::Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEntry, bool) {
    m_Variants = kEntry.m_kVariants;
}

// Linux XP2 RVA 0x2803210
int GreatPerson::GetActionCharges() const {
    return m_Variants.m_iActionCharges;
}

// Linux XP2 RVA 0x2803220
bool GreatPerson::HasPassiveEffect() const {
    return m_Variants.m_bHasPassiveEffect;
}

// Linux XP2 RVA 0x28032c0
GameCore::Cache::Unit::Instance * GreatPerson::GetUnit() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x2803430
bool GreatPerson::IsGreatPerson() const {
    return static_cast<int>(m_Variants.m_eIndividual) != -1 && static_cast<int>(m_Variants.m_eClass) != -1;
}

// Linux XP2 RVA 0x2803230
String::Basic GreatPerson::GetPassiveNameText() const {
    return m_Variants.m_sPassiveNameText;
}

// Linux XP2 RVA 0x2803250
String::Basic GreatPerson::GetPassiveEffectText() const {
    return m_Variants.m_sPassiveEffectText;
}

// Linux XP2 RVA 0x2803270
void GreatPerson::GetActivationPlots(PlotList& kPlots, int range) const {
    if (const auto* unit = GameCore::Unit::CManager::GetUnit(GetUnit()->GetComponentID())) unit->GetGreatPerson().GetActivationPlots(kPlots, range);
}

// Linux XP2 RVA 0x28032d0
void GreatPerson::GetAreaHighlightPlots(PlotList& kPlots) const {
    const auto* individual = GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(GetIndividual()));
    const auto* unit = GetUnit();
    if (individual && unit && individual->GetAreaHighlightRadius().IsValid()) {
        kPlots.clear();
        const int radius = individual->GetAreaHighlightRadius().Get();
        const auto& map = Context::GetMap();
        for (int dx = -radius; dx <= radius; ++dx) {
            for (int dy = -radius; dy <= radius; ++dy) {
                if (const auto* plot = map.GetPlotFromDeltaWithRangeCheck(GetUnit()->GetLocation(), dx, dy, radius))
                    kPlots.push_back(GameCore::Unit::Movement::PlotEntry(plot->GetIndex()));
            }
        }
    }
}

// Linux XP2 RVA 0x2803110
void GreatPerson::Initialize(const GameCore::Unit::GreatPerson* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x2803120
void GreatPerson::Update(const GameCore::Unit::GreatPerson* pkSource, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::UnitGreatPerson::Reflection::Variants1 kVariants;
        Fill(pkSource, &kVariants);
    }
    Fill(pkSource, &m_Variants);
}

// Linux XP2 RVA 0x2803180
void GreatPerson::Fill(const GameCore::Unit::GreatPerson* pkSource, GameCore::UnitGreatPerson::Reflection::Variants1* pkBuffer) {
    pkBuffer->m_eIndividual = pkSource->GetIndividual();
    pkBuffer->m_eClass = pkSource->GetClass();
    pkBuffer->m_iActionCharges = pkSource->GetActionCharges();
    pkBuffer->m_bHasPassiveEffect = pkSource->HasPassiveEffect();
    pkSource->GetPassiveNameText(pkBuffer->m_sPassiveNameText);
    pkSource->GetPassiveEffectText(pkBuffer->m_sPassiveEffectText);
}

} // namespace GameCore::Cache::Unit

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"

#ifndef _MSC_VER
namespace GameCore::Cache::Unit {

GameCore::GreatPersonIndividualTypes GreatPerson::GetIndividual() const {
    return m_Variants.m_eIndividual;
}

GameCore::GreatPersonClassTypes GreatPerson::GetClass() const {
    return m_Variants.m_eClass;
}

} // namespace GameCore::Cache::Unit
#endif

#ifdef _MSC_VER
namespace GameCore::Cache::Unit {

GameCore::GreatPersonIndividualTypes GreatPerson::GetIndividual() const {
    return m_Variants.m_eIndividual;
}

GameCore::GreatPersonClassTypes GreatPerson::GetClass() const {
    return m_Variants.m_eClass;
}

} // namespace GameCore::Cache::Unit
#endif
