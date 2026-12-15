#include "EntityShaderSourceManager.h"

#include "Except.h"
#include "Logger.h"

LDDrift::EntityShaderSourceManager::EntityShaderSourceManager() = default;

LDDrift::EntityShaderSourceManager::~EntityShaderSourceManager() = default;

std::optional<std::size_t> LDDrift::EntityShaderSourceManager::FindEntityShaderSource(const std::uint64_t id) const {
    for (std::size_t ShaderSource = 0; ShaderSource < sources.size(); ++ShaderSource) {
        if (sources[ShaderSource].ID == id) {
            return ShaderSource;
        }
    }
    return std::nullopt;
}

void LDDrift::EntityShaderSourceManager::AddShaderSource(const EntityShaderSource& entityShaderSource) {
    if (FindEntityShaderSource(entityShaderSource.ID) == std::nullopt) {
        sources.push_back(entityShaderSource);
    }
}

void LDDrift::EntityShaderSourceManager::RemoveShaderSource(const std::uint64_t id) {
    const auto FoundResult = FindEntityShaderSource(id);
    if (FoundResult.has_value()) {
        sources.erase(sources.begin() + static_cast<DeferenceType>(FoundResult.value()));
    }
}

void LDDrift::EntityShaderSourceManager::RemoveShaderSourceFromID(const std::uint64_t id,
                                                                  const ShaderSourceType& type) {
    const auto FoundResult = FindEntityShaderSource(id);
    if (FoundResult.has_value()) {
        if (type == LDDrift::ShaderSourceType::VertexShader) {
            sources[FoundResult.value()].VertexShaderSource = std::nullopt;
        } else if (type == LDDrift::ShaderSourceType::FragmentShader) {
            sources[FoundResult.value()].FragmentShaderSource = std::nullopt;
        }
    }
}

void LDDrift::EntityShaderSourceManager::Reset() {
    sources.clear();
}

std::optional<std::string> LDDrift::EntityShaderSourceManager::GetShaderSource(
    const std::uint64_t id, const ShaderSourceType& type) {
    const auto FoundResult = FindEntityShaderSource(id);
    if (FoundResult.has_value()) {
        if (type == LDDrift::ShaderSourceType::VertexShader) {
            return sources[FoundResult.value()].VertexShaderSource;
        } else if (type == LDDrift::ShaderSourceType::FragmentShader) {
            return sources[FoundResult.value()].FragmentShaderSource;
        }
    }
    return std::nullopt;
}

bool LDDrift::EntityShaderSourceManager::IsUseVertexShader(const std::uint64_t id) const {
    const auto FoundResult = FindEntityShaderSource(id);
    if (FoundResult.has_value()) {
        return sources[FoundResult.value()].VertexShaderSource != std::nullopt;
    }
    throw LDDrift::Except(ENGINE_PROGRAM, ENTITY_SHADER_SOURCE_MANAGER_SYSTEM,
                          "can not find entity with id - entity id: " + std::to_string(id));
}

bool LDDrift::EntityShaderSourceManager::IsUseFragmentShader(const std::uint64_t id) const {
    const auto FoundResult = FindEntityShaderSource(id);
    if (FoundResult.has_value()) {
        return sources[FoundResult.value()].FragmentShaderSource != std::nullopt;
    }
    throw LDDrift::Except(ENGINE_PROGRAM, ENTITY_SHADER_SOURCE_MANAGER_SYSTEM,
                          "can not find entity with id - entity id: " + std::to_string(id));
}
