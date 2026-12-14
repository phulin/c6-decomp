#pragma once

#include "FAutoArchive.hpp"
#include <EASTL/vector.h>
#include <memory>
#include "XP2/Types.hpp"

namespace GameCore::AI {

class ReligiousManager {
    using ReligiousArray = eastl::vector<std::unique_ptr<Religious>>;
public:
    // XP2 declaration 0x2182a20
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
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
private:
    // XP2 declaration 0x2182fb0
    GameCore::AI::Religious & AddReligiousAi(GameCore::PlayerTypes player);
    // XP2 declaration 0x2183120
    void RemoveReligiousAi(GameCore::PlayerTypes player);
public:
    // XP2 declaration 0x2183190
    // DWARF: static FAutoArchive * CreateMajorCivReligious(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static ::FAutoArchive * CreateMajorCivReligious(::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x2183220
    // DWARF: static bool DestroyMajorCivReligious(FAutoArchiveHeader & destroyArchive);
    static bool DestroyMajorCivReligious(::FAutoArchiveHeader & destroyArchive);
private:
    ReligiousArray m_aPlayerReligious;  // 0x0
};

} // namespace GameCore::AI
