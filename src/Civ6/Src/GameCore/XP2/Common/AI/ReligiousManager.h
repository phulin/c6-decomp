#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
class FAutoArchive;
class FAutoArchiveHeader;
namespace GameCore::AI { class Religious; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::AI { class ReligiousManager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::ReligiousManager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::ReligiousManager &);
}

namespace GameCore::AI {

class ReligiousManager {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::ReligiousManager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::ReligiousManager &);
    using ReligiousPtr = std::unique_ptr<GameCore::AI::Religious, std::default_delete<GameCore::AI::Religious> >;
    using ReligiousArray = eastl::vector<std::unique_ptr<GameCore::AI::Religious, std::default_delete<GameCore::AI::Religious> >, eastl::allocator>;
    GameCore::AI::ReligiousManager::ReligiousArray m_aPlayerReligious;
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
    static FAutoArchive * CreateMajorCivReligious(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData);
    // XP2 declaration 0x2183220
    static bool DestroyMajorCivReligious(FAutoArchiveHeader & destroyArchive);
private:
    ReligiousManager(const GameCore::AI::ReligiousManager &);
    GameCore::AI::ReligiousManager & operator=(const GameCore::AI::ReligiousManager &);
    // XP2 declaration 0x2182fb0
    GameCore::AI::Religious & AddReligiousAi(GameCore::PlayerTypes player);
    // XP2 declaration 0x2183120
    void RemoveReligiousAi(GameCore::PlayerTypes player);
};

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

namespace GameCore::AI {
inline const Religious& ReligiousManager::GetReligiousAi(PlayerTypes player) const {
    for (const auto& pkReligion : m_aPlayerReligious) {
        if (pkReligion->GetOwner() == player) return *pkReligion;
    }
    return *m_aPlayerReligious[0];
}
}
