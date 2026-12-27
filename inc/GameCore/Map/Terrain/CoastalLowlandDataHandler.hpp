#pragma once

#include "Libraries.hpp"

class FAutoArchive;
namespace GameCore::City { class Instance; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Terrain { class CoastalLowland; }
namespace GameCore::Player { class CityID; }

#include "GameCore/CoastalLowlandTypes.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandList.hpp"
#include "GameCore/RandomEventTypes.hpp"

namespace GameCore::Map::Terrain {

class CoastalLowlandDataHandler : public GameCore::Map::Terrain::CoastalLowlandDataModel {
    using HandlerParentType = GameCore::Map::Instance;
public:
    // XP2 declaration 0x2df1f50
    const GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & GetParent() const;
    // XP2 declaration 0x2df1f70
    GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & EditParent();
    // XP2 declaration 0x2df22f0
    CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive);
    // XP2 declaration 0x2dee2b0
    void AddCoastalLowland(int iPlotIndex, GameCore::CoastalLowlandTypes eLowlandType);
    // XP2 declaration 0x2dee610
    GameCore::Map::Terrain::CoastalLowland * EditCoastalLowLand(int iPlotIndex);
    // XP2 declaration 0x2dee660
    void SetFlooded(int iPlotIndex, bool bNewValue);
    // XP2 declaration 0x2dee980
    void SetProtected(int iPlotIndex, bool bNewValue);
    // XP2 declaration 0x2deead0
    void FloodCoast(GameCore::CoastalLowlandTypes eLowlandType, GameCore::RandomEventTypes eEvent);
    // XP2 declaration 0x2def3f0
    void SubmergeCoast(GameCore::CoastalLowlandTypes eLowlandType, GameCore::RandomEventTypes eEvent);
    // XP2 declaration 0x2defd80
    void ClearCoastalFlooding(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2defe80
    void ClearCoastalFlooding(const GameCore::Player::CityID kCityID);
    // XP2 declaration 0x2df2660
    GameCore::Map::Terrain::CoastalLowlandList & EditList();
protected:
    // XP2 declaration 0x2def300
    void FloodTile(int iPlotIndex);
    // XP2 declaration 0x2def840
    void SubmergeTile(int iPlotIndex);
    // XP2 declaration 0x2dee7f0
    void SetSubmerged(int iPlotIndex, bool bNewValue);
};

} // namespace GameCore::Map::Terrain
