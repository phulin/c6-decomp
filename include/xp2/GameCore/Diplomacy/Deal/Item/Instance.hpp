#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

class Instance {
public:
    // XP2 declaration 0x2c71d80
    // XP2 declaration 0x2c71da0
    virtual ~Instance();
    // XP2 declaration 0x2c72520
    virtual const char * GetSubTypeID(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c72530
    virtual const char * GetSubTypeNameID(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c72540
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c72550
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c726a0
    virtual void MakeLoggingDescription(char * pszBuffer, unsigned int uiBufferSize);
private:
    GameCore::Diplomacy::Deal::Instance * m_pkParentDeal;  // 0x8
    unsigned int m_id;  // 0x10
    unsigned int m_uiParentID;  // 0x14
    GameCore::Diplomacy::Deal::Item::Types m_eType;  // 0x18
    unsigned int m_uiSubType;  // 0x1c
    int m_iEnactTurn;  // 0x20
    int m_iDuration;  // 0x24
    GameCore::PlayerTypes m_eFromPlayer;  // 0x28
    GameCore::PlayerTypes m_eToPlayer;  // 0x2c
    xp2::Type<"GameCore::Diplomacy::Deal::Item::Instance::ParameterSet"> m_kParameters;  // 0x30
    bool m_bFromRenewed;  // 0x88
    bool m_bToRenewed;  // 0x89
    bool m_bIsLocked;  // 0x8a
    bool m_bIsUnacceptable;  // 0x8b
};

} // namespace xp2::GameCore::Diplomacy::Deal::Item
