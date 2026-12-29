#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IBarbarians.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityBuildQueue.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityCitizens.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDeal.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDealItem.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDistrict.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IFreeCities.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGame.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameDiplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameEffects.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IGameEras.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IFalloutManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameGreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameReligion.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapArea.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapFeature.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerCities.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerConfiguration.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerCulture.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerDiplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerStats.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerTechs.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerTrade.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerTreasury.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerUnits.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerVisibility.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ITradeManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitAbility.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitExperience.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitGreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IUnitRockBand.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICity.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDeal.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDealItem.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDistrict.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IFreeCities.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitAbility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitExperience.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitGreatPerson.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce65a0
void IUnitRockBand::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetLevel, 0, "lGetLevel", 0);
    lua_setfield(L, t, "GetLevel");
    hks_pushnamedcclosure(L, lGetAlbumSales, 0, "lGetAlbumSales", 0);
    lua_setfield(L, t, "GetAlbumSales");
    hks_pushnamedcclosure(L, lIsMaxLevel, 0, "lIsMaxLevel", 0);
    lua_setfield(L, t, "IsMaxLevel");
    hks_pushnamedcclosure(L, lIsMaxPromotions, 0, "lIsMaxPromotions", 0);
    lua_setfield(L, t, "IsMaxPromotions");
}

// Linux XP2 RVA 0x2ce6660
void IUnitRockBand::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
