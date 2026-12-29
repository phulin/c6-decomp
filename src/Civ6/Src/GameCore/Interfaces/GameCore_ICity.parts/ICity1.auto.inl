#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICity.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_City_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_City_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildQueue.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildings.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityCitizens.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityCulture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityDistricts.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityGold.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityGrowth.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityPower.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityReligion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICity1::GetInterfaceId() {
    static const ::Types::GUID id = {0x3036f817, 0x61d4, 0x46b3,
            {0x98, 0xd9, 0x6b, 0x27, 0xef, 0x3f, 0x65, 0xfe}};
    return id;
}
}
