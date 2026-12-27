#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Governor { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GovernorPromotionTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class CityHasGovernorWithXTitles final : public GameEffects::Requirements::SimpleRequirement {
    bool m_Established;
    int m_Amount;
    GameCore::Message::Handle m_OnGovernorEstablished;
    GameCore::Message::Handle m_OnGovernorRemoved;
    GameCore::Message::Handle m_OnGovernorPromoted;
public:
    // XP2 declaration 0x23b18e0
    // XP2 declaration 0x23b1990
    virtual ~CityHasGovernorWithXTitles();
    // XP2 declaration 0x23b1640
    static const char * GetTypeName();
    // XP2 declaration 0x23b1650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b1660
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b19b0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b1a50
    void OnGovernorEstablished(const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city);
    // XP2 declaration 0x23b1ad0
    void OnGovernorRemoved(const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city);
    // XP2 declaration 0x23b1b50
    void OnGovernorPromoted(const GameCore::Governor::Instance * governor, GameCore::GovernorPromotionTypes ePromotion);
};

} // namespace GameEffects::Requirements
