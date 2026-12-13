#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::Route::Instance
namespace GameCore::Map::Route {
class Instance {
private:
    using PropertyMap = Data::TypedVariantKeyedContainer;
public:
    // No separate body
    Instance();
    // XP2 declaration 0x2bcae80
    Instance(GameCore::Map::Plot::Instance * pkOwner);
    // No separate body
    bool IsValid() const;
    // XP2 declaration 0x2bcf310
    GameCore::Map::Route::Connections GetExplicitConnections() const;
    // XP2 declaration 0x2bcf360
    const GameCore::Map::Route::Instance::PropertyMap & GetProperties() const;
    // XP2 declaration 0x2bcf380
    GameCore::Map::Route::Instance::PropertyMap & EditProperties();
protected:
    GameCore::Map::Plot::Instance * m_pkOwner;  // offset 0x0
};
}
#endif // XP2 scaffold
