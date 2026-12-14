#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Map::Improvement {

namespace Properties {
enum class Types : int { Type = -753727512, Directions = -101016637, VisibilityState = -725446190 };
}

struct Instance {
    explicit Instance(Plot::Instance* pkOwner);
    [[nodiscard]] bool IsValid() const;
    [[nodiscard]] ImprovementTypes GetType() const;
    [[nodiscard]] PlayerTypes GetOwner() const;
    [[nodiscard]] IDType GetID() const;
    [[nodiscard]] bool HasDirection(DirectionTypes eDirection) const;
    [[nodiscard]] unsigned GetDirections() const;
    void SetDirection(DirectionTypes eDirection, bool bExclusive);
    [[nodiscard]] bool IsPillaged() const;

private:
    using PropertyMap = Data::TypedVariantKeyedContainer;
    Plot::Instance* m_pkOwner;

public:
    [[nodiscard]] const PropertyMap& GetProperties() const;
    [[nodiscard]] PropertyMap& EditProperties();
};

static_assert(sizeof(Instance) == 8);

} // namespace GameCore::Map::Improvement
