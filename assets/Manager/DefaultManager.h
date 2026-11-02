#pragma once

#include "Mesh.h"
#include "material.h"

class DefaultManager
{
public:
    static void Init(Mesh* cube, Mesh* sphere, Material* mat)
    {
        cubeMesh = cube;
        sphereMesh = sphere;
        defaultMaterial = mat;

        lshader.Init( "Resources/light.vs", "Resources/light.fs");

        defaultLightMaterial.shader = &lshader;
        defaultLightMaterial.color = glm::vec3(1.0f, 0.9f, 0.2f);
        defaultLightMaterial.useTexture = false;
    }

    static Mesh* GetCubeMesh()
    {
        return cubeMesh;
    }

    static Mesh* GetSphereMesh()
    {
        return sphereMesh;
    }

    static Material* GetDefaultMaterial()
    {
        return defaultMaterial;
    }

    static Material* GetDefaultLightMaterial()
    {
        return &defaultLightMaterial;
    }

private:
    static inline Shader lshader;
    static inline Material defaultLightMaterial;

    static inline Mesh* cubeMesh = nullptr;
    static inline Mesh* sphereMesh = nullptr;
    static inline Material* defaultMaterial = nullptr;
};