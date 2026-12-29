#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
class FAutoArchive;
class FAutoArchiveHeader;
namespace GameCore::AI { class Espionage; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::AI { class EspionageManager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::EspionageManager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::EspionageManager &);
}

namespace GameCore::AI {

class EspionageManager {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::EspionageManager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::EspionageManager &);
    using EspionagePtr = std::unique_ptr<GameCore::AI::Espionage, std::default_delete<GameCore::AI::Espionage> >;
    using EspionageArray = eastl::vector<std::unique_ptr<GameCore::AI::Espionage, std::default_delete<GameCore::AI::Espionage> >, eastl::allocator>;
    GameCore::AI::EspionageManager::EspionageArray m_aPlayerEspionage;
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
    static FAutoArchive * CreateMajorCivEspionage(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData);
    // XP2 declaration 0x20b9c70
    static bool DestroyMajorCivEspionage(FAutoArchiveHeader & destroyArchive);
private:
    EspionageManager(const GameCore::AI::EspionageManager &);
    GameCore::AI::EspionageManager & operator=(const GameCore::AI::EspionageManager &);
    // XP2 declaration 0x20b99e0
    GameCore::AI::Espionage & AddEspionageAi(GameCore::PlayerTypes player);
    // XP2 declaration 0x20b9b60
    void RemoveEspionageAi(GameCore::PlayerTypes player);
};

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

namespace GameCore::AI {
inline const Espionage& EspionageManager::GetEspionageAi(GameCore::PlayerTypes player) const {
    for (const auto& pkReligion : m_aPlayerEspionage) {
        if (pkReligion->GetOwner() == player) return *pkReligion;
    }
    return *m_aPlayerEspionage[0];
}
}
