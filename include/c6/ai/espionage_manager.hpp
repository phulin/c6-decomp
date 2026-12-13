#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::EspionageManager
namespace GameCore::AI {
class EspionageManager {
public:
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
    // XP2 declaration 0x20b9bd0
    void OnPlayerIntroduced(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x20b9420
    AutoVariableString toString() const;
    // XP2 declaration 0x20b9be0
    static FAutoArchive * CreateMajorCivEspionage(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x20b9c70
    static bool DestroyMajorCivEspionage(FAutoArchiveHeader & destroyArchive);
private:
    // No separate body
    EspionageManager(const GameCore::AI::EspionageManager &);
    // No separate body
    GameCore::AI::EspionageManager & operator=(const GameCore::AI::EspionageManager &);
    // XP2 declaration 0x20b99e0
    GameCore::AI::Espionage & AddEspionageAi(GameCore::PlayerTypes player);
    // XP2 declaration 0x20b9b60
    void RemoveEspionageAi(GameCore::PlayerTypes player);
    using EspionagePtr = std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >;
    using EspionageArray = eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>;
    GameCore::AI::EspionageManager::EspionageArray m_aPlayerEspionage;  // offset 0x0
};
}
#endif // XP2 scaffold
