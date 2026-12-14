#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game::Climate {

// Native base: public GameCore::Cache::Game::Climate::ClimateDataModel
class ClimateDataHandler {
public:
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
protected:
    // XP2 declaration 0x272f730
    void RemoveActiveStorm(GameCore::StormID kID);
public:
    // XP2 declaration 0x272f7c0
    void Update(GameCore::Cache::Game::Climate::StormUpdateData & kSource);
    // XP2 declaration 0x272f870
    void Add(const GameCore::Cache::Game::Climate::DroughtUpdateData & kSource);
    // XP2 declaration 0x272f900
    void Add(GameCore::Cache::Game::Climate::DroughtUpdateData & kSource);
    // XP2 declaration 0x272f990
    void Update(const GameCore::Cache::Game::Climate::DroughtUpdateData & kSource);
protected:
    // XP2 declaration 0x272fa40
    void RemoveActiveDrought(GameCore::DroughtID kID);
public:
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
    // XP2 declaration 0x2730b30
    ClimateDataHandler();
    // XP2 declaration 0x2730c20
    // XP2 declaration 0x273a870
    ~ClimateDataHandler();
};

} // namespace xp2::GameCore::Cache::Game::Climate
