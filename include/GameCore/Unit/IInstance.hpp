#pragma once

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/VariantMap.hpp"
#include "GameCore/Interfaces/ICore.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Unit {

class IInstance : public GameCore::Interfaces::ICore {
public:
    // XP2 declaration 0x2c1c590
    // XP2 declaration 0x2c1c630
    virtual ~IInstance();
    // XP2 declaration 0x2c1c760
    bool IsAI() const;
private:
    ::FAutoArchiveClassContainer<GameCore::Unit::IInstance> m_syncArchive{*this, "Unit"};  // 0x8
    GameCore::Definition::UnitReference m_kDefinitionRef;  // 0xa0
    ::FAutoVariable<unsigned int, GameCore::Unit::IInstance> m_id;  // 0xa8
    ::FAutoVariable<GameCore::UnitTypes, GameCore::Unit::IInstance> m_eTypeIndex;  // 0xc0
    ::FAutoVariable<GameCore::UnitAITypes, GameCore::Unit::IInstance> m_eAIType;  // 0xd8
    ::FAutoVariable<GameCore::PlotCoord, GameCore::Unit::IInstance> m_kLocation;  // 0xf0
    ::FAutoVariable<GameCore::DirectionTypes, GameCore::Unit::IInstance> m_eFacingDirection;  // 0x108
    ::FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance> m_eOwner;  // 0x120
    ::FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance> m_eOriginalOwner;  // 0x138
    ::FAutoVariable<::Data::VariantMap, GameCore::Unit::IInstance> m_kAttributes;  // 0x150
    ::FAutoVariable<::Data::TypedVariantMap, GameCore::Unit::IInstance> m_kProperties;  // 0x1e8
    ::FAutoVariable<bool, GameCore::Unit::IInstance> m_bProcessedTurn;  // 0x250
};

} // namespace GameCore::Unit
