#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/WMDTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Player { class WMDs; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::WMDs &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::WMDs &);
}

namespace GameCore::Player {

class WMDs {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::WMDs &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::WMDs &);
    FAutoArchiveClassContainer<GameCore::Player::WMDs> m_syncArchive;
    GameCore::Player::Instance * m_pkParent;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::WMDs> m_aiWMDs;
    FAutoVariable<unsigned int, GameCore::Player::WMDs> m_uiWMDArraySize;
public:
    // XP2 declaration 0x2bc6050
    WMDs(GameCore::Player::Instance * pkParent);
    // XP2 declaration 0x2bc6140
    ~WMDs() = default;
    // XP2 declaration 0x2bc6170
    void Initialize(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2bc6260
    void Uninitialize();
    // XP2 declaration 0x2bc61e0
    void Reset();
    // XP2 declaration 0x2bc6270
    void ChangeWeaponCount(GameCore::WMDTypes eWMD, int iDelta);
    // XP2 declaration 0x2bc6300
    int GetWeaponCount(GameCore::WMDTypes eWMD) const;
    // XP2 declaration 0x2bc6330
    void SetWeaponCount(GameCore::WMDTypes eWMD, int iValue);
    // XP2 declaration 0x2bc6390
    bool CanDeployWMD(GameCore::WMDTypes eWMD) const;
    // XP2 declaration 0x2bc63c0
    int GetAllWMDCounts() const;
    // XP2 declaration 0x2bc6420
    void GetWMDCounts(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x27f6370
    int GetWMDListSize() const;
    // XP2 declaration 0x242b860
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > GetWMDs() const;
};

} // namespace GameCore::Player
