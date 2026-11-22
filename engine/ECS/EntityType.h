
#pragma once
#include <string>

enum class EntityType
{
    Empty,
    Cube,
    Sphere,
    Light
};

struct CreateEntityRequest
{
    EntityType type;
    std::string name;
};