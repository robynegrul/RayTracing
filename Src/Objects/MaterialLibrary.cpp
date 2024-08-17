#pragma once

#include "MaterialLibrary.h"

void MaterialLibrary::AddMaterial(const std::string& name, const Material& material)
{
    m_Indices[name] = m_Materials.size();
    m_Materials.push_back(material);
}

size_t MaterialLibrary::GetMaterialIndex(const std::string& name) const
{
    return m_Indices.contains(name) ? m_Indices.at(name) : 0;
}

const Material& MaterialLibrary::GetMaterial(const std::string& name) const
{
    return m_Indices.contains(name) ? m_Materials[m_Indices.at(name)] : m_Materials[0];
}

const Material &MaterialLibrary::GetMaterial(size_t index) const
{
    return m_Materials.at(index);
}
