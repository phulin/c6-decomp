#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::Climate { struct ClimateEventUpdateData; }
namespace GameCore::Cache::Game::Climate { struct DroughtUpdateData; }
namespace GameCore::Cache::Game::Climate { struct StormUpdateData; }
namespace GameCore { class DroughtID; }
namespace GameCore::Game::Climate { class ClimateData; }
namespace GameCore { class StormID; }

#include "GameCore/Cache/Game/Climate/CarbonSequesteredUpdateData.hpp"
#include "GameCore/Cache/Game/Climate/ClimateDataModel.hpp"
#include "GameCore/Cache/Game/Climate/OneOffUpdateData.hpp"
#include "GameCore/Cache/Game/Climate/ResourceConsumedUpdateData.hpp"
#include "GameCore/Game/Climate/ClimateDataModel.hpp"

namespace GameCore::Cache::Game::Climate {

class ClimateDataHandler : public GameCore::Cache::Game::Climate::ClimateDataModel {
public:
    // XP2 declaration 0x2730b30
    ClimateDataHandler();
    GameCore::Game::Climate::ClimateData & EditValues();
    // XP2 declaration 0x272f130
    void Update(const GameCore::Game::Climate::ClimateData & kSource);
    // XP2 declaration 0x272f3b0
    void Update(const GameCore::Cache::Game::Climate::ClimateEventUpdateData & kSource);
    // XP2 declaration 0x272f540
    void Add(const GameCore::Cache::Game::Climate::ResourceConsumedUpdateData & kSource);
    // XP2 declaration 0x272f560
    void Add(const GameCore::Cache::Game::Climate::StormUpdateData & kSource);
    // XP2 declaration 0x272f5f0
    void Add(GameCore::Cache::Game::Climate::StormUpdateData & kSource);
    // XP2 declaration 0x272f680
    void Update(const GameCore::Cache::Game::Climate::StormUpdateData & kSource);
    // XP2 declaration 0x272f7c0
    void Update(GameCore::Cache::Game::Climate::StormUpdateData & kSource);
    // XP2 declaration 0x272f870
    void Add(const GameCore::Cache::Game::Climate::DroughtUpdateData & kSource);
    // XP2 declaration 0x272f900
    void Add(GameCore::Cache::Game::Climate::DroughtUpdateData & kSource);
    // XP2 declaration 0x272f990
    void Update(const GameCore::Cache::Game::Climate::DroughtUpdateData & kSource);
    // XP2 declaration 0x272fad0
    void Update(GameCore::Cache::Game::Climate::DroughtUpdateData & kSource);
    // XP2 declaration 0x272fb80
    void Add(const GameCore::Cache::Game::Climate::CarbonSequesteredUpdateData & kSource);
    // XP2 declaration 0x272fc10
    void Add(const GameCore::Cache::Game::Climate::OneOffUpdateData & kSource);
    // XP2 declaration 0x272fc40
    void Fill(GameCore::Cache::Game::Climate::ClimateEventUpdateData * pkBuffer) const;
    // XP2 declaration 0x272fcf0
    void Fill(GameCore::Cache::Game::Climate::ResourceConsumedUpdateData * pkBuffer) const;
    // XP2 declaration 0x272fd40
    void Fill(GameCore::Cache::Game::Climate::StormUpdateData * pkBuffer) const;
    // XP2 declaration 0x272fdd0
    void Fill(GameCore::Cache::Game::Climate::DroughtUpdateData * pkBuffer) const;
    // XP2 declaration 0x272fe60
    void Fill(GameCore::Cache::Game::Climate::CarbonSequesteredUpdateData * pkBuffer) const;
    // XP2 declaration 0x272feb0
    void Fill(GameCore::Cache::Game::Climate::OneOffUpdateData * pkBuffer) const;
protected:
    // XP2 declaration 0x272f730
    void RemoveActiveStorm(GameCore::StormID kID);
    // XP2 declaration 0x272fa40
    void RemoveActiveDrought(GameCore::DroughtID kID);
};

} // namespace GameCore::Cache::Game::Climate
