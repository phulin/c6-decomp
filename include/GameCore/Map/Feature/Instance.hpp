#pragma once

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore {
enum class DirectionTypes : int;
enum class FeatureTypes : int;
}
namespace GameCore::Map {
struct FeatureLayout;
namespace Plot { struct Instance; }
}

namespace GameCore::Map::Feature {

// Linux XP2 DWARF 0x750fc6c.
class Instance {
    using PropertyMap = Data::TypedVariantKeyedContainer;

protected:
    Plot::Instance* m_pkOwner;

public:
    Instance();
    Instance(Plot::Instance*);
    bool IsValid() const;
    FeatureTypes GetType() const;
    const FeatureLayout* GetLayout() const;
    DirectionTypes GetDirection() const;
    void SetDirection(DirectionTypes);
    const PropertyMap& GetProperties() const;
    PropertyMap& EditProperties();
};

static_assert(sizeof(Instance) == 0x8);

} // namespace GameCore::Map::Feature
