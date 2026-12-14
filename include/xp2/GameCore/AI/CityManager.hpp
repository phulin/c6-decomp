#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class CityManager {
public:
    // XP2 declaration 0x1fcf530
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x1fcf5a0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x1fcf640
    CityManager(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x1fcf700
    ~CityManager();
    // XP2 declaration 0x1fcfe00
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x1fcfe90
    void Uninitialize();
    // XP2 declaration 0x1fcff20
    GameCore::AI::CityBuild * Create();
    // XP2 declaration 0x1fcff70
    GameCore::AI::CityBuild * Find(GameCore::IDType id);
    // XP2 declaration 0x1fcff80
    void Destroy(GameCore::AI::CityBuild * ai);
    // XP2 declaration 0x1fd0030
    // DWARF: static FAutoArchive * CreateCityBuildAi(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static xp2::Type<"FAutoArchive"> * CreateCityBuildAi(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x1fd00c0
    // DWARF: static bool DestroyCityBuildAi(FAutoArchiveHeader & destroyArchive);
    static bool DestroyCityBuildAi(xp2::Type<"FAutoArchiveHeader"> & destroyArchive);
    // XP2 declaration 0x1fd0700
    bool IsInitialized() const;
private:
    GameCore::Player::Instance * m_pkPlayer;  // 0x0
    GameCore::AI::InitializationState m_eState;  // 0x8
    xp2::Type<"GameCore::Message::Handle"> m_startTurnSignal;  // 0x10
    xp2::Type<"GameCore::Message::Handle"> m_offTurnSignal;  // 0x20
    xp2::Type<"GameCore::Message::Handle"> m_turnActivatedSignal;  // 0x30
    xp2::Type<"GameCore::Message::Handle"> m_turnSignal;  // 0x40
    xp2::Type<"GameCore::Message::Handle"> m_turnDeactivatedSignal;  // 0x50
    xp2::Type<"RecycledIDContainer<GameCore::AI::CityBuild, 8, 16>"> m_cityAis;  // 0x60
    bool m_cityYieldsCalculated;  // 0xa8
};

} // namespace xp2::GameCore::AI
