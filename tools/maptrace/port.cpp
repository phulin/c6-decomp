// What trace.c calls in the port library.

#include "Host/Scripting/Maps/Pangaea.hpp"

#include "Data/TypedVariantMap.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Map/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"

extern "C" __attribute__((visibility("default"))) int c6_generate_map() {
    return Host::Scripting::Maps::GenerateNativePangaea();
}

// Only changes an option the game already set, so a wrong name is an error.
extern "C" __attribute__((visibility("default"))) int c6_set_map_option(unsigned name, int value) {
    // The game does not export EditValues.
    auto& values = const_cast<Data::TypedVariantMap&>(
        GameCore::Context::Globals::GetContext()->GetConfiguration().GetMapConfiguration().GetValues());
    if (!values.FindVariant(name)) return 0;
    values.SetVariant(name, value);
    return 1;
}
