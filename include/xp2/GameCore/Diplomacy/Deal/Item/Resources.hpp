#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Deal/Item/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

class Resources : public GameCore::Diplomacy::Deal::Item::Instance {
public:
    // XP2 declaration 0x2c72d70
    virtual ~Resources();
    // XP2 declaration 0x2c72f50
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c73780
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c737c0
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
private:
    int m_iAmount;  // 0x8c
    unsigned int ms_uiTypeHash;
};

} // namespace xp2::GameCore::Diplomacy::Deal::Item
