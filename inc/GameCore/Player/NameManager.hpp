#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/DiplomaticSourceTypes.hpp"
#include "GameCore/Random.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Player { class NameManager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::NameManager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::NameManager &);
}

namespace GameCore::Player {

class NameManager {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::NameManager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::NameManager &);
    FAutoArchiveClassContainer<GameCore::Player::NameManager> m_syncArchive;
    GameCore::Player::Instance * m_pPlayer;
    FAutoVariable<::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::NameManager> m_aiCitizenNameUsageCount;
public:
    // XP2 declaration 0x2b550f0
    NameManager(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2b551b0
    void Initialize();
    // XP2 declaration 0x2b55210
    void Uninitialize();
    // XP2 declaration 0x2b55220
    int GetNextCitizenNameIndex(GameCore::Random::RandomNumberDelegate * rndFcn, GameCore::DiplomaticSourceTypes eSourceType);
    // XP2 declaration 0x2b55510
    const char * GetNextCitizenName(GameCore::Random::RandomNumberDelegate * rndFcn, GameCore::DiplomaticSourceTypes eSourceType);
    // XP2 declaration 0x2b55540
    const char * GetCitizenNameFromIndex(int iIndex) const;
    // XP2 declaration 0x2b555d0
    int GetIndexFromCitizenName(const char * szName) const;
private:
    // XP2 declaration 0x2b55040
    void PadNameUsageCount();
};

} // namespace GameCore::Player
