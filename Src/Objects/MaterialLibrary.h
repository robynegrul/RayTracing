#pragma once

#include "rtpch.h"
#include "Material.h"

class MaterialLibrary
{
public:
    MaterialLibrary() = default;
    ~MaterialLibrary() = default;

    void AddMaterial(const std::string& name, const Material& material);
    const std::vector<Material>& GetMaterials() const { return m_Materials; }

    size_t GetMaterialIndex(const std::string& name) const;

    const Material& GetMaterial(const std::string& name) const;
    const Material& GetMaterial(size_t index) const;
private:
    std::unordered_map<std::string, size_t> m_Indices = { { "Default", 0 } };
    std::vector<Material> m_Materials = { Material{} };
};