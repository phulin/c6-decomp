#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit {

enum TemplateType { NO_TEMPLATE = -1, };

} // namespace GameCore::Unit

namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore { struct LayeredPlotCoord; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class UnitID; }
namespace GameCore::Player { class Units; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantMap.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Unit {

class IInstance : public GameCore::Interfaces::ICore {
    friend class GameCore::Cache::Unit::Instance;
    friend class GameCore::Player::Units;
protected:
    FAutoArchiveClassContainer<GameCore::Unit::IInstance> m_syncArchive;
    GameCore::Definition::UnitReference m_kDefinitionRef;
    FAutoVariable<unsigned int, GameCore::Unit::IInstance> m_id;
    FAutoVariable<GameCore::UnitTypes, GameCore::Unit::IInstance> m_eTypeIndex;
    FAutoVariable<GameCore::UnitAITypes, GameCore::Unit::IInstance> m_eAIType;
    FAutoVariable<GameCore::PlotCoord, GameCore::Unit::IInstance> m_kLocation;
    FAutoVariable<GameCore::DirectionTypes, GameCore::Unit::IInstance> m_eFacingDirection;
    FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance> m_eOwner;
    FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance> m_eOriginalOwner;
    FAutoVariable<::Data::VariantMap, GameCore::Unit::IInstance> m_kAttributes;
    FAutoVariable<::Data::TypedVariantMap, GameCore::Unit::IInstance> m_kProperties;
    FAutoVariable<bool, GameCore::Unit::IInstance> m_bProcessedTurn;
public:
    // XP2 declaration 0x2c1c180
    IInstance();
    // XP2 declaration 0x2c1c590
    // XP2 declaration 0x2c1c630
    virtual ~IInstance();
    // XP2 declaration 0x2021490
    uint GetID() const;
    // XP2 declaration 0x20e82e0
    GameCore::Player::UnitID GetComponentID() const;
    // XP2 declaration 0x1fe4ef0
    GameCore::UnitTypes GetType() const;
    // XP2 declaration 0x1fe4de0
    GameCore::UnitAITypes GetAIType() const;
    // XP2 declaration 0x20037c0
    GameCore::Definition::UnitReference GetDefinition() const;
    // XP2 declaration 0x2004620
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x2c1c790
    uint GetLocationLayer() const;
    // XP2 declaration 0x21a3c40
    GameCore::LayeredPlotCoord GetLayeredLocation() const;
    // XP2 declaration 0x213cd10
    int GetX() const;
    // XP2 declaration 0x213cd20
    int GetY() const;
    // XP2 declaration 0x2c1c820
    const GameCore::Map::Plot::Instance * GetPlot() const;
    // XP2 declaration 0x2004670
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x26b0c20
    GameCore::PlayerTypes GetOriginalOwner() const;
    // XP2 declaration 0x2c1c740
    bool IsHuman() const;
    // XP2 declaration 0x2c1c760
    bool IsAI() const;
    // XP2 declaration 0x20214c0
    bool HasProcessedTurn() const;
    const ::Data::VariantMap & GetAttributes() const;
    // XP2 declaration 0x2421a00
    const ::Data::TypedVariantMap & GetDynamicProperties() const;
protected:
    // XP2 declaration 0x2c1c640
    virtual bool Initialize(GameCore::UnitTypes eUnitType);
    // XP2 declaration 0x2c1c6e0
    void InitializeDefinition(GameCore::UnitTypes eUnitType);
    // XP2 declaration 0x2c1c850
    virtual void InitializePostLoad();
};

} // namespace GameCore::Unit

namespace GameCore::Unit {

// Linux XP2 RVA 0x2021490
inline uint IInstance::GetID() const {
    return m_id.get();
}

// Linux XP2 RVA 0x2004670
inline PlayerTypes IInstance::GetOwner() const {
    return m_eOwner.get();
}

// Linux XP2 RVA 0x26b0c20
inline PlayerTypes IInstance::GetOriginalOwner() const {
    return m_eOriginalOwner.get();
}

// Linux XP2 RVA 0x2004620
inline const PlotCoord& IInstance::GetLocation() const {
    return m_kLocation.get();
}

// Linux XP2 RVA 0x20037c0
inline Definition::UnitReference IInstance::GetDefinition() const {
    return m_kDefinitionRef;
}

} // namespace GameCore::Unit

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x20e82e0
inline GameCore::Player::UnitID IInstance::GetComponentID() const {
    return Player::UnitID(m_eOwner.get(), m_id.get());
}

inline UnitAITypes IInstance::GetAIType() const {
    return m_eAIType.get();
}
}
namespace GameCore::Unit {
inline bool IInstance::HasProcessedTurn() const {
    return m_bProcessedTurn.get();
}
}
namespace GameCore::Unit {
inline const ::Data::TypedVariantMap& IInstance::GetDynamicProperties() const {
    return m_kProperties.get();
}
}
namespace GameCore::Unit {
inline LayeredPlotCoord IInstance::GetLayeredLocation() const {
    return LayeredPlotCoord(m_kLocation.get(), GetLocationLayer());
}
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x1fe4ef0
inline UnitTypes IInstance::GetType() const {
    return m_eTypeIndex.get();
}

// Linux XP2 RVA 0x213cd10
inline int IInstance::GetX() const {
    return m_kLocation.get().x;
}

// Linux XP2 RVA 0x213cd20
inline int IInstance::GetY() const {
    return m_kLocation.get().y;
}

} // namespace GameCore::Unit
