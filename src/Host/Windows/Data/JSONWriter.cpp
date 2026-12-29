// The XP2 JSON serializers use RapidJSON's UTF-8 string buffer writer.
// Keep its release assertion settings local to this translation unit.
#ifndef NDEBUG
#define NDEBUG
#endif
#include "../rapidjson/document.h"
#include "../rapidjson/prettywriter.h"

namespace Data {

// The serializer table holds a constant UTF-8 name and its byte count.
struct VariantTypeName {
    const char* text;
    unsigned length;

    operator rapidjson::Value::StringRefType() const {
        return rapidjson::StringRef(text, length);
    }
};

} // namespace Data

namespace rapidjson {

template class Writer<StringBuffer>;
template class PrettyWriter<StringBuffer>;
template class GenericValue<UTF8<>>;
template class GenericDocument<UTF8<>>;
template bool Value::Accept<PrettyWriter<StringBuffer>>(PrettyWriter<StringBuffer>&) const;
template Value& Value::AddMember<int>(StringRefType, int, AllocatorType&);
template Value& Value::AddMember<bool>(StringRefType, bool, AllocatorType&);
template Value& Value::AddMember<::Data::VariantTypeName>(StringRefType, ::Data::VariantTypeName, AllocatorType&);

} // namespace rapidjson
