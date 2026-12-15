#pragma once

#include "Serialization/GlobalAiStream.hpp"

#include "FAutoArchive.hpp"
#include <EASTL/vector.h>
#include <memory>
#include "XP2/Types.hpp"

namespace GameCore::AI { struct Religious; }

namespace GameCore::AI {

class ReligiousManager {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const ReligiousManager&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, ReligiousManager&);
    using ReligiousArray = eastl::vector<std::unique_ptr<Religious>>;
public:
    // XP2 declaration 0x2182a20
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    ReligiousManager();
    ~ReligiousManager();
    // XP2 declaration 0x2182a60
    ReligiousManager(GameCore::AI::ReligiousManager && rhs);
    // XP2 declaration 0x2182aa0
    GameCore::AI::ReligiousManager & operator=(GameCore::AI::ReligiousManager && rhs);
    void Initialize();
    bool empty() const;
    void Destroy();
    GameCore::AI::Religious & GetReligiousAi(GameCore::PlayerTypes player);
    const GameCore::AI::Religious & GetReligiousAi(GameCore::PlayerTypes player) const;
    void OnPlayerIntroduced(GameCore::PlayerTypes ePlayer);
private:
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
