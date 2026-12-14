#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Mod/CommonData.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

class MetaData : public GameCore::WorldBuilder::Mod::CommonData {
public:
    // XP2 declaration 0x2d67390
    MetaData();
    // XP2 declaration 0x2d67460
    void Clear();
    // XP2 declaration 0x2d674c0
    void SetID(const Types::GUID & kGUID);
    // XP2 declaration 0x2d67510
    void SetVersion(unsigned int uiVersion);
    // XP2 declaration 0x2d67530
    void SetType(const char * pszType);
    // XP2 declaration 0x2d67540
    void SetTitle(const char * pszTitle);
    // XP2 declaration 0x2d67550
    void SetTeaser(const char * pszTeaser);
    // XP2 declaration 0x2d67560
    void SetDescription(const char * pszDescription);
    // XP2 declaration 0x2d67570
    void SetAuthors(const char * pszAuthors);
    // XP2 declaration 0x2d67580
    void SetSpecialThanks(const char * pszSpecialThanks);
    // XP2 declaration 0x2d68360
    ~MetaData();
    // XP2 declaration 0x2d69ab0
    Types::GUID GetID() const;
    // XP2 declaration 0x2d69ac0
    unsigned int GetVersion() const;
    // XP2 declaration 0x2d69ad0
    const String::BasicU8 & GetTitle() const;
    // XP2 declaration 0x2d69ae0
    const String::BasicU8 & GetType() const;
    // XP2 declaration 0x2d69af0
    const String::BasicU8 & GetTeaser() const;
    // XP2 declaration 0x2d69b00
    const String::BasicU8 & GetDescription() const;
    // XP2 declaration 0x2d69b10
    const String::BasicU8 & GetAuthors() const;
    // XP2 declaration 0x2d69b20
    const String::BasicU8 & GetSpecialThanks() const;
private:
    Types::GUID m_id;  // 0x4
    unsigned int m_uiVersion;  // 0x14
    String::BasicU8 m_szType;  // 0x18
    String::BasicU8 m_szTitle;  // 0x20
    String::BasicU8 m_szTeaser;  // 0x28
    String::BasicU8 m_szDescription;  // 0x30
    String::BasicU8 m_szAuthors;  // 0x38
    String::BasicU8 m_szSpecialThanks;  // 0x40
};

} // namespace xp2::GameCore::WorldBuilder::Mod
