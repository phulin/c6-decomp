#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Deal/Item/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

class Favor : public GameCore::Diplomacy::Deal::Item::Instance {
public:
    // XP2 declaration 0x2c702b0
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c702e0
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c70400
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c70450
    virtual ~Favor();
private:
    int m_iAmount;  // 0x8c
    unsigned int ms_uiTypeHash;
};

} // namespace xp2::GameCore::Diplomacy::Deal::Item
