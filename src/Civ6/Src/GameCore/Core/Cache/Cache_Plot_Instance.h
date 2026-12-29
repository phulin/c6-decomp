#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class CityAttributes; }

namespace GameCore::Cache::Map::Plot {

using CityAttributes = GameCore::Map::Plot::CityAttributes;

} // namespace GameCore::Cache::Map::Plot

namespace Data { class VariantContainer; }
namespace GameCore::Cache::Map { class CityPlots; }
namespace GameCore::Cache::Map::EventStream { struct PlotAppealEntryValue; }
namespace GameCore::Cache::Map::EventStream { class PlotEntry; }
namespace GameCore::Cache::Map::EventStream { class PlotPropertiesEntry; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map::Plot::Reflection { struct CityAttributes1; }
namespace GameCore::Map::Plot::Reflection { struct Constants1; }
namespace GameCore::Map::Plot::Reflection { struct TerrainVis1; }
namespace GameCore::Map::Plot::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Map::Plot {

class Instance : public GameCore::Map::Plot::Instance {
    friend class GameCore::Cache::Map::CityPlots;
protected:
    GameCore::Map::Plot::Reflection::CacheVariants1 m_kCacheVariants;
    GameCore::Map::Plot::Instance::PropertyMap * m_pkCachedProperties;
public:
    // XP2 declaration 0x27f7df0
    Instance();
    // XP2 declaration 0x27f7e20
    // XP2 declaration 0x27f7e50
    virtual ~Instance();
    // XP2 declaration 0x27f7e70
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x27f7e80
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x27f8c90
    virtual int GetMovementCost() const;
    // XP2 declaration 0x27f8ca0
    virtual int GetDefenseModifier() const;
    // XP2 declaration 0x27f8cb0
    virtual int GetAppeal() const;
    // XP2 declaration 0x27f8b30
    virtual const GameCore::Cache::Map::Plot::CityAttributes & GetCityAttributes() const;
    // XP2 declaration 0x27f8b40
    virtual GameCore::Cache::Map::Plot::CityAttributes & EditCityAttributes();
    // XP2 declaration 0x27f8b90
    virtual const GameCore::Map::Plot::Instance::PropertyMap & GetDynamicProperties() const;
    // XP2 declaration 0x27f8bd0
    virtual const GameCore::Map::IInstance & GetMap() const;
    // XP2 declaration 0x27f8be0
    virtual GameCore::Map::IInstance & EditMap();
    // XP2 declaration 0x27f7e90
    void Initialize(const GameCore::Map::Plot::Instance * pkPlot, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f81c0
    void Update(const GameCore::Map::Plot::Instance * pkPlot, bool bUpdateChildObjects);
    // XP2 declaration 0x27f8250
    void Update(const GameCore::Cache::Map::EventStream::PlotEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27f82e0
    void Update(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27f8460
    void Update(const GameCore::Cache::Map::EventStream::PlotAppealEntryValue & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x2cc9c40
    bool IsChokepoint() const;
    // XP2 declaration 0x27f8c60
    int GetWorkerCount() const;
    // XP2 declaration 0x27993a0
    bool IsValidFoundLocation() const;
    // XP2 declaration 0x27f8c70
    bool IsForcedWorkedState() const;
    // XP2 declaration 0x27f8bf0
    const GameCore::Map::Plot::Instance::PropertyMap & GetCachedProperties() const;
    // XP2 declaration 0x27f8c10
    const GameCore::Map::Plot::Instance::PropertyMap & GetCachedProperties(uint hKey) const;
    // XP2 declaration 0x27f8300
    void SetCachedProperties(uint hKey, const ::Data::VariantContainer & kContainer);
    // XP2 declaration 0x27f8440
    void ClearCachedProperties(uint hKey);
    // XP2 declaration 0x27f8670
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27f7f40
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Constants1 * pkData);
    // XP2 declaration 0x27f8040
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27f8470
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::TerrainVis1 * pkData);
    // XP2 declaration 0x27f80f0
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CacheVariants1 * pkData);
    // XP2 declaration 0x27f8a40
    void Fill(GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x27f8890
    void Fill(GameCore::Map::Plot::Reflection::Constants1 * pkData) const;
    // XP2 declaration 0x27f8990
    void Fill(GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x27f8690
    void Fill(GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) const;
    // XP2 declaration 0x27f8a60
    void Fill(GameCore::Map::Plot::Reflection::CacheVariants1 * pkData) const;
protected:
    // XP2 declaration 0x27f8b60
    virtual void ClearCityAttributes();
    // XP2 declaration 0x27f8b80
    virtual void InitializeCityAttributes();
};

inline int Instance::GetMovementCost() const {
    return m_kCacheVariants.m_iMovementCost;
}
}
namespace GameCore::Cache::Map::Plot {
inline int Instance::GetDefenseModifier() const {
    return m_kCacheVariants.m_iDefenseModifier;
}
}
namespace GameCore::Cache::Map::Plot {
inline bool Instance::IsChokepoint() const {
    return m_kCacheVariants.m_bChokepoint;
}
}
namespace GameCore::Cache::Map::Plot {
inline int Instance::GetWorkerCount() const {
    return m_kCacheVariants.m_cWorkerCount;
}
}
namespace GameCore::Cache::Map::Plot {
inline bool Instance::IsValidFoundLocation() const {
    return m_kCacheVariants.m_bValidFoundLocation;
}
}
namespace GameCore::Cache::Map::Plot {
inline bool Instance::IsForcedWorkedState() const {
    return m_kCacheVariants.m_bWorkedOverride;
}
}

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"

#include "Host/Windows/Data/TypedVariantSingle.hpp"

namespace Data {

inline void CopyPlotProperty(TypedVariantKeyedContainer& properties, unsigned int key, const VariantContainer& source) {
    properties.RemoveVariant(key);
    TypedVariant value;
    auto* owner = properties.GetManager();
    switch (source.GetType()) {
    case VariantContainerTypes::TYPED_VARIANT_SINGLE:
        properties.SetVariant(key, static_cast<const TypedVariantSingle&>(source).GetVariant());
        return;
    case VariantContainerTypes::TYPED_VARIANT_MAP:
        owner->CreateVariantMap(value);
        static_cast<TypedVariantMap*>(value)->Copy(static_cast<const TypedVariantMap&>(source), nullptr, false);
        break;
    case VariantContainerTypes::TYPED_VARIANT_VECTOR_MAP:
        owner->CreateVariantVectorMap(value);
        static_cast<TypedVariantVectorMap*>(value)->Copy(static_cast<const TypedVariantVectorMap&>(source), nullptr, false);
        break;
    case VariantContainerTypes::TYPED_VARIANT_VECTOR:
        owner->CreateVariantVector(value);
        static_cast<TypedVariantVector*>(value)->Copy(static_cast<const TypedVariantVector&>(source));
        break;
    default:
        return;
    }
    properties.SetVariant(key, std::move(value));
}

} // namespace Data

namespace GameCore::Cache::Map::Plot {

// Linux XP2 RVA 0x27f8cb0
inline int Instance::GetAppeal() const {
    return m_kVariants.m_iPlotAppeal;
}

} // namespace GameCore::Cache::Map::Plot
