#pragma once

#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"
#include "xp2/types.hpp"
#include "Data/typed_variant.hpp"
#include "GameCore/Interfaces/ICore.hpp"

namespace GameCore::Unit {

class IInstance : public GameCore::Interfaces::ICore {
public:
    // XP2 declaration 0x2c1c590
    // XP2 declaration 0x2c1c630
    virtual ~IInstance();
    // XP2 declaration 0x2c1c760
    bool IsAI() const;
private:
    ::c6::FAutoArchiveClassContainer<GameCore::Unit::IInstance> m_syncArchive{*this, "Unit"};  // 0x8
    GameCore::Definition::UnitReference m_kDefinitionRef;  // 0xa0
    ::c6::FAutoVariable<unsigned int, GameCore::Unit::IInstance> m_id;  // 0xa8
    ::c6::FAutoVariable<GameCore::UnitTypes, GameCore::Unit::IInstance> m_eTypeIndex;  // 0xc0
    ::c6::FAutoVariable<GameCore::UnitAITypes, GameCore::Unit::IInstance> m_eAIType;  // 0xd8
    xp2::Type<"FAutoVariable<GameCore::PlotCoord, GameCore::Unit::IInstance>"> m_kLocation;  // 0xf0
    ::c6::FAutoVariable<GameCore::DirectionTypes, GameCore::Unit::IInstance> m_eFacingDirection;  // 0x108
    ::c6::FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance> m_eOwner;  // 0x120
    ::c6::FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance> m_eOriginalOwner;  // 0x138
    xp2::Type<"FAutoVariable<Data::VariantMap, GameCore::Unit::IInstance>"> m_kAttributes;  // 0x150
    ::c6::FAutoVariable<::Data::TypedVariantMap, GameCore::Unit::IInstance> m_kProperties;  // 0x1e8
    ::c6::FAutoVariable<bool, GameCore::Unit::IInstance> m_bProcessedTurn;  // 0x250
};

} // namespace GameCore::Unit
