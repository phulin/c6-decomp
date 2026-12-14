#pragma once

#include "Data/TypedVariant.hpp"
#include "GameEffects/LexicalConversion/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace Simulation::Modifiers::Property {

enum class Storage { scalar, player_buffer };

// Remove converts the replacement according to the original Value.
inline bool write(Data::TypedVariantMap& properties, std::uint32_t key, const std::string& original,
                  const std::string& value, Storage storage = Storage::scalar) {
    switch (LexicalConversion::GetLexicalType(original)) {
    case LexicalConversion::Integer: {
        int number = 0;
        GameEffects::LexicalConversion::Convert(value, number);
        if (storage == Storage::player_buffer)
            properties.SetOwnedBuffer(key, Data::VariantValueType::dvt_Int32, &number, sizeof(number), 1);
        else properties.SetVariant(key, number);
        return true;
    }
    case LexicalConversion::Decimal: {
        float number = 0;
        LexicalConversion::Convert(value, number);
        if (storage == Storage::player_buffer)
            properties.SetOwnedBuffer(key, Data::VariantValueType::dvt_Float, &number, sizeof(number), 1);
        else properties.SetVariant(key, number);
        return true;
    }
    case LexicalConversion::Text:
        properties.SetVariant(key, value.c_str());
        return true;
    default:
        return false;
    }
}

} // namespace Simulation::Modifiers::Property
