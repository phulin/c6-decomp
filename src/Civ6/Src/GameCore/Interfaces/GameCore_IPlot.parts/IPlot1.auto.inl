#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlot.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IFeatureLayout.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapFeature.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapImprovement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlot1::GetInterfaceId() {
    static const ::Types::GUID id = {0x06d84d33, 0x1fec, 0x4d90,
            {0x8f, 0x51, 0xde, 0xca, 0xbc, 0x4b, 0x67, 0xf8}};
    return id;
}
}
