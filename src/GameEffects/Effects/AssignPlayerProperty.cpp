#include "GameEffects/Effects/AssignPlayerProperty.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameEffects/Effects/Property.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235db70
const char* AssignPlayerProperty::GetTypeName() { return "EFFECT_ASSIGN_PLAYER_PROPERTY"; }

// Linux XP2 RVA 0x235db80
void AssignPlayerProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24d01d0
AssignPlayerProperty::AssignPlayerProperty(Simulation::Modifiers::WorldBindings& bindings) : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

// Linux XP2 RVA 0x2433a50
// Linux XP2 RVA 0x2433a80
AssignPlayerProperty::~AssignPlayerProperty() = default;

// Linux XP2 RVA 0x235db90
bool AssignPlayerProperty::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor arguments(definition, context);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = GameCore::Utilities::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x235dda0
bool AssignPlayerProperty::Apply(const Player& object) {
    auto* player = data_.terrain.world.build.game.grants.game.GetPlayer(object.GetID());
    if (player != &object) return false;
    auto& properties = player->EditDynamicProperties();
    return Simulation::Modifiers::Property::write(properties, m_Key, m_Value, m_Value,
                                          Simulation::Modifiers::Property::Storage::player_buffer);
}

// Linux XP2 RVA 0x235de80
bool AssignPlayerProperty::Remove(const Player& object) {
    auto* player = data_.terrain.world.build.game.grants.game.GetPlayer(object.GetID());
    if (player != &object) return false;
    auto& properties = player->EditDynamicProperties();
    if (m_RemoveValue.empty()) {
        properties.RemoveVariant(m_Key);
        return true;
    }
    return Simulation::Modifiers::Property::write(properties, m_Key, m_Value, m_RemoveValue,
                                          Simulation::Modifiers::Property::Storage::player_buffer);
}

} // namespace GameEffects::Effects

namespace Simulation::Modifiers::Property {

bool write(Data::TypedVariantMap& properties, std::uint32_t key, const std::string& original,
           const std::string& value, Storage storage) {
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
