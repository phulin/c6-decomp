#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Values.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d67170
bool PlotFeatureHandler::Validate(const GameCore::Player::ComponentID&, uint) { return true; }

// Linux XP2 RVA 0x2d67180
bool PlotFeatureHandler::SetOriginal(const GameCore::Player::ComponentID& kID, ValueEntry& kEntry) {
    const auto* plot = GameCore::Map::GetInstance().GetPlot(kID.GetID());
    if (plot) {
        const auto& properties = plot->GetFeature().GetProperties();
        const uint key = properties.GetManager()->CreateKey(kEntry.GetName());
        if (const Data::TypedVariant* value = properties.FindVariant(key)) kEntry.SetValue(Data::TypedVariant(*value));
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d67250
bool PlotFeatureHandler::SetTarget(const GameCore::Player::ComponentID& kID, const ValueEntry& kEntry) {
    auto* plot = GameCore::Map::EditInstance().EditPlot(kID.GetID());
    if (plot) {
        auto& properties = plot->EditFeature().EditProperties();
        const uint key = properties.GetManager()->RegisterKey(kEntry.GetName());
        properties.SetVariant(key, kEntry.GetValue());
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::Map
