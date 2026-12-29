#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/WorldBuilder/Unit/Serializer.cpp.h"

namespace GameCore::WorldBuilder::Unit {

// Linux XP2 RVA 0x2d746c0
bool Serializer::Read(IDatabasePtr pkDatabase) {
    auto& players = GameCore::Player::Manager::GetInstance();
    players.Initialize();
    const auto& map = GameCore::Map::GetInstance();
    Database::QueryPtr pQuery(pkDatabase->Query("SELECT ID, UnitType, Owner, Plot from Units order by ID", -1));
    while (pQuery->Step()) {
        const int id = pQuery->GetInt(0);
        static_cast<void>(id);
        const UnitTypes type = Types::GetIndex(static_cast<UnitTypes>(Utilities::MakeHash(pQuery->GetText(1))));
        if (type == UnitTypes(-1)) continue;
        const PlayerTypes owner = Player::Serializer::SerializedIDToPlayerID(pQuery->GetInt(2));
        if (!players.IsValid(owner)) continue;
        auto& player = players.GetPlayer(owner);
        const int index = pQuery->GetInt(3);
        const auto location = map.GetPlotXY(index);
        if (!location.IsValid()) continue;
        GameCore::Unit::InitializationParameters parameters;
        parameters.m_eUnitTypeHash = static_cast<uint>(type);
        if (auto* unit = player.EditUnits().Create(parameters)) {
            const auto result = GameCore::Unit::Placement::Set(unit, location, true, false);
            if (result != 1)
                player.EditUnits().Destroy(unit);
        }
    }
    return true;
}

// Linux XP2 RVA 0x2d74870
bool Serializer::GetRemappingList(IDatabasePtr, Player::Remapping::RemapList&) {
    return true;
}

} // namespace GameCore::WorldBuilder::Unit
