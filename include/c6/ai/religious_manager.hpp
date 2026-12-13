#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::ReligiousManager
namespace GameCore::AI {
class ReligiousManager {
public:
    // XP2 declaration 0x2182a40
    ReligiousManager();
    // XP2 declaration 0x2182a50
    ~ReligiousManager();
    // XP2 declaration 0x2182a60
    ReligiousManager(GameCore::AI::ReligiousManager && rhs);
    // XP2 declaration 0x2182aa0
    GameCore::AI::ReligiousManager & operator=(GameCore::AI::ReligiousManager && rhs);
    // XP2 declaration 0x2182b00
    void Initialize();
    // XP2 declaration 0x2182e80
    void Destroy();
    // XP2 declaration 0x2182ec0
    GameCore::AI::Religious & GetReligiousAi(GameCore::PlayerTypes player);
    // XP2 declaration 0x2182f30
    const GameCore::AI::Religious & GetReligiousAi(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2182fa0
    void OnPlayerIntroduced(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2182a20
    AutoVariableString toString() const;
    // XP2 declaration 0x2183190
    static FAutoArchive * CreateMajorCivReligious(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x2183220
    static bool DestroyMajorCivReligious(FAutoArchiveHeader & destroyArchive);
private:
    // No separate body
    ReligiousManager(const GameCore::AI::ReligiousManager &);
    // No separate body
    GameCore::AI::ReligiousManager & operator=(const GameCore::AI::ReligiousManager &);
    // XP2 declaration 0x2182fb0
    GameCore::AI::Religious & AddReligiousAi(GameCore::PlayerTypes player);
    // XP2 declaration 0x2183120
    void RemoveReligiousAi(GameCore::PlayerTypes player);
    using ReligiousPtr = std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >;
    using ReligiousArray = eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>;
    GameCore::AI::ReligiousManager::ReligiousArray m_aPlayerReligious;  // offset 0x0
};
}
#endif // XP2 scaffold
