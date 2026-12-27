#pragma once

#include "Libraries.hpp"

#include "GameCore/WorldBuilder/Mod/CommonData.hpp"
#include "String/BasicT.hpp"
#include "String/BasicU8.hpp"
#include "Types/GUID.hpp"
#include "Types/guid_t.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Mod {

class MetaData : public GameCore::WorldBuilder::Mod::CommonData {
    ::Types::GUID m_id;
    uint m_uiVersion;
    ::String::BasicU8 m_szType;
    ::String::BasicU8 m_szTitle;
    ::String::BasicU8 m_szTeaser;
    ::String::BasicU8 m_szDescription;
    ::String::BasicU8 m_szAuthors;
    ::String::BasicU8 m_szSpecialThanks;
public:
    // XP2 declaration 0x2d67390
    MetaData();
    // XP2 declaration 0x2d69ab0
    ::Types::GUID GetID() const;
    // XP2 declaration 0x2d674c0
    void SetID(const ::Types::GUID & kGUID);
    // XP2 declaration 0x2d69ac0
    uint GetVersion() const;
    // XP2 declaration 0x2d67510
    void SetVersion(uint uiVersion);
    // XP2 declaration 0x2d69ae0
    const ::String::BasicU8 & GetType() const;
    // XP2 declaration 0x2d67530
    void SetType(const char * pszType);
    // XP2 declaration 0x2d69ad0
    const ::String::BasicU8 & GetTitle() const;
    // XP2 declaration 0x2d67540
    void SetTitle(const char * pszTitle);
    // XP2 declaration 0x2d69af0
    const ::String::BasicU8 & GetTeaser() const;
    // XP2 declaration 0x2d67550
    void SetTeaser(const char * pszTeaser);
    // XP2 declaration 0x2d69b00
    const ::String::BasicU8 & GetDescription() const;
    // XP2 declaration 0x2d67560
    void SetDescription(const char * pszDescription);
    // XP2 declaration 0x2d69b10
    const ::String::BasicU8 & GetAuthors() const;
    // XP2 declaration 0x2d67570
    void SetAuthors(const char * pszAuthors);
    // XP2 declaration 0x2d69b20
    const ::String::BasicU8 & GetSpecialThanks() const;
    // XP2 declaration 0x2d67580
    void SetSpecialThanks(const char * pszSpecialThanks);
    // XP2 declaration 0x2d67460
    void Clear();
};

} // namespace GameCore::WorldBuilder::Mod
