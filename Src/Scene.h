#pragma once

#include "rtpch.h"

#include "Objects/MaterialLibrary.h"
#include "Objects/Sphere.h"
#include "Objects/Triangle.h"

class Scene
{
public:
    Scene() = default;
    ~Scene() = default;

    void AddObject(const Ref<HittableObject>& object) { m_Objects.push_back(object); }
    const std::vector<Ref<HittableObject>>& GetObjects() const { return m_Objects; }

    void AddMaterials(const std::vector<std::pair<std::string, Material>>& materials) {
        for (auto&& [name, material] : materials) {
            AddMaterial(name, material);
        }
    }
    void AddMaterial(const std::string& name, const Material& material) { m_Materials.AddMaterial(name, material); }
    const std::vector<Material>& GetMaterials() const { return m_Materials.GetMaterials(); }

    size_t GetMaterialIndex(const std::string& name) const { return m_Materials.GetMaterialIndex(name); }
    const Material& GetMaterial(const std::string& name) const { return m_Materials.GetMaterial(name); }
    const Material& GetMaterial(size_t index) const { return m_Materials.GetMaterial(index); }
private:
    std::vector<Ref<HittableObject>> m_Objects;
    MaterialLibrary m_Materials;
};
