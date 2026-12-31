#include "GuidHash.h"

#include "Engine/Module/Guid/Guid.h"

size_t GuidHash::operator()(const Guid& guid) const
{
    return std::hash<std::string>()(guid.Value());
}
