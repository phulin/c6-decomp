#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Deal/Item/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

class Gold : public GameCore::Diplomacy::Deal::Item::Instance {
public:
    // XP2 declaration 0x2c70bf0
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c70c20
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c70e10
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c70ec0
    virtual ~Gold();
private:
    int m_iAmount;  // 0x8c
    unsigned int ms_uiTypeHash;
};

} // namespace xp2::GameCore::Diplomacy::Deal::Item
