#pragma once

#include "c6/auto_archive.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class EspionageManager {
public:
    // XP2 declaration 0x20b9420
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x20b9440
    EspionageManager();
    // XP2 declaration 0x20b9450
    ~EspionageManager();
    // XP2 declaration 0x20b9460
    EspionageManager(GameCore::AI::EspionageManager && rhs);
    // XP2 declaration 0x20b94a0
    GameCore::AI::EspionageManager & operator=(GameCore::AI::EspionageManager && rhs);
    // XP2 declaration 0x20b9500
    void Initialize();
    // XP2 declaration 0x20b98c0
    void Destroy();
    // XP2 declaration 0x20b9900
    GameCore::AI::Espionage & GetEspionageAi(GameCore::PlayerTypes player);
    // XP2 declaration 0x20b9970
    const GameCore::AI::Espionage & GetEspionageAi(GameCore::PlayerTypes player) const;
private:
    // XP2 declaration 0x20b99e0
    GameCore::AI::Espionage & AddEspionageAi(GameCore::PlayerTypes player);
    // XP2 declaration 0x20b9b60
    void RemoveEspionageAi(GameCore::PlayerTypes player);
public:
    // XP2 declaration 0x20b9bd0
    void OnPlayerIntroduced(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x20b9be0
    // DWARF: static FAutoArchive * CreateMajorCivEspionage(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static ::c6::FAutoArchive * CreateMajorCivEspionage(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x20b9c70
    // DWARF: static bool DestroyMajorCivEspionage(FAutoArchiveHeader & destroyArchive);
    static bool DestroyMajorCivEspionage(xp2::Type<"FAutoArchiveHeader"> & destroyArchive);
private:
    xp2::Type<"GameCore::AI::EspionageManager::EspionageArray"> m_aPlayerEspionage;  // 0x0
};

} // namespace GameCore::AI
